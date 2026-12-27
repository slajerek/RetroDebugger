#ifndef _CDebugInterfaceC64_H_
#define _CDebugInterfaceC64_H_

#include "CDebugInterface.h"
#include "CC64BackendCapabilities.h"
#include "CDataAdapter.h"
#include "CByteBuffer.h"
#include "DebuggerDefs.h"

extern "C"
{
#include "ViceWrapper.h"
};

#include <map>

class CViewC64;
class CSlrMutex;
class CSlrString;
class CImageData;
class CSlrImage;
class CSlrFont;
class C64KeyMap;
class CDiskImageD64;
class CWaveformData;
class CDebugSymbolsC64;
class CDebugSymbolsDrive1541;

// abstract class
class CDebugInterfaceC64 : public CDebugInterface
{
public:
	CDebugInterfaceC64(CViewC64 *viewC64);
	virtual ~CDebugInterfaceC64();
	
	CViewC64 *viewC64;
	
	virtual int GetEmulatorType();
	virtual CSlrString *GetEmulatorVersionString();
	virtual const char *GetPlatformNameString();
	virtual const char *GetPlatformNameEndpointString();
	virtual CC64BackendCapabilities GetC64BackendCapabilities();

	virtual float GetEmulationFPS();
	virtual void SetBreakOnUnexecutedDrive1541Code(bool enabled) {}
	virtual bool IsBreakOnUnexecutedDrive1541Code() const { return false; }

	// this is main emulation cpu cycle counter
	virtual u64 GetMainCpuCycleCounter();
	virtual u64 GetCurrentCpuInstructionCycleCounter();
	virtual u64 GetPreviousCpuInstructionCycleCounter();
	
	// resettable counters for debug purposes
	virtual void ResetMainCpuDebugCycleCounter();
	virtual u64 GetMainCpuDebugCycleCounter();
	virtual void ResetEmulationFrameCounter();
	virtual unsigned int GetEmulationFrameNumber();

	virtual void RefreshScreenNoCallback();

	virtual void RunEmulationThread();
	virtual void RestartAudio();
	virtual void RefreshSync();

	virtual void InitKeyMap(C64KeyMap *keyMap);
	
	virtual uint8 *GetCharRom();
	virtual uint8 *GetDefaultCharRom();
	
	float emulationSpeed, emulationFrameRate;

	// symbols defined in CDebugInterface
	CDebugDataAdapter *dataAdapterC64;
	CDebugDataAdapter *dataAdapterC64DirectRam;


	// C64
	CDebugSymbolsC64 *symbolsC64;	// note this is the same pointer as default from base class CDebugSymbols *symbols
	
	// 1541 disk drive stack annotations
	CStackAnnotationData driveStack;

	// 1541 disk drive
	CDebugSymbolsDrive1541 *symbolsDrive1541;
	CDebugDataAdapter *dataAdapterDrive1541;
	CDebugDataAdapter *dataAdapterDrive1541DirectRam;
	CDebugDataAdapter *dataAdapterDrive1541MinimalRam;
	CDebugSymbols *symbolsDrive1541DiskContents;
	CDebugDataAdapter *dataAdapterDrive1541DiskContents;
	bool debugOnDrive1541;
	
	// cartridge
	CDebugSymbols *symbolsCartridgeC64;
	CDebugDataAdapter *dataAdapterCartridgeC64;


	// data adapters

	virtual int GetC64ModelType();
	virtual uint8 GetC64MachineType();
	
	virtual int GetScreenSizeX();
	virtual int GetScreenSizeY();
	
	virtual void ResetSoft();
	virtual void ResetHard();
	virtual void DiskDriveReset();
	
	// C64 keyboard & joystick mapper
	virtual bool KeyboardDown(uint32 mtKeyCode);
	virtual bool KeyboardUp(uint32 mtKeyCode);

	virtual void JoystickDown(int port, uint32 axis);
	virtual void JoystickUp(int port, uint32 axis);

	//
	virtual void EmulatedMouseUpdateSettings();
	virtual bool EmulatedMouseEnable(bool enable);
	virtual void EmulatedMouseSetType(int mouseType);
	virtual void EmulatedMouseSetPort(int port);
	virtual void EmulatedMouseSetPosition(int x, int y);
	virtual void EmulatedMouseButtonLeft(bool isPressed);
	virtual void EmulatedMouseButtonMiddle(bool isPressed);
	virtual void EmulatedMouseButtonRight(bool isPressed);
	virtual void EmulatedPointerSetDevice(int deviceType);
	virtual void EmulatedPointerSetPort(int port);
	virtual void EmulatedPointerSetPosition(int x, int y, bool onScreen);
	virtual void EmulatedPointerButtonLeft(bool isPressed);
	virtual void EmulatedPointerButtonRight(bool isPressed);
	virtual bool IsEmulatedPointerEnabled();
	virtual bool IsEmulatedLightPenEnabled();

	// debugger control
	virtual void SetDebugOnC64(bool debugOnC64);
	virtual void SetDebugOnDrive1541(bool debugOnDrive1541);
	
	// circuitry states
	virtual int GetCpuPC();
	virtual int GetDrive1541PC();
	virtual void GetC64CpuState(C64StateCPU *state);
	virtual void GetDrive1541CpuState(C64StateCPU *state);
	virtual void GetVICState(C64StateVIC *state);
	virtual void GetDrive1541State(C64StateDrive1541 *state);
	
	// preferences
	virtual void InsertD64(CSlrString *path);
	// detaches the disk from the default drive (unit 8)
	virtual void DetachDriveDisk();
	// detaches the disk from the given unit (8..11). Does not reset the machine.
	virtual void DetachDriveDisk(int deviceNumber);
	
	virtual bool GetSettingIsWarpSpeed();
	virtual void SetSettingIsWarpSpeed(bool isWarpSpeed);

	virtual void GetSidTypes(std::vector<CSlrString *> *sidTypes);
	virtual void GetSidTypes(std::vector<const char *> *sidTypes);
	virtual void SetSidType(int sidType);
	virtual void SetUSBSIDSettings();
	virtual bool GetUSBSIDInfo(int *numSids, int *pcbVersion);
	
	// samplingMethod: Fast=0, Interpolating=1, Resampling=2, Fast Resampling=3
	virtual void SetSidSamplingMethod(int samplingMethod);
	// emulateFilters: no=0, yes=1
	virtual void SetSidEmulateFilters(int emulateFilters);
	// passband: 0-90
	virtual void SetSidPassBand(int passband);
	// filterBias: -500 500
	virtual void SetSidFilterBias(int filterBias);
	// 0=none, 1=stereo, 2=triple
	virtual void SetSidStereo(int stereoMode);
	virtual void SetSidStereoAddress(uint16 sidAddress);
	virtual void SetSidTripleAddress(uint16 sidAddress);
	virtual int GetNumSids();

	virtual void UpdateSidDataHistory();

	CWaveformData *sidChannelWaveform[C64_MAX_NUM_SIDS][3];
	CWaveformData *sidMixWaveform[C64_MAX_NUM_SIDS];
	virtual void AddWaveformData(int sidNumber, int voice1, int voice2, int voice3, short mix);
	virtual void UpdateWaveforms();
	virtual void UpdateWaveformsMuteStatus();
	
	//
	virtual void GetC64ModelTypes(std::vector<CSlrString *> *modelTypeNames, std::vector<int> *modelTypeIds);
	virtual void GetC64ModelTypes(std::vector<const char *> *modelTypeNames, std::vector<int> *modelTypeIds);
	virtual void SetC64ModelType(int modelType);
	
	virtual void SetEmulationMaximumSpeed(int maximumSpeed);
	
	virtual void SetVSPBugEmulation(bool isVSPBugEmulation);

	virtual void SetSkipDrawingSprites(bool isSkipDrawingSprites);

	// memory access
	virtual void SetByteC64(uint16 addr, uint8 val);
	virtual void SetByteToRamC64(uint16 addr, uint8 val);
	virtual uint8 GetByteC64(uint16 addr);
	virtual uint8 GetByteFromRamC64(uint16 addr);
	virtual uint8 GetByteC64ForCycleState(uint16 addr, uint8 memory0001, uint8 exrom, uint8 game);
	
	// make jmp without resetting CPU depending on dataAdapter
	virtual void MakeJmpNoReset(CDataAdapter *dataAdapter, uint16 addr);

	// make jmp and reset CPU
	virtual void MakeJmpAndReset(uint16 addr);
	// Sets the C64 CPU program counter. Returns true when the new PC has been
	// committed to the CPU, false when the request is still queued (see
	// CDebugInterfaceVice::MakeJmpC64).
	virtual bool MakeJmpC64(uint16 addr);
	
	// make jmp without resetting CPU
	virtual void MakeJmpNoResetC64(uint16 addr);
	
	// make jsr (push PC to stack)
	virtual void MakeJsrC64(uint16 addr);
	
	virtual void SupportsBreakpoints(bool *writeBreakpoint, bool *readBreakpoint);
	virtual void ClearTemporaryBreakpoint();

	//
	virtual void SetStackPointerC64(uint8 val);
	virtual void SetRegisterAC64(uint8 val);
	virtual void SetRegisterXC64(uint8 val);
	virtual void SetRegisterYC64(uint8 val);
	virtual void SetRegisterPC64(uint8 val);
	
	///
	virtual void SetStackPointer1541(uint8 val);
	virtual void SetRegisterA1541(uint8 val);
	virtual void SetRegisterX1541(uint8 val);
	virtual void SetRegisterY1541(uint8 val);
	virtual void SetRegisterP1541(uint8 val);
	
	virtual void SetByte1541(uint16 addr, uint8 val);
	virtual void SetByteToRam1541(uint16 addr, uint8 val);
	virtual uint8 GetByte1541(uint16 addr);
	virtual uint8 GetByteFromRam1541(uint16 addr);
	virtual void MakeJmp1541(uint16 addr);
	virtual void MakeJmpNoReset1541(uint16 addr);
	
	// memory access for memory map
	virtual void GetWholeMemoryMap(uint8 *buffer);
	virtual void GetWholeMemoryMapFromRam(uint8 *buffer);
	virtual void GetWholeMemoryMap1541(uint8 *buffer);
	virtual void GetWholeMemoryMapFromRam1541(uint8 *buffer);

	// memory access
	virtual void GetMemory(uint8 *buffer, int addrStart, int addrEnd);
	virtual void GetMemoryFromRam(uint8 *buffer, int addrStart, int addrEnd);
	virtual void GetMemoryDrive1541(uint8 *buffer, int addrStart, int addrEnd);
	virtual void GetMemoryFromRamDrive1541(uint8 *buffer, int addrStart, int addrEnd);
	
	//
	virtual void FillC64Ram(uint16 addr, uint16 size, uint8 value);
	
	//
	virtual void MakeJMPToBasicRunC64();

	//
	virtual void GetVICColors(uint8 *cD021, uint8 *cD022, uint8 *cD023, uint8 *cD025, uint8 *cD026, uint8 *cD027, uint8 *cD800);
	virtual void GetVICSpriteColors(uint8 *cD021, uint8 *cD025, uint8 *cD026, uint8 *spriteColors);
	
	virtual void GetCBMColor(uint8 colorNum, uint8 *r, uint8 *g, uint8 *b);
	virtual void GetFloatCBMColor(uint8 colorNum, float *r, float *g, float *b);

	// cartridge
	virtual void AttachCartridge(CSlrString *filePath);
	virtual void DetachCartridge();
	virtual void CartridgeFreezeButtonPressed();
	virtual void GetC64CartridgeState(C64StateCartridge *cartridgeState);

	// drive leds
	float ledGreenPwm[C64_NUM_DRIVES];
	float ledRedPwm[C64_NUM_DRIVES];

	// TODO: refactor diskImage from view to debug interface (blocked by refactoring to have multiple interfaces for c64 drives)
//	// disk
//	CDiskImageD64 *diskImage[C64_NUM_DRIVES];
	
//	// set correct disk ID to let 1541 ROM not throw 29, 'disk id mismatch'
//	// see $F3F6 in 1541 ROM: http://unusedino.de/ec64/technical/misc/c1541/romlisting.html#FDD3
//	virtual void UpdateDriveDiskID(int driveId);
	
	virtual void DetachEverything();

	// tape
	virtual void AttachTape(CSlrString *filePath);
	virtual void DetachTape();
	virtual void DatasettePlay();
	virtual void DatasetteStop();
	virtual void DatasetteForward();
	virtual void DatasetteRewind();
	virtual void DatasetteRecord();
	virtual void DatasetteReset();
	virtual void DatasetteSetSpeedTuning(int speedTuning);
	virtual void DatasetteSetZeroGapDelay(int zeroGapDelay);
	virtual void DatasetteSetResetWithCPU(bool resetWithCPU);
	virtual void DatasetteSetTapeWobble(int tapeWobble);

	// reu
	virtual void SetReuEnabled(bool isEnabled);
	virtual void SetReuSize(int reuSize);
	virtual bool LoadReu(char *filePath);
	virtual bool SaveReu(char *filePath);

	// IDE64 (deviceNum is 1..4)
	virtual void AttachIde64Cartridge(CSlrString *filePath);
	virtual void DetachIde64Cartridge();
	virtual void SetIde64Image(int deviceNum, const char *path);	// "" detaches
	virtual void SetIde64Version(int version);						// 0=V3, 1=V4.1, 2=V4.2
	virtual void SetIde64UsbServerEnabled(bool enabled);
	virtual void SetIde64UsbServerAddress(const char *address);
	virtual void SetIde64RtcSave(bool enabled);
	virtual void SetIde64AutodetectSize(int deviceNum, bool enabled);

	// snapshots
	virtual bool LoadFullSnapshot(CByteBuffer *snapshotBuffer);
	virtual void SaveFullSnapshot(CByteBuffer *snapshotBuffer);
	virtual bool LoadFullSnapshot(char *filePath);
	virtual void SaveFullSnapshot(char *filePath);

	// these calls should be synced with CPU IRQ so snapshot store or restore is allowed
	// store CHIPS only snapshot, not including DISK DATA
	virtual bool LoadChipsSnapshotSynced(CByteBuffer *byteBuffer);
	virtual bool SaveChipsSnapshotSynced(CByteBuffer *byteBuffer);
	// store DISK DATA only snapshot, without CHIPS
	virtual bool LoadDiskDataSnapshotSynced(CByteBuffer *byteBuffer);
	virtual bool SaveDiskDataSnapshotSynced(CByteBuffer *byteBuffer);

	virtual bool IsDriveDirtyForSnapshot();
	virtual void ClearDriveDirtyForSnapshotFlag();

//	virtual void UiInsertD64(CSlrString *path);
	
	virtual bool IsCpuJam();
	virtual void ForceRunAndUnJamCpu();

	// state recording
	virtual void SetVicRecordStateMode(uint8 recordMode);
	
	// VIC
	virtual void SetVicRegister(uint8 registerNum, uint8 value);
	virtual u8 GetVicRegister(uint8 registerNum);
	virtual u8 GetVicRegister(vicii_cycle_state_t *viciiState, uint8 registerNum);

	// CIA
	virtual void SetCiaRegister(uint8 ciaId, uint8 registerNum, uint8 value);
	virtual u8 GetCiaRegister(uint8 ciaId, uint8 registerNum);
	
	// SID
	virtual void SetSidRegister(uint8 sidId, uint8 registerNum, uint8 value);
	virtual u8 GetSidRegister(uint8 sidId, uint8 registerNum);
	virtual void SetSIDMuteChannels(int sidNumber, bool mute1, bool mute2, bool mute3, bool muteExt);
	virtual void SetSIDReceiveChannelsData(int sidNumber, bool isReceiving);

	// VIA
	virtual void SetViaRegister(uint8 driveId, uint8 viaId, uint8 registerNum, uint8 value);
	virtual u8 GetViaRegister(uint8 driveId, uint8 viaId, uint8 registerNum);
	
	virtual void SetPalette(uint8 *palette);
	
	virtual void SetPatchKernalFastBoot(bool isPatchKernal);
	virtual void SetRunSIDWhenInWarp(bool isRunningSIDInWarp);
	
	//
	virtual void SetRunSIDEmulation(bool isSIDEmulationOn);
	virtual void SetAudioVolume(float volume);
	
	//
	virtual void DumpC64Memory(CSlrString *path);
	virtual void DumpC64MemoryMarkers(CSlrString *path);
	virtual void DumpDisk1541Memory(CSlrString *path);
	virtual void DumpDisk1541MemoryMarkers(CSlrString *path);
	
	//
	virtual CDebugDataAdapter *GetDataAdapter();
	virtual CDebugDataAdapter *GetDataAdapterDirectRam();

	//
	// @returns NULL when monitor is not supported
	virtual bool IsCodeMonitorSupported();
	virtual CSlrString *GetCodeMonitorPrompt();
	virtual bool ExecuteCodeMonitorCommand(CSlrString *commandStr);

	//
	virtual void CheckLoadedRoms();
	
	//
	virtual void Shutdown();
	
	// profiler
	// if fileName is NULL no file will be created, if runForNumCycles is -1 it will run till ProfilerDeactivate
	virtual void ProfilerActivate(char *fileName, int runForNumCycles, bool pauseCpuWhenFinished);
	virtual void ProfilerDeactivate();
	virtual bool IsProfilerActive();
	
	//
	virtual CDebuggerApi *GetDebuggerApi();
	virtual CDebuggerServerApi *GetDebuggerServerApi();

};

#endif
