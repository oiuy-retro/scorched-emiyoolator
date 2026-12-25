# Scorched eMiYoolator

Scorched Earth 1.5 (Wendell Hicken, 1995) for the **Miyoo Mini / Mini Plus** on **OnionOS**,
as a native ARM program. It is the original game, not a remake: a static recompiler
translates the game's own `SCORCH.EXE` (16-bit DOS, Borland C++ 4.0 and Fastgraph 4.02)
into C, which is compiled for the Mini. A small emulated PC supplies what the program
expects around it: DOS, a VGA/VESA card, keyboard, mouse, timer and PC speaker.

![Scorched Earth on the Miyoo Mini: a missile bursts on a mountain peak at sunset](docs/screenshot.png)

The repository contains no game data and nothing generated from it. The build reads
your own copy of the game (`Original_EXE/`) and writes the translated code to `build/gen/`.

## Install

1. Download `scorched-emiyoolator-<version>.zip` from the
   [latest release](https://github.com/uncannyowly/scorched-emiyoolator/releases/latest).
2. Extract it to the root of the SD card of a Miyoo Mini, Mini v4 or Mini Plus running
   OnionOS. The zip holds a `Roms` folder that merges with the card's own.
3. On the Mini: Games > Ports > Strategy > Scorched Earth. If it is not listed yet, run
   "~Import ports" in the Ports list.

The release zip is ready to play: it includes the shareware version of Scorched Earth
1.5, unmodified (the author's manual says to share it with your friends), next to the
native build of the port. Updating works the same way and keeps your settings and saved
games. A first-game walkthrough is in
[`README.txt`](packaging/Roms/PORTS/Games/ScorchedEarth/README.txt), installed next to the
game.

## Controls

| Button | PC key | What it does |
|---|---|---|
| D-pad | arrow keys | Aim: left/right turns the turret, up/down sets the power (the numbers run fast while you hold). Menus, the shop's marker. |
| A | Space | Fire. Buy in the shop. |
| B | Esc | Back, cancel, finish buying. |
| X | Tab | Next weapon (hold L1 for the previous one). |
| Y | Enter | OK, Done. |
| L1, held | Shift | With the D-pad: aim at half speed. |
| R1, held | Alt | With the D-pad: one step per press (keep holding for slow repeats). |
| L2 / R2 | Page Down / Page Up | Power down / up fast. Shop pages. |
| START | F1 | System menu: save and restore games, new game, mass kill, quit. |
| SELECT, tap | | On-screen keyboard, for names and the menus' hot keys. |
| SELECT, hold | | Mouse pointer: tap the D-pad to move it one pixel, hold to glide (it speeds up the longer you hold). A and B click left and right. |
| MENU, tap | | Mouse click where the pointer is. |
| MENU, hold 2 s | | Quit at once. |

- **Aiming:** hold the D-pad to get close, then hold R1 and tap the D-pad for single steps.
- **On-screen keyboard:** the D-pad picks a key, A types it, X is backspace, Y shift,
  START Enter; B or SELECT closes it, and L1/R1 move it to the top or bottom of the
  screen. The menus' hot keys are the letters shown in colour (S = Start, H = Hardware...).
- **Mouse speed:** the game's own Mouse Rate (Hardware menu) scales the pointer too.
- **Quitting the usual way:** START, Quit Game, Yes, then A on the closing screen.
- **Screen:** the game starts in 320x240, which fills the screen with readable text. For
  more detail and smaller text, choose Hardware... > Graphics Mode 640x480 in the main
  menu, then Save Changes, quit and start again.

## How it works

| Part | Where |
|---|---|
| Static recompiler: finds the functions, writes one C function per x86 function | `tools/recomp.c` |
| Instruction semantics shared by the compiled code and the interpreter | `src/ops.h`, `src/ops.c`, `src/fpu.c` |
| Decoder (8086 to 286, the 386 forms the runtime uses, x87, Borland's FPU emulator interrupts) | `src/decode.c` |
| Interpreter: runs what the recompiler did not find, and is the reference in tests | `src/interp.c` |
| Run loops, interrupts, time, ports | `src/machine.c` |
| DOS (loader, memory, files, console), BIOS, VGA/VESA, timer and speaker, keyboard, mouse | `src/dos.c`, `src/bios.c`, `src/vga.c`, `src/pit.c`, `src/kbd.c`, `src/mouse.c` |
| Handheld controls and on-screen keyboard | `src/ui.c` |
| Desktop (SDL2, headless tests) and Miyoo (`/dev/fb0`, evdev, MI_AO) | `src/platform_sdl.c`, `src/platform_miyoo.c` |

Compiled functions call each other directly. When compiled code meets something it
cannot handle (a call through a pointer to code it does not know, an unexpected return
address), it hands over to the interpreter at the exact instruction, and the interpreter
calls compiled code again as soon as it reaches a known function. Addresses the
interpreter had to run are written to `uncompiled.txt`; `tools/entries.txt` collects them
for the next recompile.

The compiled code and the interpreter count instructions identically and take interrupts
at the same points (taken backward branches), so with virtual time two runs can be
compared exactly (`--trace-events`).

## Building

Desktop (needs SDL2 and dosbox, nasm for the VGA fonts, Python 3):

```sh
make recompile          # build/gen/*.c from Original_EXE/SCORCH.EXE
make                    # build/host/scorch (compiled game + runtime)
make interp             # build/host/scorch-interp (interpreter only)
build/host/scorch --dir path/to/game     # a copy of the game folder: it writes SCORCH.CFG
```

Desktop keys are the PC keyboard and mouse; `--pad` turns the keyboard into the Mini's
buttons instead (arrows = D-pad, X = A, Z = B, S = X, A = Y, Q/W = L1/R1, 1/2 = L2/R2,
Right Shift = SELECT, Enter = START, Esc = MENU).

Miyoo Mini (needs Docker; uses the GTA1 port's toolchain image `gta1-miyoo-toolchain`,
or builds it from `Dockerfile`):

```sh
scripts/package.sh                      # dist/Roms/... and dist/scorched-emiyoolator-<version>.zip
scripts/deploy-sd.sh /run/media/$USER/CARD
```

The `VGA ROM fonts` (`build/fonts.bin`) are dumped from DOSBox by `scripts/make-fonts.sh`.

## Testing

```sh
scripts/equivalence.sh       # compiled vs interpreter, and compiled at 30 fps: traces must be identical
make test-nheap              # native heap checks (no game files needed)
scripts/names-check.sh       # tools/names.txt changes only names in build/gen
scripts/equivalence.sh arm   # also the Miyoo build under QEMU (docker, linux/arm/v7)
```

`--poll-clock` (test runs) moves time only when the game looks at it: a read of its tick
counter or keyboard state, the BIOS keyboard buffer or ticks, the retrace or timer ports,
or a keyboard, mouse or time call. Runs then do not depend on how many instructions any
code takes, which is what lets rewritten code be compared with the original
(`docs/REWRITE_PLAN.md`). `tests/ai4.txt`, a match of four computer players, is made for
it. `--frame-log-all FILE` writes a hash of every frame, and `scripts/coverage.sh` lists
which translated functions the interpreter runs reached (`build/eq/coverage.txt`).
`--sound-log FILE` writes every change of the speaker's tone, and `--state-log FILE` a
record of the game's data once a second (the wind, each tank's angle and power, and the rest
as checksums). `tests/ai4_320.txt`, `tests/ai4_1024.txt` and `tests/ai4_arms.txt` (with
`tests/ai4_arms.cfg`) are more such matches, and `tests/golden/poll.sha256` holds the
checksums their logs must have (made with the blank fonts that Actions uses;
`UPDATE_GOLDEN=1 scripts/equivalence.sh` renews them after a change that is meant to change
the game).

Some of the game's functions are rewritten as plain C (`src/rewrite.c`, listed in
`src/rewrite_list.h`; so far the runtime's maths helpers, the random numbers, the
playing field (`src/rw_land.c`), the mountain files (`src/rw_mtn.c`), the sky
(`src/rw_sky.c`), the falling ground and tanks (`src/rw_dirt.c`), the shots in flight
(`src/rw_shot.c`) and the explosions (`src/rw_explode.c`), with floating point through
`src/x87.h`, and the busiest parts of the graphics library and the keyboard check
(`src/rw_gfx.c`), the round shapes that effects are drawn with (`src/rw_fx.c`), the tanks and the mouse
(`src/rw_tank.c`), the keyboard's helpers, boxes, lines and the round of play (`src/rw_round.c`), the
C runtime's busiest routines and the menu screens (`src/rw_crt.c`, `src/rw_menu.c`), the rest of the C runtime that the recordings reach and the shop (`src/rw_crt2.c`, `src/rw_shop.c`), the dialog system and text drawing (`src/rw_dialog.c`, `src/rw_text.c`), the players, helpers, start-up and more graphics (`src/rw_play.c`, `src/rw_util.c`, `src/rw_main.c`, `src/rw_gfx2.c`), the rest of what the recordings reach (`src/rw_crt3.c`, `src/rw_rest.c`), what two newer matches reach (`src/rw_more.c`), what the settings and shop sessions reach (`src/rw_screens.c`), what the weapons session reaches (`src/rw_arsenal.c`), what the System Menu session reaches (`src/rw_sysmenu.c`), what a match with unusual rules reaches (`src/rw_wild.c`), and what the battle inventory, turn-key, quit, defense panel, 360x480 battle, teams, simultaneous-play and guidance sessions reach (`src/rw_record.c`)) and run in place of their translated code on desktop
builds. `--no-rewrite` runs the translated
code only, and `--rewrite-check N` runs every call both ways from the same state and logs
any difference (every Nth call, and the first 100 of each function, compared over all of
memory). Rewrites that call other functions are checked with `--rewrite-trace FILE`
instead, which has to come out the same with `--no-rewrite`; `scripts/equivalence.sh`
does both in the computer-player matches.

The game's data segment lives in native memory while the game runs (`src/mv.h`): every
memory access finds it there, whatever address it came from. `src/dg_names.h` names the
variables in it that are known (`tools/dg_names.py`: the settings, the item table, the
game's texts, the tanks' records and more), and the rewrites use those names. The C
runtime's string and memory routines (strlen, strcpy, strcmp, memcpy, memset and others)
are done by the host's C library (`src/rw_libc.c`), with the same results the game's own
copy of the Borland runtime gave, and the rewritten code calls them as C functions. So are
sprintf and vsprintf with `--host-printf` (off by default: the game reads what its own
printf leaves on the stack in one place, so a match with the host's can go otherwise).
The game's random numbers, its long arithmetic and its low-level file reads, writes and
seeks, date and time are real C functions (`src/game_math.c`, `src/game_io.c`) on the
port's own files and clock, and the rewritten code calls them directly.
The long division and shifts, the round shapes' aspect and points (`src/game_draw.c`),
and opening, creating, deleting, renaming and finding files are real C functions too, and
the rewritten code reads and writes the tanks' records as a C struct (`src/tank.h`).
So are going through the tanks, a tank's fuel and its shown angle (`src/game_player.c`),
the players', teams' and computer players' small decisions (`src/game_logic.c`: which tanks
fight, whether the round goes on for the teams, a computer player's correction after a
shot, line-of-sight steps), a round's turns, the people's keys in simultaneous play, the next computer player's step and the round's setting up of the tanks' countdowns (`src/game_turn.c`, `src/game_round.c`, which call the game's translated code through `src/game_call.c` with the original's stack frame, registers and timer ticks), and the colour, points, pixel reads, filled boxes, lines and saved pictures, which draw
on the port's native picture (`src/game_draw.c`) and leave the stack as the original's
code does (`scripts/stack-check.sh`, run by `scripts/equivalence.sh` for every session, compares what each call leaves there with the original's, byte by byte); the rewritten code's calls through the game's drawing switch go straight to them. `tools/cfg_order.py` checks that the game reads every line of the
sessions' settings files: it reads them in a fixed order and skips a line written out of it.

On GitHub Actions the `replays` job downloads the shareware game from the original port's
v0.3.4 release (checked against a fixed checksum), recompiles it and runs
`scripts/equivalence.sh` on every pull request. The game is only used there, never stored
or uploaded.

The sessions in `tests/` are scripted input on a virtual 25 MIPS clock, so every run is
deterministic. The ARM runs need binfmt support for arm
(`docker run --privileged --rm tonistiigi/binfmt --install arm`). A single run:

```sh
build/host/scorch --dir path/to/game --headless --ms 30000 --script tests/walkfire.txt
```

Script lines are `<ms> key <name> [down|up]`, `type <text>`, `mouse <x> <y>`,
`mickeys <dx> <dy>`, `click [left|right]`, `pad <BUTTONS>`, `shot <file.ppm>`, `quit`.
`SCORCH_SLEEPQ=6000` makes real-time sleeps as coarse as the Mini's (a 0.2 ms sleep takes
about 9 ms there), to check that nothing timed depends on short sleeps.

### Native routines

With `--native` the game's sound, timer, palette and drawing routines (PC speaker tone,
delay, palette reads and writes, pixel, pixel read, box fill, line, saving and restoring
screen areas, the colour table and clearing the screen on a mode change, and the joystick
check) run as C code that works on the picture and the speaker directly, instead of the
translated code driving the simulated ports, planes and banks one access at a time. The
mouse, video BIOS, keyboard BIOS and DOS calls were already answered by C code. The game's
own logic is untouched.
It is on by default when the game runs in real time on its own clock (the Windows build, or
`--pace`) and off otherwise, so the Miyoo build and the test runs are unchanged; `--no-native` (or
`SCORCH_NATIVE=0`) turns it off. A routine that meets a case it does not cover leaves it to
the original code. `SCORCH_NATIVE_CHECK=N` runs every Nth call both ways and logs any
difference in registers, memory or picture state (`SCORCH_NATIVE_CHECK_ONLY=line` limits it
to routines whose name contains the text); the counts are in the log at exit. A routine that
waits for the retrace shows the timer ticks of its wait as a difference there, because the
checked original runs with interrupts held.

### Native heap

On Windows and Linux desktops (`NATIVE_HEAP`, `src/nheap.c`) the game's memory blocks
(`malloc`, `farmalloc`, `new`, `free` and `realloc` of its C runtime) come from normal host
memory instead of the 640 KB below the video memory, with up to 1 GB of address space
(256 MB in a 32-bit build) and no ceiling of their own. The game's heap is what grows with the
screen size (it keeps a block per screen column), so with it out of the way the game's DOS
memory stays at the same 389 KB at every screen size (it reached 560 KB at 1024x768 before).
Each block gets a segment of its own (D000-EFFF, which the game never uses otherwise), so the
game keeps its far pointers; blocks are rounded as Borland's heap rounds them, and cleared.
It is on with the native routines (`--native`, on by default on Windows) and
`--no-native-heap` (or `SCORCH_NATIVE_HEAP=0`) turns it off. The Miyoo build keeps the game's
own heap. `make test-nheap` runs checks that need no game files, and a test build with
`make HOST_DEFS=-DNHEAP_CHECK` logs any read or write outside a heap block.
`--frame-log FILE` writes a line for every picture that stays on screen, with a hash of it,
to compare two runs picture by picture.

## Windows

Build `scorch.exe` as a Windows GUI program (no console). Put it next to a `game` folder that holds `SCORCH.EXE`, `SCORCH.CFG` and the `.MTN` files, then double-click the exe. The window uses the Windows cursor; the game's own arrow is not drawn. A 360x480 picture fills the 4:3 window, because those pixels are wide on a CRT. Alt+Enter toggles fullscreen (see Display settings below). The CPU is capped around 20 MIPS so the game and the PC speaker stay at a 1995 pace. `--mips N` changes that cap (`0` leaves it uncapped). `--dir` still selects another game folder.

### One self-contained scorch.exe

`scripts/build-windows.sh [GAME_FOLDER]`, run in an MSYS2 MINGW64 shell (packages `make python mingw-w64-x86_64-gcc mingw-w64-x86_64-SDL2`), builds `dist/scorch.exe` with everything inside: the recompiled game, SDL2 (linked statically, so no `SDL2.dll`), the VGA fonts and your game files. It needs only Windows' own DLLs, and the script checks that. On its first start it writes the game files to `%APPDATA%\Scorched eMiYoolator`, because the game writes its own settings (`SCORCH.CFG`) and saves next to its files; the display settings (`scorch-display.ini`) go there too. Later starts reuse that folder, keep the game's settings and saves, and only replace `SCORCH.EXE` if it differs. A `game` folder or a `SCORCH.EXE` next to the program still takes precedence, as before. The same works on Linux with `make GAME=folder` (the files go to `~/.local/share/scorched-emiyoolator`).

The exe holds your copy of the game, so it is yours alone: do not share it. The repository's automatic builds never contain the game; they only check that the static link and the file embedding work.

### Display settings

On Windows and Linux desktops the window is drawn by its own thread, so how often the screen is redrawn does not depend on the game. The settings are in the game's own menu: **Hardware**, then **Display...** (or press Y in the Hardware dialog). That dialog is made with the game's own dialog code, so it works like the game's other options; changes take effect when it closes and are saved in `scorch-display.ini` next to `scorch.exe` (in the game folder on Linux, in the AppData folder for the self-contained exe). Ctrl+F12 opens the same settings as an overlay at any time, also during a round (Up/Down pick, Left/Right change, Esc close). F12 alone goes to the game again. The same names work on the command line, for example `--vsync on --max-fps 144`, and `--settings FILE` picks another file. Command line values are not saved.

| Setting | Values | What it changes |
|---|---|---|
| `display` | `windowed`, `borderless`, `fullscreen` | Window, borderless window covering the screen, or exclusive fullscreen. Alt+Enter switches between windowed and the last fullscreen kind. |
| `window_size` | `WxH` | Window size. The menu offers the usual 4:3 sizes and every resolution your screen reports, as long as it fits on the screen. Dragging the window edge also changes it. |
| `fullscreen_mode` | `desktop` or `WxH[@Hz]` | Screen resolution and refresh rate used by exclusive fullscreen. The menu lists every mode the screen reports. |
| `vsync` | `on`, `off` (default) | Wait for the monitor's refresh before showing a frame (no tearing). |
| `max_fps` | `0` (no limit, default) or a number | Frame rate limit. With vsync off and no limit, frames are shown as fast as the computer can. |
| `inbetween_frames` | `on`, `off` (default) | Also show the game's drawing between the original screen refreshes. See below. |
| `scaling` | `fit`, `integer`, `stretch` | Fill the window keeping the shape, use whole-number sizes only, or fill it completely. |
| `aspect` | `4:3`, `square` | Show the picture with the 4:3 shape of a CRT, or with square pixels. |
| `filter` | `sharp`, `smooth`, `blocky` | Crisp pixels with smooth edges, soft blending, or hard pixel blocks. |
| `show_fps` | `on`, `off` | Shows frames a second and new game pictures a second in the top left corner. |
| `monitor` | number | Which monitor to use, counting from 0. |

The frame rate is unlocked by default: vsync off and no limit. What these settings cannot change: the game finishes its own pictures at the pace it always did, one per screen refresh of the original PC (60 a second in the 480-line and SVGA modes, 70 in the 400-line modes). A higher frame rate shows the newest picture more often, which lowers delay and smooths the mouse arrow. Real in-between frames (interpolation) are not possible, because the game draws pixels straight into video memory and keeps no positions to blend between. What is possible is `inbetween_frames`: the window also takes the game's picture every millisecond between refreshes, so explosions, falling dirt and the landscape being drawn show more of their steps (in a test the game's new pictures went from 6 to about 90 a second over a round start). The catch is that some of those pictures are half drawn, so this is off by default.

The game's own picture size (its detail) is set in the game's Hardware menu, Graphics Mode, then save and restart. Besides the game's own sizes (320x200 up to 1024x768), the desktop build adds bigger ones, up to your screen's size: 1152x864, 1280x960, 1280x1024, 1600x900, 1600x1200, 1920x1080, 1920x1200, 2560x1440 and 3840x2160 where the screen is that big, the screen's own size, and the size saved in `SCORCH.CFG` (`GRAPHICS_MODE=WxH`, from 1024x576 up to 3840x2160, the width a multiple of 8). The game draws these with its original logic and look: the landscape, sky and play area fill the bigger screen, while its text, buttons, tanks and weapons keep their pixel size. So that they don't look tiny on a big screen, Picture Scale (Hardware, Display, or `picture_scale` in `scorch-display.ini`) has the game draw a bigger mode at a share of its size, and the picture is enlarged back to it: Auto takes one share for every 768 rows, so 3840x2160 is drawn at 1920x1080 and doubled (text and tanks twice as big, still more room than 1024x768), while 2560x1440 and below draw every pixel; 1x always draws every pixel, and 2x, 3x and 4x pick that share (never below 640x480). Scale Style (`scale_style`) says what that share enlarges: Whole Picture (as above) or Bigger Pieces, where the game draws every pixel of the screen and only its pieces are enlarged. So far that covers the menus and dialogs, the battle's status line and wind, the shop, the main screen's title and footer and the game's messages: the code that draws them works as if the screen were that share of its size, and where it draws, reads the screen's size or the mouse, the native code scales the drawing up and the size and the mouse down, so each keeps its layout, grows, and takes clicks where it is drawn. The battlefield starts below the taller status line, so it is a little shorter. In the battle the tanks grow too (the game's own tank shapes, turret lengths, widths and heights), and so do the turrets' thickness, the shots' icons and trails, the shields and the blasts (the game's Explosion Scale times the share). Since the game finds a hit tank or shield by the colour of the pixel a shot meets, a bigger tank is also a bigger target: the game plays as it looks. The battle's pieces grow at most 2 times, since the game's own routines that sit a tank on the ground hold at most 21 pixels under it; at 3x and 4x the menus and status line still grow 3 or 4 times. The tanks in the player dialogs keep their original look, and the parachute keeps its pixel size. Restart the game after changing either. The bigger modes are shown with square pixels, whatever the Aspect setting says. The window and fullscreen resolutions above can still be anything the screen supports, and the picture is scaled to them.

How the bigger sizes work: the game's graphics library (Fastgraph 4.02) knows VESA modes up to 1024x768, and the game keeps a list of nine screen modes. The extra modes are added to that list (in free space of the emulated BIOS ROM) and read by native code where the game reads the list; when the game starts one, the library's 1024x768 mode gets the new size in its tables and the VESA BIOS offers that size, with picture memory for one page, as 1 MB was for 1024x768. Two things in the game needed help on tall screens: its sky colours are worked out in 16 bits and wrapped round past 1129 rows, so there the native code does that one multiplication in 32 bits; and the game draws its sky and landscape pixel by pixel, so the CPU pace (20 MIPS) rises with the screen's area in a bigger mode (about 10 times at 3840x2160), and a screen draws as fast as at 1024x768. A PC that cannot run the game that fast simply draws slower. These run with the native routines (`--native`, the Windows default); the game's own nine sizes, and every recorded replay, run exactly as before. The Miyoo build is unchanged.

## License

The recompiler and runtime are MIT licensed (`LICENSE`). Scorched Earth is (c) 1991-1995
Wendell Hicken; its files are not part of this repository.
