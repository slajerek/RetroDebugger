# Retro Debugger — changelog

This file records what changed in each release. The full release history
starting from the first public releases lives in
[docs/release-notes.txt](release-notes.txt).

## 1.0.2 (stable, December 2026)

Everything that changed since 1.0.0. The 1.0.1 development builds were never
released as stable; their changes are included here.

**macOS packages are now Apple Silicon (arm64) only.**

### Emulation

- C64 and 1541 emulation upgraded to VICE 3.10: CPU, VIC-II, CIA, VIA, SID,
  1541 drive and snapshot handling
- Light pens and light guns for the C64: up/left trigger, Datel and Inkwell
  pens, Magnum Light Phaser and Stack Light Rifle. Mice and pens are now chosen
  in one "Mouse / Light Pen" menu
- IDE64 cartridge: ROM versions 3, 4.1 and 4.2, up to four HD images, USB server
  (pc-link) and RTC saving
- USBSID-Pico support (thanks to LouDnl): SID writes are sent cycle exact to a
  USBSID-Pico board over USB. The engine and its settings menu are listed only
  when a board is attached at startup; the board is muted on pause and above
  100% speed or in warp. On Windows the board's "USBSID-Pico Data" interface
  needs the WinUSB driver (Zadig), as with VICE
- Fixed: attaching or detaching cartridges and changing IDE64 settings could
  crash or leave the cartridge unmapped, both while running and while paused

### Debugger

- Break on Unexecuted Code: stop when the CPU runs code that was never executed
  before. Available for C64, Atari XL/XE and NES, and separately for the 1541
- `-segment <name>` (or `-seg`) command line option selects the symbols segment
  to activate (thanks to SingleCopy)
- 1541 directory and disk contents views work with ordinary G64 images (thanks
  to c64cryptoboy)
- Fixed #155: keys typed in the monitor console were also typed on the C64
  screen, and `g` / `g <addr>` did nothing in VICE monitor mode
- Fixed: the Code menu showed "Pause" because of emulators that were not running
  (thanks to c64cryptoboy)
- Security: fixed CVE-2019-17544, an out-of-bounds read in the VICE monitor

### User interface and settings

- UI Scale setting for HiDPI displays, with automatic detection
- Settings are kept per release: each version and channel (stable or unstable)
  has its own settings, copied on first start from the newest compatible earlier
  one, so trying a development build no longer changes the settings of an
  installed release
- Render backend can be selected in Settings / UI on systems offering more than
  one
- New "System" theme, and custom themes are kept
- "Main window always on top" is remembered
- The layout lock checkbox is now labelled "Locked layout"

### GoatTracker plugin

- New views: Song Settings, SID, Instruments Browser, Instrument Table Row and
  Pattern Row
- Pattern list editing, synchronized or separately per channel
- New options: Keep Playing on Stop, Fix Instrument Gatetimer on Load

### MCP server and remote debugging

- New MCP tools (thanks to c64cryptoboy): attach a disk without reset or
  autorun, list the directory of the mounted disk, read the drive's DOS status,
  read the 1541 state, pause it or run it to an address, inspect and navigate
  the C64 timeline, find the code that last accessed a memory address, and read
  C64 physical RAM
- Remote API (thanks to arekbr): new `run/frames` and `warp/get` endpoints,
  `$` hex literals in assemble, hex patterns in search, and the same register
  format for reading and writing chips
- Changed: the key down/up endpoints now really press keys on the C64. They
  answer 202 with `"queued": true` instead of 200, and 406 for a missing or
  unmapped key code. Clients that check for 200 need updating
- Fixed: crash when the WebSockets server was enabled from the menu, and the
  16 kB payload limit (thanks to arekbr)
- Fixed: MCP server startup race and startup on Windows (thanks to c64cryptoboy)

### Platforms

- Uses SDL3 instead of SDL2
- Fixed: saving PNG images on Linux systems with a newer libpng (thanks to
  arekbr)
- Many build fixes for Linux, macOS and Windows (thanks to arekbr and
  c64cryptoboy)
