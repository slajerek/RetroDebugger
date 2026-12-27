#include "C64BasicSession.h"
#include "sgSHA256/sgSHA256.h"
#include "json.hpp"
#include <algorithm>

namespace C64Basic
{
	bool CSession::IsCurrent() const
	{
		return valid && image.epoch == capture.Epoch();
	}

	bool CSession::Update(int guiFrame, double seconds)
	{
		if (guiFrame == lastFrame)
			return IsCurrent();
		// A hidden view may have left one completed request behind.
		if (guiFrame != lastFrame + 1)
			capture.Invalidate();
		lastFrame = guiFrame;

		if (capture.Consume(image))
		{
			received = seconds;
			valid = Decode();
			++generation;
		}
		if (valid && seconds - received > 0.5)
		{
			valid = false;
			error = "Waiting for a fresh C64 image";
		}
		uint64_t epoch = capture.Epoch();
		if (epoch != requestedEpoch || seconds >= nextRequest)
		{
			requestedEpoch = epoch;
			nextRequest = seconds + 0.1;
			capture.Request();
		}
		if (image.epoch != epoch)
			error = "Waiting for C64 RAM";
		return IsCurrent();
	}

	bool CSession::Decode()
	{
		const Memory &ram = image.ram;
		if (!DecodeTables(ram, tables, error))
			return false;

		// VARTAB moves on edits. A same-size edit can change every reference.
		auto first = ram.begin() + tables.text;
		auto end = ram.begin() + tables.variables;
		if (programStart != tables.text || !std::equal(first, end, programBytes.begin(), programBytes.end()))
		{
			CSource replacement;
			if (!IndexSource(ram, tables.text, tables.variables, replacement))
			{
				error = "Invalid BASIC V2 program links or bounds";
				return false;
			}
			source = std::move(replacement);
			programStart = tables.text;
			programBytes.assign(first, end);
			sgSHA256 hash;
			hash.update(programBytes.data(), programBytes.size());
			program = std::to_string(programStart) + ":" + sgSHA256::toString(hash.digest());
			selected.clear();
			if (!notes.dirty && !NotesMatch())
			{
				notes = CNotes();
				notes.program = program;
			}
		}

		for (const auto &entry : source.references)
		{
			const std::string &name = entry.first;
			auto result = tables.records.try_emplace(name);
			if (result.second)
			{
				CVariable &v = result.first->second;
				if (name.compare(0, 3, "FN ") == 0) v.type = Type::Function;
				else if (name.find('$') != std::string::npos) v.type = Type::String;
				else if (name.find('%') != std::string::npos) v.type = Type::Integer;
			}
		}
		if (!tables.records.count(selected))
			selected.clear();
		return true;
	}

	const CAnnotation &CSession::Annotation(const std::string &name) const
	{
		static const CAnnotation empty;
		auto it = notes.entries.find(name);
		return NotesMatch() && it != notes.entries.end() ? it->second : empty;
	}

	static bool Fits(const Indices &indices, const Indices &dimensions)
	{
		if (indices.size() != dimensions.size()) return false;
		for (size_t i = 0; i < indices.size(); i++)
			if (indices[i] < 0 || indices[i] >= dimensions[i]) return false;
		return true;
	}

	Indices CSession::Subscripts(const std::string &name) const
	{
		const auto &dims = tables.records.at(name).dimensions;
		const auto &indices = Annotation(name).indices;
		return Fits(indices, dims) ? indices : Indices(dims.size(), 0);
	}

	std::string CNotes::Serialize() const
	{
		using nlohmann::json;
		json vars = json::object();
		for (const auto &entry : entries)
		{
			const CAnnotation &note = entry.second;
			json &item = vars[entry.first];
			item["comment"] = note.comment;
			if (!note.indices.empty()) item["indices"] = note.indices;
			if (!note.suggestion.empty())
			{
				item["suggestion"] = note.suggestion;
				item["evidence"] = note.evidence;
			}
		}
		return json{{"version", "c64-basic-v2-1"}, {"program", program}, {"variables", vars}}.dump(2) + "\n";
	}

	// Direct-mode names may no longer have slots after CLR. Allow their
	// annotations to survive, but never create live variables from a file.
	static bool ValidName(const std::string &key)
	{
		bool function = key.compare(0, 3, "FN ") == 0;
		size_t i = function ? 3 : 0;
		if (key[i] < 'A' || key[i] > 'Z') return false;
		++i;
		if ((key[i] >= 'A' && key[i] <= 'Z') || (key[i] >= '0' && key[i] <= '9')) ++i;
		if (function) return i == key.size();
		if (key[i] == '$' || key[i] == '%') ++i;
		return i == key.size() || key.compare(i, std::string::npos, "()") == 0;
	}

	bool CNotes::Parse(const std::string &text, const std::string &expectedProgram, const CTables &tables)
	{
		using nlohmann::json;
		if (expectedProgram.empty() || text.size() > 1024 * 1024) return false;
		const json data = json::parse(text, nullptr, false);
		if (!data.is_object() || data.size() != 3 || !data.contains("version") || data["version"] != "c64-basic-v2-1"
			|| !data.contains("program") || data["program"] != expectedProgram
			|| !data.contains("variables") || !data["variables"].is_object()) return false;
		CNotes next;
		next.program = expectedProgram;
		for (auto it = data["variables"].begin(); it != data["variables"].end(); ++it)
		{
			if (!ValidName(it.key()) || !it->is_object()) return false;
			auto &note = next.entries[it.key()];
			for (auto field = it->begin(); field != it->end(); ++field)
			{
				if (field.key() == "indices")
				{
					if (it.key().back() != ')' || !field->is_array() || field->empty() || field->size() > 255) return false;
					for (const auto &n : *field)
					{
						if (!n.is_number_integer() || n < 0 || n > 65535) return false;
						note.indices.push_back(n.get<int>());
					}
					auto row = tables.records.find(it.key());
					if (row != tables.records.end() && row->second.record >= 0 && !Fits(note.indices, row->second.dimensions)) return false;
					continue;
				}
				if (!field->is_string()) return false;
				const auto &s = field->get_ref<const std::string &>();
				if (s.find('\0') != std::string::npos || s.size() > (field.key() == "evidence" ? 1200 : 160)) return false;
				if (field.key() == "comment") note.comment = s;
				else if (field.key() == "suggestion") note.suggestion = s;
				else if (field.key() == "evidence") note.evidence = s;
				else return false;
			}
			if (!note.evidence.empty() && note.suggestion.empty()) return false;
		}
		*this = std::move(next);
		return true;
	}
}
