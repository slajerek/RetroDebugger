RetroDebugger by Marcin 'slajerek' Skoczylas
------------------------------------------------

Retro Debugger 1.0.1 (unstable, 19.12.2026, e6968e5a)

C64 Debugger (C) 2016 Marcin Skoczylas
VICE (C) 1993 The VICE Team
65XE Debugger (C) 2018 Marcin Skoczylas
Atari800 emulator (C) The Atari800 emulator Team
NES Debugger (C) 2020 Marcin Skoczylas
NestopiaUE emulator (C) The NestopiaUE and Nestopia teams

Retro Debugger lets you examine and change code and memory on a Commodore 64,
Atari XL/XE, or NES in real time. It's also a quick prototyping tool where you
can play with an 8-bit machine and its internals.

Retro Debugger embeds VICE, Atari800, and NestopiaUE emulation engines.
You can also connect to a real C64 Ultimate.


See promo videos here:
https://youtu.be/Xu6EknKA7GE
https://youtu.be/Lxd296tDdoo
https://youtu.be/_s6s7qnXBx8


* Installation

Download the version for your system from:
https://github.com/slajerek/RetroDebugger/releases

Unpack the archive into a separate folder. On Windows, run
retrodebugger-notsigned.exe. On macOS, open Retro Debugger.app. On Linux, run
./retrodebugger. If the Open or Save dialogue doesn't appear on Linux, check
that Zenity is installed.

With no saved settings, only the C64 starts. You should see the blue screen
and READY. The Windows, Linux, and macOS versions include the original
Commodore BASIC, KERNAL, character generator, and 1541 drive ROMs. You can
also use your own ROM images (see C64 ROMs).

Use the File menu to switch emulators on or off. Closing a Screen view does not
stop the emulator. For Atari, select your ROMs folder in Settings/Atari 800 and
switch on the emulator with File/Atari XL/XE.

On macOS, use Command instead of Ctrl for menu shortcuts.


* Beer Donation

If you like this tool and you feel that you would like to share with me
some beers, then you can use this link: https://tinyurl.com/C64Debugger-PayPal

Or send me some Bitcoins using this address: 1G3ZRT7j27QycHnkoo176t9j5a2J49fsXc

Donations will help me in development, thanks!


* Loading programs

Drag and drop a file into the Retro Debugger window, or press Ctrl+O. The file
type determines which emulator opens it. You can also leave File/File browser
open and double-click a file or select it with the arrow keys and press Enter.

Ctrl+L loads the first file on the recent files list again. Quite handy when
you've made a change, reassembled your program, and want to try it out. There's
one list for all the emulators.

If several emulators are running, Pause, Continue, and reset can affect all of
them. Even Detach Disk Image can detach both C64 and Atari disks. Switch off any
machines you don't need in the File menu.


* Opening views

Each emulator has its own debugging views. When this manual says to open Memory,
for example, go to your machine's menu and select C64 Memory, Atari Memory,
or NES Memory.

You can also press Ctrl+Shift+O and type just part of the name. Try "disass".
Suppose your Disassembly view is already open but hidden behind another view.
Selecting it in your machine's menu will close it, whereas selecting it with
Ctrl+Shift+O will bring it to the front.

Right-click inside a view to see its own menu. In Disassembly, use the Font Size
slider to make the code easier to read. In C64 CPU and C64 VIC, the text fits
the view automatically. You can adjust it by hand, but resizing the view
restores automatic sizing.

Settings/UI/UI Scale changes the size of the whole interface. You'll also find
Theme style and Main window always on top under Settings/UI.

When this manual says to use the mouse wheel, point at the view first. On a
touchpad or trackpad, try scrolling with two fingers instead.

In this manual, a $ before a number means hexadecimal. In the debugger's hex
fields, type just the digits. For example, to go to $0400 in Memory, press
Ctrl+G and type 0400.


* Emulator screens and joysticks

When C64 Screen, Atari Screen, or NES Screen is selected, the emulator normally
gets first chance to use the keys. On Atari, the same key can also trigger a
debugger shortcut. To give the debugger priority on all three machines, switch
off "Bypass keyboard shortcuts" in the screen's context menu. By default, F10
and F11 work even when the emulator screen is selected.

If a debugger shortcut doesn't work, finish any text entry and click in
Disassembly. Try the shortcut before moving the pointer. Some views, such as
VIC Editor, can use a key just because the pointer is over them.

To use the keyboard as a joystick, select the port in Settings, e.g.,
Settings/Joystick #2/Keyboard. Click on the screen. The arrow keys control
direction and Right Alt is fire (A on NES). Even Ctrl+Left can move the
joystick. If both ports are set to Keyboard, you'll move both joysticks at once.
To move the cursor in BASIC instead, switch off the keyboard joystick first.

You can also open C64 Joystick, Atari Joystick, or NES Joystick and
press the buttons with the mouse. Select Sticky if you would like to
keep a button pressed when stepping the code. Click again to release it.

Right-click on the screen to switch CRT emulation on or off.


* Sound output

In Settings/Audio/Audio Mixer, you can adjust the volume of each sound source
separately. For example, if you have GoatTracker and a C64 tune playing at the
same time, click M for the one you want to mute.

Select the output device in Settings/Audio/Audio Device. If sound is breaking
up, try increasing Buffer samples. This also increases the delay.


* Keyboard shortcuts

Default layout shortcuts for C64, Atari, and NES:

Ctrl+F1
	Show only the emulator screen
Ctrl+F2
	Show the screen, CPU registers, Disassembly, Memory Map, and Memory (the
	data dump). NES adds Counters.
Ctrl+F3
	Show the screen, CPU registers, Disassembly, and Memory. C64 adds VIC
	state and shows instruction bytes and cycle counts in Disassembly. NES
	adds Counters.
Ctrl+F5
	Show the screen, CPU registers, and Counters. C64 adds VIC, SID, CIA,
	REU, and 1541 VIA. Atari adds ANTIC, GTIA, PIA, and POKEY. NES adds
	Disassembly, Memory, PPU state, nametables, nametable memory, and the
	PPU palette.
Ctrl+F6
	Show the screen, CPU registers, Disassembly, Memory, and a larger Memory
	Map. Atari adds GTIA, ANTIC, and POKEY.
Ctrl+F8
	Show the Monitor console, screen, CPU registers, Disassembly, Memory,
	and Memory Map.

Layout shortcuts work when just one emulator is running. If several are running,
choose the layout from the Workspace menu.

If Ctrl+F2 does nothing, save any customised default layouts under new names
first. Select Workspace/Auto Layout/Create Default Layouts..., leave "Create
context shortcuts" switched on, and click Create.

Additional layouts for C64 and Atari:

Ctrl+Shift+F2
	Cycler: screen, CPU registers, Disassembly, and Memory. C64 adds VIC
	state and shows code labels. Atari adds Memory Map.
Ctrl+Shift+F3
	Show source code alongside Disassembly, CPU registers, and screen
Ctrl+Shift+F4
	Display Lite: screen, CPU registers, Disassembly, Memory, and Memory Map

On NES, Ctrl+F4 shows the screen, CPU registers, APU state, piano keyboard, and
Counters. On C64, there are a few more layouts:

Ctrl+F4
	Show the screen and both sets of CPU registers, disassemblers, and
	memory maps for the C64 and 1541
Ctrl+F7
	As Ctrl+F4, with the C64 CIA and 1541 VIA states
Ctrl+Shift+F1
	Show Full Screen Zoom layout
Ctrl+Shift+F5
	Show VIC Display with VIC controls
Ctrl+Shift+F7
	Show bitmaps, screens, charsets, and sprites
Ctrl+Shift+F8
	Show SIDs, piano keyboard, and music tracker
Ctrl+Shift+F9
	Show memory debugger with two disassemblers and three data dumps

Both reset keys affect all running emulators. Save any rewind history you need
before resetting, detaching media, or resetting counters. To change disks, don't
use Detach Everything.

Global shortcuts:

Ctrl+Shift+O
	Find a view by name
Ctrl+W
	Close the selected view
Ctrl+`
	Change focus to next view
Ctrl+Shift+`
	Change focus to previous view
Alt+Enter
	Toggle fullscreen in emulator screen
Ctrl+O
	Open file (PRG, D64, CRT, XEX, NES, etc.)
Ctrl+L
	Reload most recently opened file
Ctrl+P
	Switch warp on or off for C64 and Atari, not NES
Ctrl+R
	Soft reset. Clears C64 rewind history.
Ctrl+Shift+R
	Hard reset. Clears rewind history.
Ctrl+Shift+D
	Detach Everything. Reset all three machines and unload the NES image,
	C64 and Atari cartridges, C64 tape, and disks (drive 8 and D1:).
Ctrl+Shift+8
	Detach the disk in C64 drive 8 and disable Atari D1:. For an NES disk,
	use File/Eject NES Disk instead.
Ctrl+Shift+0
	Detach cartridges, power cycle the C64, and cold start the Atari. Does
	not detach an NES cartridge.
Ctrl+Shift+- (minus)
	Detach Executable. Hard reset the C64 and Atari if running, even
	if no program was loaded. Clear the remembered PRG or XEX
	filename and markers.
F10
	Stop running code or step one instruction if paused. This is a step
	command, not just Pause.
Alt+F10
	Step back one instruction using recorded history
Ctrl+F10
	Step over a JSR or step one instruction at any other opcode. With
	Disassembly selected, this acts on its CPU, including the 1541.
	Otherwise, it acts on the running emulators.
Shift+F10
	Run one CPU cycle (C64 only)
F11
	Run/continue emulation
Ctrl+Arrow Left
	Rewind emulation back one frame
Ctrl+Arrow Right
	Forward emulation one frame
Ctrl+Alt+Arrow Left
	Rewind emulation back one second
Ctrl+Alt+Arrow Right
	Forward emulation one second
Ctrl+Shift+Arrow Left
	Rewind selected number of frames (default 10 frames)
Ctrl+Shift+Arrow Right
	Forward selected number of frames (default 10 frames)
Alt+Shift+F10
	Go back the selected number of cycles (default 10)
Ctrl+Shift+F10
	Go forward the selected number of cycles (default 10)
Shift+F11
	Go to the cycle entered in each emulator's Timeline
Alt+Shift+F11
	Go to the frame entered in each emulator's Timeline
Shift+Backspace
	Clear C64 rewind history and memory markers. Reset the frame and
	internal debug cycle counters and clear debug events on all machines.
	This doesn't zero the CYCLE display.
Ctrl+S
	Save a snapshot of the first running machine in this order: C64, Atari,
	then NES. Keep the pointer and focus out of VIC Editor or you may save a
	picture instead.
Ctrl+D
	Load a snapshot. The file selects the machine: .snap for C64, .a8s for
	Atari, or .sav for NES.
Ctrl+Shift+1, 2, 3, ..., 7
	Save to the chosen slot for every running emulator. This overwrites
	previous snapshots in that slot without asking.
Ctrl+1, 2, 3, ..., 7
	Load the chosen slot for every running emulator
Ctrl+;
	Select the next symbols segment on each machine
Ctrl+'
	Select the previous symbols segment on each machine

For cycle commands, C64 counts CPU cycles, Atari counts cycles at instruction
boundaries, and NES counts instructions. Set the step sizes in Code/Rewind.

On a paused C64, reset can leave you paused. If the CPU has jammed, reset
resumes execution. On NES, both reset keys eject an FDS disk. Depending on your
settings, the first side may be reinserted.

Additional keys are given with the respective machines.

In Disassembly view:

Mouse Click on memory address
	Add/remove PC breakpoint
` (backtick)
	Add/remove PC breakpoint at cursor position
Arrow Up/Down
	Scroll code one instruction up/down
Page Up/Page Down or Shift+Arrow Up/Down
	Scroll code by approx. $100 bytes up/down
[ or ]
	Scroll code one byte up/down
Space Bar
	Toggle tracking of code display by current PC
Arrow Right
	Follow a JMP, JSR, or branch. For a data address, show the operand in
	Memory. For example, LDA $2000,X takes you to $2000, not $2000 plus X.
	For ($FB),Y, you'll see the pointer at $FB.
Arrow Left
	Go back to previous code address
Ctrl+G <addr>
	Go to an address without changing the PC, e.g., Ctrl+G EA31 Enter
Ctrl+J
	JMP to current cursor's address (change CPU PC!)
Enter
	Enter code editing mode (assemble)
Ctrl+C
	Copy assembly code
Ctrl+Shift+C
	Copy in hex/address form
Ctrl+V
	Assemble code from clipboard starting at cursor
Mouse wheel
	Scroll code (faster with Shift pressed)

You can click on the instruction itself and drag to select more lines.
If you prefer not to set breakpoints accidentally when selecting code,
switch on "Press CTRL to set breakpoint" in Settings/UI/Disassembly.

When editing, press Enter to assemble. If the hex codes are visible, press Left
at the start of the mnemonic to edit individual bytes. Replacing a JSR with a
NOP leaves two bytes from the JSR behind. The CPU will take them for
instructions!

The disassembler uses execution history to help find instruction boundaries. To
decode consecutive bytes instead, switch off
Settings/UI/Disassembly/Execute-aware disassembly.


In Memory view (data dump):

Mouse Click on hex value
	Select hex value
Double Mouse Click on hex value
	Scroll disassembly to selected address
Arrow keys
	Move editing cursor
Page Up/Page Down or Shift+Arrow Up/Down
	Scroll one page up/down
Home, End
	Go to beginning or end of memory
Ctrl+G <addr>
	Move cursor to specific address (e.g., Ctrl+G 0400)
Enter or 0-9 or A-F
	Start editing hex value
TAB
	Change between hex and character editing
Left Shift+Left Alt
	Change charset
Ctrl+C
	Copy selected bytes or text
Ctrl+Shift+C
	Copy in hex/address form
Ctrl+V
	Paste hex codes or text. A selection doesn't limit how many bytes
	you can paste.

In hex mode, the debugger writes the byte as soon as you type the second digit.
Press Arrow Right to move to the next byte. In character mode, typing a
character writes it and advances the cursor.

In NES Memory and NES Disassembly, you can change bytes in RAM but not in the
cartridge's program ROM. For example, a write to $8000 may do nothing or switch
in a different ROM bank, depending on the cartridge.

When pasting hex, one or two digits give a byte and three or four set the
address. For example, 0400: 01,02,03 writes three bytes starting at $0400. You
can separate entries with spaces, tabs, line breaks, commas, colons, or hyphens.


In Memory Map view:

Each pixel represents one byte. In Settings/UI/Memory map, choose how to
display the values:

RGB
	Zero is black. Values 1 to 84 are reddish, 85 to 169 greenish, and 170
	to 255 bluish.
Gray
	Higher values are brighter.
None
	Hide the values so you can see just the access markers.

The debugger draws these markers over the byte colours:
  white shows current PC
  cyan  marks opcodes
  blue  marks read access and instruction arguments
  red   marks write access

If you change PC without running the program, only the white mark
moves. Note that when you assemble an instruction in Disassembly,
its opcode is marked even before you execute it.

The ICU colour scheme uses green for reads. To keep markers from fading, set
Markers fade out speed to 0 in Settings/UI/Memory map. Later accesses can still
change the marks.

Ctrl+Backspace clears markers, not memory. If the File menu lists C64, the
shortcut clears the C64, 1541, and cartridge markers. This applies even if C64
isn't ticked and you're looking at the Atari or NES map. The disk browser and
VIC Editor use this key for other purposes.

Mouse Click
	Scroll data dump to selected address
Double Mouse Click
	Scroll disassembly to selected address

To zoom in or out, point at the map and turn the mouse wheel. To move around
the map, hold down the right mouse button and drag. If the map zooms the wrong
way round, select "Invert memory map zoom" in Settings/UI/Memory map.

In both Memory and Memory Map views:

Ctrl+Mouse Click
	Scroll disassembly to code address that stored that value
Ctrl+Shift+Mouse Click
	Scroll disassembly to code address that last read that value
Ctrl+Alt+Mouse Click
	Rewind to the last recorded write
Ctrl+Shift+Alt+Mouse Click
	Rewind to the last recorded read

Suppose you Ctrl+Click on $1234 and Disassembly shows STA $1235.
How could this instruction have written to $1234? Well, it may have
been STA $1234 at the time. Ctrl+Click takes you to the address of
the instruction but shows you what is there NOW.

Try Ctrl+Alt+Click on $1234 instead. If the write is still in the
rewind history, you can see the instruction as it was THEN. Quite
handy when debugging self-modifying code.


* Memory Monitor

The memory monitor allows you to compare the current contents of memory
with an earlier capture to see which bytes have changed.

For example, suppose you have 3 lives in a game and would like to know
where they are stored. Open C64 Memory Monitor, Atari Memory Monitor,
or NES Memory Monitor. Click Capture, lose one life, and pause the game.
Set Matches prev to 03 and Matches current to 02. You will see which
bytes were 03 when you clicked Capture and are now 02.

On the C64 try 33 and 32 as well. These are the standard screen codes
for 3 and 2, so you may find the digit on the screen instead of the
counter used by the game.

Click on Memory to see the value in data dump. If the debugger recorded
which instruction wrote there, you can click on Code to see it or Rewind
to go back to the write if it is still in history. Capture only takes
a copy for comparison. You can select previous captures without
disturbing the running program.


* Memory Plot

Addresses run from $0000 on the left to $FFFF on the right. By default,
the height of each step shows the byte value, from 0 to 255. Use the
mouse wheel to zoom in or out.

Memory cleared to zero shows up as a flat line at zero. With 7-bit data,
the peaks stay below 128. You can often recognise the power-up pattern
in unused RAM and, with practice, tell machine code from data.

Right-click on the plot and select Data format to choose between
nibbles, bytes, and words. If a sine table gives you a wave that's cut
in two, try switching from 8-bit unsigned to 8-bit signed or vice versa.


* Watches

The Watches view lists each selected memory address, its label (if any),
and its current value.

To add a watch, click on + in C64 Data watch, Atari Watches, or NES
Watches. Enter an address or select a label, and click Add.

You can change the display format for each watch in the list. For
example, if two consecutive bytes are 34 and 12, a watch on the first
byte shows 1234 with Hex 16-bits LE and 3412 with Hex 16-bits BE.


* CPU registers and stack

In C64 CPU, Atari CPU, and NES CPU, the registers are marked as follows:

PC = program counter
AR, XR, YR = CPU registers A, X, and Y
SP = stack pointer
NV-BDIZC = processor flags register

Note that B is not a stored CPU flag. BRK and PHP push the status byte
with bit 4 set, whereas IRQ and NMI push it with bit 4 clear. Neither
PLP nor RTI restores B.

To distinguish a BRK from an IRQ, examine the status byte pushed onto
the stack on entry. Don't use PHP to get another copy, as bit 4 will
always be set!

You can change values in C64 CPU and Atari CPU by clicking on them.
In NES CPU, you can see the values but not change them. To change PC,
you can still use Ctrl+J in Disassembly.

In Stack, the first byte shown is the byte above SP. For example, when SP is
$FD, the first byte is taken from $01FE. If you see an address next to a stack
entry, click on it to see where the byte came from.

Suppose you are stopped on this instruction:

C000  20 00 10  JSR $1000

Press F10 and you will be at $1000. Look in Stack. You should see
02 C0, not 03 C0, as RTS will add 1 to the address taken off the stack.

If you press Ctrl+F10 instead, the debugger sets a temporary breakpoint at $C003
and runs the code. It's waiting for the PC to reach $C003, not for an RTS. If
the routine jumps elsewhere and never comes back, the program can keep running.


* Breakpoints

PC Breakpoints
	Stop when the CPU reaches the selected instruction address
Memory Breakpoints
	Stop on a write to one address or a range of addresses

Click on + to add an address, clear Active to disable the breakpoint, or click
on X to remove it. Closing the view doesn't remove breakpoints.

In Disassembly, click an address to toggle a PC breakpoint there, or press the
backtick key at the cursor. If you know the address of an interrupt handler, try
setting a PC breakpoint there.

For memory breakpoints, the comparisons are ==, !=, <, <=, >, and >=.
For example, 4FFF <= 3F will stop when a value less than or equal to $3F
is written to $4FFF. The default condition (<= FF) stops on any write,
even if the value doesn't change.

To stop on writes to a whole block, enter the last address after the two dots.
Use Tab to move to the next field. Enter creates the breakpoint straight away.

You can also right-click a byte in Memory and select Write under Breakpoint. For
example, if you know where a game keeps the number of lives, set a write
breakpoint there. Lose a life and you should find the instruction that took it
away. In C64 Memory, you can also select Read. At the time of writing,
Atari Memory and NES Memory offer Write only.

Where to put the breakpoint if you are looking for the routine which
fires a missile? Play for a while without firing, switch on Code/Break
on Unexecuted Code, and press fire. Of course, if some other code is
executed for the first time, you will stop there instead :)


* Timeline and snapshots

Counters shows the frame number, emulated time, and CPU cycles. On NES, CYCLE
counts instructions, not CPU cycles.

To move back and forth in time, click or drag in Timeline. Press F10 first if
you want to stay at that position. Otherwise, emulation can continue from the
selected frame. Right-click in the view to go to a particular frame or cycle.
Use Code/Rewind to set how far the shortcut keys move you.

In Settings/Emulation/Rewind history, choose how often to save snapshots
and how many to keep. The default is 900 snapshots, one every 10 frames.
That's about 3 minutes on PAL. You can still rewind to a point between
snapshots. To get to a particular cycle,
the debugger restores an earlier snapshot and runs the code up to that
cycle. This is also how you can step BACK one instruction with Alt+F10.
Of course, "Record snapshots history" has to be switched on while running
the code, not when you already want to go back.

To repeat joystick movements, open Input Events. Pause and note the
frame number. Click Record, continue emulation, and play for a while.
Pause, click Stop, and rewind to the starting frame. Click Play and
continue emulation. Play itself does not rewind. If you start recording
again after rewinding, later input events will be removed.

To keep the whole timeline (*.rdtl), right-click in Timeline and select Save
timeline. Input events are saved with it. Do this before resetting the C64,
loading a C64 snapshot, or pressing Shift+Backspace. All three clear the C64
rewind history.

For a C64 snapshot file, first check that the machine model matches the one you
saved, especially when changing between PAL and NTSC. A VIC-II model mismatch
can make the load fail and reset the C64.

If you just want to try something and go back, press Ctrl+Shift+1 and later
Ctrl+1. There are seven quick slots. Saving overwrites that slot for every
running emulator without asking. Loading also affects all running emulators.

To name the file yourself, use Code/Save Snapshot. It takes the first running
machine in this order: C64, Atari, then NES. With Code/Load Snapshot, the file
extension selects the machine: *.snap for C64, *.a8s for Atari, or
*.sav for NES.


* Monitor screen

Press Ctrl+F8 or open C64 Monitor console, Atari Monitor console, or
NES Monitor console. Addresses and values are in hex, e.g., M 0400 0440.
You can use these instructions in Default code monitor:

HELP or ?
	Show help
M [from address] [to address]
	Print memory
D [NH] [from address] [to address] [file name]
	Disassemble memory, with option NH without hex codes
A <address> <instruction>
	Assemble, e.g., A C000 LDA #03. Next address will be given for you
F <from address> <to address> <value>
	Fill memory with value
C <from address> <to address> <destination address>
	Compare memory with memory
H <from address> <to address> <value> [<value> ...]
	Hunt for given bytes in memory
HC <from address> <to address> <value> [<value> ...]
	Continue hunt at addresses found in previous hunt
T <from address> <to address> <destination address>
	Copy memory
L <address> [file name]
	Load raw data to memory
L PRG [address] [file name]
	Load PRG to its load address or to given address instead
S [PRG] <from address> <to address> [file name]
	Save memory, with option PRG add two bytes with load address
B
	Show breakpoints in current segment
B <address>
	Add/remove PC breakpoint
B <address> <comparison> <value>
	Set/change memory write breakpoint, e.g., B 0400 == 02. Repeat
	same command to remove it
G <address>
	JMP to address

Use the mouse wheel to scroll the output and Up or Down to recall commands. At
the end of the command history, press Enter on an empty line to continue a
disassembly or memory display. In the assembler, an empty line ends assembly.
Take care when pasting several lines. Each line break can execute a command
immediately.

For example, to look for STA $D020 in $1000-$1FFF on C64, use:

H 1000 2000 8D 20 D0

You can also write H 1000 2000 8D D020 as a word will be searched low
byte first. H and HC check starting addresses up to but not including
$2000. When HC finds nothing or exactly a multiple of 8 addresses, the
old list can remain for next HC, so start with H again in this case.

Note that F, C, and T do not include the last address whereas S does.
For example, to fill 256 bytes of C64 RAM and save them as a PRG, use:

F C000 C100 AA
S PRG C000 C0FF

Note that F will overwrite $C000-$C0FF. If you omit the file name in S,
you will get a file dialogue box. When giving a file name, use a name without
spaces; it is relative to the memory dump folder.

To see drive memory in the C64 Monitor console, use DEVICE:

DEVICE C / D / 8
	Set current device (C64/Disk/Disk), DEVICE alone shows current one

On the C64, you can also use the original VICE monitor. Type VICE to enter
it and c64d to come back, or choose one in Settings/C64/Code monitor.
The syntax is different; for example, to see drive memory, use:

device 8:
m $0300 $033f
device c:

Use the debugger's own breakpoints and step keys when debugging code.
Breakpoints set in the VICE monitor are separate and do not reliably stop the
code in the embedded monitor. Atari and NES use the Default monitor.


* Commodore 64 screen

Click on C64 Screen to use the C64 keyboard. The default map assigns RUN/STOP to
Esc, DEL to Backspace, the Commodore key to Left Alt, and CTRL to Left Control
(Left Command on macOS).

RESTORE has no default key. To assign one, open Settings/C64/Keyboard mapping,
click RESTORE on the picture of the keyboard, select ASSIGN KEY, and press the
key you want to use. You can also export or import the map (*.c64kbm).

Open C64 Viewfinder to magnify the area around the raster beam.
Use the mouse wheel to zoom in or out.

Additional keys for C64:

Ctrl+T
	Mute C64 sound On/Off
Ctrl+[
	Select the previous speed preset
Ctrl+]
	Select the next speed preset
Ctrl+Alt+R
	Reset the first 1541 drive CPU
Ctrl+Alt+8
	Insert the next disk image in the folder without starting a PRG
Alt+F7
	Browse the disk in drive 8
Alt+F3
	Load the first PRG directly from the disk image in drive 8
Ctrl+Shift+A
	Reports a change but doesn't make it. Use Settings/C64/Load first PRG on
	disk insert instead.
Ctrl+Shift+H
	Cycle through the reset modes for the next PRG load: no reset, soft
	reset, hard reset, the four built-in snapshots, and a custom snapshot if
	you've selected one.
Ctrl+Shift+J
	Reports a change but doesn't make it. Use Settings/C64/Always JMP to
	loaded addr instead.
Ctrl+F
	Press the freeze button if the cartridge has one
Ctrl+Shift+T
	Attach tape image
Ctrl+Alt+Shift+T
	Detach tape image
Ctrl+Alt+Shift+P
	Datasette Play
Ctrl+Alt+Shift+S
	Datasette Stop
Ctrl+Alt+Shift+F
	Datasette Fast forward
Ctrl+Alt+Shift+R
	Datasette Rewind
Ctrl+M
	Switch the main C64 and 1541 maps and dumps between RAM and what the CPU
	sees, including I/O and ROM
Ctrl+Backspace
	Clear C64, 1541, and cartridge memory markers
Ctrl+K
	Change colour mode for sprites/characters
Ctrl+E
	Show/hide raster beam position
Ctrl+U
	Dump 65536 bytes of C64 memory to a file without a load address. Ctrl+M
	selects which memory you get.
Ctrl+Shift+U
	Dump 1541 drive memory to a file
Ctrl+Shift+P
	Save the C64 screen as a PNG. Choose a fresh name so you don't overwrite
	the extra pictures described below.
Ctrl+Shift+I
	Start or stop the C64 profiler. Starting replaces the output file.

Ctrl+Shift+P also saves a reconstructed 320x200 picture ending in -display.png.
With "Each VIC cycle" recording, the sprite scan can save -sprite-*.png files as
well. These are pictures, not the raw .sprite files exported by VIC Editor.


* Loading C64 programs

To save time when loading a PRG, you can start with the C64 already
at the BASIC READY prompt. Retro Debugger comes with four snapshots,
one each for C64 and C64C in PAL and NTSC. Select one in
Settings/C64/Reset C64 before PRG load.

If you use one of these snapshots and change Machine model between
these four models, the debugger selects the corresponding snapshot
for you. If you then select a PAL snapshot yourself, the next PRG
load will switch the C64 back to PAL.

You can also use your own snapshot. If you always need another program loaded
first, load it once, save a snapshot, and select it as Custom Snapshot in "Reset
C64 before PRG load".

The debugger normally starts a BASIC PRG loaded at $0801 or $0800 with RUN. For
machine code, you can select "Always JMP to loaded addr". The debugger starts
execution at the load address without putting a return address on the stack.
Be careful if your program starts with data, as the CPU will execute it as code.
Switching off reset alone doesn't stop the program from starting.

For a RAM expansion unit, select the size and enable it in Settings/C64/REU.
You can also drop a *.reu file into the debugger. In C64 REU, BASE ADDR is
the address in the C64, RAM ADDR is the address in expansion RAM, and
BLOCK LEN is the number of bytes to transfer. Be careful when editing the
command register. You can actually start the transfer!


* C64 CPU and memory

C64 CPU registers are presented as:
PC AR XR YR SP 01 NV-BDIZC CC VC RSTY RSTX EG

Besides the usual registers, you have:

01 = value of processor port, i.e. $0001
CC = current cycle of CPU instruction
VC = current VIC cycle in raster line
RSTY = current raster Y position
RSTX = current raster X position
EG = status of EXROM and GAME lines (cartridge related)

Note that changing 01 can also change the code that is visible in
Disassembly. With Ctrl+M, you can see RAM under the ROMs and I/O in the main
memory dump and map without changing 01. For example, you can check your
graphics at $E000 and still have the KERNAL switched on. Ctrl+M also changes
the main 1541 data dump and map.

You can dump C64 memory to a file by pressing Ctrl+U. This is 65536 bytes
without load address. If you dump it twice and the files are completely
different from $A000 up, check if you had RAM only selected (Ctrl+M).
There is also Dump C64 memory markers in Settings/C64/Memory which writes
a CSV file with memory access information.

Note that "Map C64 memory to file" is something quite different, i.e.
the file is used as live RAM after restart and you can change the contents
of C64 memory from another application. Use a new file as it can be
truncated on startup. To stop using the file, select Unmap C64 memory from
file and restart the debugger.


* C64 breakpoints

All three machines have PC Breakpoints and Memory Breakpoints views. The
C64 also has:

C64 Raster Breakpoints
	Stop when the VIC reaches the selected raster line, even if the program
	hasn't set up a raster interrupt
C64 IRQ Breakpoints
	Break on VIC, CIA, or NMI

You can also set raster breakpoints directly in VIC Display.

To stop on writes to the whole standard C64 text screen, click on +
in C64 Memory Breakpoints, enter 0400 in the first field and 07E7 after
the two dots, then click Create Breakpoint.

To try it on just one character, remove this breakpoint first. On a
freshly started C64, type:

POKE1024,1

You'll see an A in the top left corner. In C64 Memory, go to 0400,
right-click on 01, and select Write under Breakpoint. Leave <= FF as it is.
Now type on the C64:

POKE1024,2

You should stop in BASIC ROM on STA ($14),Y. You can have 02 in memory
and still see A on the screen as VIC did not yet display the new character.
Remove the breakpoint in C64 Memory Breakpoints and press F11 to see B.

In the context menu of C64 Memory, you can select Read instead of Write.
Note that you can even get a read breakpoint on STA as the 6510 performs
dummy reads. There is an option "Skip dummy read on STA" for this in
C64 settings.

In C64 Debug Events History, you will find places where breakpoints were
hit. You can add your own by clicking MARK and write a comment. Click on
the cycle number to go back to this place while it is still in history.
Note that these comments are not saved in the timeline file.


* C64 ROMs

You can select your own C64 ROMs in Settings/C64/Select C64 ROMs folder.
File names and sizes are:

     8192 basic
     4096 chargen
    16384 dos1541
    16384 dos1541ii
     8192 kernal

If you want to see the whole reset procedure, check also the setting
"Fast boot kernal patch".


* 1541 disk drive

You can open D64, G64, P64, and X64 disk images in the emulated 1541.
By default, the debugger tries to load the first PRG on the disk. To switch this
off, clear "Load first PRG on disk insert" in Settings/C64.

Press Alt+F7 to browse the directory. If the C64 screen still has the keyboard,
click inside the browser. Use Up or Down to select a PRG and press Enter to load
it. Backspace changes the browser display. Alt+F3 loads the first PRG.

Note that in this case the debugger takes the PRG from the disk and loads
it directly to C64 memory. So if you put a breakpoint in the drive ROM to
see how a file is loaded, you may wait quite long :) Switch off loading
first PRG and type LOAD"*",8,1 on C64 instead.

When a program asks for the next disk, use Ctrl+O with first PRG loading
switched off. Ctrl+Alt+8 inserts the next disk image in the same folder without
starting the first PRG, whatever the setting. After the last image, it goes back
to the first. To remove just the disk, use File/Detach Disk Image, not
Detach Everything.

Ctrl+F7 shows both CPUs. You can follow a fastloader on C64 and at
the same time see the code that was sent to the drive. Click on address
in 1541 Disassembly to stop the drive at that address. To step over JSR
in drive code, select 1541 Disassembly, not C64 Disassembly. Open 1541 VIA
to see what is going on on serial bus and disk side of the drive.

There are separate 1541 PC Breakpoints, 1541 Memory Breakpoints, and
1541 IRQ Breakpoints. In the last one you can select VIA1, VIA2, and IEC.
There is also a separate 1541 Stack, 1541 Data watch, and 1541 Memory
Monitor. Thus you can compare drive RAM with a previous capture just
as on the C64.

1541 Memory shows memory of drive CPU whereas 1541 Disk contents shows
bytes on disk. Addresses on disk are presented as track.sector.byte, all
values in hex, for example:

12.00.00   track 18 sector 0 byte 0 (BAM sector)
12.01.00   track 18 sector 1 byte 0 (normally first directory sector)

When you change one byte in 1541 Disk contents, the whole sector is written.
You can also create a disk, format it, or insert a file from context menu
of 1541 Disk directory. Please work on a copy, especially when playing
with the format option. Rewinding emulation will not undo writes to the
image file on your disk!


* VIC state view

Open C64 VIC from C64/C64 VIC to see the display mode, scroll values, video
base, charset or bitmap address, and sprite table. Video base is the screen
matrix, not the bitmap. In text mode, its bytes select characters. In bitmap
mode, they hold colours.

The sprite table shows positions, expansion, priority, pointers, and data
addresses. Quite handy when a sprite is enabled but isn't where you expected.
Settings/UI/Graphics position format switches the sprite positions and the
cursor coordinates in VIC Control between hex (the default) and decimal.

Each colour box shows its hex code. Left-click to lock a colour and right-click
to cycle through the colours. Left-click again to release it. This changes the
preview in views such as Memory and VIC Display, not the VIC registers. To
change the C64 palette, use Settings/C64/VIC/VIC Palette.

Click unused space in C64 VIC to switch between decoded state and register
values. Click a register value to edit it in hex. This time you're writing to
the VIC register. A running program may overwrite your change immediately.


* VIC Display screen

VIC Display is like an X-ray of the VIC chip. Press Ctrl+Shift+F5 or open C64
VIC Display and C64 VIC Control from C64/C64 VIC. Instead of showing the actual
C64 picture, VIC Display draws the whole screen as if the VIC settings at the
selected raster position applied everywhere.

For example, suppose a program uses its own charset at the top of the screen and
the standard C64 charset at the bottom. Move the mouse above the split. Now
you'll see the program's charset on the WHOLE screen. Move below the split and
see what the top looks like with the standard charset. Meanwhile, C64 Screen
still shows both charsets.

Under Settings/C64/VIC/VIC Display recording, "Each raster line" records one
state per line. "Each VIC cycle" lets you inspect changes within a line. Let the
program run to record a frame before inspecting it. The "None" setting shows the
current VIC state, not the recorded state at the cursor position.

Move the mouse over VIC Display and watch C64 VIC and C64 CPU. A reddish
background indicates recorded state. In RASTER mode, Disassembly follows the
code at that position. Click to lock the cursor, or use the arrow keys to move
and lock it. Click near the locked cursor again, or press L, to unlock it.

The address lists let you force screen, charset, or bitmap addresses.
Green follows the selected VIC state; red means you forced a selection.
STD/EXT, TEXT/BITMAP, and HIRES/MULTI force the interpretation too. Do not
forget to release these overrides when comparing with the real screen.
They change the preview, not the program's display mode.

Buttons in C64 VIC Control:

SCROLL
	Apply fine scrolling. Turning it off can make a border-opening
	effect easier to inspect without the reconstructed picture jumping.
BADLINE
	Show badlines and mark the programmed raster IRQ line if enabled. This
	doesn't tell you whether the CPU ran the handler there. Red text
	indicates the fetch-line condition.
BORDER
	Cycle between no border, visible border area, and full frame
GRID
	Show the character and pixel grid
SPRITES
	Show sprites in the preview. To see what they cover on the C64 screen
	itself, use Settings/C64/VIC/Skip drawing sprites.
FRAMES
	Show frames around sprites, including their transparent area
BREAK
	Toggle a raster-line breakpoint at the cursor. Red indicates an
	existing breakpoint on that line.
LOCK CURSOR
	Keep the selected raster position while moving the mouse elsewhere

The RASTER/SCREEN/BITMAP/COLOUR/CHARSET button changes what you look at:
where the CPU was executing, or the last tracked code writing the graphics
data. In the data modes the memory dump follows the corresponding address.
CHARSET points to the character definition, SCREEN to its matrix entry.
This is a nice way to get from a letter on screen to the code drawing it.

Keys that you can use in this view are:

Arrow keys
	Move the cursor; Left/Right move eight pixels, Up/Down one line
Shift+Arrow keys
	Move 32 pixels horizontally or eight lines vertically
Ctrl+Left, Ctrl+Right
	Move one pixel horizontally instead of moving through time
L
	Lock/unlock cursor
Space
	Unlock cursor and return to RASTER with disassembly PC tracking
X
	Select next auto-scroll mode
R
	Select RASTER auto-scroll mode
S
	Select SCREEN auto-scroll mode
B
	Select BITMAP auto-scroll mode
C
	Select COLOUR auto-scroll mode
T
	Select CHARSET auto-scroll mode
V
	Cycle border display
` (backtick)
	Toggle raster-line breakpoint


* VIC Editor screen

The VIC Editor screen is for displaying and editing graphics in real time.
You can paint directly on the graphics of a running program. On the C64
layers, your edits change C64 RAM or VIC registers, not just the picture
in the editor. Save a snapshot first so you can return to the point just
before you started painting.

Choose VIC Editor/Show VIC Editor. The same menu opens C64 Charset,
C64 Sprite, C64 Palette, and C64 Layers. Use the VIC Editor menu to import,
save, or export a picture. On the canvas, the right mouse button paints
instead of opening a menu.

For example, select Sprites in C64 Layers and paint a dot on one spaceship.
If other ships use the same sprite data, you'll see the dot on them too.

Use Create New Picture only if you want to start from scratch. As soon as
you choose a graphics mode, the editor detaches any cartridge and resets
the C64.

In C64 Layers, you will find the following graphics layers:

Unrestricted
	Paint with C64 colours in hires without the usual cell limits.
	This is an editor overlay, not an extra C64 graphics mode
Sprites
	Paint on virtual sprites found in the frame, including multiplexed
	sprites. The P switch enables painting, not sprite rendering here.
	Use C64 Screen to see the sprites as the VIC rendered them
C64 Sprites
	Sprites from the selected raster state, like in VIC Display
Display
	The picture as reconstructed by VIC Display. With "Each VIC cycle"
	recording, you can see how the whole screen would look using the
	VIC settings at the cycle under the cursor.
Reference
	An imported image with its original colours. Select this layer to
	paint on it; otherwise painting on Reference is disabled.
C64 Screen
	The screen rendered by the emulator. When paused, changes to its
	graphics data become visible here after the VIC renders again.

The V buttons set layer visibility. Click a layer name to select it and
click it again to deselect it. If you select a paintable layer, you paint
on it even if it's hidden. With no layer selected, the editor tries the
visible layers from top to bottom. For example, if there's no sprite
under the cursor, you can paint on the bitmap underneath.

Select left and right painting colours by clicking in C64 Palette with
the respective mouse button. Hold Shift while clicking the canvas to
sample instead. X exchanges the two colours. Hold Alt to paint dither:
pixels alternate between LMB and RMB colours, using a grid started at the
first painted pixel. Release Alt to reset the dithering grid.

If a stroke needs more colours than an 8x8 bitmap cell allows, painting
stops. Hold Ctrl to replace the colour under the cursor. In multicolour
bitmap mode, if you paint over the background, the editor replaces the
least used of the cell's three other colours instead. Other pixels in
the cell using the replaced colour change too. The VIC Editor option
"Block paint on char color change" controls whether you need Ctrl.

C64 Sprite shows the sprite under the cursor, with its pointer byte in hex
beside the coordinates. With Scan on, the editor looks for sprites in each
recorded frame. This needs "Each VIC cycle" under Settings/C64/VIC/VIC Display
recording. Both are on by default.

Ctrl+Shift+click a sprite on the canvas to lock it. If two sprites overlap, try
clicking outside the overlap. The editor picks the first rectangle it finds,
even if the pixel there is transparent.

Use the arrow keys to move the locked sprite one pixel at a time, or hold Shift
to move it four pixels at a time. Ctrl+Shift+click again to unlock it. Multi
switches multicolour mode on or off. Horiz and Vert double the width and height
respectively.

Click a colour in C64 Sprite to select its painting slot. Shift+1 selects
$D025, Shift+2 the individual colour at $D027 plus sprite number, and
Shift+3 selects $D026. For the background slot, click its $D021 box; the
0 key instead copies $D021 into the left palette colour. Choose a new
left palette colour to replace the selected slot. Click unused space in
C64 Sprite to release the colour-slot selection and paint with palette
colours again. If that colour is unavailable, Ctrl forces replacement of
the individual sprite colour. RMB painting on sprites uses background
$D021, making transparent pixels, rather than the selected RMB colour.
$D025 and $D026 are common to all sprites, $D021 is screen background.

Note that changing colours, positions, and settings of Sprites is
quasi-intelligent. Suppose that somewhere in your IRQ you have:

        LDA #$02
        STA $D027

and further down the screen you use sprite 0 again:

        LDA #$05
        STA $D027

Now which colour should be changed? For the selected raster position the
editor looks for pairs of LDA/LDX/LDY and STA/STX/STY in the code that
was executed in this frame. Thus it can replace the $05 in the
second LDA in C64 RAM and leave the $02 in the first one as it was.
This way you can write your own sprite multiplexer and still change the
colours with the mouse. Of course, if you do all sorts of calculations to
get the colour, it may not find it. Remember, you can be changing the CODE
of your program as well as graphics!

C64 Charset shows the current charset. Select a character to paint with
in text mode. Its context menu has Multicolor, Import Charset, and
Export Charset. Import changes the character data in memory, so existing
uses of those characters change as well.

Use the mouse wheel to zoom, Shift+wheel for quicker zooming, and hold
Space while moving the mouse to pan. With multitouch navigation enabled,
the wheel pans instead. Zoom in deeply to see pixel addresses and values;
Image grid in the menu controls their zoom thresholds. Reset zoom brings
the canvas back when you have lost it.

Import from file reads VCE, PNG, Koala (KLA, multicolour bitmap),
Art Studio (ART, hires bitmap), and Doodle (DD, hires bitmap) files.

A PNG is converted to the current graphics mode: hires bitmap, multicolour
bitmap, or hires text. To keep the original colours instead, select the
Reference layer before importing.

Use 320x200 for the picture or 384x272 to include the borders. Other sizes
are scaled to fit, with a warning. Each colour is matched to the nearest
C64 colour. In hires bitmap mode, each 8x8 cell gets its two most common
colours. In multicolour bitmap mode, the whole picture shares a background
colour and each cell gets its three most common remaining colours.

To import sprite graphics, first run a PRG to position the sprites and
set their colours. Use a 384x272 PNG. The editor matches pixels to the
existing sprite colours, even in the side borders. A 320x200 PNG skips
sprite conversion.

Save VCE keeps the editor picture for further work. Save as PNG makes an
image; Save as PRG makes a C64 picture program, not a saved copy of the
original game's behaviour. Export to file saves multicolour bitmaps as
KLA, hires bitmaps as ART, and text screens as raw text. A Koala (KLA) file
starts with the load address $6000.

Note that when you export raw text, it contains these blocks (no load
address, 2002 bytes altogether):

$0000-$03E7: Current video memory, e.g., values stored in $0400-$07E7
$03E8-$07CF: Colour memory (values stored in $D800-$DBE7)
$07D0:       Background colour (value stored in $D021)
$07D1:       Border colour (value stored in $D020)

Text export creates also a *.charset file (2048 bytes). Sprites can be
exported to separate *.sprite files with position and sprite number in
the file name. Note that existing files can be overwritten.

When the mouse is over VIC Editor, you can use the editor keys even
if another view is selected. For example, Ctrl+S will save your picture
in VCE format. To save a snapshot instead, click on the disassembler
and press Ctrl+S with the mouse still over the disassembler.

VIC Editor keys: (LMB=left mouse button, RMB=right mouse button)

Ctrl+N
	Create new picture
LMB, RMB
	Paint with selected colour
Alt+LMB, Alt+RMB
	Paint dither
Ctrl+LMB, Ctrl+RMB
	Force painting/colour replacement
Shift+LMB
	Get colour at cursor as LMB colour
Shift+RMB
	Get colour at cursor as RMB colour
X
	Exchange LMB/RMB colours
1 2 3 4 5 6 7 8 Q W E R T Y U I
	Select LMB colour 0 through 15
0
	Set LMB colour from $D021
Shift+0
	Set background AND border from colour under cursor or palette box
Shift+1, Shift+2, Shift+3
	Select sprite colour slot ($D025, $D027+, $D026)
Ctrl+Shift+LMB
	Lock or unlock a sprite
Arrow keys
	Move the locked sprite by one pixel
Shift+Arrow keys
	Move the locked sprite by four pixels
Space Bar (hold)
	Move display with mouse
Mouse wheel
	Zoom in/out the canvas
Shift+Mouse wheel
	Quickly zoom in/out the canvas
[ or ]
	Select circle brush size
Ctrl+[ or Ctrl+]
	Select rectangle brush size
P
	Show/hide colours palette
C
	Show/hide character set window
S
	Show/hide sprite window
L
	Show/hide layers window
G
	Show/hide grid
Ctrl+G
	Show/hide sprite frames
' (apostrophe)
	Show/hide raster cursor
` (backtick)
	Select the next visible layer
Ctrl+Backspace
	Clear the editor layers, not the memory access markers
Ctrl+Z
	Undo
Ctrl+Shift+Z
	Redo
Ctrl+S
	Save the picture in VIC Editor format (*.vce)
Ctrl+O
	Load or import a picture (VCE, PNG, KLA, ART, or DD)
Ctrl+Shift+E
	Export a picture as KLA, ART, or raw text


* I/O and memory access

Suppose you are examining code that changes $d020 all over the screen and you
would like to know where exactly it is changed. You can of course put a memory
breakpoint on $D020 and press F11 a few hundred times. Or select "Each VIC
cycle" in VIC Display recording, open C64 I/O Access, select Write, and
under VIC select register $20. You can switch the whole group OFF and
then switch on just this one register by right-clicking its colour.
Left-click to change the marker colour.

In C64 VIC Editor Layers, switch on I/O Access. Now you can see the writes on
top of your graphics. The Access Log table in C64 I/O Access shows the raster
line, cycle, and value written. The Addr column shows the PC, not $D020. Click
on an entry to see the responsible code in Disassembly. If you want just one
cycle and not the whole instruction, select Settings/C64/I/O & Memory Access
marking/Access cycle only.

You can do the same for a block of memory in C64 Memory Access. Under Add Watch,
enter 0400 for Start and 0427 for End, then click Add. Enable Write, switch on
the Memory Access layer, and let your program scroll some text on the first
line. In this table, PC shows the address of the instruction and Addr shows
where it wrote the byte.

Both Access Log tables use a PAL grid of 312 lines and 63 cycles per line. On
NTSC, a write that always falls in one of the extra cycles can be missing from
the log altogether. Try a write breakpoint instead.


* All Graphics screen

This screen allows you to see all images stored in memory at once. Use
Ctrl+Shift+F7 or open C64 All Bitmaps, C64 All Screens, C64 All Charsets,
or C64 All Sprites from C64/C64 VIC. Each has a separate Control view,
also available through its context menu. Use Fit to window to see all
images again when zoomed in.

In All Bitmaps and All Screens, you can force HIRES or MULTI. B/W shows each bit
as a separate black or white pixel, so multicolour graphics can change shape. In
All Charsets and All Sprites, use Ctrl+K to switch between hires and
multicolour. These changes affect the previews, not the emulated VIC.

ROM controls whether the previews use the character ROM. Left-click a colour box
to lock its current colour, or right-click to force another.

Click on a picture to select it and click again to release it. Charsets are
shown in blocks of $0800 bytes, screens in blocks of $0400 bytes, and bitmaps in
blocks of $2000 bytes. Each sprite slot holds 63 bytes of sprite data and one
unused byte.


* SID state view

Click a waveform to mute a SID channel and click again to unmute it. Click the
mixed waveform to mute or unmute all the voices together. The notes next to the
frequency values use A4 = 440 Hz. Watch how a player produces vibrato,
arpeggios, and pulse width modulation.

To play a SID file, select Settings/C64/SID/SID file import mode/PSID64
and open the file with Ctrl+O. If you just want to have the music in
memory to call it from your own code, select Copy to RAM instead.
The debugger will display load, init, and play addresses. In SID stereo
you can select Two SIDs or Three SIDs. Remember to set also SID #2 and
SID #3 addresses according to your music.

Click inside a VIC, SID, CIA, or VIA state view to see the registers. Click a
value to change it. If the music player keeps overwriting your changes, pause
emulation. Switch off Mute SID on pause if you want to hear the result.

Export SID registers and Import SID registers in the context menu are for these
register values, not for *.sid files.

You can even use real SIDs with USBSID-Pico. Connect the board before
starting Retro Debugger, otherwise you will not have USBSID-Pico in
Settings/C64/SID/SID engine. On Windows you need WinUSB driver for
"USBSID-Pico Data" interface (Zadig), on Linux a build with libusb
support. Check also Mute board on pause in USBSID-Pico settings.


* Music tracker screen

Press Ctrl+Shift+F8 or open C64 SID Tracker history and C64 SID Piano keyboard
from the C64/C64 SID menu. The piano keyboard shows the notes in real time. Red,
green, and blue represent voices 1, 2, and 3. When you mute a voice, its notes
disappear from the piano as well.

SID states are stored and displayed in a tracker-like format. Thus you
can see your music in a tracker even if you never used a tracker to
compose it :) You can group rows with Step buttons, use 1 to see changes
in each recorded row.

Tracker keys:

Arrow Up/Down
	Scroll one row up/down
Shift+Arrow Up/Down or Page Up/Page Down
	Scroll 16 rows up/down
Space Bar
	Pause C64 emulation, not just the music. If you're paused on an older
	row, Space returns to the newest row. Press it there to resume.

Mouse wheel and vertical dragging also scroll. Note that Scrub on scroll
is initially enabled in the view's layout parameters. Scrolling can apply
recorded SID settings so you can hear them. It does not rewind the CPU.
Turn it off when you only want to read the history.

You can also play notes yourself. Switch on Show channels in the tracker's
layout parameters, select a channel of the first SID, and click on the piano
keyboard. With the piano or tracker selected, q2w3er5t6y7ui play notes and [ and
] select the octave. You play with the sound at that position in the music! This
also changes the selected history entry.

You can dump music to a text file in SidDump or CSV format. Right click
in tracker and select Clear history, play your music, and then select
Save SID history to file. You can set how much music will fit in the
buffer in Settings/C64/SID/SID Tracker history length.

You can load it again with Load SidDump history from file. With Autoplay
recorded SID history you can play the recorded register changes without
the original player code. Save a copy before using Reset filter commands
as these change the recorded data.


* GoatTracker

At the time of writing, Retro Debugger includes a modified version of
GoatTracker 2.75, Lasse Öörni's C64 music tracker.

To compose your own music, select Plugins/Goat Tracker 2. You can now use
the GoatTracker menu to switch individual GT2 views on or off. Note that
closing the original Goat Tracker plugin view will switch off the whole
plugin. GT2 SID is the SID used by GoatTracker and not the SID of the
running C64.

Load a *.sng file with GoatTracker/Load Song... and try it out. Use Save Song
As... to keep the original. Check GoatTracker/Keyboard Layout first. Tracker is
the default. You can also select DMC, Janko, Renoise, or Custom. Use Cmd instead
of Ctrl on macOS.

To step or continue the emulator, move out of GoatTracker first. In Tracker, F10
and F11 load and save a song. In Renoise, they jump to rows 16 and 32.

Renoise layout, with GT2 Patterns active:

Space
	Start at the selected order position, or stop playback
Shift+Space
	Play from the current pattern row
Escape
	Toggle JAM MODE and EDITMODE. Watch GT2 Status.
Enter
	Play the current row and advance by the edit step. On an instrument
	number, open the instrument instead.
Tab, Shift+Tab
	Move between note tracks
Ctrl+Z
	Undo
Ctrl+Y
	Redo

Select an instrument in GT2 Instruments and in JAM MODE try Z X C in
GT2 Patterns. S is the black key between Z and X, next octave starts
at Q. You can change octave in GT2 Toolbar. Press Escape and try the
same again, now notes will be entered into the pattern together with
instrument number. Press Escape again to just play without entering
notes.

In the Tracker layout, Space switches note entry on or off in Patterns. F1 plays
from the beginning, F2 from the selected position, and F3 plays the current
patterns. F4 stops playback. Shift+F4 mutes the current channel. In this layout,
Escape asks you to confirm quitting GoatTracker. Don't confuse this with
Shift+Escape, the clear song command!

In GT2 Order List, you can arrange patterns for each voice. If you use the
same pattern 4 times and want to change just the ending the 4th time, use
Duplicate in GT2 Pattern List and put the new pattern number in the last
position. Otherwise, you'll change all 4 endings. To edit the command and
argument at the cursor, you can also use GT2 Pattern Row.

Right-click an instrument slot to load or save an .ins file. In GT2
Instruments Browser, clicking a file replaces the selected slot even with
Preview off; Undo takes the load back. GT2 Instrument edits the envelope
and table pointers, while GT2 Tables exposes shared wave, pulse, filter,
and speed data. A table change can affect several instruments.

For example, right click in a pattern and try Generate Echo... on a copy.
Row step is the distance between echoes and Sustain step is how much
quieter each echo should be. The nice thing is that the echo is written
into the pattern itself. You can edit the echo notes afterwards as well.
With Enable Arp Columns you can put more notes in a row on one channel.
These will be played as arpeggio. Use separate patterns if the arpeggios
are different on different channels, otherwise on export you will get the
same arpeggio for the shared pattern.

Save Song saves your song in *.sng format. To use it in your own program,
select GoatTracker/Export Song... and set player and zero page addresses.
You can save the packed music with player as SID, PRG, or BIN. BIN is
without two bytes of load address. If you would like to just load the PRG
and type RUN, use PSID64 PRG, not PRG.

GT2 Song Settings selects timing and SID model. GoatTracker initially uses
PAL independently of the C64 debugger; select NTSC there for an NTSC tune.
Import Renoise Song... can bring in an .xrns arrangement, but replaces the
current arrangement and does not recreate samples, effects, or BPM.

To mute or solo individual GoatTracker channels, use M or S in GT2 Mixer.


* Atari XL/XE screen

Select File/Atari XL/XE. In Settings/Atari 800, choose Machine type before
Ram size, as changing the type also sets the default memory size. There
are even two 320 KB configurations, Rambo and Compy-Shop. You can choose
PAL or NTSC in Video system.

If you have a black screen and the frame counter is running, check the ROMs.
Use Select Atari ROMs folder and restart the debugger. For XL/XE, you need
an OS ROM (atarixl.rom). For BASIC, you also need ataribas.rom.

Drag and drop an XEX or OBX file to load code, an ATR to insert a disk
in D1:, or a SAP to play music. Use a copy of your disk as the emulator
opens it for writing. For a boot disk, select File/Hard Reset after insertion.

Additional keys in Atari:

F2
	Option key
F3
	Select key
F4
	Start key
F6
	Help key
Home
	Clear key

Atari CPU shows also IRQ. In Atari ANTIC you can see the display list
decoded with mode numbers, LMS addresses, DLI, HSCROL, VSCROL, etc.
Just take an address from LMS and go to that address in Atari Memory
to see the screen data. Note that not all lines have to be in the same
mode or even one after the other in memory. For player/missile graphics
check PMBASE and Atari GTIA view.

For example, type in Atari BASIC:

PRINT PEEK(712)
POKE 712,64

Note the first value so you can put it back. You changed border colour,
but where is this 64? In Atari Memory you can see $40 at $02C8 and in
Atari GTIA the same $40 in COLBK. The funny thing is that if you look for
code that writes to COLBK, you will find the operating system and not your
POKE. The operating system copies the value from its shadow register at
$02C8 during vertical blank. So put your write breakpoint at $02C8 instead
and repeat the POKE.

You can check ports and memory banking in Atari PIA and sound channels,
keyboard, and interrupts in Atari POKEY. When using two POKEYs, switch on
POKEY Stereo.


* NES screen

Select a *.nes file with File/Open. Retro Debugger starts the NES emulator,
loads the cartridge, and opens NES Screen.

Select Keyboard in Settings/Joystick #1 and click on NES Screen. Besides the
arrow keys for directions and Right Alt for A, you can use:

Right Control or Right Super (Right Command on macOS)
	B button
F1
	Start
F2
	Select

NES Joystick shows the controllers. NES Joysticks, with an s, has the switches
for recording and playing back input.

For the Famicom Disk System, you need disksys.rom. Select the folder containing
this file in Settings/NES/Select NES ROMs folder. When you load an FDS image,
the emulator inserts the first disk, side A. In the File menu, you can now use
Eject NES Disk, Insert NES Disk, and Flip NES Disk Side. A reset ejects the disk
and can reinsert the first side.

In NES CPU, you can see IRQ and the horizontal and vertical counters
of the PPU (HCLK and VCLK).

NES Nametables shows background of nametable 0, without sprites and without
scrolling. In NES Nametables Memory you can see the values. $2000-$23BF
are the 32x30 character numbers and $23C0-$23FF are the attributes. Try
changing one character number and you can see what it does. You may have
changed it in another nametable as well due to mirroring.

Note that this is $2000 in PPU memory. If you go to $2000 in NES Memory,
you will find a PPU control register there instead! If you want to see
where the code sends data to PPU, you can set a write breakpoint at $2007
in NES Memory.

NES PPU State shows the registers, and NES PPU Palette shows the colours.
In NES APU State, click a waveform to mute or unmute that channel.
You can see the notes in NES APU Piano Keyboard.

DNDK Trainer in Plugins menu is for Dungeons and Doomknights on NES.
It writes to memory of the running game, so do not use it with another
cartridge.


* C64 Ultimate

If you have a C64 Ultimate, you can have both machines on the screen, the
emulated one and the real one. All views of the real machine start with
C64U. Switch on File/C64U, put address of your Ultimate in Settings/C64
Ultimate/Hostname, and click Connect in C64U Connection Status. Leave
Auto-connect off until you have this working.

Default ports are:
  HTTP         80
  TCP          64
  Video UDP    11000
  Audio UDP    11001
  Trace UDP    11002

If you have more than one network interface, you can put address of your
computer in Local IP Override. This is where the Ultimate should send the
picture. Check Frames and Age in Connection Status. Even if you see the
last picture, it does not mean you are still receiving frames. For sound
switch on Audio Enabled and check C64U Audio Monitor. Use your keyboard
and joystick on the Ultimate itself.

With "<< Trace Mode" you can see bus activity instead of video, so do not
be surprised that the picture stops. Select the type of trace you have
set up on the Ultimate (6510 Only, 6510 & VIC, etc.). This selection tells
the debugger how to interpret the data. Check Entries in C64U Bus Trace
and open C64U Execution Flow to follow the code. Click on ">> Screen Mode"
to get the picture back.

Note that memory is buffered on the PC side. Auto-refresh memory reads
pages of memory that you look at. When you edit one byte, you may write
back the whole page including 255 other, possibly already changed bytes!
Also reading I/O can change state of the machine. Leave "Allow I/O reads
$D000-$DFFF" off. Even with this off, switching to Trace Mode reads VIC,
SID, and CIA registers. "Helper-assisted reads (invasive)" actually runs
code on your machine to get to RAM under ROMs. Leave this off when you
just want to watch what is going on.

Use a trusted network as control uses HTTP and password is stored in
settings. C64U Terminal makes a separate Telnet connection. Snapshots,
stepping, and rewinding described above are for emulation, you cannot
restore your Ultimate by pressing Ctrl+1.


* Workspaces

A workspace remembers which views you have open and how you have arranged
them. To bring back a saved layout, select it from the Workspace menu.

Suppose you would like to have the data dump below the disassembler
and not next to it.

Drag the data dump by its title bar onto the disassembler. If
"Docking with shift" is selected in Settings/UI, hold Shift while
dragging. Drop it on the bottom one of the small rectangles that
appear. Dropping in the middle will put both views one on top of
the other with tabs. To detach, just drag the tab out. You can also
let the debugger arrange the views for you, see Workspace/Auto Layout.

When you have the views arranged as you like, select Workspace/New Workspace...,
give it a name, and optionally assign a keyboard shortcut. If you select
"Locked layout" ("Preserve views layout" in the 19 December build), you can
still move the views around. Next time you select this workspace, they'll be
back where you originally put them. A star marks these workspaces.

Use Save Workspaces to store the layouts. If you changed one of the default
layouts, save it under another name before creating the defaults again.

If you would like to change Ctrl+F1, Ctrl+F2, etc., click on Set...
when creating default layouts. The same key can be used for different
machines. For example, Ctrl+F3 will show C64 Debugger when you run
C64 and Atari800 Debugger when you run Atari.


* Command line options

You can call Retro Debugger directly from your assembler or editor.
For example, on Linux:

./retrodebugger -prg "demo.prg" -autojmp

Now, you probably do not want to start a new debugger each time you
assemble your demo. Just add -pass:

./retrodebugger -pass -c64 -prg "demo.prg" -autojmp -unpause

The program will be sent to the already running debugger. If it is not
running, a new one will be started. Use full paths and put file names in
quotation marks when there are spaces in the path.

C64 loading options:

-prg <file>
	Load a C64 PRG into memory
-d64 <file>
	Insert a C64 disk image. Loading the first program depends on the
	disk autorun setting, which is enabled by default.
-tap <file>
	Attach a C64 tape image (TAP or T64)
-crt <file>
	Attach a C64 cartridge. Also accepts -cartridge.
-reu <file>
	Select a REU image and enable the REU
-snapshot <file>
	Load a C64 snapshot, replacing the machine state
-autojmp
	Request program autostart. BASIC programs at $0800 or $0801 use
	the BASIC run path.
-alwaysjmp
	Always start at PRG load address when autostart is enabled
-autorundisk
	Enable loading and running the first program on an inserted disk
-jmp <address>
	Jump to a C64 execution address. Use -jmp x1000 for hexadecimal $1000 or
	-jmp 4096 for the same address in decimal. Don't use 0x1000.

Atari loading options:

For a new session, switch on File/Atari XL/XE before quitting the previous one.
Neither -xex nor -atr switches the Atari on at startup.

-xex <file>
	Load an Atari executable
-atr <file>
	Insert an Atari disk image

If the debugger is already running, use -pass -atari to switch on the Atari if
necessary and send the file to that instance:

./retrodebugger -pass -atari -xex "demo.xex"

For NES, use File/Open. The -ines option doesn't load the cartridge.

Debugging files:

-symbols <file>
	Load text code labels, also spelt -vicesymbols or -vs
-breakpoints <file>
	Load the text breakpoints format described below. Alias: -b.
-watch <file>
	Load legacy text watches. Alias: -w.
-debuginfo <file>
	Load Kick Assembler-compatible XML debug information
-segment <name>
	Select a symbols segment after loading debugging files

Other options:

-unpause
	Request running on the loading paths which support it
-reset
	Request a hard reset
--help
	Print help and exit. -help and -h are also accepted.
--version
	Print the version and exit
-wait <ms>
	Delay startup tasks by this many milliseconds, not between
	individual options.
-fullscreen
	Start in fullscreen mode
-soundout <name>
	Set sound output device by name
--layouts-file <file>
	Use this file for loading and saving layouts
--log-dir <directory>
	Select a writable log directory
-playlist <file>
	Load and start a JukeBox JSON playlist. Also accepts -jukebox.
-clearsettings
	Clear old settings (make a backup first!)
-pass
	Send supported requests to an already running instance. If none
	is found, start a new process instead.

With -pass, use -c64 or -atari to choose which machine receives symbols and
other debugging files. A new instance starts the emulators selected in the saved
settings. Not all options are passed. For example, -segment is for startup only.

Order of parameters is not the order of execution. For example, if you
supply both -d64 and -prg and loading first PRG is switched on, you can
get the program from disk instead of the one you gave after -prg.

VICE also sees the command line. Its log can say "VICE: error parsing
commandline args" even when Retro Debugger starts. Check whether the file loaded
or the requested action took place.

At startup, debugging files go to the C64 if the C64 interface is present,
otherwise to Atari, not NES. To send symbols to an Atari debugger you already
have running, use:

./retrodebugger -pass -atari -symbols "demo.vs"

On startup breakpoints are loaded first, then symbols, watches, and
debug information. Now when you load symbols, you can lose the
breakpoints you just loaded, as symbols can create completely new
segments. Also files found near your program can replace these
definitions again.

To try a new configuration without clearing your settings, you can run the
debugger with a separate settings folder. For example, on Linux:

MT_SETTINGS_DIR="$HOME/retro-test" ./retrodebugger

Use a new folder and do not use -pass in this case. To have your previous
settings back, just start the debugger normally.


* Debugging files

In Code menu there are separate submenus for each machine. For example,
for NES you will find NES Labels, NES Watches, and NES Breakpoints. If
you have two emulators running, you can have a different label for the
same address in each of them.

Export labels, watches, and breakpoints separately. Load the labels
first, THEN the watches and breakpoints. Why in this order? Loading
new labels can remove the watches and breakpoints. Also if you moved
a variable when assembling your code, a watch connected to that label
can move with it. If the label is not found, the saved address will
be used.

You can also keep symbols in settings, see Code/Keep symbols.


* Code labels (symbols)

You can give addresses names in disassembly without loading source code.
For example, on C64 select Code/C64 Labels/Import labels.
For text labels you can also use -symbols <file>.

VICE code labels file format example (demo.vs):

al C:1000 .entry
al C:d019 .vic2_int_reg

C: identifies computer memory. The leading dot is skipped, so the displayed
names are entry and vic2_int_reg. Do not use drive-prefixed records as a
way to import 1541 labels through this text reader.

64tass labels file format example (demo.txt):

entry = $1000
vic2_int_reg = $D019

Use the spacing shown. A $ value is hexadecimal; an unprefixed assignment
value is decimal. Only one displayed label is retained at an address.

When loading demo.prg, the debugger can also load the symbols file
automatically from the same folder. The same works with demo.xex on
Atari. First demo.labels is checked and then, if not found, demo.vs.
There are actually two formats with *.labels extension! The automatic
loader expects text whereas Export labels saves Hjson. Thus it is
best to use *.vs for text labels and load the exported *.labels file
with Import labels from the menu.

After the labels, the debugger looks for demo.watch and then demo.dbg.
Note that demo.dbg can replace the labels and watches you just loaded.
For NES, use Import labels. The .nes loader doesn't look for companion
files.


* Watches file

You can also load watches from a text file, e.g., demo.watch:

counter = $2000
vic2_int_reg = $D019

Load it with -watch demo.watch or put it in the same folder as demo.prg
or demo.xex. Note the difference between *.watch and *.watches. The
latter is what you get with Export watches:

{
  "Version": "1",
  "Segments": [{
    "Name": "Default",
    "Watches": [
      {"Address": "2000", "Label": "counter", "Format": "hex8"}
    ]
  }]
}

Use Import watches for this file. This will clear the watches in the
current segment first. Address is a hexadecimal string without $. Label
is optional. Remove Label for an address-only watch.

Saved numeric Format names include hex8, hex16le, hex16be, hex32le,
hex32be, and bin. Decimal formats use udec or sdec, e.g., udec8 or sdec16le.
Export watches saves the watches without their values and array counts.


* Breakpoints file

If you select Export breakpoints in Code menu, you will get an Hjson
file, for example:

{
  "Version": "1",
  "Segments": [{
    "Name": "Default",
    "Breakpoints": [{
      "Type": "CpuPC",
      "Items": [{"IsActive": true, "Addr": 4096, "Actions": 2, "Data": 0}]
    }]
  }]
}

Here Addr is decimal 4096, i.e. $1000 and Actions 2 means stop. You
can load this file again with Import breakpoints, not -breakpoints.
Note that importing clears current segment's breakpoints first.

You can also generate a text file directly from your assembler, for
example using Kick Assembler user defined files. Load this one with
-breakpoints <file>. Possible entries are (one per line):

break 3FFF
	Stop when the PC reaches hexadecimal $3FFF
breakmem D018 <= FF
	Stop on a memory write to $D018 when the written byte is at most
	$FF. This example catches any byte written there.

Commands are case-insensitive. Addresses and byte values are hexadecimal.
Start commands at the left margin and use spaces as shown. A line
beginning with # is a comment. Memory comparisons are ==, !=, <, <=,
>, and >=.

Additional commands for C64:

breakraster 40
	On C64, stop at raster line $40, decimal 64
breakvic
	Enable stopping on a VIC interrupt
breakcia
	Enable stopping on a CIA interrupt
breaknmi
	Enable stopping on NMI
setbkg 1000 06
	When PC reaches $1000, set border/background colour to $06
	($D020/$D021) without stopping the code

You can combine setbkg and break at the same PC if you also want to
stop there.

For example, to see how much raster time your music routine takes each
frame, instead of putting INC $D020 and DEC $D020 into your code, you
can put two setbkg lines in a file. If the routine starts at $1000
and ends with RTS at $10F3:

setbkg 1000 01
setbkg 10F3 00

With I/O switched on and the routine running in the visible border you
should now see a white stripe on black, and you did not have to reassemble
anything. Note that if your routine also changes the colours, you may get
quite interesting results :)


* KickAss debug symbols

Integration with Kick Assembler was done with Mads Nielsen
(Slammer/Camelot) based on Stein Pedersen's idea.

Load the program and the XML .dbg file from the same assembly. Use
Import labels to load the .dbg file or -debuginfo <file> on the
command line. A cc65 .dbg file is not the same format.

Open C64 Source code, Atari Assembler source, or NES Assembler source
together with Disassembly. On C64 and Atari you can also press
Ctrl+Shift+F3. Move cursor in disassembly and the source will scroll
to the respective line if there is debug information for it.

Here is the basic format. Note that in this example there are two
different pieces of code assembled to the same address:

<C64debugger version="1.0">
  <Sources values="INDEX,FILE">
    0,/home/coder/demo.asm
  </Sources>
  <Segment name="BANK1" values="START,END,FILE_IDX,LINE1,COL1,LINE2,COL2">
    <Block name="Program">
      $1000,$1002,0,16,9,16,11
    </Block>
  </Segment>
  <Segment name="BANK2" values="START,END,FILE_IDX,LINE1,COL1,LINE2,COL2">
    <Block name="Program">
      $1000,$1000,0,28,3,28,5
      $1003,$1004,0,35,3,35,5
    </Block>
  </Segment>
  <Labels values="SEGMENT,ADDRESS,NAME">
    BANK1,$1000,entry
    BANK2,$1003,update
  </Labels>
  <Watchpoints values="SEGMENT,ADDRESS,COUNT,FORMAT">
    BANK1,$2000,2,hex8
    BANK2,$3000,1,text
  </Watchpoints>
  <Breakpoints values="SEGMENT,ADDRESS,ARGUMENT">
    BANK1,$1000,nmi
    BANK2,$1003,
  </Breakpoints>
</C64debugger>

Everything is inside a <C64debugger> tag. Keep version first as shown.
In <Sources> you have all source files and their indexes. Put the actual
path of your source file instead of /home/coder/demo.asm.

There can be several <Segment> tags, one for each segment. Inside are
<Block> tags with the actual debug data. For example, the first line in
block Program in BANK1 means that code from $1000 to $1002 belongs to
file 0, line 16 column 9 to line 16 column 11.

<Labels> gives the segment name, address, and label text.

<Watchpoints> adds entries to the watch list. The segment and address alone,
e.g., BANK1,$2000, give you one hex8 value. The optional third field is the
count (default 1) and the fourth is the format:

hex8, hex16, hex32                  h or h8, h16, h32
signed8, signed16, signed32         s8, s16, s32
unsigned8, unsigned16, unsigned32   u8, u16, u32
text

The short forms on the right are for the XML file. At present, Watches displays
only one numeric value per address and leaves text values blank.

<Breakpoints> contains one line for each breakpoint. First argument is
segment, second is address, and third is what you put in .break in your
source. If empty, you will have a normal PC breakpoint. On C64 for nmi,
cia, or vic, an address is not needed but you still have to give it.

So which source line do you see when the PC is at $1000? That depends on the
selected segment. On the C64, for example, select BANK1 in Code/C64 Segments to
see line 16 or BANK2 to see line 28. The source view shows the segment at the
top and the block name below it.

Ctrl+; and Ctrl+' select the next and previous segments. Switching segments
changes the symbols, source, and breakpoints, not the hardware bank in
your program.

Note that source code itself is not in the .dbg file; thus, if you
assemble on one computer and debug on another, make sure the source
files are available at the paths given in Sources.


* Champ-6502 profiler for C64

Retro Debugger can record which instructions the C64 executes and, optionally,
the VIC timings. The profile doesn't include your labels, watches, or screen.
Champ uses this file to make an HTML report showing which routines take most CPU
time. You need Ruby and, for the graphs, Graphviz.

Starting the profiler overwrites the output file. Go to Settings/C64/Profiler
and select Set Profiler file (*.pd). For VIC timings, also select Perform VIC
profiling. Press Ctrl+Shift+I just before the part you want to profile and again
to stop. Keep it short as these files grow very quickly.

Use the C64 version of Champ from tools/c64d-champ in Retro Debugger
sources. For example, run the following from a new empty folder:

ruby /path/to/tools/c64d-champ/c64d-champ.rb /path/to/run.pd

Open report.html with your browser. Keep report-files folder together
with report.html. Note that Champ removes an existing report-files folder
and replaces report.html in current directory!

The report log file consists of these types of events:

cpu <clock> <frame> <old PC> <A> <X> <Y> <PC> <SP> <flags> <profile cycles> <raster line> <raster cycle> <bad line>
	Instruction record with CPU state and raster position
vic <clock> <frame> <raster line> <raster cycle> <bad line> <sprite DMA> <raster IRQ line>
	Additional VIC timing record when VIC profiling is enabled
jsr 0x<address> <cycles>
	Subroutine call target and accumulated profile cycle count
rts <cycles>
	Return event and accumulated profile cycle count
cycles <cycles>
	Progress marker for the accumulated profile cycle count


* JukeBox playlist and automated tests on C64

The idea is that you can write a JSON file in which actions and settings
for the JukeBox are set. Examples of usage include:
- simply playing C64 demos from a playlist, with fade out/fade in
  transitions, good for the big screen!
- switch warp on, load demo, switch warp off, automatically press Space
  on the note, and dump memory later on
- load a game, automatically move joystick, take screenshots, etc.

Save the file with a .c64jukebox extension and open it with File/Open.
Loading starts the playlist. Save your current work first, as entries can
reset the machine and replace its media. Use absolute paths. In JSON,
Windows backslashes must be doubled, or you can use forward slashes.
Field names and string options are case-sensitive.

For example, if you would like to press SPACE on C64 every 5 seconds,
you can do it like this:

{
  "FastBootPatch": false,
  "FadeAudioVolume": false,
  "Playlist": [
    {
      "Name": "Keyboard test",
      "ResetMode": "none",
      "WaitTime": 5,
      "Actions": [
        {"DoAfterDelay": 1, "KeyDown": " "},
        {"DoAfterDelay": 0.1, "KeyUp": " "}
      ]
    }
  ]
}

Note that DoAfterDelay is counted from the previous action, so in this
example after 1 second SPACE will be pressed and after another 0.1 second
it will be released. Use separate actions for KeyDown and KeyUp.

All timings are given in seconds. Actions are synchronised to VIC frames
(50 per second for PAL, 60 for NTSC), one action per frame at most. If
you switch on warp, the JukeBox will run faster as well. If you pause
emulation, the JukeBox will also stop. Leave enough time for loading as
the JukeBox has no idea if your demo has already loaded or not.
DelayAfterReset is a delay in real time after hard or soft reset.

Global settings:

FastBootPatch=true/false
	Enable or disable the fast boot KERNAL patch

DelayAfterReset=number
	Default reset delay before loading; an entry can override it

ShowLoadAddress=true/false
	Show load address information when loading

FadeAudioVolume=true/false
	Change audio volume along with the picture fades

ShowPopup=true/false
	Display the entry's Name during the transition

PopupFadeTime=number
	Duration of the popup fade in and fade out

PopupVisibleTime=number
	How long the popup stays visible. Use positive popup times.

Playlist=[]
	Array of entries, played in order. Include at least one entry.

SetLayout is not applied; select the wanted layout yourself.

Entry settings:

Name=string
	Text for the popup

FilePath=string
	File to load: PRG, D64, G64, CRT, REU, SNAP, or VSF. Leave it out
	for actions on the current machine, as in the example. SID files
	do not have a playlist loader.

ResetMode="hard"/"soft"/"none"
	Always give reset mode, use "none" for no reset. Note that
	autostart itself can also reset the machine.

AutoRun=true/false
	Autostart a loaded PRG or a program from a disk image. False loads
	the PRG or inserts the disk without requesting that autostart.

RunFile=integer
	Program number on the disk when AutoRun is true; 1 selects the
	first PRG. Set it explicitly for disk entries.

WaitTime=number
	Time from entry start until its fade out or next entry. Supply a
	positive value; omitting it does not mean wait forever.

DelayAfterReset=number
	Override the global reset delay for this entry

FadeInTime=number
	Fade the C64 Screen in from black at entry start

FadeOutTime=number
	Fade to black after WaitTime, then advance to the next entry

Actions=[]
	Array of actions for this entry, performed in order

To load a demo in the above example, add these two lines after Name:

      "FilePath": "C:/demos/demo.prg",
      "AutoRun": true,

Change the file name and set WaitTime accordingly. This time includes
loading and fade in, fade out will follow. Do not forget to release any
pressed keys before WaitTime expires.

Action options:

DoAfterDelay=number
	Delay before this action. Give each action an explicit delay.

KeyDown=string
	Press and hold one ASCII key, for example " " for SPACE

KeyUp=string
	Release the matching key. There is no automatic short key press.

KeyDownCode=integer
KeyUpCode=integer
	Press or release a numeric host key code. For example, 13 is RETURN and
	32 is SPACE. Character keys go through the C64 keyboard mapping. For
	special keys, see src/Engine/Core/SYS_KeyCodes.h in the
	MTEngineSDL sources.

Joystick1Down=string
Joystick1Up=string
Joystick2Down=string
Joystick2Up=string
	Hold or release a joystick control. Use fire/f, up/n/north, and
	down/s/south. Use west or w for left and east or e for right. A bug
	reverses the words left and right on both ports.
	For a diagonal, hold two directions with separate Down actions, then
	release each with its own Up action. A diagonal name can press fire
	instead. The reader doesn't recognise ne or northeast.

WarpMode=true/false
	Switch warp on or off. Remember to switch it off again.

DumpC64Memory=string
DumpDiskMemory=string
	Save a 64 KB C64 or 1541 memory dump to the supplied path. The
	current direct-RAM versus mapped-memory selection affects it.

DetachCartridge=true
	Remove the cartridge. The presence of this option triggers it;
	false does not cancel the action.

SaveScreenshot=string
	Save the C64 picture as PNG, e.g., "C:/captures/demo.png". This uses
	the VIC Editor export and can also write display/sprite pictures.

ExportScreen=string
	Export through VIC Editor, using a base path without extension.
	Bitmap mode selects .kla or .art, with sprite data also exported.
	Text-mode .raw export is unreliable here; use a PNG or memory dump
	instead. Use a new base name for each capture.

Shutdown=true
	Quit Retro Debugger. Like DetachCartridge, false still triggers
	it; omit the operation entirely when you do not want it.

The playlist is looped, so remember that dumps and screenshots can be
overwritten on the next pass. To finish, restart Retro Debugger without
the playlist. Resetting C64 will not remove the playlist.


* Integration via MCP and WebSockets

You can connect your editor, script, or AI assistant to Retro Debugger
using MCP (Model Context Protocol). Have your MCP client start Retro
Debugger with one of the following parameters:

--mcp-server
	Start debugger with GUI and MCP server on stdin/stdout
--mcp-headless
	The same without GUI
--mcp-live
	Connect to already running Retro Debugger

Want the client to look at a program you already have running? Use --mcp-live.
With --mcp-server, you would get a new session instead. On the C64, for example,
you might just see READY! Switch on Settings/Emulation/WebSockets debugger
server in the running debugger and let the client start a second copy with
these parameters:

--mcp-live --host 127.0.0.1 --port 3563 --path /stream

This copy will only pass commands and replies between your client and
the running debugger. 3563 is the default port; if you changed it in
settings, use the same number here.

Your MCP client will ask the debugger for the current list of tools.
The platform names are c64, atari800, and nes. Not all machines support
all the commands. If you get an empty list of tools on startup, try
again after initialisation. For example, to see the beginning of C64
screen memory, you can use:

retro_list_platforms {}
retro_machine_state {"platform":"c64"}
retro_cpu_status {"platform":"c64"}
retro_memory_read {"platform":"c64","address":1024,"length":16,"memorySpace":"ram"}

These are names and arguments for the MCP client, not Monitor commands.
Check that c64 is listed by the first one. The last one will read 16
bytes at $0400 and return them encoded in Base64. Note that a machine
can be running but paused, see isPaused in retro_machine_state. Also
when loading files, give paths as seen by the debugger, not the client.

For a list of the tools and what they do, see Appendix: MCP commands.

You can of course use WebSockets directly, without MCP. Connect to
ws://127.0.0.1:3563/stream and send:

{"fn":"server/endpoints","token":"list-1","params":{}}

You will get the list of available functions. The reply contains status
and the same token you sent, here list-1. Note that you should accept
binary WebSocket messages also for JSON replies. When there is additional
binary data, it follows the JSON header separated by one zero byte.

To see the communication, switch on Settings/Emulation/Show WS Log.
Please use this only on a trusted network and restrict access to the
port. There is no password or encryption and the server listens also
outside localhost. The ordinary MCP server starts the WebSocket server
as well. To disconnect, just close the client; retro_shutdown will quit
the debugger too!


* Known bugs

Atari and NES don't support Step One Cycle. Use F10 to step through
instructions. On NES, CYCLE counts instructions, not CPU cycles.

NES PPU Patterns, PPU Attributes, and PPU Oam show the NES screen instead
of the respective data. You can see attribute bytes in Nametables Memory.

When loading a snapshot, the machine can stay paused even if you cancelled
the file dialogue box. Press F11 to continue.

The old -layout option does not select a workspace. Also the datasette
Record shortcut (Ctrl+Alt+Shift+Y) does not start recording.


* Thanks for testing and ideas

Euan Gamble
Robert Troughton
Jesper Rune Larsen
Steve West
Lukhash
Markus Dano Burgstaller
Brush/Elysium
Alex Goldblat
Cescom
Artix
Isildur/Samar
Dkt/Samar
Mojzesh/Samar
Pajero/MadTeam^Samar
Tebe
Linus Nielsen Boogaloo/Horizon
zero211
Mr.Mouse/XeNTaX/Genesis Project
Yugorin/Samar - donated the certificate for signing the Windows version
Scan/House
Dr.J/Delysid
Mr Wegi/Elysium - valuable suggestions and cartridge knowledge
ElfKaa/Avatar
Don Kichote/Samar
Ruben Aparicio
64 bites
Stein Pedersen
Mads Nielsen (Slammer/Camelot)
Roy C Riggs (furroy)


* Beer Donation

If you like Retro Debugger and would like to send a few beers for further
development, you can use this link:
https://tinyurl.com/C64Debugger-PayPal

Or send me some Bitcoins using this address: 1G3ZRT7j27QycHnkoo176t9j5a2J49fsXc

Donations will help me in development, thanks!


* Facebook page

Join Retro Debugger Facebook page here:
https://tinyurl.com/RetroDebugger-Facebook


* Contact

If you have ideas or found a bug:
https://github.com/slajerek/RetroDebugger/issues

Please mention which version, operating system, and emulated machine you
are using. If the problem occurs when loading a PRG, include also how
you loaded it, reset settings, PAL/NTSC, and how to reproduce the problem.


*
* License
*

C64 Debugger is (C) Marcin Skoczylas, aka Slajerek/Samar.

  This program is free software; you can redistribute it and/or
  modify it under the terms of the GNU General Public License as
  published by the Free Software Foundation; either version 2 of the
  License, or (at your option) any later version.

  This program is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with this program; if not, write to the Free Software
  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA
  02111-1307  USA

The ROM files are Copyright (C) by Commodore Business Machines.


*
* Acknowledgements
*

Retro Debugger is based on MTEngineSDL, SDL3, and Dear ImGui.

MTEngineSDL: https://github.com/slajerek/MTEngineSDL
SDL3: https://github.com/libsdl-org/SDL
ImGui: https://github.com/ocornut/imgui

Thanks to the authors of the emulators:

VICE: https://sourceforge.net/projects/vice-emu/
Atari800: https://atari800.github.io/
NestopiaUE: http://0ldsk00l.ca/nestopia/

GoatTracker 2 is (C) Lasse Öörni and GoatTracker 2 team.
ASAP library is (C) Piotr Fusik et al.

The following component notices and credits are from the original manual.

Portions of this Software may utilize the following copyrighted material,
the use of which is hereby acknowledged:


* VICE License

 VICE, the Versatile Commodore Emulator

    Copyright C 1998-2008 Andreas Boose
    Copyright C 1998-2008 Dag Lem
    Copyright C 1998-2008 Tibor Biczo
    Copyright C 1999-2008 Andreas Matthies
    Copyright C 1999-2008 Martin Pottendorfer
    Copyright C 2000-2008 Spiro Trikaliotis
    Copyright C 2005-2008 Marco van den Heuvel
    Copyright C 2006-2008 Christian Vogelgsang
    Copyright C 2007-2008 Fabrizio Gennari
    Copyright C 1999-2007 Andreas Dehmel
    Copyright C 2003-2005 David Hansel
    Copyright C 2000-2004 Markus Brenner

    Copyright C 1999-2004 Thomas Bretz
    Copyright C 1997-2001 Daniel Sladic
    Copyright C 1996-1999 Ettore Perazzoli
    Copyright C 1996-1999 André Fachat
    Copyright C 1993-1994, 1997-1999 Teemu Rantanen
    Copyright C 1993-1996 Jouko Valta
    Copyright C 1993-1994 Jarkko Sonninen

	Copyright C 1999-2017 Martin Pottendorfer
	Copyright C 2007-2017 Fabrizio Gennari
	Copyright C 2009-2017 Groepaz
	Copyright C 2010-2017 Olaf Seibert
	Copyright C 2011-2017 Marcus Sutton
	Copyright C 2011-2017 Kajtar Zsolt
	Copyright C 2016-2017 AreaScout
	Copyright C 2016-2017 Bas Wassink


  This program is free software; you can redistribute it and/or
  modify it under the terms of the GNU General Public License as
  published by the Free Software Foundation; either version 2 of the
  License, or (at your option) any later version.

  This program is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with this program; if not, write to the Free Software
  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA
  02111-1307  USA

* Commodore ROMs

The ROM files embedded in the source code are Copyright C by Commodore
 Business Machines.

* Atari800 emulator license is GPL, full credits at
https://github.com/atari800/atari800/blob/master/DOC/CREDITS

Credits below:

Atari800 emulator version 4.2.0

Current active members of the Atari800 development team:
--------------------------------------------------------

Petr Stehlik        (maintainer)
Perry McFarlane     (core developer)
Piotr Fusik         (core developer)
Tomasz Krasuski     (core developer)
Mark Grebe          (Mac OSX)
Kostas Nakos        (Windows CE, Android)
James Wilkinson     (DOS, BeOS, Win32)
Christian Groessler (Sega Dreamcast)
Andrey Dj           (Raspberry Pi)
Miro Kropacek       (Atari Falcon)

* NestopiaUE emulator engine license is GPL, credits below:

Nestopia is Copyright (C) 2003-2008 by Martin Freij.
NES is either a trademark or registered trademark of Nintendo of America Inc.
Famicom is either a trademark or registered trademark of Nintendo Co., LTD.
All other trademarks are property of their respective owners.
Nestopia is not affiliated with or endorsed by any of the companies mentioned.

Authors: [yang], Alexander Roshal, Andrea Mazzoleni, Bootgod, Brad Taylor,
CaH4e3, Chris Covell, Christophe Thibault, Derek Liauw Kie Fa, Enri, FireBug,
Gilles Vollant, Goroh, hap, Hellsbane, Igor Pavlov, Jean-loup Gailly,
Jeremy Chadwick, John West, Kevin Horton, Ki, Loopy, MAME dev. team,
Marat Fayzullin, Mark Adler, Mark Knibbs, Marko Mäkelä, Matthew Conte,
Maxim Stepin, NewRisingSun, Norix, Pongbashi, Quietust, Richard Hoelscher,
Shay Green (aka blargg), The Mad Dumper, Xodnizel


* Libraries

libjpeg
	is a free software library written for JPEG image compression.
libjson
	Copyright 2010 Jonathan Wallace. All rights reserved.
libpng version 1.5.2
	March 31, 2011 Copyright (c) 1998-2011 Glenn Randers-Pehrson
	(Version 0.96 Copyright (c) 1996, 1997 Andreas Dilger)
	(Version 0.88 Copyright (c) 1995, 1996 Guy Eric Schalnat, Group 42, Inc.)
LodePNG
	version 20140801 Copyright (c) 2005-2014 Lode Vandevenne
minizip
	Version 1.01e, February 12th, 2005 Copyright (C) 1998-2005 Gilles Vollant
mtrand
	// Coded by Takuji Nishimura and Makoto Matsumoto.
	// Ported to C++ by Jasper Bedaux 2003/1/1 (see
	http://www.bedaux.net/mtrand/).
	// The generators returning floating point numbers are based on
	// a version by Isaku Wada, 2002/01/09
	//
	// Copyright (C) 1997 - 2002, Makoto Matsumoto and Takuji Nishimura,
	// All rights reserved.
utf8
	Copyright 2006 Nemanja Trifunovic
zlib
	Copyright (C) 1995-2006, 2010 Mark Adler
portaudio
	Copyright (c) 1999-2002 Ross Bencina and Phil Burk
pthread-win32
	https://www.sourceware.org/pthreads-win32/
mman-32
	https://github.com/witwall/mman-win32
libclipboard
	Copyright (c) 2016 Jeremy Tan
	https://github.com/jtanx/libclipboard
md5
	Copyright (C) 1999 Aladdin Enterprises.  All rights reserved.
	This code has been derived by Michael Schwendt <mschwendt@yahoo.com>
	from original work by L. Peter Deutsch <ghost@aladdin.com>
pugixml
	Light-weight, simple and fast XML parser for C++ with XPath support
	https://pugixml.org
psid64
	Create a C64 executable from a PSID file
    Copyright (C) 2001-2003  Roland Hermans <rolandh@users.sourceforge.net>
	PSID64 contains the following contributed or derived work. In the order
	they
	first supplied contributions or code was derived from their work:
    Dag Lem           - PSID driver reference implementation
    Simon White       - SidUtils library
    Michael Schwendt  - SidTune library
    LaLa              - STILView library
    Magnus Lind       - Exomizer compressor
Champ 65c02 Profiler
	A 6502/65C02 emulator / profiler that enables you to really get to know
	your APPLE ][ HiRes Graphics Mode Demo.
	(C) Micha Specht. https://github.com/specht/champ
Native File Dialog
	Copyright (C) 2014-2019 Frogtoss Games, Inc. File LICENSE covers all
	files in this repo.
	Native File Dialog by Michael Labbe mike@frogtoss.com
	Tomasz Konojacki for microutf8
	Denis Kolodin for mingw support.
	Tom Mason for Zenity support.
resampler
	resampler.cpp, Separable filtering image rescaler v2.2, public domain,
	Rich Geldreich - richgel99@gmail.com
circlebuf.h
	Copyright (c) 2013 Hugh Bailey <obs.jim@gmail.com>


*
* Change log
*

v1.0.1 (unstable)
Added: MCP server and bridge to a running Retro Debugger
Added: USBSID-Pico support
Added: -segment command line option to select symbols segment
Changed: Updated C64 and 1541 emulation to VICE 3.10 code
Changed: Remote debugging via WebSockets

For more details, see docs/CHANGELOG.md and docs/release-notes.txt in
the Retro Debugger sources.

The entries below are from docs/README-C64-65XE-NES-Debugger.txt. Some
shortcuts and menu names have since changed.

v0.64.58.6 (2021/05/29) maintenance release
Changed: Data watch view shows more characters of the variable name (requested
         by multiple people)
Added: Option to set markers speed to 0 (requested by Jens Björnhager)
Added: Support for MagicDesk 1MB cartridge (from Vice 3.5)
Bug fixed: Adding a breakpoint by clicking on disassemble did not work sometimes
           (thanks to Markus Dano Burgstaller)
Bug fixed: Adding a NES cartridge did not clean up timeline snapshots
Bug fixed: Dumping memory markers to a file crashed the debugger
Bug fixed: Koala export has now more compatible address $6000 instead of $2000
           (thanks to Isildur)


v0.64.58.4 (2021/02/22), a celebration of my birthday
Added: Possibility to rewind emulation to state when memory was last written by
       Alt+Ctrl+click on value in memory dump/memory map view, or last read by
       Alt+Ctrl+Shift+click
Added: You can click a few pixels above bottom Timeline to make it sticky and
       always visible, click again to hide it
Bug Fixed C64: -autorundisk command line option was not working properly, thanks
               to Franck Gotthold
Added NES: New layouts, emulation rewind, back-stepping code, Nametables view,
           PPU state, APU and piano view, etc.


v0.64.58.2 (2020/12/24) X-mas release!
Added C64: Key shortcut to insert next disk from current folder (Ctrl+Alt+8)
Added C64: Bitmaps, screens, charsets and sprites sheet in All Graphics layout
           at Ctrl+Shift+F7 (thanks to Digger/Elysium for the idea)
Added C64: SIDs layout with piano keyboard at Ctrl+Shift+F8 (thanks to me and
           Alex Goldblat for the idea and pushing this forward)
Added C64: C64/Drive Memory debugger layout at Ctrl+Shift+F9 (thanks to
           Brush/Elysium for the idea)
Added C64: Setting to skip drawing of VIC sprites (thanks to Isildur/Samar for
           the idea)
Added C64: Show raster breakpoints and VIC IRQs as lines in VIC Display (shown
           using BADLINES switch)
Added C64: Drag-drop of *.REU files on debugger window
Added: New command line option -fullscreen (requested by Gary Metheringham)
Added: M command (print memory) and tweaks for D command in monitor, Enter key
       continues memory and disassemble
Added: Setting to select decimal or hex representation of raster and sprite
       positions (default is hex now)
Added: Setting to restart audio engine on emulation reset, needed when selected
       audio out device changes its properties (thanks to Brush/Elysium for the
       hint)
Bug fixed: Backwards stepping (Alt+F10) was not pausing code when it was running
Bug fixed: Rewinding to not available frame (f.e. negative time) using keyboard
           caused video refresh to be blocked (thanks to Alex Goldblat)
Bug fixed: Mouse scroll and multitouch zoom on a raster/zoomed C64 screen
           (Ctrl+Shift+F1, Ctrl+Shift+F2) was not receiving zoom events
Bug fixed: When C64 emulation speed was below 100% then C64 Debugger crashed on
           startup (thanks to Steve West)
Bug fixed Linux: Open/Save file NFD library was crashing in new GTK3, replaced
                 default method to use Zenity instead (thanks to Compyx for help)
Changed: Updated *.dbg parser to reflect new KickAss label format (thanks to
         Yugorin/Samar for checking this)
Changed: Performance tweaks for images re-binding mechanism
Added Windows: Remember window position and size
Added macOS: Automatic update of audio out routing on change device event when
             'Default' audio out device is selected
Added macOS: Big Sur support, thanks to Steve West and Brush/Elysium for
             extensive testing
Added NES: NestopiaUE v1.50 integrated, new views added, NES Debugger first
           alpha release!


v0.64.58 (2020/2/22), a celebration of my birthday
Bug fixed: Some edge cases for timeline and code-backstepping fixed
Bug fixed: Ctrl+G (go to address) was not working in Disassemble view
Bug fixed: Memory hunt command in monitor was not finding values when
           end address was near end of memory (thanks to Shallan)
Bug fixed Atari: Joystick up was not properly emulated sometimes
                 (thanks to Pajero/MadTeam^Samar)
Bug fixed Atari: Some keyboard shortcuts were crashing
                 (thanks to Pajero/MadTeam^Samar)
Bug fixed Atari: Changing CPU registers was not reflected when code
                 was paused (thanks to Pajero/MadTeam^Samar)
Bug fixed MacOS: Sometimes C64 65XE Debugger window was not visible
                 when started for the first time (thanks to Yosi and Stephen)
Added: Scroll disassemble to address that read memory value
              by Ctrl+Shift+Click (written by Ctrl+Click)
Added: Version can be checked using --version command line option.
       Console output works also on Windows (requested by Marco)
Added: Scroll monitor console content with mouse scroll
Added: Hunt-continue, a HC command in monitor that searches of addresses which
       contain values that were also found in previous hunt command
Added Atari: Atari800 emulator code base upgraded to version 4.2.0
Added Atari: Timeline and code back-stepping
Added Atari: Source code debugging symbols and watches
Added Atari: PIA and GTIA registers related to joystick
Added Atari: New layouts available
Added Atari: Passing command line to running instance and options
             to load XEX and ATR
Added C64: Switch to use VICE monitor in Settings
           (requested by Bacchus/Fairlight)
Added Windows: Possibility to set process priority and boosting (Settings/UI)

And a lot other	fixes and tweaks for the Atari XL/XE debugger!


v0.64.56.8 (2019/12/24) X-mas release!
Bug fixed: Changing layout was also changing VIC Display's layout border mode
Bug fixed: Crash when adding PC breakpoint in Layout #4
Bug fixed: Passing empty breakpoints.txt file was hanging the debugger
           (thanks to Erol Tahirovic)
Bug fixed: Use of Keyboard as joystick settings are now properly stored and
           restored (thanks to Ollie and Roy C Riggs)
Added: Drag'n'drop of g64 files (requested by Bacchus/Fairlight)
Added: Show colour hex code in VIC State view (requested by Bacchus/Fairlight)
Added: Memory hunt (H) command also accepts 16-bit values, so H 1000 2000 D418
       is searching now also for existence of 18 D4 pair
       (requested by Alex Goldblat)
Added: Layout that shows all bitmaps in the memory at once (Ctrl+Shift+F7)
       (requested by Digger/Elysium)
Added: Snapshots Recorder! Rewind emulation backwards as well forward.
       When timeline is active you can access it by hovering mouse near bottom
       of the debugger window and scrubbing by clicking and moving a red box.
Added Linux: Full screen mode on Linux, activate using Alt+Enter.
             (thanks to szczm_/Samar code snippets)
Added MacOS: Window size and position are properly restored after app restart
             (thanks to Mojzesh/Arise for reporting)
Added MacOS and Linux: Integration via standard fifo named pipe, check specs
             how to interact remotely with the C64 Debugger (good for UI/IDEs!)


v0.64.56.6 (2019/05/17), released at Moonshine Dragons demo party
Bug Fixed: Changing SID register was not reflected when CPU emulation
           was paused in some SID emulation engines
Bug Fixed: Detach everything was not detaching cartridge
Bug Fixed: 1541 Drive memory map was showing pixels based on C64 memory map
Bug Fixed: Disassemble command in monitor console was sometimes not adding
           a new line character (thanks to Alex Goldblat)
Added: REU settings menu and REU registers view in Ctrl+F5
Added: Timestamp, frame number and cycle number counters shown in in Ctrl+F5
       (zero by Shift+Backspace)
Added: Frame number, cycle number, raster line, raster cycle and a fetch line
       ("bad line") state added to profiler log. Note, the event name has
       been changed from 'log' to 'cpu'
Added: Settings switch to also do VIC profiling (event 'vic')
Added: Keyboard shortcut to switch auto load reset and jump modes
Added: Some more Debugger API functionalities and a dummy plugin example


v0.64.56.4 (2019/02/22), a celebration of my 40th birthday
                         and 3 years duration of the project! Cheers!
Added: Sprite view in VIC Editor also shows sprite pointer value (requested by
       Dr.J)
Added: You can zoom in and out using mouse wheel within zoomed screen view
Added: You can set C64 screen texture supersampling factor in Settings
Added: Opening SID tunes: conversion is done using psid64 by Roland Hermans! You
       can now drag & drop SID tune onto debugger's window and it will be
       played. You can also just load the SID into RAM. Select preferred
       behavior in Settings.
Added: Simple debugger emulation API to create own plugins for code proof of
       concepts (early draft)
Added: Champ 6502 profiler integration (early draft, , thanks to Brush/Elysium
       for the idea)
Added: NestopiaUE emulator engine aka NES Debugger (early draft)
Bug Fixed: Comparing commands in monitor was not properly matching command names
           that overlap
Bug Fixed: Memory dump to file was not properly reading values of address $00
           and $01 (thanks to Bacchus/Fairlight)
Bug Fixed: Detach tape was not saving settings and tape was always reattached
           again after restart (thanks to Bacchus/Fairlight)
Bug Fixed: Saving on d64 disk was not flushing data on quit, now a periodic
           check is performed that flushes data (thanks to Isildur/Samar)
Bug Fixed Linux: When system open/file dialogs were not used and folder was not
                 existing a fatal error was thrown (thanks to Tetsuo/Samar)
Bug Fixed MacOS: Sometimes a mixture of CMD key and other key does not send KeyUp
                 event to the application in MacOS, workaround applied


v0.64.56.2 (2018/12/24), X-Mas maintenance release
Added: You can right-click on a C64 Screen in any layout to change display mode:
       screen, zoomed raster, VIC Display
Added Atari: ANTIC/GTIA/PIA/POKEY states view, loading and saving snapshots
             (a8s), breakpoints screen and a proper binary release
Changed: Emulation is paused while saving snapshot (Ctrl+S)
Bug Fixed: Tabs in source files were displayed as "A" (thanks to Scan/House)
Bug Fixed: Breakpoint red markers in disassembly are now properly displayed when
           loaded from dbg symbols file (thanks to Scan/House)
Bug Fixed: Breakpoints in some Segments from dbg symbols file were set on by
           default (thanks to Scan/House)
Bug Fixed: NMI breakpoint is fixed (thanks to Scan/House)
Bug Fixed: Crash when editing $d418 register with selected ReSID-fp emulation
           engine
Bug Fixed: Adding a breakpoint on Breakpoints view did not set breakpoint switch
Bug Fixed: Empty breakpoints.txt file could cause crash (thanks to Yugorin/Samar)
Bug Fixed Windows: On some keyboards with AltGr (Polish, German, ...) the
                   Right-Alt sends also Left-Ctrl keypress events. A workaround
                   to skip bogus Left-Ctrl when Right-Alt is pressed was applied


v0.64.56 (the X Party 2018 release)
Added: PALette palette.
Added: CHARSET mode in VIC Display
Added: Joystick keys can be defined as regular keyboard shortcut keys
Added: New actions to JukeBox scripting: save screenshot, export screen to
       kla/art/raw, shutdown the C64 Debugger
Added: Edit values of registers in VIC/SID/CIA/VIA state views
Added: Quick disassemble mouse scroll with Shift pressed
Added: Copy (Ctrl+C) and Paste (Ctrl+V) assembly line as text in Disassembly view
Added: Copy (Ctrl+C) and Paste (Ctrl+V) value (or address with Shift pressed) in
       Memory Dump view
Added: Create new Picture in VIC Editor using Ctrl+N
Added: Export and import Charset in VIC Editor
Added: Export and import Sprite in VIC Editor
Added: New unrestricted image Reference layer in VIC Editor
Added: TAP/T64 load and Tape menu in Settings (thanks to Pontus Berg and Josefin
       Svensson for reminding me this!)
Added: Loading sources and debug info from new *.dbg file format. You can view
       diassembled code together with original source code in new Ctrl+Shift+F3
       view. Thanks to Mads Nielsen for his valuable suggestions on the
       integration of the debug info file format in his KickAssembler. Idea by
       Stein Pedersen.
Added: Atari 800/65XE emulator aka 65XE Debugger (early draft)
Added Linux: New compile Makefile by Kuba Skrzypnik, Eclipse is no more needed
             to compile sources!
Changed: Cycler layout (Ctrl+Shift+F2) now contains also memory dump
Changed: Ctrl+O starts a generic file dialog to open any supported file
Bug Fixed: Drive CPU status was not displayed in Monitor view when Drive device
           was selected (thanks to Javier Martin for bug report)
Bug Fixed: Markers are cleared automatically after PRG load (thanks to Alex
           Goldblat for bug report)
Bug Fixed: Zooming in memory map was sometimes blocked
Bug Fixed: Command line -help option now properly displays message box on
           Windows (thanks to Timsa Uotila for bug report)
Bug fixed: Painting on vertically-stretched multicolor sprite caused crash
           (thanks to Isildur/Samar for bug report)


v0.64.2

Bug fixed: VIC Sequencer state was displayed reversed
           (thanks to Mattias Weidhagen for bug reporting)
Bug fixed: Muting a channel in Stereo/Triple SID state view did not work correctly
Bug fixed: Automatic loading of *.watch file sometimes caused lock of the debugger
           (thanks to Yugorin/Samar for bug reporting)
Bug fixed: Automatic focus for C64 screen was not triggered
           (thanks to Isildur/Samar for bug reporting)
Bug fixed: Crash when ReSID emulation was selected and Run SID emulation
           option was set to No (thanks to Isildur/Samar for bug reporting)
Bug fixed: When PRG was selected from command line and disk was attached with
           autorun set then the file entry from D64 was started instead of PRG
           (thanks to Isildur/Samar for bug reporting)
Added: Saving VIC Display state with VCE file
       (thanks to Isildur/Samar for suggestion)


v0.64 (2017/12/24), X-Mas release!

Added: JukeBox playlist feature! Allows to play your favourite demos from
       playlist with transitions, run automated tests of your games and programs
       with keystrokes and joystick movements, run your productions in Warp mode
       and then do a memory dump after selected time... and more!
Added: BASIC-compatible auto run
Added: Setting CPU registers value in registers view
Added: Setting for Stereo and Triple SID, showing registers of additional SIDs in
       SID state view
Added: Switch off SID emulation in Settings
Added: Mute audio using Ctrl+T shortcut, also select switch mute mode between just
       muting the volume, or switching SID emulation off when muted, selectable in
       Settings (thanks to Mojzesh/Arise and Wegi/Elysium for the help and idea)
Added: Support of 64tass code labels
Added: Automatically load Vice code labels if file with *.labels extension is
       found near loaded PRG
Added: Watch selected memory locations (Ctrl+W), automatically load *.watch file
       with PRG. Simple for now, update soon!
Added: Change menus colour theme and disassembly colour theme, new menus colour
       themes by Mojzesh/Arise and Isildur/Samar
Added: Export sprite raw data with screen save
Added: Show multi-colour charset in Vic Editor
Added: Setting to adjust focus border width
Change: You can now save current screen using Ctrl+Shift+E keyboard shortcut in
        any view, not only Vic Editor
Change: Saving current screen to file also exports sprites data and charset data
Change: Shift+0 in Vic Editor sets both $D020 and $D021 colors
Bug fixed: On Windows it was not possible to enter opcodes in the disassembly pane
           due to keycodes mismatch (thanks to Scan/House for bug report)
Bug fixed: On MacOS accent keys that needed double keystroke on ISO keyboards
           were not recognised (thanks to Ruben Aparicio for bug report and
           great help with fixing)
Bug fixed: Importing key map from file caused corruption in key map editor
           (thanks to Ruben Aparicio for bug report)


v0.62 (2017/08/02), released at Riverwash demo party

Added: MIDI support, the usual -midi* command line flags work as they normally
       do in VICE itself. Thanks to David Hogans for help
Added: Select audio out device via command line (-soundout <"device name" |
       device number>)
Added: Quick workaround for Linux open/save file dialogs problems on broken GTK,
       you can select custom open/save file dialogs in Settings/UI
       (no UTF support yet, sorry!)
Bug fixed: Loading PRG while waiting after automatic Reset for previous PRG load
           caused Fatal Error
Bug fixed: Painting on vertically-stretched sprite caused crash

And other overall tweaks here and there.


v0.60 (2017/06/23), released at Silesia 8 demo party

See a promo video here: https://youtu.be/_s6s7qnXBx8

Added: Integrated Vice 3.1 emulation engine
Added: new VIC Display screen (Ctrl+Shift+F5) and VIC Display lite (Ctrl+Shift+F4)
Added: new VIC Editor screen (Ctrl+Shift+F6). Simple for now, more features on
       the way!
Added: show music notes in SID State view
Added: you can Ctrl+Click on Memory Dump or Memory Map view to scroll
       Disassembly to code address that stored that value
Added: you can follow code jumps and branches in Dissasembly view using
       Right-Arrow key, and move back with Left-Arrow key, when argument is a
       memory address then Data Dump view will be scrolled to that address
Added: colors are shown in VIC State, also you can lock (Left Click) or force
       (Right Click) these colors in previews
Added: show code cycles in some Disassembly views
Added: setting to completely stop SID emulation when in warp mode
Added: setting to select nearest or billinear interpolation mode for rendering of
       the C64 Screen in Settings
Added: setting to select VIC colors palette in Settings
Added: reset only disk drive by Ctrl+Alt+R
Added: zoomed full screen in Ctrl+Shift+F1
Added: save C64 screenshot and sprite bitmaps to PNG files by Ctrl+Shift+P
Added: key shortcut to browse and run PRG files from attached disk image (F7)
Added: key shortcut to auto run first PRG file from the attached disk image (F3)
Added: setting and command line option to auto load and run first PRG from
       inserted disk
Added: key shortcut to switch auto run from disk (Ctrl+Shift+A)
Added: setting and command line option to always jmp to loaded PRG address even if
       no Basic SYS is detected
Added: setting and command line option to un-pause debugging code when PRG is
       loaded
Added: setting to reset or hard reset C64 before starting PRG
Added: key shortcut to detach disk image (Ctrl+Shift+8), cartridge (Ctrl+Shift+0)
       and everyting (Ctrl+Shift+D)
Added: you can drag & drop file into C64 Debugger window on MacOS & Windows
Added: mouse cursor is hidden when window is full screen, and only C64 Screen is
       shown (in Ctrl+F1 view)
Change: default key mapping of OS '\' key changed to C64 key '='
Change: default VIC colors palette changed to colodore
Change: default SID model changed to 8580 FastSID
Change: in Disassembly view you can move cursor to current address -1 by [ key,
        and to address +1 by ] key
Change: Settings menu is now split into sub-menus
Bug fixed: processor status flags were not correctly updated for N and Z flags
           (thanks to Flavioweb/Aura^Hokuto Force for reporting)
Bug fixed: when loading PRG additional space in Basic SYS was not properly
           parsed giving wrong start address (thanks Yugorin/Samar for reporting)
Bug fixed: when SYS is hidden by $00 trick the address was not properly parsed
           (thanks Yugorin/Samar for reporting)
Bug fixed: stored folders paths for D64/PRG/CRT were not properly set in macOS
           Sierra open/save dialogs
Bug fixed: the PC breakpoint did not stop code execution when it was placed on
           first instruction after manual jump or IRQ, now it's properly trapped
           (thanks to 64bites for reporting)
Bug fixed: idle CIA timers were not properly updated when emulation was paused
           or in single stepping mode (thanks Scan/House Designs for reporting)
Bug fixed: code labels are properly placed in disassemble view after PRG file load
Bug fixed: drive memory breakpoints were not correctly set
Bug fixed: menu items for resetting the C64 were not properly handled
Bug fixed: some another not done key mappings on Windows reported by
           Isildur/Samar ;#)

Windows binary is now signed. Thanks to Yugorin/Samar for donation!!

v0.56
Bug fixed: Loading of PRG is now always to RAM (skipping I/O), not based on
value of $01 as previously (thanks DKT/Samar for spotting this)
Bug fixed: Displaying Sprite bit states in compact VIC (Ctrl+F3) was showing
repeated states 1-4 for 5-8 and Sprite Exp states were displayed only for
Sprite #1 (thanks Scan/House for a bug report)
Bug fixed: When no output audio device was found the debugger was closed
silently on startup throwing error only to system console. Now additional
error message box is displayed that audio device is missing
(thanks Isildur/Samar for a bug report)
Added: "pass" command line option to pass parameters to already running instance
Added: S PRG function in monitor console to save memory dump as a PRG file
Added: L PRG function in monitor console to load memory from a PRG file
Added: D function in monitor to disassemble code, also to text file
Added: Setting to adjust fade out speed of memory markers
Added: Setting to customise grid lines and raster cross colors
Added: Setting to show debugger window always on top
Added: Paste (Ctrl+V) hex data from system clipboard into RAM in memory dump view


v0.54 (2016/09/03), released at Riverwash Demoparty 2016

Bug fixed: S command in monitor saves last address byte inclusive as in VICE
monitor
Bug fixed: Memory map was showing wrong values in $0000 and $0001
Bug fixed: Audio output is reactivated when emulation speed is higher than
10% (thanks Scan/House for bug report)
Bug fixed: Cycle-by-cycle screen refreshing tweaks. 8 additional pixels for
each VIC cycle were painted and sometimes one not needed additional line in
last VIC cycle was copied, that caused over-painting of whole spurious
background line to a current raster line
Bug fixed: Breakpoints loaded from command line were not displayed in
disassembly view
Bug fixed: Memory breakpoints less & greater were checked inversely
Buf fixed: Windows: shifted keys are again working (damn Windows WinAPI
hell!). For C= + Shift press first Shift and then Left ALT
Changed: When hex codes are not visible in disassembly view then all ???s
are displayed as hex codes
Added: Keyboard shortcuts to control emulation speed (CTRL+[ and CTRL+])
Added: Option in settings to switch on/off the PC-execute-aware disassemble
(switch to use straight disassemble as in any monitor instead of
PC-execute-aware)
Added: New cycler-view (Ctrl+Shift+F2) for cycle-exact code debugging, with
VIC states, code labels and zoomed C64 screen (view suggested by
Brush/Elysium)
Added: Loading and viewing Vice labels by new command line option:
-vicesymbols <file-name>, visible in cycler-view.
Added: autojmp command line option
Added: New 0-cycle background value action for breakpoint. In breakpoints
file you can set a background for PC address with "setbkg <addr> <value>"


v0.52 (2016/06/25)
Bug fixed: Key "7" was not mapped to C64 (thanks Wolfram Heyer for spotting this)
Bug fixed: Basic pointers $2D-$32, $AE/$AF were initialised when PRG is loaded
           and basic SYS is detected. That caused some decrunchers to not work
           properly when PRG was started automatically (thanks Michael Tackett
           for reporting and iAN CooG for help)
C64 keyboard mapping screen in Settings
Mapping keyboard shortcuts screen in Settings
Mapping of C64 memory to a file (read/write via mmap on MacOS/Linux, read-only
    on Windows)
Select Audio Output device in Settings
Apply fast boot kernal patch in Settings
When CPU is in jam state then CTRL+R will start running emulation automatically
    (thanks Marc Schoe Nefeld for suggestion)
Hi-res sprites in VIC state are rendered with their colours if colour data
    rendering is selected (change with CTRL+K)
Emulation Speed parameter in Settings
Shortcut to Clear memory markers
Save memory state & access markers to a CSV file (suggested by Wackee)


v0.5 (2016/06/04)
First public release at "Stary Piernik 11", Torun 2016

v0.41
PAL/NTSC machine model select
Fixed fullscreen problem on Windows

v0.4
Memory map zoom and better marking of code-execute.
Bug fixes.

v0.32
Bug fixes.

v0.31
Step over JSR (Ctrl+F10), thanks Mr Wegi/Elysium for suggestion.
Execute-aware code disassemble.
Quick store & restore snapshots ([Shift+] Ctrl+1,2,...)
UI tweaks suggested by Isildur.

v0.3
Mark code execution (thanks Mr Wegi/Elysium for suggestion)
Code monitor with basic commands DEVICE, F, C, H, T, L, S, G. (thanks DKT for
suggestion)

v0.22
Additional Settings: choose SID model and SID engine, ICU colours scheme,
mute SID on pause, select joystick port, detach everything
Store: default folders per file type, last screen layout
Settings are stored and restored on startup
Linux tweaks
Bug fixes

v0.21 (2016/04/30)
Cartridge bank peek bug fixed, found by Mr Wegi/Elysium (thanks!)
SID state bug fixed and waveform views added
All data is now embedded into executable
Code optimizations

v0.2 (2016/04/23)
Cartridge support and memory peek
1541 drive breakpoints and debugging
Added to command line: 'wait', 'layout', 'cartridge'
Bug fixes (thanks Isildur)
Overall UI tweaks

v0.11 (2016/04/17)
VICE chips state is displayed (including sprites)
Some UX changes suggested by eLK/Avatar (thanks!)

v0.10 (2016/04/10)
First Vice integration preview

v0.03 (2016/03/30) aka "Samar meeting version"
Bug fixes.

v0.025 (2016/03/26)
Tweaked disassemble code functionality
Added: VIC/SID/CIA/Disk state screen
Added: assemble mnemonics is possible in code view by pressing ENTER key
Added: Linux GTK3 open/save dialogs

v0.024 (2016/03/19)
Cleaned engine. Code refactoring
Mangled keyboard shortcuts a bit
Added: mouse wheel scroll now works
Added: 1541 disk breakpoints

v0.023 (2016/03/12)
You can click inside memory map to scroll data dump view.
Added: reading breakpoints file
Added: command line options
Added: Ctrl+G for goto address in memory dump & disassemble
Added: in disassemble view: Ctrl+J make JMP to address shown by cursor

v0.022 (2016/03/05)
Traversing views in a main screen using TAB or Shift+TAB keys.
Added: Show current raster beam position (Ctrl+E)
Added: Snapshots menu. Store and restore full snapshots at any emulation cycle

v0.021 (2016/02/28)
Fixed mapping of some keys on Windows (thx DKT & Isildur)
ESC key returns, Alt+F4 closes app
Added: Data dump view shows characters and sprites (Ctrl+K for colour mode)

v0.02 (2016/02/27)
Loading PRG automatically starts if SYS basic command is detected
Disassembled code can be scrolled using keyboard
Added: Data dump screen with hex editing
Added: Memory breakpoints

v0.01-test2 (2016/02/20)
Added: Breakpoints screen
Added: Settings screen

v0.01-test1 (2016/02/15)
First internal release


* Appendix: MCP commands

These are the tools your MCP client can use to examine and control Retro
Debugger. For help connecting, see Integration via MCP and WebSockets.

For example, which instruction last wrote to the C64 border colour register?
Ask for the last access to $D020. In JSON, give the address in decimal:

retro_memory_last_access {"platform":"c64","address":53280}

Look under "write" in the reply. If "available" is true, "pc" gives you the
address of the last instruction recorded as writing to $D020. It may have
written the same colour again.

Most tools take a platform name: c64, atari800, or nes. Your client can
ask for the current list of tools and their arguments with tools/list.
A tool may be listed even if your machine doesn't support it.

Emulators and CPU:

retro_list_platforms
	List the emulators and show which are switched on.
retro_start_platform
	Switch on an emulator.
retro_stop_platform
	Switch off an emulator. To stop at the current point, use
	retro_pause instead.
retro_machine_state
	Check whether the emulator is running and whether it's paused.
retro_cpu_status
	Read the CPU registers, including the program counter and flags.
retro_cpu_counters
	Read the cycle, instruction, and frame counters. On the NES, the
	cycle counter counts instructions, not clock cycles.
retro_pause
	Pause emulation.
retro_continue
	Resume emulation.
retro_step_instruction
	Execute one instruction.
retro_step_cycle
	Run one CPU clock cycle (C64 only).
retro_step_subroutine
	Step over a JSR rather than into the subroutine.
retro_cpu_jump
	Set the program counter (C64 only). Check that applied is true
	before stepping at the new address.
retro_warp
	Switch warp speed on or off.
retro_reset
	Reset the machine. For a soft reset, set hard to false.
retro_timeline
	Use action "status" to check the recorded history on the C64.
	To go to a recorded frame, pause first, then use action "frame"
	and give the frame number. Set waitMs to 5000 to wait up to five
	seconds for "completed". If you get "pending", use action "status"
	with the returned requestId to check again.

Memory and code:

retro_memory_read
	Read a block of bytes as seen by the CPU. To read the RAM under ROM
	or I/O on the C64, set memorySpace to "ram". The reply uses Base64.
retro_memory_write
	Write bytes supplied in Base64. This uses the CPU memory map, so a
	write to an I/O address can change a hardware register.
retro_memory_last_access
	Find the last recorded read and write at a CPU address.
retro_memory_search
	Find addresses containing a particular byte value.
retro_disassemble
	List instructions starting at an address. The default is 64
	instructions, not 64 bytes.
retro_assemble
	Assemble instructions and write the resulting bytes to memory.
retro_code_map
	List the address ranges marked as executed. Unmarked code may
	simply not have run yet.
retro_search_pattern
	Find instructions matching a pattern, e.g., DEC ?? or LDA #??.
	By default, only code marked as executed is searched.

Breakpoints, watches, and symbols:

retro_breakpoint_add
	Set a breakpoint to stop when the PC reaches an address.
retro_breakpoint_remove
	Remove the PC breakpoint at an address.
retro_breakpoint_list
	List PC breakpoints.
retro_memory_breakpoint_add
	Stop on a write to one CPU address or a range (C64, Atari 800, or NES).
	For example, to catch writes anywhere in the C64's default 40 by 25
	screen, use one breakpoint for $0400 through $07E7, not 1,000:
	{"platform":"c64","address":1024,"endAddress":2023}
	Both ends count.  Use an endAddress greater than address, or omit it
	for one byte.  A range needs a free start address.  For reads, set
	access to "read".  To stop only on a particular byte, add, for
	example, "comparison":"==" and "value":42.
retro_memory_breakpoint_list
	List the current segment's memory breakpoints.  A range also shows
	endAddress.  Two ranges can overlap if they start at different bytes.
retro_memory_breakpoint_remove
	Supply the same platform and address, and for a range, the same
	endAddress.  For the screen example, reuse the exact JSON above.
	This leaves any separate breakpoints inside the block in place.
retro_watch_add
	Watch a memory location. You can give the watch a name.
retro_watch_remove
	Remove the watch at an address.
retro_watch_list
	List watches.
retro_segment_read
	Get the name of the current debug symbol segment.
retro_segment_write
	Select another debug symbol segment by name.

Programs and disks:

Give file paths as seen by Retro Debugger, not by the MCP client. This
also applies to snapshots and screenshots.

retro_load
	Open a program or media file. A reply of "loaded" means the request
	was accepted. The program may not have finished loading yet.
retro_disk_detach
	Eject one disk without resetting the machine. Use devices 8 through
	11 on the C64 or drives 1 through 8 on the Atari.
retro_disk_attach
	Insert a disk in C64 drive 8 without resetting the machine or
	starting the first program. Use this to change disks during a game.
retro_media_detach
	Detach all media. On the C64, this also switches the machine off
	and back on, so don't use it just to change disks.
retro_disk_directory
	Read the standard DOS directory of a mounted D64 or G64 image on
	C64 devices 8 through 11. Check complete before counting the files.
retro_drive_dos_status
	Read the buffered DOS status on C64 devices 8 through 11 without
	clearing it. This doesn't send a new request to the drive.

1541 drive CPU (C64 device 8):

retro_drive1541_state
	Read the drive registers, flags, cycle count, and head position.
retro_drive1541_pause
	Request a pause and check whether the emulator has stopped. This
	pauses the C64 as well as the drive.
retro_drive1541_run_until
	Start with the emulator paused. Run until the drive PC reaches an
	address. Check ownedTargetHit to see if it got there and parked to
	see if emulation stopped. A timeout doesn't guarantee a pause.

Snapshots and screenshots:

retro_snapshot_save
	Save the emulator state to a file. Give a writable path.
retro_snapshot_load
	Restore the emulator state from a file.
retro_snapshot_quick_save
	Overwrite a numbered snapshot slot. Use slots 1 through 7 if you
	also want to load them from the Code menu.
retro_snapshot_quick_load
	Restore the snapshot from the specified slot.
retro_screenshot
	Capture the emulator screen as a PNG. Give a savePath to save the
	picture to a file, or leave it out to get the picture in Base64.

Keyboard and joysticks:

retro_input_key
	Press or release a key. The default action is "press". Make a
	second call with action "release" to let go of the key.
retro_input_joystick
	Press or release directions or buttons on port 0 or 1. As with
	keys, send a separate release.
retro_input_joystick_state
	Find out which directions and buttons are held down on a port.

Connection and shutdown:

retro_transport_diagnostics
	Check the connection to the running debugger (--mcp-live only).
retro_reconnect
	Try to reconnect to the running debugger (--mcp-live only).
retro_shutdown
	Quit Retro Debugger, including the desktop application if you're
	using --mcp-live. To disconnect without quitting, close your client.


CIAO!
