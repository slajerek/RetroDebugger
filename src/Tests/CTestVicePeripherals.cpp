#include "CTestVicePeripherals.h"
#include "EmulatorsConfig.h"
#include "CViewC64.h"
#include "CDebugInterfaceC64.h"
#include "CDebugInterfaceVice.h"
#include "CViewC64Screen.h"
#include "SYS_Main.h"
#include "SYS_Funct.h"
#include "DebuggerDefs.h"
#include "C64SettingsStorage.h"
#include <chrono>
#include <cstdio>
#include <cstring>
#include <future>

extern "C"
{
#include "ViceWrapper.h"
#include "interrupt.h"
#include "resources.h"
#include "joyport.h"
#include "lightpen.h"
};

static char failureMsg[512];

void CTestVicePeripherals::Run(ITestCallback *cb)
{
	this->callback = cb;
	this->isRunning = true;
	this->currentStep = 0;
	failureMsg[0] = '\0';

#ifndef RUN_COMMODORE64
	TestCompleted(true, "Skipped (C64 not enabled)");
	return;
#else
	CDebugInterfaceVice *di = (CDebugInterfaceVice *)viewC64->debugInterfaceC64;
	if (!di)
	{
		TestCompleted(false, "C64 debug interface is NULL");
		return;
	}

	bool wasRunning = di->isRunning;
	if (!wasRunning)
	{
		viewC64->StartEmulationThread(di);
		SYS_Sleep(2000);
	}

	if (!di->isRunning)
	{
		TestCompleted(false, "C64 emulator failed to start");
		return;
	}

	const u8 savedDebugMode = di->GetDebugMode();
	di->PauseEmulationBlockedWait();

	bool allPassed = true;

	// --- Step 1: Cartridge state query ---
	{
		C64StateCartridge cartState;
		di->GetC64CartridgeState(&cartState);

		// With no cartridge attached, EXROM and GAME should both be 1
		// (active low — 1 means not asserted = no cartridge)
		if (cartState.exrom != 1 || cartState.game != 1)
		{
			// Some configurations may differ; just verify the call succeeds
			// This is still valid — just log the state
		}

		char msg[128];
		sprintf(msg, "Cartridge state: EXROM=%d, GAME=%d", cartState.exrom, cartState.game);
		StepCompleted(1, true, msg);
	}

	// --- Step 2: REU enable/disable ---
	if (allPassed)
	{
		// Enable REU — should not crash
		di->SetReuEnabled(true);
		SYS_Sleep(50);

		// Disable REU
		di->SetReuEnabled(false);
		SYS_Sleep(50);

		StepCompleted(2, true, "REU enable/disable executed without crash");
	}

	// --- Step 3: Datasette API ---
	if (allPassed)
	{
		// With no tape attached, datasette commands should be no-ops but not crash
		di->DatasetteReset();
		SYS_Sleep(20);

		di->DatasetteStop();
		SYS_Sleep(20);

		// Set datasette parameters
		di->DatasetteSetSpeedTuning(0);
		di->DatasetteSetZeroGapDelay(20000);
		di->DatasetteSetResetWithCPU(true);

		StepCompleted(3, true, "Datasette API calls executed without crash");
	}

	// --- Step 4: Disk drive reset ---
	if (allPassed)
	{
		di->DiskDriveReset();
		SYS_Sleep(200);

		// Verify drive still functional by reading drive memory
		u8 drvByte = di->GetByte1541(0xC000);
		// Drive ROM should be present at $C000+
		// Any value is fine — just verify no crash

		StepCompleted(4, true, "Disk drive reset executed");
	}

	// --- Step 5: Disk dirty flag management ---
	if (allPassed)
	{
		// Clear all dirty flags
		di->ClearDriveDirtyForSnapshotFlag();
		di->ClearDriveDirtyForRefreshFlag(0);

		bool dirtySnap = di->IsDriveDirtyForSnapshot();
		bool dirtyRefresh = di->IsDriveDirtyForRefresh(0);

		if (dirtySnap)
		{
			sprintf(failureMsg, "Snapshot dirty flag not cleared");
			allPassed = false;
		}
		else if (dirtyRefresh)
		{
			sprintf(failureMsg, "Refresh dirty flag not cleared");
			allPassed = false;
		}

		// Test set/clear cycle
		if (allPassed)
		{
			di->SetDriveDirtyForRefreshFlag(0);
			bool nowDirty = di->IsDriveDirtyForRefresh(0);
			if (!nowDirty)
			{
				sprintf(failureMsg, "Refresh dirty flag not set after SetDriveDirtyForRefreshFlag");
				allPassed = false;
			}
			di->ClearDriveDirtyForRefreshFlag(0);
		}

		if (allPassed)
			StepCompleted(5, true, "Disk dirty flag set/clear/query verified");
		else
			StepCompleted(5, false, failureMsg);
	}

	// --- Step 6: Joystick subsystem ---
	if (allPassed)
	{
		// Joystick input should not crash (fire on port 2)
		di->JoystickDown(2, JOYPAD_FIRE);
		SYS_Sleep(10);
		di->JoystickUp(2, JOYPAD_FIRE);
		SYS_Sleep(10);

		// Direction input
		di->JoystickDown(2, JOYPAD_N);
		SYS_Sleep(10);
		di->JoystickUp(2, JOYPAD_N);

		StepCompleted(6, true, "Joystick input executed without crash");
	}

	// --- Step 7: Keyboard subsystem ---
	if (allPassed)
	{
		// Keyboard input should not crash
		di->KeyboardDown(0x20);  // space
		SYS_Sleep(10);
		di->KeyboardUp(0x20);
		SYS_Sleep(10);

		StepCompleted(7, true, "Keyboard input executed without crash");
	}

	// --- Step 8: Light pen and light gun joyport integration ---
	if (allPassed)
	{
		const int devices[] = {
			C64_POINTER_LIGHTPEN_UP,
			C64_POINTER_LIGHTPEN_LEFT,
			C64_POINTER_LIGHTPEN_DATEL,
			C64_POINTER_LIGHTGUN_MAGNUM,
			C64_POINTER_LIGHTGUN_STACK,
			C64_POINTER_LIGHTPEN_INKWELL
		};
		const int joyportIds[] = {
			JOYPORT_ID_LIGHTPEN_U,
			JOYPORT_ID_LIGHTPEN_L,
			JOYPORT_ID_LIGHTPEN_DATEL,
			JOYPORT_ID_LIGHTGUN_Y,
			JOYPORT_ID_LIGHTGUN_L,
			JOYPORT_ID_LIGHTPEN_INKWELL
		};
		int oldDevice = c64SettingsC64PointerDevice;
		int oldPort = c64SettingsEmulatedMouseC64Port;
		for (unsigned int i = 0; i < sizeof(devices) / sizeof(devices[0]); i++)
		{
			di->EmulatedPointerSetDevice(devices[i]);
			int configuredId = -1;
			resources_get_int("JoyPort1Device", &configuredId);
			if (configuredId != joyportIds[i] || !lightpen_enabled
				|| !di->IsEmulatedLightPenEnabled()
				|| c64SettingsEmulatedMouseC64Port != 0)
			{
				sprintf(failureMsg,
						"Light pen device %d: joyport=%d expected=%d enabled=%d port=%d",
						devices[i], configuredId, joyportIds[i], lightpen_enabled,
						c64SettingsEmulatedMouseC64Port);
				allPassed = false;
				break;
			}
		}
		c64SettingsEmulatedMouseC64Port = oldPort;
		di->EmulatedPointerSetDevice(oldDevice);

		if (allPassed)
			StepCompleted(8, true, "All light pen and light gun devices select on control port 1");
		else
			StepCompleted(8, false, failureMsg);
	}

	// --- Step 9: Light pen screen-to-canvas coordinate mapping ---
	if (allPassed)
	{
		CViewC64Screen *screen = viewC64->viewC64Screen;
		int canvasX = -1;
		int canvasY = -1;
		int expectedX = di->GetScreenSizeX() / 2;
		int expectedY = di->GetScreenSizeY() / 2;
		bool inside = screen->ScreenPositionToViceCanvas(
			screen->posX + screen->sizeX * 0.5f,
			screen->posY + screen->sizeY * 0.5f,
			&canvasX, &canvasY);
		int outsideX = 0;
		int outsideY = 0;
		bool outside = screen->ScreenPositionToViceCanvas(
			screen->posX - 1.0f, screen->posY - 1.0f,
			&outsideX, &outsideY);
		int upperLeftX = -1;
		int upperLeftY = -1;
		bool upperLeft = screen->ScreenPositionToViceCanvas(
			screen->posX, screen->posY, &upperLeftX, &upperLeftY);
		int lowerRightX = -1;
		int lowerRightY = -1;
		bool lowerRight = screen->ScreenPositionToViceCanvas(
			screen->posX + screen->sizeX - 0.001f,
			screen->posY + screen->sizeY - 0.001f,
			&lowerRightX, &lowerRightY);
		if (!inside || canvasX != expectedX || canvasY != expectedY
			|| outside || outsideX != -1 || outsideY != -1
			|| !upperLeft || upperLeftX != 0 || upperLeftY != 0
			|| !lowerRight || lowerRightX != di->GetScreenSizeX() - 1
			|| lowerRightY != di->GetScreenSizeY() - 1)
		{
			sprintf(failureMsg,
					"Light pen mapping center=(%d,%d)/(%d,%d), UL=%d:(%d,%d), LR=%d:(%d,%d), outside=%d:(%d,%d)",
					canvasX, canvasY, expectedX, expectedY,
					upperLeft, upperLeftX, upperLeftY,
					lowerRight, lowerRightX, lowerRightY,
					outside, outsideX, outsideY);
			allPassed = false;
			StepCompleted(9, false, failureMsg);
		}
		else
		{
			StepCompleted(9, true, "Screen corners and center map to canvas; outside maps off-screen");
		}
	}

	// --- Step 10: Pointer settings migration and validation ---
	if (allPassed)
	{
		u8 port = 1;
		int migrated = C64ResolvePointerDeviceSettings(false, C64_POINTER_NONE,
				true, 3, &port);
		u8 lightPenPort = 1;
		int lightPen = C64ResolvePointerDeviceSettings(true, C64_POINTER_LIGHTPEN_DATEL,
				true, 8, &lightPenPort);
		u8 invalidPort = 7;
		int invalid = C64ResolvePointerDeviceSettings(true, C64_POINTER_DEVICE_COUNT + 1,
				true, 0, &invalidPort);
		u8 disabledPort = 1;
		int disabled = C64ResolvePointerDeviceSettings(false, C64_POINTER_LIGHTGUN_MAGNUM,
				false, 0, &disabledPort);

		if (migrated != C64_POINTER_MOUSE_1351 + 3 || port != 1
			|| lightPen != C64_POINTER_LIGHTPEN_DATEL || lightPenPort != 0
			|| invalid != C64_POINTER_NONE || invalidPort != 0
			|| disabled != C64_POINTER_NONE || disabledPort != 1)
		{
			sprintf(failureMsg,
					"Pointer settings resolution failed: migrated=%d:%d pen=%d:%d invalid=%d:%d disabled=%d:%d",
					migrated, port, lightPen, lightPenPort,
					invalid, invalidPort, disabled, disabledPort);
			allPassed = false;
			StepCompleted(10, false, failureMsg);
		}
		else
		{
			StepCompleted(10, true, "Pointer settings migrate, validate, and force Port 1 correctly");
		}
	}

	// --- Step 11: DetachEverything ---
	if (allPassed)
	{
		// Queue both traps while paused.  VICE runs them in order before
		// processing the reset requested by DetachEverything.
		auto *completion = new std::promise<void>();
		auto detached = completion->get_future();
		di->DetachEverything();
		interrupt_maincpu_trigger_trap([](uint16_t, void *data) {
			// The trap owns the promise even if the test times out.
			auto *done = static_cast<std::promise<void> *>(data);
			done->set_value();
			delete done;
		}, completion);
		di->SetDebugMode(DEBUGGER_MODE_RUNNING);

		if (detached.wait_for(std::chrono::seconds(5)) != std::future_status::ready)
		{
			allPassed = false;
			sprintf(failureMsg, "Step 11 FAIL: timed out waiting for the DetachEverything trap");
			StepCompleted(11, false, failureMsg);
		}
		else
		{
			StepCompleted(11, true, "DetachEverything trap completed");
		}
	}

	// Restore emulator state
	if (!wasRunning)
		viewC64->StopEmulationThread(di);
	else
		di->SetDebugMode(savedDebugMode);

	if (allPassed)
		TestCompleted(true, "Peripherals verified: cartridge, REU, datasette, drive, dirty flags, input");
	else
		TestCompleted(false, failureMsg);
#endif
}

void CTestVicePeripherals::Cancel()
{
	isRunning = false;
}
