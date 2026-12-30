#include "CTestMCPProtocol.h"
#include "CMCPServer.h"
#include "CDebuggerServer.h"
#include "CDebuggerServerProtocol.h"
#include "CViewC64.h"
#include "CDebugInterface.h"
#include "CDebugMemoryCell.h"
#include "CTimelineNavigation.h"
#include "CDrive1541Control.h"
#include "C64DShutdown.h"
#include "SYS_Main.h"
#include <cstdio>
#include <cstring>
#include <limits>
#include <string>
#include <vector>
#include <future>
#include <thread>

using namespace nlohmann;

static char failureMsg[512];

// --- Shutdown test doubles -------------------------------------------------

static C64DShutdownRequest sRecordedShutdown;
static int sRecordedShutdownCount = 0;

static void RecordShutdown(const C64DShutdownRequest &request)
{
	sRecordedShutdown = request;
	sRecordedShutdownCount++;
}

// Swaps in a recording executor so a shutdown request never actually takes the
// test runner down, and restores the real one on every exit path. Installing an
// executor also clears the pending flag, so this arms a clean slate.
struct CShutdownExecutorGuard
{
	CShutdownExecutorGuard(C64DShutdownExecutorFn executor)
	{
		sRecordedShutdownCount = 0;
		sRecordedShutdown = C64DShutdownRequest();
		C64DSetShutdownExecutor(executor);
	}
	~CShutdownExecutorGuard()
	{
		C64DSetShutdownExecutor(NULL);
	}
};

// The shutdown is scheduled on its own thread, so the executor runs
// asynchronously. Returns true once the expected number of calls landed.
static bool WaitForShutdownCalls(int expected, int timeoutMs)
{
	for (int elapsed = 0; elapsed < timeoutMs; elapsed += 10)
	{
		if (sRecordedShutdownCount >= expected)
			return true;
		SYS_Sleep(10);
	}
	return sRecordedShutdownCount >= expected;
}

// CMCPServer registers its tools lazily.  Fake tool servers publish their own
// readiness separately; keep the real server available for later suite tests.
//
// Deliberately never stopped again: CDebuggerServerWebSockets does not survive
// a Start() after a Stop(), and later tests in the suite (CTestMCPBridge) need
// a server that is actually reachable on the port.
static void EnsureDebuggerServerPresent()
{
	if (viewC64 != NULL && viewC64->debuggerServer == NULL)
	{
		viewC64->DebuggerServerWebSocketsStart();
	}
}

// Publish the complete fake endpoint registry through the same readiness gate
// used by the application. RegisterDebuggerTools alone neither publishes the
// server nor completes lazy registration, so every request would wait ten seconds.
static void PrepareToolTestServer(CMCPServer &server, CDebuggerServer &debuggerServer)
{
	debuggerServer.SetEndpointRegistryReady(true);
	server.SetDebuggerServer(&debuggerServer);
}

// Stands in for the debugger server (or the bridge to a remote one) so the
// retro_shutdown tool can be exercised without a live websocket or a live app.
class CRecordingDebuggerServer : public CDebuggerServer
{
public:
	CRecordingDebuggerServer() : callCount(0) {}

	std::string lastFn;
	json lastParams;
	int callCount;

	virtual std::vector<char> *RunEndpointFunction(const std::string &endpointName, const std::string token,
												   json params, u8 *binaryData, int binaryDataSize)
	{
		lastFn = endpointName;
		lastParams = params;
		callCount++;

		json response;
		response["status"] = HTTP_OK;
		response["result"] = C64DShutdownRequestToJson(C64DParseShutdownParams(params, "test"));
		std::string raw = response.dump();
		return new std::vector<char>(raw.begin(), raw.end());
	}
};

// Answers every endpoint with one canned envelope, so the tool layer can be
// driven against endpoint failures without a live emulator behind it.
class CCannedDebuggerServer : public CDebuggerServer
{
public:
	CCannedDebuggerServer(const json &envelope) : envelope(envelope), callCount(0) {}

	json envelope;
	int callCount;
	std::string lastEndpointName;
	json lastParams;

	virtual std::vector<char> *RunEndpointFunction(const std::string &endpointName, const std::string token,
												   json params, u8 *binaryData, int binaryDataSize)
	{
		callCount++;
		lastEndpointName = endpointName;
		lastParams = params;
		std::string raw = envelope.dump();
		return new std::vector<char>(raw.begin(), raw.end());
	}
};

// Drives one tool through the public JSON-RPC entry point.
static json CallTool(CMCPServer &server, int id, const char *toolName, const json &arguments)
{
	json request;
	request["jsonrpc"] = "2.0";
	request["id"] = id;
	request["method"] = "tools/call";
	request["params"]["name"] = toolName;
	request["params"]["arguments"] = arguments;
	return server.HandleRequest(request);
}

// The MCP error text a tool call carried, or an empty string when it succeeded.
static std::string ToolErrorText(const json &response)
{
	if (!response.contains("result") || !response["result"].value("isError", false))
		return std::string();
	return response["result"]["content"][0].value("text", std::string());
}

class CTestMCPDebuggerServer : public CDebuggerServer
{
public:
	CTestMCPDebuggerServer()
	{
		numCalls = 0;
	}

	virtual std::vector<char> *RunEndpointFunction(const std::string& endpointName, const std::string token, nlohmann::json params, u8 *binaryData, int binaryDataSize)
	{
		numCalls++;
		lastEndpointName = endpointName;
		lastParams = params;
		if (endpointName.find("/readBlock") != std::string::npos)
		{
			json response = {{"status", 200}};
			std::string raw = response.dump();
			auto *result = new std::vector<char>(raw.begin(), raw.end());
			int size = params.at("size").get<int>();
			result->push_back('\0');
			for (int i = 0; i < size; i++)
				result->push_back(static_cast<char>((params.at("address").get<int>() + i) & 0xFF));
			return result;
		}

		json response;
		response["status"] = 200;
		response["result"]["pc"] = 0x1000;
		std::string responseStr = response.dump();
		return new std::vector<char>(responseStr.begin(), responseStr.end());
	}

	int numCalls;
	std::string lastEndpointName;
	json lastParams;
};


// Exercise the registered tool through tools/call, not a parallel validation model.
static bool TestMemoryReadProtocol()
{
	CTestMCPDebuggerServer debuggerServer;
	debuggerServer.SetEndpointRegistryReady(true);
	CMCPServer server;
	server.SetDebuggerServer(&debuggerServer);
	auto Call = [&](const json &args) -> json
	{
		return server.HandleRequest({{"jsonrpc", "2.0"}, {"id", 11}, {"method", "tools/call"},
			{"params", {{"name", "retro_memory_read"}, {"arguments", args}}}}).at("result");
	};

	json expected = {{"status", 200}, {"result", {{"data", "AAEC"}, {"encoding", "base64"}, {"byteCount", 3}}}};
	for (const char *platform : {"c64", "atari800", "nes"})
	{
		for (const char *space : {"", "cpu", "ram"})
		{
			if (std::string(space) == "ram" && std::string(platform) != "c64") continue;
			json args = {{"platform", platform}, {"address", 0}, {"length", 3}};
			if (space[0]) args["memorySpace"] = space;
			json result = Call(args);
			std::string endpoint = std::string(platform) + (std::string(space) == "ram" ? "/ram/readBlock" : "/cpu/memory/readBlock");
			if (result.value("isError", false) || debuggerServer.lastEndpointName != endpoint
				|| debuggerServer.lastParams != json({{"address", 0}, {"size", 3}})
				|| json::parse(result.at("content").at(0).at("text").get<std::string>()) != expected)
				return false;
		}
	}

	// Existing defaults and length-over-size precedence, including ignored malformed aliases.
	for (const json &args : std::vector<json>{
		{{"address", 0}}, {{"address", 0}, {"size", 1}},
		{{"address", 0}, {"length", 1}, {"size", false}}})
	{
		json result = Call(args);
		if (result.value("isError", false) || debuggerServer.lastEndpointName != "c64/cpu/memory/readBlock"
			|| debuggerServer.lastParams.at("size") != 1) return false;
	}

	for (const char *space : {"cpu", "ram"})
	{
		for (const json &range : std::vector<json>{
			{{"address", 65536}, {"length", 0}}, {{"address", 65535}, {"length", 1}},
			{{"address", 0}, {"length", 65536}}})
		{
			json args = range;
			args["memorySpace"] = space;
			json result = Call(args);
			if (result.value("isError", false)) return false;
			json payload = json::parse(result.at("content").at(0).at("text").get<std::string>());
			int size = range.at("length").get<int>();
			if (size == 0)
			{
				if (payload != json({{"status", 200}})) return false;
			}
			else if (payload.at("result").at("byteCount") != size
				|| payload.at("result").at("encoding") != "base64"
				|| payload.at("result").at("data").get<std::string>().size() != static_cast<size_t>((size + 2) / 3 * 4)
				|| (size == 1 && payload.at("result").at("data") != "/w==")) return false;
		}
	}

	std::vector<json> invalid = {
		true, 42, 1.5, "invalid", nullptr, json::array(),
		{{"address", 0}, {"memorySpace", "rom"}}, {{"address", 0}, {"memorySpace", false}},
		{{"address", 0}, {"memorySpace", nullptr}}, {{"address", 0}, {"memorySpace", 1}},
		{{"address", 0}, {"memorySpace", json::array()}}, {{"address", 0}, {"memorySpace", json::object()}},
		{{"address", 0}, {"memorySpace", "ram"}, {"platform", "atari800"}},
		{{"address", 0}, {"memorySpace", "ram"}, {"platform", "nes"}},
		{{"address", 0}, {"memorySpace", "ram"}, {"platform", "unknown"}},
		{{"address", 0}, {"platform", false}}, {{"length", 1}},
		{{"address", 65536}, {"length", 1}}, {{"address", 65537}, {"length", 0}},
		{{"address", 65535}, {"length", 2}}, {{"address", 0}, {"length", 65537}},
		{{"address", 2147483647}, {"length", 1}}
	};
	for (const json &value : std::vector<json>{-1, false, true, 1.0, 1.5, "1", nullptr, json::array(), json::object(),
		std::numeric_limits<int64_t>::min(), std::numeric_limits<int64_t>::max(), std::numeric_limits<uint64_t>::max(),
		std::numeric_limits<int32_t>::min(), std::numeric_limits<int32_t>::max(),
		uint64_t(2147483648), uint64_t(4294967295), uint64_t(4294967296)})
	{
		invalid.push_back({{"address", value}, {"length", 1}});
		invalid.push_back({{"address", 0}, {"length", value}});
		invalid.push_back({{"address", 0}, {"size", value}});
	}
	for (const json &args : invalid)
	{
		int before = debuggerServer.numCalls;
		if (!Call(args).value("isError", false) || debuggerServer.numCalls != before) return false;
	}
	return true;
}

// Range calls must never fall back to a single address on an older desktop.
static bool TestMemoryBreakpointProtocol()
{
	json envelope = {{"status", HTTP_OK}, {"result", {{"breakpointId", 7}}}};
	CCannedDebuggerServer backend(envelope);
	CMCPServer server;
	PrepareToolTestServer(server, backend);
	for (const char *platform : {"c64", "atari800", "nes"})
	{
		auto Check = [&](const char *action, const char *route, json args, const json &expected, const json &payload)
		{
			args["platform"] = platform;
			std::string tool = std::string("retro_memory_breakpoint_") + action;
			std::string endpoint = std::string(platform) + "/cpu/memory/breakpoint/" + route;
			int before = backend.callCount;
			json response = CallTool(server, 34, tool.c_str(), args);
			if (backend.callCount != before + 1 || backend.lastEndpointName != endpoint || backend.lastParams != expected)
				return false;
			if (payload.is_null())
				return ToolErrorText(response).find("Unknown endpoint") != std::string::npos;
			return ToolErrorText(response).empty()
				&& json::parse(response["result"]["content"][0]["text"].get<std::string>()) == payload;
		};

		json single = {{"address", 0}};
		json range = {{"address", 0}, {"endAddress", 65535}};
		json add = {{"addr", 0}, {"access", "write"}, {"comparison", ">="}, {"value", 0}};
		json remove = {{"addr", 0}, {"addrEnd", 65535}};
		json removed = {{"status", "memory_breakpoint_removed"}, {"address", 0}};
		backend.envelope = envelope;
		if (!Check("add", "add", single, add, envelope)
			|| !Check("remove", "remove", single, {{"addr", 0}}, removed))
			return false;
		add["addrEnd"] = 65535;
		removed["endAddress"] = 65535;
		if (!Check("add", "addRange", range, add, envelope)
			|| !Check("remove", "removeRange", range, remove, removed))
			return false;
		json custom = {{"access", "read"}, {"comparison", "=="}, {"value", 42}};
		json read = range;
		read.update(custom);
		json readParams = remove;
		readParams.update(custom);
		if (!Check("add", "addRange", read, readParams, envelope)
			|| !Check("add", "add", {{"address", 0}, {"access", "read"}, {"comparison", "=="}, {"value", 42}},
				{{"addr", 0}, {"access", "read"}, {"comparison", "=="}, {"value", 42}}, envelope))
			return false;
		backend.envelope = {{"status", HTTP_OK}, {"result", {{"breakpoints", json::array({range})}}}};
		if (!Check("list", "list", json::object(), json(), backend.envelope))
			return false;
		backend.envelope = {{"status", HTTP_NOT_FOUND}, {"result", {{"error", "Unknown endpoint"}}}};
		if (!Check("add", "addRange", range, add, nullptr)
			|| !Check("add", "addRange", read, readParams, nullptr)
			|| !Check("remove", "removeRange", range, remove, nullptr))
			return false;
	}
	return true;
}

void CTestMCPProtocol::Run(ITestCallback *cb)
{
	this->callback = cb;
	this->isRunning = true;
	failureMsg[0] = '\0';

	// --- Test 1: RequestContext parsing from v1 request ---
	{
		json v1req;
		v1req["fn"] = "c64/cpu/status";
		v1req["token"] = "abc123";
		v1req["params"] = json::object();

		RequestContext ctx = DebuggerProtocol::ParseRequest(v1req);
		if (ctx.protocolVersion != 1)
		{
			sprintf(failureMsg, "Test 1 FAIL: v1 request parsed as version %d", ctx.protocolVersion);
			TestCompleted(false, failureMsg);
			return;
		}
		if (ctx.token != "abc123")
		{
			sprintf(failureMsg, "Test 1 FAIL: token='%s' expected 'abc123'", ctx.token.c_str());
			TestCompleted(false, failureMsg);
			return;
		}
	}

	// --- Test 2: RequestContext parsing from v2 request ---
	{
		json v2req;
		v2req["protocolVersion"] = 2;
		v2req["requestId"] = "req-42";
		v2req["fn"] = "server/hello";
		v2req["params"] = json::object();

		RequestContext ctx = DebuggerProtocol::ParseRequest(v2req);
		if (ctx.protocolVersion != 2)
		{
			sprintf(failureMsg, "Test 2 FAIL: v2 request parsed as version %d", ctx.protocolVersion);
			TestCompleted(false, failureMsg);
			return;
		}
		if (ctx.requestId != "req-42")
		{
			sprintf(failureMsg, "Test 2 FAIL: requestId='%s' expected 'req-42'", ctx.requestId.c_str());
			TestCompleted(false, failureMsg);
			return;
		}
	}

	// --- Test 3: MakeError produces valid error object ---
	{
		json err = DebuggerProtocol::MakeError("endpoint_not_found", "Not found");
		if (err["code"] != "endpoint_not_found" || err["message"] != "Not found")
		{
			sprintf(failureMsg, "Test 3 FAIL: error object malformed");
			TestCompleted(false, failureMsg);
			return;
		}
	}

	// --- Test 4: MakeResponse v1 includes token ---
	{
		RequestContext ctx;
		ctx.protocolVersion = 1;
		ctx.token = "tok1";
		json resp = DebuggerProtocol::MakeResponse(ctx, 200, {{"data", "ok"}});
		if (resp["status"] != 200 || resp["token"] != "tok1" || !resp.contains("result"))
		{
			sprintf(failureMsg, "Test 4 FAIL: v1 response malformed");
			TestCompleted(false, failureMsg);
			return;
		}
		if (resp.contains("protocolVersion"))
		{
			sprintf(failureMsg, "Test 4 FAIL: v1 response should not contain protocolVersion");
			TestCompleted(false, failureMsg);
			return;
		}
	}

	// --- Test 5: MakeResponse v2 includes protocolVersion and requestId ---
	{
		RequestContext ctx;
		ctx.protocolVersion = 2;
		ctx.requestId = "req-99";
		json resp = DebuggerProtocol::MakeResponse(ctx, 200, {{"data", "ok"}});
		if (!resp.contains("protocolVersion") || resp["protocolVersion"] != 2)
		{
			sprintf(failureMsg, "Test 5 FAIL: v2 response missing protocolVersion");
			TestCompleted(false, failureMsg);
			return;
		}
		if (resp["requestId"] != "req-99")
		{
			sprintf(failureMsg, "Test 5 FAIL: v2 response requestId mismatch");
			TestCompleted(false, failureMsg);
			return;
		}
	}

	// --- Test 6: EndpointDescriptor serialization ---
	{
		EndpointDescriptor desc;
		desc.fn = "c64/cpu/status";
		desc.platform = "c64";
		desc.category = "cpu";
		desc.description = "Get CPU registers";
		desc.isStubbed = false;

		json j = desc.ToJson();
		if (j["fn"] != "c64/cpu/status" || j["platform"] != "c64" || j["category"] != "cpu")
		{
			sprintf(failureMsg, "Test 6 FAIL: descriptor serialization wrong");
			TestCompleted(false, failureMsg);
			return;
		}
	}

	// --- Test 7: CMCPServer HandleInitialize returns correct protocol version ---
	{
		CMCPServer server;
		json initParams;
		initParams["protocolVersion"] = "2024-11-05";
		initParams["capabilities"] = json::object();
		initParams["clientInfo"]["name"] = "test";

		// Call HandleInitialize directly (it's public enough via HandleRequest)
		json request;
		request["jsonrpc"] = "2.0";
		request["id"] = 1;
		request["method"] = "initialize";
		request["params"] = initParams;

		json response = server.HandleRequest(request);
		if (!response.contains("result"))
		{
			sprintf(failureMsg, "Test 7 FAIL: initialize response missing result");
			TestCompleted(false, failureMsg);
			return;
		}
		if (response["result"]["protocolVersion"] != "2024-11-05")
		{
			sprintf(failureMsg, "Test 7 FAIL: protocol version mismatch");
			TestCompleted(false, failureMsg);
			return;
		}
		if (!response["result"].contains("capabilities"))
		{
			sprintf(failureMsg, "Test 7 FAIL: missing capabilities in init response");
			TestCompleted(false, failureMsg);
			return;
		}
	}

	// --- Test 8: CMCPServer unknown method returns error ---
	{
		CMCPServer server;
		json request;
		request["jsonrpc"] = "2.0";
		request["id"] = 2;
		request["method"] = "nonexistent/method";
		request["params"] = json::object();

		json response = server.HandleRequest(request);
		if (!response.contains("error"))
		{
			sprintf(failureMsg, "Test 8 FAIL: unknown method should return error");
			TestCompleted(false, failureMsg);
			return;
		}
		if (response["error"]["code"] != -32601)
		{
			sprintf(failureMsg, "Test 8 FAIL: wrong error code %d", (int)response["error"]["code"]);
			TestCompleted(false, failureMsg);
			return;
		}
	}

	// --- Test 9: shutdown request defaults to the graceful watchdog deadline ---
	{
		C64DShutdownRequest request;
		request.Normalize();
		if (request.force != false)
		{
			sprintf(failureMsg, "Test 9 FAIL: default request should not be forced");
			TestCompleted(false, failureMsg);
			return;
		}
		if (request.timeoutMs != C64D_SHUTDOWN_TIMEOUT_DEFAULT_MS)
		{
			sprintf(failureMsg, "Test 9 FAIL: default timeoutMs=%d expected %d",
					request.timeoutMs, C64D_SHUTDOWN_TIMEOUT_DEFAULT_MS);
			TestCompleted(false, failureMsg);
			return;
		}
		if (request.graceMs != C64D_SHUTDOWN_GRACE_DEFAULT_MS)
		{
			sprintf(failureMsg, "Test 9 FAIL: default graceMs=%d expected %d",
					request.graceMs, C64D_SHUTDOWN_GRACE_DEFAULT_MS);
			TestCompleted(false, failureMsg);
			return;
		}
	}

	// --- Test 10: force only shortens the watchdog deadline ---
	{
		C64DShutdownRequest request;
		request.force = true;
		request.Normalize();
		if (request.timeoutMs != C64D_SHUTDOWN_TIMEOUT_FORCED_MS)
		{
			sprintf(failureMsg, "Test 10 FAIL: forced timeoutMs=%d expected %d",
					request.timeoutMs, C64D_SHUTDOWN_TIMEOUT_FORCED_MS);
			TestCompleted(false, failureMsg);
			return;
		}
	}

	// --- Test 11: an explicit timeout survives normalization, forced or not ---
	{
		C64DShutdownRequest request;
		request.timeoutMs = 4321;
		request.Normalize();
		if (request.timeoutMs != 4321)
		{
			sprintf(failureMsg, "Test 11 FAIL: explicit timeoutMs overwritten with %d", request.timeoutMs);
			TestCompleted(false, failureMsg);
			return;
		}

		C64DShutdownRequest forced;
		forced.force = true;
		forced.timeoutMs = 4321;
		forced.Normalize();
		if (forced.timeoutMs != 4321)
		{
			sprintf(failureMsg, "Test 11 FAIL: explicit timeoutMs overwritten by force with %d", forced.timeoutMs);
			TestCompleted(false, failureMsg);
			return;
		}
	}

	// --- Test 12: out-of-range values are clamped, not trusted ---
	{
		C64DShutdownRequest tooSmall;
		tooSmall.timeoutMs = 1;
		tooSmall.graceMs = -500;
		tooSmall.Normalize();
		if (tooSmall.timeoutMs != C64D_SHUTDOWN_TIMEOUT_MIN_MS || tooSmall.graceMs != C64D_SHUTDOWN_GRACE_MIN_MS)
		{
			sprintf(failureMsg, "Test 12 FAIL: low values not clamped (timeoutMs=%d graceMs=%d)",
					tooSmall.timeoutMs, tooSmall.graceMs);
			TestCompleted(false, failureMsg);
			return;
		}

		C64DShutdownRequest tooBig;
		tooBig.timeoutMs = 999999999;
		tooBig.graceMs = 999999999;
		tooBig.Normalize();
		if (tooBig.timeoutMs != C64D_SHUTDOWN_TIMEOUT_MAX_MS || tooBig.graceMs != C64D_SHUTDOWN_GRACE_MAX_MS)
		{
			sprintf(failureMsg, "Test 12 FAIL: high values not clamped (timeoutMs=%d graceMs=%d)",
					tooBig.timeoutMs, tooBig.graceMs);
			TestCompleted(false, failureMsg);
			return;
		}
	}

	// --- Test 13: empty params parse to a normalized graceful request ---
	{
		C64DShutdownRequest request = C64DParseShutdownParams(json::object(), "unit-test");
		if (request.force != false || request.timeoutMs != C64D_SHUTDOWN_TIMEOUT_DEFAULT_MS)
		{
			sprintf(failureMsg, "Test 13 FAIL: empty params gave force=%d timeoutMs=%d",
					(int)request.force, request.timeoutMs);
			TestCompleted(false, failureMsg);
			return;
		}
		if (request.reason != "unit-test")
		{
			sprintf(failureMsg, "Test 13 FAIL: default reason='%s' expected 'unit-test'", request.reason.c_str());
			TestCompleted(false, failureMsg);
			return;
		}
	}

	// --- Test 14: params carry force, timeout, grace and reason through ---
	{
		json params;
		params["force"] = true;
		params["timeoutMs"] = 2500;
		params["graceMs"] = 50;
		params["reason"] = "proxy teardown";

		C64DShutdownRequest request = C64DParseShutdownParams(params, "unit-test");
		if (request.force != true || request.timeoutMs != 2500 || request.graceMs != 50)
		{
			sprintf(failureMsg, "Test 14 FAIL: parsed force=%d timeoutMs=%d graceMs=%d",
					(int)request.force, request.timeoutMs, request.graceMs);
			TestCompleted(false, failureMsg);
			return;
		}
		if (request.reason != "proxy teardown")
		{
			sprintf(failureMsg, "Test 14 FAIL: reason='%s'", request.reason.c_str());
			TestCompleted(false, failureMsg);
			return;
		}
	}

	// --- Test 15: force alone selects the shorter deadline ---
	{
		json params;
		params["force"] = true;
		C64DShutdownRequest request = C64DParseShutdownParams(params, "unit-test");
		if (request.timeoutMs != C64D_SHUTDOWN_TIMEOUT_FORCED_MS)
		{
			sprintf(failureMsg, "Test 15 FAIL: force gave timeoutMs=%d expected %d",
					request.timeoutMs, C64D_SHUTDOWN_TIMEOUT_FORCED_MS);
			TestCompleted(false, failureMsg);
			return;
		}
	}

	// --- Test 16: wrong-typed params fall back instead of throwing ---
	{
		json params;
		params["force"] = "yes";
		params["timeoutMs"] = "soon";
		params["graceMs"] = json::array();
		params["reason"] = 42;

		C64DShutdownRequest request = C64DParseShutdownParams(params, "unit-test");
		if (request.force != false || request.timeoutMs != C64D_SHUTDOWN_TIMEOUT_DEFAULT_MS
			|| request.graceMs != C64D_SHUTDOWN_GRACE_DEFAULT_MS || request.reason != "unit-test")
		{
			sprintf(failureMsg, "Test 16 FAIL: wrong-typed params not ignored (force=%d timeoutMs=%d graceMs=%d reason='%s')",
					(int)request.force, request.timeoutMs, request.graceMs, request.reason.c_str());
			TestCompleted(false, failureMsg);
			return;
		}
	}

	// --- Test 17: the reply payload describes the scheduled shutdown ---
	{
		json params;
		params["force"] = true;
		params["graceMs"] = 25;
		json payload = C64DShutdownRequestToJson(C64DParseShutdownParams(params, "unit-test"));

		if (payload.value("status", std::string()) != "shutting_down")
		{
			sprintf(failureMsg, "Test 17 FAIL: payload status='%s'", payload.value("status", std::string()).c_str());
			TestCompleted(false, failureMsg);
			return;
		}
		if (payload.value("force", false) != true
			|| payload.value("timeoutMs", 0) != C64D_SHUTDOWN_TIMEOUT_FORCED_MS
			|| payload.value("graceMs", 0) != 25)
		{
			sprintf(failureMsg, "Test 17 FAIL: payload does not describe the request: %s", payload.dump().c_str());
			TestCompleted(false, failureMsg);
			return;
		}
	}

	// --- Test 18: a shutdown request reaches the executor with a normalized request ---
	{
		CShutdownExecutorGuard guard(RecordShutdown);

		C64DShutdownRequest request;
		request.force = true;
		request.graceMs = 0;
		request.reason = "test-18";

		if (!C64DRequestShutdown(request))
		{
			sprintf(failureMsg, "Test 18 FAIL: first shutdown request was refused");
			TestCompleted(false, failureMsg);
			return;
		}
		if (!WaitForShutdownCalls(1, 2000))
		{
			sprintf(failureMsg, "Test 18 FAIL: executor never ran (%d calls)", sRecordedShutdownCount);
			TestCompleted(false, failureMsg);
			return;
		}
		if (sRecordedShutdown.force != true || sRecordedShutdown.timeoutMs != C64D_SHUTDOWN_TIMEOUT_FORCED_MS)
		{
			sprintf(failureMsg, "Test 18 FAIL: executor got force=%d timeoutMs=%d",
					(int)sRecordedShutdown.force, sRecordedShutdown.timeoutMs);
			TestCompleted(false, failureMsg);
			return;
		}
		if (sRecordedShutdown.reason != "test-18")
		{
			sprintf(failureMsg, "Test 18 FAIL: executor got reason='%s'", sRecordedShutdown.reason.c_str());
			TestCompleted(false, failureMsg);
			return;
		}
		if (!C64DIsShutdownPending())
		{
			sprintf(failureMsg, "Test 18 FAIL: shutdown should be pending after a request");
			TestCompleted(false, failureMsg);
			return;
		}
	}

	// --- Test 19: a second request while one is pending is refused, not doubled ---
	{
		CShutdownExecutorGuard guard(RecordShutdown);

		C64DShutdownRequest request;
		request.graceMs = 0;
		request.reason = "test-19-first";
		if (!C64DRequestShutdown(request))
		{
			sprintf(failureMsg, "Test 19 FAIL: first shutdown request was refused");
			TestCompleted(false, failureMsg);
			return;
		}
		if (!WaitForShutdownCalls(1, 2000))
		{
			sprintf(failureMsg, "Test 19 FAIL: executor never ran");
			TestCompleted(false, failureMsg);
			return;
		}

		C64DShutdownRequest second;
		second.graceMs = 0;
		second.reason = "test-19-second";
		if (C64DRequestShutdown(second))
		{
			sprintf(failureMsg, "Test 19 FAIL: second shutdown request should have been refused");
			TestCompleted(false, failureMsg);
			return;
		}

		SYS_Sleep(200);
		if (sRecordedShutdownCount != 1)
		{
			sprintf(failureMsg, "Test 19 FAIL: executor ran %d times, expected 1", sRecordedShutdownCount);
			TestCompleted(false, failureMsg);
			return;
		}
		if (sRecordedShutdown.reason != "test-19-first")
		{
			sprintf(failureMsg, "Test 19 FAIL: refused request still reached the executor ('%s')",
					sRecordedShutdown.reason.c_str());
			TestCompleted(false, failureMsg);
			return;
		}
	}

	// Tests 20 and 21 both drive CMCPServer tool dispatch.
	EnsureDebuggerServerPresent();

	// --- Test 20: retro_shutdown forwards to the server/shutdown endpoint ---
	{
		// Guard the real executor for the whole block: nothing
		// in this test may be able to take the test runner down.
		CShutdownExecutorGuard guard(RecordShutdown);

		CRecordingDebuggerServer recordingServer;
		CMCPServer server;
		PrepareToolTestServer(server, recordingServer);

		json request;
		request["jsonrpc"] = "2.0";
		request["id"] = 20;
		request["method"] = "tools/call";
		request["params"]["name"] = "retro_shutdown";
		request["params"]["arguments"]["force"] = true;
		request["params"]["arguments"]["reason"] = "test-20";

		json response = server.HandleRequest(request);
		if (!response.contains("result") || response["result"].value("isError", false))
		{
			sprintf(failureMsg, "Test 20 FAIL: retro_shutdown call failed: %s", response.dump().c_str());
			TestCompleted(false, failureMsg);
			return;
		}
		if (recordingServer.callCount != 1)
		{
			sprintf(failureMsg, "Test 20 FAIL: endpoint called %d times, expected 1", recordingServer.callCount);
			TestCompleted(false, failureMsg);
			return;
		}
		if (recordingServer.lastFn != "server/shutdown")
		{
			sprintf(failureMsg, "Test 20 FAIL: forwarded to '%s', expected 'server/shutdown'",
					recordingServer.lastFn.c_str());
			TestCompleted(false, failureMsg);
			return;
		}
		if (recordingServer.lastParams.value("force", false) != true
			|| recordingServer.lastParams.value("reason", std::string()) != "test-20")
		{
			sprintf(failureMsg, "Test 20 FAIL: forwarded params wrong: %s",
					recordingServer.lastParams.dump().c_str());
			TestCompleted(false, failureMsg);
			return;
		}

		// Outside bridge mode nothing local is scheduled -- the target app is
		// the one hosting this MCP server, and it quits via the endpoint.
		std::string text = response["result"]["content"][0]["text"].get<std::string>();
		json toolResult = json::parse(text);
		if (toolResult.value("target", std::string()) != "application")
		{
			sprintf(failureMsg, "Test 20 FAIL: target='%s' expected 'application'",
					toolResult.value("target", std::string()).c_str());
			TestCompleted(false, failureMsg);
			return;
		}
		if (toolResult.value("bridgeExiting", true) != false)
		{
			sprintf(failureMsg, "Test 20 FAIL: bridgeExiting should be false outside bridge mode");
			TestCompleted(false, failureMsg);
			return;
		}
	}

	// --- Test 21: retro_shutdown is listed with force, timeoutMs and exitBridge ---
	{
		CShutdownExecutorGuard guard(RecordShutdown);

		CRecordingDebuggerServer recordingServer;
		CMCPServer server;
		PrepareToolTestServer(server, recordingServer);

		json request;
		request["jsonrpc"] = "2.0";
		request["id"] = 21;
		request["method"] = "tools/list";
		request["params"] = json::object();

		json response = server.HandleRequest(request);
		const json *shutdownTool = NULL;
		if (response.contains("result") && response["result"].contains("tools"))
		{
			for (const auto &tool : response["result"]["tools"])
			{
				if (tool.value("name", std::string()) == "retro_shutdown")
				{
					shutdownTool = &tool;
					break;
				}
			}
		}
		if (shutdownTool == NULL)
		{
			sprintf(failureMsg, "Test 21 FAIL: retro_shutdown missing from tools/list");
			TestCompleted(false, failureMsg);
			return;
		}
		const json &properties = (*shutdownTool)["inputSchema"]["properties"];
		if (!properties.contains("force") || !properties.contains("timeoutMs")
			|| !properties.contains("exitBridge") || !properties.contains("reason"))
		{
			sprintf(failureMsg, "Test 21 FAIL: retro_shutdown schema incomplete: %s", properties.dump().c_str());
			TestCompleted(false, failureMsg);
			return;
		}
	}

	// --- Test 22: retro_disk_detach forwards to <platform>/detachDiskImage ---
	{
		CRecordingDebuggerServer recordingServer;
		CMCPServer server;
		PrepareToolTestServer(server, recordingServer);

		json request;
		request["jsonrpc"] = "2.0";
		request["id"] = 22;
		request["method"] = "tools/call";
		request["params"]["name"] = "retro_disk_detach";
		request["params"]["arguments"]["platform"] = "c64";
		request["params"]["arguments"]["device"] = 9;

		json response = server.HandleRequest(request);
		if (!response.contains("result") || response["result"].value("isError", false))
		{
			sprintf(failureMsg, "Test 22 FAIL: retro_disk_detach call failed: %s", response.dump().c_str());
			TestCompleted(false, failureMsg);
			return;
		}
		if (recordingServer.lastFn != "c64/detachDiskImage")
		{
			sprintf(failureMsg, "Test 22 FAIL: forwarded to '%s', expected 'c64/detachDiskImage'",
					recordingServer.lastFn.c_str());
			TestCompleted(false, failureMsg);
			return;
		}
		if (recordingServer.lastParams.value("device", 0) != 9)
		{
			sprintf(failureMsg, "Test 22 FAIL: forwarded params wrong: %s",
					recordingServer.lastParams.dump().c_str());
			TestCompleted(false, failureMsg);
			return;
		}

		// Without an explicit device the tool must stay silent about it, so the
		// endpoint picks the platform default (C64: unit 8, Atari: D1:)
		json requestNoDevice;
		requestNoDevice["jsonrpc"] = "2.0";
		requestNoDevice["id"] = 22;
		requestNoDevice["method"] = "tools/call";
		requestNoDevice["params"]["name"] = "retro_disk_detach";
		requestNoDevice["params"]["arguments"]["platform"] = "atari800";

		json responseNoDevice = server.HandleRequest(requestNoDevice);
		if (!responseNoDevice.contains("result") || responseNoDevice["result"].value("isError", false))
		{
			sprintf(failureMsg, "Test 22 FAIL: retro_disk_detach without device failed: %s",
					responseNoDevice.dump().c_str());
			TestCompleted(false, failureMsg);
			return;
		}
		if (recordingServer.lastFn != "atari800/detachDiskImage" || recordingServer.lastParams.contains("device"))
		{
			sprintf(failureMsg, "Test 22 FAIL: fn='%s' params=%s, expected 'atari800/detachDiskImage' with no device",
					recordingServer.lastFn.c_str(), recordingServer.lastParams.dump().c_str());
			TestCompleted(false, failureMsg);
			return;
		}
	}

	// --- Test 23: retro_disk_detach is listed and distinct from retro_media_detach ---
	{
		CRecordingDebuggerServer recordingServer;
		CMCPServer server;
		PrepareToolTestServer(server, recordingServer);

		json request;
		request["jsonrpc"] = "2.0";
		request["id"] = 23;
		request["method"] = "tools/list";
		request["params"] = json::object();

		json response = server.HandleRequest(request);
		const json *diskDetachTool = NULL;
		bool hasMediaDetach = false;
		if (response.contains("result") && response["result"].contains("tools"))
		{
			for (const auto &tool : response["result"]["tools"])
			{
				const std::string name = tool.value("name", std::string());
				if (name == "retro_disk_detach")
					diskDetachTool = &tool;
				else if (name == "retro_media_detach")
					hasMediaDetach = true;
			}
		}
		if (diskDetachTool == NULL || !hasMediaDetach)
		{
			sprintf(failureMsg, "Test 23 FAIL: tools/list missing retro_disk_detach (%d) or retro_media_detach (%d)",
					diskDetachTool != NULL ? 1 : 0, hasMediaDetach ? 1 : 0);
			TestCompleted(false, failureMsg);
			return;
		}
		const json &properties = (*diskDetachTool)["inputSchema"]["properties"];
		if (!properties.contains("platform") || !properties.contains("device"))
		{
			sprintf(failureMsg, "Test 23 FAIL: retro_disk_detach schema incomplete: %s", properties.dump().c_str());
			TestCompleted(false, failureMsg);
			return;
		}
	}


	// --- Test 24: a failing endpoint makes retro_load an MCP error ---
	//
	// The handler used to throw the endpoint result away and answer
	// {"status":"loaded"} regardless, so a path the RetroDebugger process
	// cannot open -- a Linux-style path handed to a Windows build -- looked
	// like a successful load while the drive reported error 21.
	{
		json envelope;
		envelope["status"] = HTTP_NOT_FOUND;
		envelope["result"]["error"] = "File not found: /docker-share/c64TestData/test.d64";

		CCannedDebuggerServer cannedServer(envelope);
		CMCPServer server;
		PrepareToolTestServer(server, cannedServer);

		json response = CallTool(server, 24, "retro_load", {{"path", "/docker-share/c64TestData/test.d64"}});
		std::string error = ToolErrorText(response);
		if (error.empty())
		{
			sprintf(failureMsg, "Test 24 FAIL: failing load reported success: %s", response.dump().c_str());
			TestCompleted(false, failureMsg);
			return;
		}
		if (error.find("retro_load") == std::string::npos
			|| error.find("File not found") == std::string::npos)
		{
			sprintf(failureMsg, "Test 24 FAIL: error text lost the endpoint message: %s", error.c_str());
			TestCompleted(false, failureMsg);
			return;
		}
		if (cannedServer.callCount != 1)
		{
			sprintf(failureMsg, "Test 24 FAIL: endpoint called %d times, expected 1", cannedServer.callCount);
			TestCompleted(false, failureMsg);
			return;
		}
	}

	// --- Test 25: a successful endpoint still reports the load ---
	{
		json envelope;
		envelope["status"] = HTTP_OK;
		envelope["result"]["status"] = "queued";
		envelope["result"]["path"] = "/tmp/game.prg";

		CCannedDebuggerServer cannedServer(envelope);
		CMCPServer server;
		PrepareToolTestServer(server, cannedServer);

		json response = CallTool(server, 25, "retro_load", {{"path", "/tmp/game.prg"}});
		std::string error = ToolErrorText(response);
		if (!error.empty())
		{
			sprintf(failureMsg, "Test 25 FAIL: successful load reported an error: %s", error.c_str());
			TestCompleted(false, failureMsg);
			return;
		}
		json toolResult = json::parse(response["result"]["content"][0]["text"].get<std::string>());
		if (toolResult.value("status", std::string()) != "loaded"
			|| toolResult.value("path", std::string()) != "/tmp/game.prg")
		{
			sprintf(failureMsg, "Test 25 FAIL: unexpected tool result: %s", toolResult.dump().c_str());
			TestCompleted(false, failureMsg);
			return;
		}
	}

	// --- Test 26: the bridge's flat transport error survives too ---
	//
	// CMCPBridgeClient answers with {"status", "error", "message"} at the top
	// level instead of the PrepareResult envelope when no desktop app is
	// attached, which must not read as a successful command either.
	{
		json envelope;
		envelope["status"] = HTTP_SERVICE_UNAVAILABLE;
		envelope["error"] = "desktop_unavailable";
		envelope["message"] = "No RetroDebugger desktop instance is currently attached";

		CCannedDebuggerServer cannedServer(envelope);
		CMCPServer server;
		PrepareToolTestServer(server, cannedServer);

		json response = CallTool(server, 26, "retro_load", {{"path", "/tmp/game.prg"}});
		std::string error = ToolErrorText(response);
		if (error.find("desktop_unavailable") == std::string::npos
			|| error.find("currently attached") == std::string::npos)
		{
			sprintf(failureMsg, "Test 26 FAIL: bridge transport error not propagated: '%s'", error.c_str());
			TestCompleted(false, failureMsg);
			return;
		}
	}

	// --- Test 27: every command tool propagates, not just retro_load ---
	{
		json envelope;
		envelope["status"] = HTTP_NOT_ACCEPTABLE;
		envelope["result"]["error"] = "endpoint refused";

		const char *toolNames[] = {
			"retro_pause", "retro_continue", "retro_reset", "retro_step_instruction",
			"retro_cpu_jump", "retro_breakpoint_add", "retro_breakpoint_remove",
			"retro_watch_add", "retro_watch_remove", "retro_segment_write",
			"retro_media_detach", "retro_disk_detach", "retro_warp"
		};

		for (int i = 0; i < (int)(sizeof(toolNames) / sizeof(toolNames[0])); i++)
		{
			CCannedDebuggerServer cannedServer(envelope);
			CMCPServer server;
			PrepareToolTestServer(server, cannedServer);

			json arguments;
			arguments["platform"] = "c64";
			arguments["address"] = 0x1000;
			arguments["segment"] = "Default";
			arguments["enabled"] = true;

			json response = CallTool(server, 27, toolNames[i], arguments);
			std::string error = ToolErrorText(response);
			if (error.find("endpoint refused") == std::string::npos)
			{
				sprintf(failureMsg, "Test 27 FAIL: %s swallowed the endpoint failure: %s",
						toolNames[i], response.dump().c_str());
				TestCompleted(false, failureMsg);
				return;
			}
		}
	}

	// --- Test 28: MCP cannot acquire a server before endpoint registration ---
	// (PR #130's Test 9, carried into the private tree's numbering)
	{
		CTestMCPDebuggerServer debuggerServer;
		CMCPServer server;
		server.SetDebuggerServer(&debuggerServer);

		if (server.GetReadyDebuggerServer() != NULL)
		{
			sprintf(failureMsg, "Test 28 FAIL: unready debugger server was published");
			TestCompleted(false, failureMsg);
			return;
		}

		debuggerServer.SetEndpointRegistryReady(true);
		if (server.GetReadyDebuggerServer() != &debuggerServer)
		{
			sprintf(failureMsg, "Test 28 FAIL: ready debugger server was not acquired");
			TestCompleted(false, failureMsg);
			return;
		}

		debuggerServer.SetEndpointRegistryReady(false);
		if (server.GetReadyDebuggerServer() != NULL)
		{
			sprintf(failureMsg, "Test 28 FAIL: stopped debugger server remained ready");
			TestCompleted(false, failureMsg);
			return;
		}
	}

	// --- Test 29: debugger tools capture the server acquired after readiness ---
	// (PR #130's Test 10, carried into the private tree's numbering)
	{
		CTestMCPDebuggerServer debuggerServer;
		debuggerServer.SetEndpointRegistryReady(true);

		CMCPServer server;
		server.SetDebuggerServer(&debuggerServer);

		json request;
		request["jsonrpc"] = "2.0";
		request["id"] = 3;
		request["method"] = "tools/call";
		request["params"]["name"] = "retro_cpu_status";
		request["params"]["arguments"]["platform"] = "c64";

		json response = server.HandleRequest(request);
		if (!response.contains("result") || debuggerServer.numCalls != 1)
		{
			sprintf(failureMsg, "Test 29 FAIL: debugger tool did not call the ready server");
			TestCompleted(false, failureMsg);
			return;
		}
		if (debuggerServer.lastEndpointName != "c64/cpu/status")
		{
			sprintf(failureMsg, "Test 29 FAIL: endpoint='%s'", debuggerServer.lastEndpointName.c_str());
			TestCompleted(false, failureMsg);
			return;
		}
	}

	// --- Test 30: last-access MCP forwards exact address/platform and payload ---
	{
		json absent = {{"available", false}, {"pc", nullptr}, {"cycle", nullptr},
			{"frame", nullptr}, {"rasterLine", nullptr}, {"rasterCycle", nullptr}};
		json recorded = {{"available", true}, {"pc", 0}, {"cycle", (1ULL << 42)},
			{"frame", 0}, {"rasterLine", nullptr}, {"rasterCycle", nullptr}};
		for (const char *platform : {"c64", "atari800", "nes"})
		{
			for (int address : {0, 65535})
			{
				json payload = {{"platform", platform}, {"address", address}, {"addressSpace", "cpu"},
					{"read", absent}, {"write", recorded}};
				CCannedDebuggerServer debuggerServer({{"status", HTTP_OK}, {"result", payload}});
				CMCPServer server;
				PrepareToolTestServer(server, debuggerServer);
				json response = CallTool(server, 30, "retro_memory_last_access",
					{{"platform", platform}, {"address", address}});
				if (!ToolErrorText(response).empty() || debuggerServer.callCount != 1
					|| debuggerServer.lastEndpointName != std::string(platform) + "/cpu/memory/lastAccess"
					|| debuggerServer.lastParams != json({{"address", address}})
					|| json::parse(response["result"]["content"][0]["text"].get<std::string>()) != payload)
				{
					sprintf(failureMsg, "Test 30 FAIL: last-access forwarding/payload mismatch");
					TestCompleted(false, failureMsg);
					return;
				}
			}
		}
	}

	// --- Test 31: reject missing, non-integer, overflowing and bad-platform inputs ---
	{
		CCannedDebuggerServer debuggerServer({{"status", HTTP_OK}, {"result", json::object()}});
		CMCPServer server;
		PrepareToolTestServer(server, debuggerServer);
		json invalid = json::array({json::object(), {{"platform", "c64"}}, {{"address", 0}}});
		for (const auto &address : json::array({nullptr, true, "4096", 1.5, -1, 65536,
			18446744073709551615ULL, json::object(), json::array()}))
			invalid.push_back({{"platform", "c64"}, {"address", address}});
		for (const auto &platform : json::array({nullptr, 7, "", "unknown", "c64u"}))
			invalid.push_back({{"platform", platform}, {"address", 0}});
		for (const auto &arguments : invalid)
		{
			json response = CallTool(server, 31, "retro_memory_last_access", arguments);
			if (ToolErrorText(response).empty() || debuggerServer.callCount != 0)
			{
				sprintf(failureMsg, "Test 31 FAIL: invalid last-access input reached endpoint");
				TestCompleted(false, failureMsg);
				return;
			}
		}
	}

	// --- Test 32: last-access endpoint and bridge failures become MCP errors ---
	{
		for (const auto &envelope : json::array({
			{{"status", HTTP_SERVICE_UNAVAILABLE}, {"result", {{"error", "CPU memory access tracking is unavailable"}}}},
			{{"status", HTTP_SERVICE_UNAVAILABLE}, {"error", "desktop_unavailable"}, {"message", "Desktop disconnected"}}}))
		{
			CCannedDebuggerServer debuggerServer(envelope);
			CMCPServer server;
			PrepareToolTestServer(server, debuggerServer);
			json response = CallTool(server, 32, "retro_memory_last_access", {{"platform", "c64"}, {"address", 0}});
			if (ToolErrorText(response).empty() || debuggerServer.callCount != 1)
			{
				sprintf(failureMsg, "Test 32 FAIL: last-access endpoint failure swallowed");
				TestCompleted(false, failureMsg);
				return;
			}
		}
	}

	// --- Test 33: record sentinels, zero PC/cycle, unknown hooks and clear semantics ---
	{
		CDebugMemoryCell cell(0);
		DebugMemoryCellLastAccess access = cell.GetLastAccess();
		bool valid = !access.read.IsAvailable() && !access.write.IsAvailable();
		cell.MarkCellRead(0, 0, 0, -1, -1);
		cell.MarkCellWrite(0, (1ULL << 42), 0, 0, 12, 34);
		access = cell.GetLastAccess();
		valid = valid && access.read.IsAvailable() && access.read.pc == 0 && access.read.cycle == 0
			&& access.write.IsAvailable() && access.write.cycle == (1ULL << 42)
			&& access.write.rasterLine == 12 && access.write.rasterCycle == 34;
		cell.ClearDebugMarkers();
		access = cell.GetLastAccess();
		valid = valid && access.read.IsAvailable() && access.write.IsAvailable();
		cell.MarkCellRead();
		cell.MarkCellWrite(0);
		access = cell.GetLastAccess();
		valid = valid && !access.read.IsAvailable() && !access.write.IsAvailable();
		cell.MarkCellRead(1, 1, 0x1000, -1, -1);
		cell.MarkCellWrite(0, 2, 1, 0x2000, -1, -1);
		cell.ClearReadWriteDebugMarkers();
		access = cell.GetLastAccess();
		valid = valid && !access.read.IsAvailable() && !access.write.IsAvailable();
		// Legacy cells do not free these buffers in their destructor.
		circlebuf_free(&cell.valuesHistory);
		circlebuf_free(&cell.executeHistory);
		if (!valid)
		{
			sprintf(failureMsg, "Test 33 FAIL: memory-access record semantics");
			TestCompleted(false, failureMsg);
			return;
		}
	}

	// --- Test 34: memory read/breakpoint selection, compatibility, and refused dispatch ---
	if (!TestMemoryBreakpointProtocol())
	{
		TestCompleted(false, "Test 34 FAIL: memory breakpoint routing, envelope, or refusal mismatch");
		return;
	}
	if (!TestMemoryReadProtocol())
	{
		TestCompleted(false, "Test 34 FAIL: memory read routing/envelope/range or refusal mismatch");
		return;
	}

	// --- Test 35: native-frame tool forwards acceptance/status without upgrading it ---
	{
		for (bool statusOnly : {true, false})
		{
			json payload = statusOnly ? TimelineNavigation::StatusJson(TimelineNavigation::Status())
				: json({{"status", "queued"}, {"accepted", true}, {"completionKnown", false}});
			CCannedDebuggerServer debuggerServer({{"status", HTTP_OK}, {"result", payload}});
			CMCPServer server;
			PrepareToolTestServer(server, debuggerServer);
			json args = {{"platform", "c64"}, {"action", statusOnly ? "status" : "frame"}};
			if (!statusOnly) args["frame"] = INT_MAX;
			json response = CallTool(server, 34, "retro_timeline", args);
			if (!ToolErrorText(response).empty() || debuggerServer.callCount != 1
				|| debuggerServer.lastEndpointName != (statusOnly ? "c64/timeline/status" : "c64/timeline/frame")
				|| debuggerServer.lastParams != (statusOnly ? json::object() : json({{"frame", INT_MAX}}))
				|| json::parse(response["result"]["content"][0]["text"].get<std::string>()) != payload)
			{
				TestCompleted(false, "Test 35 FAIL: frame-navigation forwarding/payload mismatch");
				return;
			}
		}
	}

	// --- Test 36: frame input validation occurs before dispatch; no other backend ---
	{
		CCannedDebuggerServer debuggerServer({{"status", HTTP_OK}, {"result", json::object()}});
		CMCPServer server;
		PrepareToolTestServer(server, debuggerServer);
		json invalid = json::array({nullptr, json::object(), {{"platform", "c64"}},
			{{"platform", "c64"}, {"action", "cycle"}}, {{"platform", "c64"}, {"action", "frame"}},
			{{"platform", "c64"}, {"action", "status"}, {"frame", 0}},
			{{"platform", "c64"}, {"action", "status"}, {"extra", true}}});
		for (const auto &frame : json::array({nullptr, true, "1", 1.5, -1, 2147483648ULL, 18446744073709551615ULL}))
			invalid.push_back({{"platform", "c64"}, {"action", "frame"}, {"frame", frame}});
		for (const auto &platform : json::array({nullptr, 1, "atari800", "nes", "c64u", "unknown"}))
			invalid.push_back({{"platform", platform}, {"action", "status"}});
		for (const auto &args : invalid)
		{
			if (ToolErrorText(CallTool(server, 35, "retro_timeline", args)).empty() || debuggerServer.callCount != 0)
			{
				TestCompleted(false, "Test 36 FAIL: invalid timeline input reached endpoint");
				return;
			}
		}
	}

	// --- Test 37: refusals remain refusals; transport failures remain MCP errors ---
	{
		for (const auto &payload : json::array({{{"accepted", false}, {"status", "refused"}, {"reason", "busy"}},
			{{"accepted", false}, {"status", "refused"}, {"reason", "no_history"}}}))
		{
			CCannedDebuggerServer debuggerServer({{"status", HTTP_OK}, {"result", payload}});
			CMCPServer server;
			PrepareToolTestServer(server, debuggerServer);
			json response = CallTool(server, 36, "retro_timeline", {{"platform", "c64"}, {"action", "frame"}, {"frame", 1}});
			if (!ToolErrorText(response).empty() || debuggerServer.callCount != 1
				|| json::parse(response["result"]["content"][0]["text"].get<std::string>()) != payload)
			{
				TestCompleted(false, "Test 37 FAIL: navigation refusal changed"); return;
			}
		}
		CCannedDebuggerServer debuggerServer({{"status", HTTP_SERVICE_UNAVAILABLE}, {"error", "desktop_unavailable"}});
		CMCPServer server;
		PrepareToolTestServer(server, debuggerServer);
		if (ToolErrorText(CallTool(server, 36, "retro_timeline", {{"platform", "c64"}, {"action", "status"}})).empty())
		{
			TestCompleted(false, "Test 37 FAIL: timeline transport error swallowed"); return;
		}
	}

	// --- Test 38: drive pause forwarding preserves observations and refusals ---
	{
		for (const auto &outcome : {"paused_observed", "timeout", "busy", "unavailable"})
		{
			json payload = {{"device", 8}, {"outcome", outcome}, {"parked", false}, {"debugMode", 0}, {"pauseRequested", false}};
			CCannedDebuggerServer debuggerServer({{"status", HTTP_OK}, {"result", payload}});
			CMCPServer server;
			PrepareToolTestServer(server, debuggerServer);
			json response = CallTool(server, 38, "retro_drive1541_pause", {{"platform", "c64"}});
			if (!ToolErrorText(response).empty() || debuggerServer.callCount != 1
				|| debuggerServer.lastEndpointName != "c64/drive1541/pause"
				|| debuggerServer.lastParams != json({{"device", 8}, {"timeoutMs", 1000}})
				|| json::parse(response["result"]["content"][0]["text"].get<std::string>()) != payload)
			{
				TestCompleted(false, "Test 38 FAIL: drive pause payload/routing changed"); return;
			}
		}
	}

	// --- Test 39: invalid drive pause requests cannot reach execution control ---
	{
		CCannedDebuggerServer debuggerServer({{"status", HTTP_OK}, {"result", json::object()}});
		CMCPServer server;
		PrepareToolTestServer(server, debuggerServer);
		json invalid = json::array({nullptr, json::object(), {{"platform", "c64"}, {"extra", true}}});
		for (const auto &platform : json::array({nullptr, true, 8, "atari800", "nes", "c64/drive1541"}))
			invalid.push_back({{"platform", platform}});
		for (const auto &device : json::array({nullptr, true, "8", 8.0, -1, 9, 18446744073709551615ULL}))
			invalid.push_back({{"platform", "c64"}, {"device", device}});
		for (const auto &timeout : json::array({nullptr, true, "1", 1.5, -1, 5001, 18446744073709551615ULL}))
			invalid.push_back({{"platform", "c64"}, {"timeoutMs", timeout}});
		for (const auto &args : invalid)
		{
			if (ToolErrorText(CallTool(server, 39, "retro_drive1541_pause", args)).empty() || debuggerServer.callCount != 0)
			{
				TestCompleted(false, "Test 39 FAIL: invalid drive pause reached endpoint"); return;
			}
		}
		int timeoutMs = -1;
		if (!Drive1541Control::ParsePause(json::object(), false, timeoutMs) || timeoutMs != 1000
			|| !Drive1541Control::ParsePause({{"device", 8}, {"timeoutMs", 0}}, false, timeoutMs) || timeoutMs != 0
			|| !Drive1541Control::ParsePause({{"device", 8}, {"timeoutMs", 5000}}, false, timeoutMs) || timeoutMs != 5000
			|| Drive1541Control::ParsePause({{"platform", "c64"}}, false, timeoutMs)
			|| Drive1541Control::ParsePause({{"device", 9}}, false, timeoutMs)
			|| Drive1541Control::ParsePause({{"timeoutMs", -1}}, false, timeoutMs))
		{
			TestCompleted(false, "Test 39 FAIL: backend drive pause contract mismatch"); return;
		}
	}

	// --- Test 40: transport failure is not a successful pause ---
	{
		CCannedDebuggerServer debuggerServer({{"status", HTTP_SERVICE_UNAVAILABLE}, {"error", "desktop_unavailable"}});
		CMCPServer server;
		PrepareToolTestServer(server, debuggerServer);
		if (ToolErrorText(CallTool(server, 40, "retro_drive1541_pause", {{"platform", "c64"}})).empty())
		{
			TestCompleted(false, "Test 40 FAIL: drive pause transport error swallowed"); return;
		}
	}

	// --- Test 41: run-until forwards owned evidence without inventing stop attribution ---
	{
		for (const auto &outcome : {"target_observed", "already_at_target", "stopped_unknown", "timeout", "not_paused", "busy", "unavailable"})
		{
			json payload = {{"device", 8}, {"outcome", outcome}, {"parked", false}, {"ownedTargetHit", false}, {"requestId", 9}};
			CCannedDebuggerServer debuggerServer({{"status", HTTP_OK}, {"result", payload}});
			CMCPServer server;
			PrepareToolTestServer(server, debuggerServer);
			json response = CallTool(server, 41, "retro_drive1541_run_until", {{"platform", "c64"}, {"address", 49152}});
			if (!ToolErrorText(response).empty() || debuggerServer.callCount != 1
				|| debuggerServer.lastEndpointName != "c64/drive1541/run-until"
				|| debuggerServer.lastParams != json({{"device", 8}, {"address", 49152}, {"timeoutMs", 1000}})
				|| json::parse(response["result"]["content"][0]["text"].get<std::string>()) != payload)
			{
				TestCompleted(false, "Test 41 FAIL: drive run-until routing/evidence changed"); return;
			}
		}
	}

	// --- Test 42: validate every input before reaching execution control ---
	{
		CCannedDebuggerServer debuggerServer({{"status", HTTP_OK}, {"result", json::object()}});
		CMCPServer server;
		PrepareToolTestServer(server, debuggerServer);
		json invalid = json::array({nullptr, json::object(), {{"platform", "c64"}},
			{{"platform", "c64"}, {"address", 0}, {"extra", true}}});
		for (const auto &address : json::array({nullptr, true, "0", 0.0, -1, 65536, 18446744073709551615ULL}))
			invalid.push_back({{"platform", "c64"}, {"address", address}});
		for (const auto &platform : json::array({nullptr, true, 8, "atari800", "nes", "c64/drive1541"}))
			invalid.push_back({{"platform", platform}, {"address", 0}});
		for (const auto &device : json::array({nullptr, true, "8", 8.0, 9, -1, 18446744073709551615ULL}))
			invalid.push_back({{"platform", "c64"}, {"address", 0}, {"device", device}});
		for (const auto &timeout : json::array({nullptr, true, "1", 1.5, 0, -1, 5001, 18446744073709551615ULL}))
			invalid.push_back({{"platform", "c64"}, {"address", 0}, {"timeoutMs", timeout}});
		for (const auto &args : invalid)
			if (ToolErrorText(CallTool(server, 42, "retro_drive1541_run_until", args)).empty() || debuggerServer.callCount != 0)
			{
				TestCompleted(false, "Test 42 FAIL: invalid drive run-until reached endpoint"); return;
			}
		int address = -1, timeoutMs = -1;
		if (!Drive1541Control::ParseRunUntil({{"address", 0}, {"timeoutMs", 1}}, false, address, timeoutMs) || address != 0 || timeoutMs != 1
			|| !Drive1541Control::ParseRunUntil({{"address", 65535}, {"timeoutMs", 5000}}, false, address, timeoutMs) || address != 65535 || timeoutMs != 5000
			|| Drive1541Control::ParseRunUntil({{"address", 0}, {"platform", "c64"}}, false, address, timeoutMs))
		{
			TestCompleted(false, "Test 42 FAIL: backend run-until contract mismatch"); return;
		}
	}

	// --- Test 43: transport refusal cannot become arrival at the target ---
	{
		CCannedDebuggerServer debuggerServer({{"status", HTTP_SERVICE_UNAVAILABLE}, {"error", "desktop_unavailable"}});
		CMCPServer server;
		PrepareToolTestServer(server, debuggerServer);
		if (ToolErrorText(CallTool(server, 43, "retro_drive1541_run_until", {{"platform", "c64"}, {"address", 0}})).empty())
		{
			TestCompleted(false, "Test 43 FAIL: drive run-until transport error swallowed"); return;
		}
	}

	// --- Test 44: directory routing, explicit outcomes, and bounds ---
	{
		for (const char *status : {"ok", "empty", "busy", "unavailable", "timeout", "partial", "cyclic", "malformed", "unreadable", "unsupported"})
		{
			json payload = {{"status", status}};
			CCannedDebuggerServer debuggerServer({{"status", HTTP_OK}, {"result", payload}});
			CMCPServer server;
			PrepareToolTestServer(server, debuggerServer);
			for (int device = 8; device <= 11; ++device)
			{
				json response = CallTool(server, 44, "retro_disk_directory", {{"platform", "c64"}, {"device", device}});
				if (!ToolErrorText(response).empty() || debuggerServer.lastEndpointName != "c64/disk/directory"
					|| debuggerServer.lastParams != json({{"device", device}})
					|| json::parse(response["result"]["content"][0]["text"].get<std::string>()) != payload)
				{
					TestCompleted(false, "Test 44 FAIL: directory routing or outcome changed"); return;
				}
			}
			CallTool(server, 44, "retro_disk_directory", {{"platform", "c64"}});
			if (debuggerServer.lastParams != json({{"device", 8}}))
			{
				TestCompleted(false, "Test 44 FAIL: directory default device"); return;
			}
			int before = debuggerServer.callCount;
			json invalid = json::array({json::object(), {{"platform", "c64u"}}, {{"platform", "nes"}}});
			for (const auto &value : json::array({7, 12, "8", 8.0, true, nullptr, 18446744073709551615ULL}))
				invalid.push_back({{"platform", "c64"}, {"device", value}});
			for (const auto &args : invalid)
			{
				if (ToolErrorText(CallTool(server, 44, "retro_disk_directory", args)).empty()
					|| debuggerServer.callCount != before)
				{
					TestCompleted(false, "Test 44 FAIL: invalid directory request dispatched"); return;
				}
			}
		}
	}

	// --- Test 45: DOS-status forwarding and explicit observation refusals ---
	{
		for (int device : {8, 9, 10, 11})
		for (const char *outcome : {"complete", "unsupported", "transient", "unavailable", "busy", "timeout"})
		{
			json payload = {{"outcome", outcome}, {"available", std::string(outcome) == "complete"},
				{"backend", "true-drive-rom-workspace"}, {"rawBytes", json::array({48, 48, 44})}};
			CCannedDebuggerServer debuggerServer({{"status", HTTP_OK}, {"result", payload}});
			CMCPServer server;
			PrepareToolTestServer(server, debuggerServer);
			json response = CallTool(server, 45, "retro_drive_dos_status", {{"platform", "c64"}, {"device", device}});
			if (!ToolErrorText(response).empty() || debuggerServer.callCount != 1
				|| debuggerServer.lastEndpointName != "c64/drive/dosStatus"
				|| debuggerServer.lastParams != json({{"device", device}})
				|| json::parse(response["result"]["content"][0]["text"].get<std::string>()) != payload)
			{
				TestCompleted(false, "Test 45 FAIL: DOS-status forwarding or refusal changed"); return;
			}
		}
	}

	// --- Test 46: status input bounds and native-only routing ---
	{
		CCannedDebuggerServer debuggerServer({{"status", HTTP_OK}, {"result", json::object()}});
		CMCPServer server;
		PrepareToolTestServer(server, debuggerServer);
		json invalid = json::array({json::object(), {{"platform", "c64"}}, {{"device", 8}}});
		for (const auto &device : json::array({nullptr, true, "8", 8.0, -1, 7, 12, 18446744073709551615ULL}))
			invalid.push_back({{"platform", "c64"}, {"device", device}});
		for (const auto &platform : json::array({nullptr, 7, "c64u", "nes", "atari800", "unknown"}))
			invalid.push_back({{"platform", platform}, {"device", 8}});
		for (const auto &args : invalid)
		{
			if (ToolErrorText(CallTool(server, 46, "retro_drive_dos_status", args)).empty() || debuggerServer.callCount)
			{
				TestCompleted(false, "Test 46 FAIL: invalid DOS-status input reached endpoint"); return;
			}
		}
	}

	// --- Test 47: transport/device endpoint errors are not status success ---
	{
		for (const auto &envelope : json::array({
			{{"status", HTTP_BAD_REQUEST}, {"result", {{"error", "invalid device"}}}},
			{{"status", HTTP_SERVICE_UNAVAILABLE}, {"error", "desktop_unavailable"}}}))
		{
			CCannedDebuggerServer debuggerServer(envelope);
			CMCPServer server;
			PrepareToolTestServer(server, debuggerServer);
			if (ToolErrorText(CallTool(server, 47, "retro_drive_dos_status", {{"platform", "c64"}, {"device", 8}})).empty())
			{
				TestCompleted(false, "Test 47 FAIL: DOS-status transport failure swallowed"); return;
			}
		}
	}

	// --- Test 48: state observations, including unavailable/null fields, remain unchanged ---
	{
		for (const auto &payload : json::array({
			{{"available", true}, {"outcome", "sampled"}, {"pc", 49152}, {"flags", 167}, {"cycle", 123456789ULL}, {"parked", true}},
			{{"available", false}, {"outcome", "unavailable"}, {"pc", nullptr}, {"flags", nullptr}, {"cycle", nullptr}}}))
		{
			CCannedDebuggerServer debuggerServer({{"status", HTTP_OK}, {"result", payload}});
			CMCPServer server;
			PrepareToolTestServer(server, debuggerServer);
			json response = CallTool(server, 48, "retro_drive1541_state", {{"platform", "c64"}});
			if (!ToolErrorText(response).empty() || debuggerServer.callCount != 1
				|| debuggerServer.lastEndpointName != "c64/drive1541/state"
				|| debuggerServer.lastParams != json({{"device", 8}})
				|| json::parse(response["result"]["content"][0]["text"].get<std::string>()) != payload)
			{
				TestCompleted(false, "Test 48 FAIL: drive state routing or null observations changed"); return;
			}
		}
	}

	// --- Test 49: state query accepts only drive8, without execution-control arguments ---
	{
		CCannedDebuggerServer debuggerServer({{"status", HTTP_OK}, {"result", json::object()}});
		CMCPServer server;
		PrepareToolTestServer(server, debuggerServer);
		json invalid = json::array({nullptr, json::object(), {{"platform", "c64"}, {"timeoutMs", 1}},
			{{"platform", "c64"}, {"extra", true}}});
		for (const auto &platform : json::array({nullptr, true, 8, "atari800", "nes", "c64/drive1541"}))
			invalid.push_back({{"platform", platform}});
		for (const auto &device : json::array({nullptr, true, "8", 8.0, -1, 9, 18446744073709551615ULL}))
			invalid.push_back({{"platform", "c64"}, {"device", device}});
		for (const auto &args : invalid)
			if (ToolErrorText(CallTool(server, 49, "retro_drive1541_state", args)).empty() || debuggerServer.callCount != 0)
			{
				TestCompleted(false, "Test 49 FAIL: invalid drive state request reached endpoint"); return;
			}
		if (!Drive1541Control::ParseState(nullptr, false) || !Drive1541Control::ParseState(json::object(), false)
			|| !Drive1541Control::ParseState({{"device", 8}}, false)
			|| Drive1541Control::ParseState({{"device", 9}}, false)
			|| Drive1541Control::ParseState({{"platform", "c64"}}, false)
			|| Drive1541Control::ParseState({{"timeoutMs", 0}}, false))
		{
			TestCompleted(false, "Test 49 FAIL: backend drive state contract mismatch"); return;
		}
	}

	// --- Test 50: failed transport is not an unavailable sample ---
	{
		CCannedDebuggerServer debuggerServer({{"status", HTTP_SERVICE_UNAVAILABLE}, {"error", "desktop_unavailable"}});
		CMCPServer server;
		PrepareToolTestServer(server, debuggerServer);
		if (ToolErrorText(CallTool(server, 50, "retro_drive1541_state", {{"platform", "c64"}})).empty())
		{
			TestCompleted(false, "Test 50 FAIL: drive state transport error swallowed"); return;
		}
	}

	// --- Test 51: optional completion arguments/schema and untouched payloads ---
	{
		for (const char *outcome : {"completed", "pending", "cancelled", "unavailable"})
		for (bool statusOnly : {false, true})
		{
			json payload = {{"status", outcome}, {"requestId", 7}, {"observedFrame", nullptr}};
			CCannedDebuggerServer debuggerServer({{"status", HTTP_OK}, {"result", payload}});
			CMCPServer server;
			PrepareToolTestServer(server, debuggerServer);
			json endpointArgs = statusOnly ? json({{"requestId", 7}}) : json({{"frame", 120}, {"waitMs", 5000}});
			json args = endpointArgs;
			args["platform"] = "c64";
			args["action"] = statusOnly ? "status" : "frame";
			json response = CallTool(server, 51, "retro_timeline", args);
			if (!ToolErrorText(response).empty() || debuggerServer.callCount != 1
				|| debuggerServer.lastParams != endpointArgs
				|| debuggerServer.lastEndpointName != (statusOnly ? "c64/timeline/status" : "c64/timeline/frame")
				|| json::parse(response["result"]["content"][0]["text"].get<std::string>()) != payload)
			{
				TestCompleted(false, "Test 51 FAIL: completion observation/arguments changed"); return;
			}
			json request = {{"jsonrpc", "2.0"}, {"id", 51}, {"method", "tools/list"}};
			json tools = server.HandleRequest(request)["result"]["tools"];
			bool found = false;
			for (const auto &tool : tools)
			{
				if (tool.value("name", "") != "retro_timeline") continue;
				const auto &schema = tool["inputSchema"];
				found = schema["properties"]["waitMs"]["maximum"] == TimelineNavigation::MaxWaitMs
					&& schema["properties"]["requestId"]["minimum"] == 1
					&& schema.contains("oneOf") && schema["additionalProperties"] == false;
			}
			if (!found) { TestCompleted(false, "Test 51 FAIL: completion schema missing/bounds mismatch"); return; }
		}
		CCannedDebuggerServer debuggerServer({{"status", HTTP_OK}, {"result", json::object()}});
		CMCPServer server;
		PrepareToolTestServer(server, debuggerServer);
		json invalid = json::array({
			{{"platform", "c64"}, {"action", "status"}, {"waitMs", 1}},
			{{"platform", "c64"}, {"action", "frame"}, {"frame", 1}, {"requestId", 1}}});
		for (const auto &value : json::array({nullptr, true, "1", 1.0, -1, 5001, 18446744073709551615ULL}))
			invalid.push_back({{"platform", "c64"}, {"action", "frame"}, {"frame", 1}, {"waitMs", value}});
		for (const auto &value : json::array({nullptr, true, "1", 1.0, -1, 0}))
			invalid.push_back({{"platform", "c64"}, {"action", "status"}, {"requestId", value}});
		for (const auto &args : invalid)
		{
			if (ToolErrorText(CallTool(server, 51, "retro_timeline", args)).empty() || debuggerServer.callCount)
			{ TestCompleted(false, "Test 51 FAIL: invalid completion input dispatched"); return; }
		}
		for (int waitMs : {0, TimelineNavigation::MaxWaitMs})
		{
			TimelineNavigation::Arguments args;
			if (!TimelineNavigation::ParseEndpoint({{"frame", INT_MAX}, {"waitMs", waitMs}}, false, args)
				|| args.frame != INT_MAX || args.waitMs != waitMs)
			{ TestCompleted(false, "Test 51 FAIL: inclusive completion bounds rejected"); return; }
		}
	}

	// --- Test 52: the production completion handshake, with no emulator fixture ---
	{
		TimelineNavigation::Completion completion;
		uint64_t id = completion.Begin(120);
		// An empty queue/unrelated pause is NOT a target event, even after load.
		completion.Restored(true);
		completion.Paused(true, 119, 100);
		auto timeout = completion.Wait(id, 1);
		bool valid = std::string(timeout.status) == "pending" && std::string(timeout.reason) == "wait_timeout";
		completion.Paused(false, 119, 101);
		valid = valid && std::string(completion.Wait(id, 0).status) == "cancelled";
		completion.TargetReached(120);
		completion.Paused(false, 120, 102);
		valid = valid && !TimelineNavigation::ObservationJson(completion.Wait(id, 0))["completionKnown"].get<bool>();

		id = completion.Begin(120);
		completion.TargetReached(120); // Target recognition before load cannot arm completion.
		valid = valid && !completion.AwaitingStablePause();
		completion.Restored(true);
		completion.Paused(false, 120, 103);
		valid = valid && std::string(completion.Wait(id, 0).status) == "cancelled";

		id = completion.Begin(120);
		completion.Restored(false);
		completion.TargetReached(120);
		completion.Paused(false, 120, 104);
		valid = valid && std::string(completion.Wait(id, 0).reason) == "restore_failed";

		id = completion.Begin(120);
		auto start = std::chrono::steady_clock::now();
		timeout = completion.Wait(id, 5);
		valid = valid && std::string(timeout.status) == "pending"
			&& std::chrono::steady_clock::now() - start < std::chrono::seconds(2);
		// Timeout must leave ownership intact.  Signal from a second thread;
		// the waiter must release its lock and observe only this request.
		std::promise<void> ready;
		auto started = ready.get_future();
		std::thread producer([&completion, &ready]{
			ready.set_value();
			completion.Restored(true);
			completion.TargetReached(119); // Wrong frame cannot complete.
			completion.TargetReached(120);
			completion.Paused(true, 120, 12344); // Not stable while a load/import is active.
			completion.Paused(false, 121, 12345); // Report actual, not promised exact frame.
		});
		started.wait();
		auto done = completion.Wait(id, 5000);
		producer.join();
		json result = TimelineNavigation::ObservationJson(done);
		valid = valid && result["status"] == "completed" && result["completionKnown"] == true
			&& result["requestId"] == id && result["requestedFrame"] == 120
			&& result["observedFrame"] == 121 && result["observedCycle"] == 12345
			&& !completion.AwaitingStablePause();
		completion.Cancel("history_cleared"); // Terminal evidence is immutable.
		valid = valid && std::string(completion.Wait(id, 0).status) == "completed";

		for (const char *reason : {"cancelled", "history_cleared", "snapshot_load", "superseded", "reset"})
		{
			uint64_t previous = id;
			id = completion.Begin(120);
			valid = valid && std::string(completion.Wait(previous, 0).status) == "unavailable";
			completion.Cancel(reason);
			completion.Restored(true);
			completion.TargetReached(120);
			completion.Paused(false, 120, 12346);
			auto cancelled = completion.Wait(id, 5000);
			valid = valid && std::string(cancelled.status) == "cancelled" && std::string(cancelled.reason) == reason;
		}
		// Regression: target arrival must protect an intervening IRQ/drive
		// pause until the main-CPU hook, despite the legacy restore flag ending.
		id = completion.Begin(120);
		completion.Restored(true);
		completion.TargetReached(120);
		valid = valid && completion.AwaitingStablePause();
		completion.Paused(true, 120, 12347);
		valid = valid && completion.AwaitingStablePause()
			&& std::string(completion.Wait(id, 0).status) == "pending";
		completion.Cancel("cancelled");
		valid = valid && !completion.AwaitingStablePause();
		uint64_t previous = completion.Begin(120);
		id = completion.Begin(121);
		valid = valid && std::string(completion.Wait(previous, 5000).status) == "unavailable"
			&& std::string(completion.Wait(id, 0).status) == "pending";
		if (!valid) { TestCompleted(false, "Test 52 FAIL: completion ownership/lifecycle/wait mismatch"); return; }
	}

	TestCompleted(true, "All MCP protocol tests passed (52/52)");
}

void CTestMCPProtocol::Cancel()
{
	isRunning = false;
}
