#ifndef _VICEDEBUGINTERFACE_H_
#define _VICEDEBUGINTERFACE_H_

#include "SYS_Types.h"
#include "DebuggerDefs.h"
#include "vicetypes.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C++" {
#include <atomic>
}
#endif

#define C64DEBUGGER_VICE_VERSION_STRING		"3.10"

#ifndef VICII_NUM_SPRITES
#define VICII_NUM_SPRITES      8
#endif

struct vicii_sprite_state_s {
	uint16 data;
	uint8 mc;
	uint8 mcbase;
	uint8 pointer;
	int exp_flop;
	int x;
};
typedef struct vicii_sprite_state_s vicii_sprite_state_t;

struct vicii_cycle_state_s
{
	uint8 regs[0x40];
	
	unsigned int raster_cycle;
	unsigned int raster_line;
	unsigned int raster_irq_line;
	
	int vbank_phi1;
	int vbank_phi2;
	
	int idle_state;
	int rc;
	int vc;
	int vcbase;
	int vmli;
	
	int bad_line;

	uint8 last_read_phi1;
	uint8 sprite_dma;
	unsigned int sprite_display_bits;
	
	vicii_sprite_state_t sprite[VICII_NUM_SPRITES];
	
	// additional vars
	uint8 exrom, game;
	uint8 export_ultimax_phi1, export_ultimax_phi2;
	uint16 vaddr_mask_phi1;
	uint16 vaddr_mask_phi2;
	uint16 vaddr_offset_phi1;
	uint16 vaddr_offset_phi2;
	
	uint16 vaddr_chargen_mask_phi1;
	uint16 vaddr_chargen_value_phi1;
	uint16 vaddr_chargen_mask_phi2;
	uint16 vaddr_chargen_value_phi2;
	
	// cpu
	uint8 a, x, y;
	uint8 processorFlags, sp;
	uint16 pc;
	//	uint8 intr[4];		// Interrupt state
	uint16 lastValidPC;
	uint8 instructionCycle;
	
	uint8 memory0001;
	
	// # of register written this cycle, -1 if none
	int registerWritten;

	// # of register read this cycle, -1 if none
	int registerRead;

	// CIA1 register access this cycle, -1 if none
	int cia1RegisterWritten;
	int cia1RegisterRead;
	uint8 cia1WriteValue;
	uint8 cia1ReadValue;

	// CIA2 register access this cycle, -1 if none
	int cia2RegisterWritten;
	int cia2RegisterRead;
	uint8 cia2WriteValue;
	uint8 cia2ReadValue;

	// SID register access this cycle, -1 if none
	int sidRegisterWritten;
	int sidRegisterRead;
	uint8 sidWriteValue;
	uint8 sidReadValue;

	// Memory access tracking for user-defined watch addresses
	int memAccessAddr;         // watched address accessed this cycle, -1 if none
	uint8 memAccessValue;      // value (c64d_peek_c64 for reads, param for writes)
	uint8 memAccessIsWrite;    // 1=write, 0=read

	// ghostbyte: VIC-local address (0x3FFF or 0x39FF if ECM) and value
	uint16 ghostbyteAddr;
	uint8 ghostbyteValue;
};

typedef struct vicii_cycle_state_s vicii_cycle_state_t;

//
#ifdef __cplusplus
extern "C" {
#endif

void c64d_sound_init();
void c64d_sound_pause();
void c64d_sound_resume();

extern uint16 viceCurrentC64PC;
extern uint16 viceCurrentDiskPC[4];

unsigned long mt_SYS_GetCurrentTimeInMillis();
void mt_SYS_Sleep(unsigned long milliseconds);
void mt_SYS_FatalExit(char *text);

void c64d_mark_c64_cell_read(uint16 addr);
void c64d_mark_c64_cell_write(uint16 addr, uint8 value);
void c64d_mark_c64_cell_execute(uint16 addr, uint8 opcode);

// TODO: add device num
void c64d_mark_drive1541_cell_read(uint16 addr);
void c64d_mark_drive1541_cell_write(uint16 addr, uint8 value);
void c64d_mark_drive1541_cell_execute(uint16 addr, uint8 opcode);

void c64d_mark_drive1541_contents_track_dirty(uint16 track);

void c64d_clear_screen();
void c64d_refresh_screen_no_callback();
void c64d_refresh_screen_paused();
void c64d_refresh_screen();
void c64d_refresh_previous_lines();
void c64d_refresh_dbuf();
void c64d_refresh_cia();

// Read one C64 palette index (0..15) from VIC's internal draw_buffer.
// (x, y) are in interior screen coordinates: x in 0..319, y in 0..199.
// 0 = background (black on the default palette). Bypasses the
// screenImageData triple-buffer and the GUI-render dependent refresh
// path — use when you need the just-rendered VIC pixel state directly
// (e.g. cycle-level diagnostics). Returns -1 if VIC is not yet
// initialised or the request is out of bounds.
int c64d_vic_read_interior_pixel(int x, int y);

int c64d_set_vicii_border_mode(int borderMode);
int c64d_get_vicii_border_mode();

void c64d_c64_set_vicii_record_state_mode(uint8 recordMode);

void c64d_vicii_copy_state(vicii_cycle_state_t *viciiCopy);
void c64d_vicii_copy_state_data(vicii_cycle_state_t *viciiDest, vicii_cycle_state_t *viciiSrc);

vicii_cycle_state_t *c64d_get_vicii_state_for_raster_cycle(int rasterLine, int rasterCycle);
vicii_cycle_state_t *c64d_get_vicii_state_for_raster_line(int rasterLine);
void c64d_c64_vicii_cycle();

// Multi-frame VIC state recording. Allocates a ring of N frames; each
// frame holds the full 312×64 cycle-state grid. Call _start(N) once,
// let the emulator run for N frames; _get_count() reports how many
// frames have been captured so far. _stop() releases the buffer.
// Frame 0 is the OLDEST captured frame, frame (count-1) the newest.
//
// Memory: ~36 MB per frame on PAL (vicii_cycle_state_t is ~450 B and
// the grid is 312×64). Keep N small (≤4).
//
// Diagnostic-only API — not threadsafe with concurrent _start/_stop.
void c64d_vicii_multiframe_start(int numFrames);
void c64d_vicii_multiframe_stop();
int  c64d_vicii_multiframe_get_count();
int  c64d_vicii_multiframe_get_capacity();
vicii_cycle_state_t *c64d_vicii_multiframe_get(int frameIdx, int rasterLine, int rasterCycle);

void c64d_c64_vicii_start_frame();
void c64d_c64_vicii_start_raster_line(uint16 rasterLine);

void c64d_display_speed(float speed, float frame_rate);
void c64d_display_drive_led(int drive_number, unsigned int pwm1, unsigned int led_pwm2);

extern uint8 c64d_palette_red[16];
extern uint8 c64d_palette_green[16];
extern uint8 c64d_palette_blue[16];

extern float c64d_float_palette_red[16];
extern float c64d_float_palette_green[16];
extern float c64d_float_palette_blue[16];

void c64d_set_palette(uint8 *palette);
void c64d_set_palette_vice(uint8 *palette);

int c64d_is_debug_on_c64();
int c64d_is_debug_on_drive1541();

#ifdef __cplusplus
extern std::atomic<int> c64d_debug_mode;
extern "C" {
#endif
extern const char *c64d_debug_mode_last_setter;
void c64d_debug_mode_trace(int newMode, const char *setter);
// Thread-safe accessors for c64d_debug_mode — use these from C code
// instead of reading/writing c64d_debug_mode directly
int c64d_debug_mode_get(void);
void c64d_debug_mode_store(int newMode);
#ifdef __cplusplus
}
#endif

void c64d_c64_check_pc_breakpoint(uint16 pc);
void c64d_c64_check_break_on_unexecuted_code(uint16 pc);
void c64d_c64_check_raster_breakpoint(uint16 rasterLine);
int c64d_c64_is_checking_irq_breakpoints_enabled();
void c64d_drive1541_check_pc_breakpoint(uint16 pc);
void c64d_drive1541_check_break_on_unexecuted_code(uint16 pc);
int c64d_drive1541_is_checking_irq_breakpoints_enabled();
void c64d_drive1541_check_irqiec_breakpoint();
void c64d_drive1541_check_irqvia1_breakpoint();
void c64d_drive1541_check_irqvia2_breakpoint();

void c64d_c64_check_irqvic_breakpoint();
void c64d_c64_check_irqcia_breakpoint(int ciaNum);
void c64d_c64_check_irqnmi_breakpoint();
void c64d_debug_pause_check(int allowRestore);
int c64d_is_monitor_command_thread(void);
void c64d_set_monitor_command_thread(int isActive);

// c64d: deferred PC change requested by the debugger (CDebugInterfaceVice::MakeJmpC64).
// c64d_set_c64_pc() queues a VICE trap to write the CPU's PC, but that trap is only
// dispatched at the top of the main CPU loop, which is ABOVE the pause point a CPU
// breakpoint parks on. c64d_apply_pending_debugger_pc() writes the working register
// set directly and MUST only be called from the emulation thread with the CPU between
// instructions (from the pause loop, or at the pause-loop exit in maincpu_mainloop).
// It returns 1 if a pending change was applied.
int c64d_is_pc_change_pending(void);
int c64d_apply_pending_debugger_pc(void);

// 1 while the emulation thread is parked in the pause loop holding no debugger locks.
int c64d_is_cpu_parked_in_pause_loop(void);

// Drive8-only observation, not a lease against reset, GUI actions, or shutdown.
int c64d_is_drive1541_available(void);
int c64d_drive1541_try_begin_control(void);
void c64d_drive1541_end_control(void);
typedef struct c64d_drive1541_pause_result_s
{
	int debugMode;
	int parked;
	int pauseRequested;
} c64d_drive1541_pause_result_t;
enum
{
	C64D_DRIVE_PAUSE_OBSERVED = 0,
	C64D_DRIVE_PAUSE_TIMEOUT,
	C64D_DRIVE_CONTROL_BUSY,
	C64D_DRIVE_UNAVAILABLE,
	C64D_DRIVE_INVALID_ARGUMENT,
	C64D_DRIVE_PAUSE_PENDING,
	C64D_DRIVE_TARGET_OBSERVED,
	C64D_DRIVE_ALREADY_AT_TARGET,
	C64D_DRIVE_STOPPED_UNKNOWN,
	C64D_DRIVE_RUN_TIMEOUT,
	C64D_DRIVE_NOT_PAUSED
};
// Pure observation decision, shared by polling and focused unit tests.
int c64d_drive1541_pause_outcome(int mode, int parked, int deadlineReached);
// timeoutMs0..5000 bounds observation waiting, not forced CPU suspension.
int c64d_drive1541_pause(int timeoutMs, c64d_drive1541_pause_result_t *result);

typedef struct c64d_drive1541_run_result_s
{
	uint64_t requestId;
	int initialPc; // -1 until an available drive was sampled
	int resumed;
	int ownedTargetHit;
	c64d_drive1541_pause_result_t pause;
} c64d_drive1541_run_result_t;
// Device8 only; address0..65535, timeoutMs1..5000.  Does not modify user breakpoints.
int c64d_drive1541_run_until(int address, int timeoutMs, c64d_drive1541_run_result_t *result);
void c64d_drive1541_control_boundary(uint16 pc);

typedef struct c64d_drive1541_state_s
{
	uint16 pc;
	uint8 a, x, y, sp, flags;
	uint64_t cycle;
	int model;
	int headTrackPosition;
} c64d_drive1541_state_t;
// One best-effort drive8 sample, with complete N/Z status; caller uses normal API locking.
int c64d_drive1541_sample_state(c64d_drive1541_state_t *state);

void c64d_show_message(char *message);

// SID
extern int c64d_is_receive_channels_data[C64_MAX_NUM_SIDS];
void c64d_sid_receive_channels_data(int sidNum, int isOn);
void c64d_sid_channels_data(int sidNum, int v1, int v2, int v3, short mix);
void c64d_set_volume(float volume);
extern int c64d_skip_sound_run_sound_in_sound_store;

// VIC
void c64d_set_color_register(uint8 colorRegisterNum, uint8 value);

extern int c64d_skip_drawing_sprites;

// I/O access tracking globals (set by CIA/SID store/read, consumed by c64d_vicii_copy_state)
extern int c64d_cia1_register_written;
extern int c64d_cia1_register_read;
extern uint8 c64d_cia1_write_value;
extern uint8 c64d_cia1_read_value;
extern int c64d_cia2_register_written;
extern int c64d_cia2_register_read;
extern uint8 c64d_cia2_write_value;
extern uint8 c64d_cia2_read_value;
extern int c64d_sid_register_written;
extern int c64d_sid_register_read;
extern uint8 c64d_sid_write_value;
extern uint8 c64d_sid_read_value;

// Memory access tracking globals (set by c64d_mark_c64_cell_read/write, consumed by c64d_vicii_copy_state)
extern uint8 c64d_mem_access_watch[65536];
extern int c64d_mem_access_addr;
extern uint8 c64d_mem_access_value;
extern uint8 c64d_mem_access_is_write;

// ROM patch
extern int c64d_patch_kernal_fast_boot_flag;

// run SID when in warp mode?
extern int c64d_setting_run_sid_when_in_warp;

// run SID emulation at all or always skip?
extern int c64d_setting_run_sid_emulation;

// Stack annotations (pointers set by C++ debug interface, written by CPU emulation)
extern uint8  *c64d_main_cpu_stack_entry_types;
extern uint8  *c64d_main_cpu_stack_irq_sources;
extern uint16 *c64d_main_cpu_stack_origin_pc;
extern uint8  *c64d_drive_cpu_stack_entry_types;
extern uint8  *c64d_drive_cpu_stack_irq_sources;
extern uint16 *c64d_drive_cpu_stack_origin_pc;

// Stack entry types (must match CStackEntryType enum in CStackAnnotation.h)
#define C64D_STACK_ENTRY_UNKNOWN     0
#define C64D_STACK_ENTRY_VALUE       1
#define C64D_STACK_ENTRY_STATUS      2
#define C64D_STACK_ENTRY_JSR_PCH     3
#define C64D_STACK_ENTRY_JSR_PCL     4
#define C64D_STACK_ENTRY_BRK_PCH     5
#define C64D_STACK_ENTRY_BRK_PCL     6
#define C64D_STACK_ENTRY_BRK_STATUS  7
#define C64D_STACK_ENTRY_IRQ_PCH     8
#define C64D_STACK_ENTRY_IRQ_PCL     9
#define C64D_STACK_ENTRY_IRQ_STATUS  10
#define C64D_STACK_ENTRY_NMI_PCH     11
#define C64D_STACK_ENTRY_NMI_PCL     12
#define C64D_STACK_ENTRY_NMI_STATUS  13

// IRQ sources (must match CIrqSource enum in CStackAnnotation.h)
#define C64D_IRQ_SOURCE_UNKNOWN      0
#define C64D_IRQ_SOURCE_VIC          1
#define C64D_IRQ_SOURCE_CIA1         2
#define C64D_IRQ_SOURCE_CIA2_NMI     3
#define C64D_IRQ_SOURCE_RESTORE_NMI  4
#define C64D_IRQ_SOURCE_CARTRIDGE    5
#define C64D_IRQ_SOURCE_VIA1         6
#define C64D_IRQ_SOURCE_VIA2         7
#define C64D_IRQ_SOURCE_IEC          8

// Main CPU cycle of previous instruction (CLOCK = uint64_t since VICE 3.10)
extern CLOCK c64d_maincpu_current_instruction_clk;
extern volatile CLOCK c64d_maincpu_previous_instruction_clk;
extern volatile CLOCK c64d_maincpu_previous2_instruction_clk;

//// render transparent c64 screen (for Vic Display), transparent color = $d021
//extern int c64d_setting_render_transparent_screen;

unsigned int c64d_get_frame_num();
void c64d_reset_counters();

int c64d_is_performing_snapshot_restore();
int c64d_is_external_snapshot_request_active();
// True while a snapshot save/load is running, whoever started it.
int c64d_is_snapshot_operation_in_progress();
int c64d_check_cpu_snapshot_manager_restore();
void c64d_check_cpu_snapshot_manager_store();
void c64d_check_snapshot_interval();

// Fast C-level flag — set from C++ when replay/recording/tasks are active
extern volatile int c64d_vice_input_tasks_flag;
int c64d_has_pending_input_tasks();

// When set, keyboard and joystick latch immediately (zero delay) instead of
// using random alarm delays. This ensures deterministic input replay.
extern volatile int c64d_input_latch_immediate;

// Processes pending input-event tasks / pause-cycle checks and, when
// allowSnapshotRestore != 0, executes a pending timeline snapshot restore.
// IMPORTANT: the snapshot restore loads CPU registers into maincpu_regs but
// does NOT sync the working register set (reg_pc etc.) — that is done by
// IMPORT_REGISTERS in c64d_check_cpu_snapshot_manager_restore at the
// instruction boundary. Therefore allowSnapshotRestore MUST be 0 when called
// from the per-cycle hook (mid-instruction): restoring there leaves the CPU
// running with a stale reg_pc and jams it. Returns 1 if a snapshot was restored.
int c64d_check_snapshot_restore(int allowSnapshotRestore);

// check if disk image changed, required for snapshots manager
int c64d_is_drive_dirty_for_snapshot();
void c64d_clear_drive_dirty_for_snapshot();

// check if disk image changed, required for disk browser
int c64d_is_drive_dirty_and_needs_refresh(int driveNum);
void c64d_set_drive_dirty_needs_refresh_flag(int driveNum);
void c64d_clear_drive_dirty_needs_refresh_flag(int driveNum);

unsigned int c64d_get_drive_is_disk_attached(int driveId);

void c64d_uimon_print(char *p);
void c64d_uimon_print_line(char *p);

void c64d_lock_mutex();
void c64d_unlock_mutex();

#ifdef __cplusplus
}
#endif

#endif
