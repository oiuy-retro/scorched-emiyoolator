# Plan: from translated DOS code to plain C, in checked steps

Today the game runs as its original 16-bit code translated function by function into C
(`tools/recomp.c`, 1155 functions in `build/gen/`). The translated code still works on a
simulated processor: registers in `cpu`, memory reached as segment:offset in one array,
the game's data where the DOS program kept it. The hardware under it is native now (PR 3),
and so is the game's heap (`src/nheap.c`). This plan turns the rest into ordinary C, one
part of the game at a time, so that at the end there is no simulated processor or DOS
memory left, and every step is checked by the computer, not by someone playing.

The rule for every step: **the game must do exactly what it did before**, shown by runs
that compare byte for byte with the step before. A step that cannot be checked that way is
not started until a check for it exists.

## What the checks are

These exist today:

- **Recorded sessions** (`tests/*.txt`): scripted input on a virtual clock, so every run is
  the same. `scripts/equivalence.sh` compares the state at every interrupt (registers and
  a hash of the game's data) between the translated build and the interpreter.
- **Per-routine double runs** (`SCORCH_NATIVE_CHECK=N`): a native routine and the original
  run from the same state, and any difference in registers, memory or picture is logged.
- **Picture log** (`--frame-log`): a hash of every picture that stays on screen.
- **Native heap checks** (`make test-nheap`, and the `NHEAP_CHECK` test build).

What they lack, and what the first chunk adds:

1. **Time that does not depend on the code.** The test clock counts instructions (25 MIPS),
   so code that does the same thing in fewer instructions changes when keys are seen (a
   held key raised Power to 426 instead of 429 in one test when the heap changed, with
   the same game logic). Rewritten C has no instruction count at all.
2. **A check that does not depend on where the data is.** The trace hashes the game's
   data segment as bytes; once data moves into C structs, that hash means nothing.
3. **Coverage.** The six recordings run 538 of the 1155 functions (47%). A function no
   recording reaches cannot be checked, so it cannot be rewritten yet.
4. **Running on GitHub Actions**, now in place (PR 5): the `replays` job downloads the shareware
   game from the original port's release (with a fixed checksum), recompiles it and runs
   `scripts/equivalence.sh` on every pull request. Every chunk below adds its checks there.

## The chunks

Each chunk is one pull request, stacked on the one before, with the checks it must pass
written in its description and the run's results in a comment. Nothing in a chunk depends
on someone playing; playing a build is welcome at any point, never required.

### 0. The test bench (no change to the game)

- **Poll clock** (`--poll-clock`), *done in stage 1*: in test runs, time moves only when
  the game looks at it, by 10 us each time. A look is a read of the game's own tick counter
  or keyboard state (what its interrupt handlers write, found by watching them), the BIOS
  keyboard buffer or tick count, the retrace and timer ports, or a keyboard, mouse or time
  call. A delay or a wait for an interrupt moves time to its end. The same game logic then
  sees the same times however many instructions it takes: a 5-minute match of four
  computer players gives the same picture in all 18,000 frames with the native heap on
  and off, though the two take different instruction counts, and the same trace in the
  recompiled build and the interpreter. What a rewritten function must keep, then, is the
  game's looks, in order: the native drawing routines skip the retrace waits of the code
  they replace, so they give other pictures than the simulated hardware under this clock,
  and these checks run with the native routines on. The old sessions in `tests/` were
  timed for the instruction clock, so they keep it; new sessions are made for this one.
- **Game state record** (`--state-log`), *started in stage 2*: once a second of game time,
  the wind, the aim being worked on, and each tank's angle, power and most power (its
  health) whenever its record changed, then the rest as checksums: each tank's record, the
  whole data segment and the native heap's blocks (the ground's columns live there). The
  named part grows as the rewrite finds what each variable is; while the data still lives
  where the original kept it, the checksums catch any difference the names miss. Before
  data moves out of the DOS layout (chunk 10), every variable it moves must have a name
  here, so the record stays the same when the layout changes.
- **Full picture log** (`--frame-log-all`), *done in stage 1*: a hash of every frame.
  **Sound log** (`--sound-log`), *done in stage 2*: every change of the speaker's tone with
  its time on the game's clock.
- **More recordings**: computer-only matches (no input, so no timing questions) at every
  graphics mode and several settings files, plus scripted sessions through the shop,
  every menu and dialog, saving and loading, each weapon and accessory, and every
  terrain and sky type. Target: 90% of the functions that a long computer-only run reaches,
  with a list of the rest and why (error paths, hardware the port never has).
  *Stage 1 added the first one* (`tests/ai4.txt`, four computer players at 640x480), and
  *stage 2 three more*: 320x240 through to the final scores, 1024x768, and 640x480 with
  more cash, arms level 4, strong changing wind, air viscosity and bouncing walls
  (`tests/ai4_arms.cfg`).
- **Coverage report** (`scripts/coverage.sh`), *done in stage 1*: which translated
  functions the recordings run, so every later chunk can show it only touched functions
  that are covered. After stage 1: 660 of the 1155 (57%); after stage 2: 683 (59%).
- **Golden files**, *started in stage 2*: the checksums of the poll clock runs' frame,
  sound and state logs, kept in `tests/golden/poll.sha256` and checked by
  `scripts/equivalence.sh` (no game data, only checksums). They catch a change that
  alters the game in the recompiled build and the interpreter alike, which comparing the
  two with each other cannot.

Checks for chunk 0 itself: two runs of everything are identical; all pairs above agree;
the coverage list is in the PR.

### 1. Names and modules (no change to the game)

Group the 1155 functions into modules (terrain, tanks, projectile flight, explosions and
falling dirt, weapons, computer players, shop, menus and dialogs, text and fonts, files,
the Borland C runtime) and give each a name, in a map file the recompiler reads. The
translated C changes only in its names.
Check: the generated code is identical apart from names; `scripts/check.sh` passes.

*Started in stage 3*: `tools/names.txt`, read by `tools/recomp.c --names`. Every one of
the 121 code segments has a part of the game (a module): 36 rest on firm ground (the
eleven source files whose names the game prints in its error messages, the settings file,
the timer and keyboard handlers, the mouse, the Fastgraph drawing routines already
replaced in `src/hal.c`, the runtime) and 85 are guesses from what the code calls, draws
and prints, marked with "?". Borland's linker put the source files in alphabetical order
(comments.cpp at 1254 ... team.cpp at 3b5c), which bounds what each guessed file can be.
82 functions have names so far, the ones whose code shows what they are (a message, a DOS
call, a replaced routine, an interrupt handler). The rest keep their addresses until a
later chunk works out what they do; a function is named when it is rewritten at the
latest. `scripts/names-check.sh` translates the game with the names and without, takes
the names back out, and needs the two to be the same byte for byte; it runs on Actions.

### 2. A way to swap one function

A rewritten function is plain C that reads and writes the game's variables through named
accessors (for example `g.wind`, which still points into the game's data where the
original kept it), takes its arguments as C values and returns a C value. The recompiler
calls it in place of the translated function, through a small adapter that takes the
arguments off the simulated stack. A switch (`SCORCH_SHADOW=name`) runs both the original
and the rewrite from the same state on every call and logs any difference in memory,
registers that the caller reads, picture and sound.
Check: one small function (for example the random number helper) is swapped; the shadow
run shows zero differences on every call in every recording; `scripts/check.sh` passes.

*Started in stage 4*: `src/rewrite_list.h` lists the rewritten functions (name, address,
first bytes), `src/rewrite.c` holds them, and `tools/recomp.c` puts a call to the rewrite
at the start of each one's translated code; the interpreter keeps running the original,
so the usual recompiled-against-interpreter checks compare the two. The first one is the
game's random numbers (Borland's `rand` at 0110:1fa5). For now a rewrite still works on
the simulated registers and stack and leaves them exactly as the original did, down to
the instruction count, so that every recording stays the same; the named accessors and C
arguments come once callers are rewritten too. The switch is `--rewrite-check N`
(`SCORCH_REWRITE_CHECK=N`): every Nth call runs the rewrite, then the original from the
same state, and compares registers, flags, memory, the picture, the instruction count and
the time looks; the game goes on with the original's result. `--no-rewrite`
(`SCORCH_REWRITE=0`) turns the rewrites off; the Miyoo build leaves them off.
`scripts/equivalence.sh` runs the four computer-player matches with every call checked
(no difference allowed) and with the rewrites off (every frame, sound and state the
same). A deliberately wrong rewrite (one bit of a register) was caught on every call.
`rand` runs 500 times as each game starts, to fill the 250-entry table (at 2d09:0004)
that the game's later random numbers come from, so every recording reaches it the same
way; functions that run during play come with the modules below.

### 3 to 8. The game, module by module

In this order, smallest and most self-contained first:

3. Maths, random numbers, fixed-point helpers, string and number formatting.
4. Terrain: generation, the sky, drawing and scanning the ground.
5. Projectile flight, explosions, falling dirt, damage.
6. Weapons, accessories, the shop and money.
7. Computer players.
8. Menus, dialogs, text, the main loop and round flow.

For each module, one PR or a few. A function is only rewritten if the coverage report
shows the recordings run it; if not, a recording that reaches it comes first. Checks for
every one of these PRs:

- the shadow run of every rewritten function over every recording: zero differences;
- `scripts/check.sh`: state dumps, frame hashes and sound log identical to the golden files;
- the compiled build and the interpreter still agree (for what is still translated);
- the Windows and Linux builds compile on Actions; the Miyoo build still builds.

*Module 3 started in stage 5*: the runtime's float-to-whole-number conversion (`ftol`,
called about 69 million times in a five-minute match, for points of the picture), its
32-bit multiply and shifts, `sin` and `cos`, and the game's own random numbers (`r250`
and `random(n)` over the table that `rand` fills). `--rewrite-check N` now checks every
call: registers, flags, the FPU, the instruction count, the time looks, the stack around
the call and the data the function owns; the first 100 calls of each function and then
every Nth also over all of the memory and the picture (about 10 ms each: comparing all
memory on each of 69 million calls would take days; `scripts/equivalence.sh` uses
N = 100000, and a write a rewrite made outside what is compared on every call would
still show in the recordings' traces, states and pictures). A rewrite can leave a call to the original (it says
so in its counts); these do that only when the stack check would end the game, or
for `sin` and `cos` of 2^52 and more, which go through the math library's error
handling. Functions with loops wait: a loop in the original is where an interrupt can
come in, so its rewrite has to stop at the same places, which comes with the next
module. Number formatting (`sprintf` and the like) is all loops, so it waits too.

*Module 4 started in stage 6*: functions with loops and calls. A rewrite now reaches the
same state as the original at every place where anything outside it can look in: each
call to another function (the callee, and the interpreter if the callee gives up, carry on
from there) and each backward jump of a loop, where the original lets a waiting interrupt
in (`LOOP` in `src/rewrite_impl.h` does the same). Such rewrites can't run twice from the
same state (the callees draw and draw random numbers), so they are checked by
`--rewrite-trace FILE`: the machine's state (registers, instruction count, the stack
around the call, on return also the flags, the time looks and a checksum of the game's
data segment) as each starts and returns; `--no-rewrite` writes the same for the
originals, and the files must be the same line for line. A deliberate one-instruction
miscount in one loop showed in the trace at once. The first module is the playing field
(234a, `src/rw_land.c`, 18 functions): the new round's field, its frame and sky colours,
the rolling-hills ground column by column, and the wind indicator. Its names in
`tools/names.txt` come from what the code does; the original's are unknown.

*Module 4 continued in stage 7*: the mountain files (2d54, `src/rw_mtn.c`, 6 functions:
finding the `*.MTN` files, picking one at random, reading its picture into the field
column by column), the sky (33d2, `src/rw_sky.c`, 9 functions: each pixel of sky by sky
type, the table of pixels where it was changed, the colours) and the falling ground and
tanks (1a85, `src/rw_dirt.c`, 4 functions: settling, which tanks lost their footing, one
step of the fall with parachutes, fall damage). A new recording, `tests/ai4_mtn.txt`
(`MTN_PERCENT=100`), plays four rounds on mountain files: Actions takes the `*.MTN` files
from the same shareware download as the game. Its golden lines were added to
`tests/golden/poll.sha256`; the lines for the other recordings did not change. The
function that makes the round's sky (33d2:00ff `sky_new`, about 800 instructions, five
calls a match) stays translated: it is mostly x87 floating-point code for the sunset
colours, which waits for a way to write such code in plain C (module 5's flight paths
need the same).

*Module 5 started in stage 8*: floating point and the shots and explosions. The port's
x87 keeps each register as a C `double` (`src/fpu.c`), so the replays are defined by
that, not by a real x87's 80-bit numbers; `src/x87.h` gives plain C the same operations
(load, store, the arithmetic with memory or registers, compare, the status word) through
the very code the translated instructions use, so a rewrite's floating point gives the
same bits. The rewrite trace now also records a checksum of the FPU's state at each start
and return, and, so that functions called millions of times can be traced, it keeps a
running checksum of every start and return (written at the end, `end run`) and writes
full lines only for the first 4000 of each function and every 4096th after that (each
with the data segment's checksum on return). A deliberate change in the last bits of
the wind's effect on one shot showed in the trace at once. Rewritten: the shots
in flight (1b5a, `src/rw_shot.c`, 3 functions: one step of every shot, with speed limit,
friction, gravity, wind, the field's edges and bounces; what each pixel of the path hits;
the shot's dot) and the line walker and explosions (182b, `src/rw_explode.c`, 6
functions: the Bresenham walker that both use, the tank's flash, the burst of rays with
its dots, the disc cleared back to sky). In `tests/ai4_arms.txt` that is about 11.5
million calls each of the shot step, the pixel test and the walker. Still translated in
these two parts: the dispatcher for a tank's death (182b:0005, eleven calls a match, a
jump table over twelve kinds of death), 182b:081b (two calls) and the round's sky
(33d2:00ff `sky_new`, five calls a match: it has hooks of the native drawing in the
middle, a jump table and a call to itself), left for a later stage.

*Module 5 continued in stage 9*: the rest of those two parts. The round's sky
(33d2:00ff `sky_new`, in `src/rw_sky.c`) and a tank's death (182b:0005 `tank_death` and
182b:081b `death_drop`, in `src/rw_explode.c`) are drafted from the translated code by
`tools/rw_from_gen.py` and then read over: the same instructions with the game's variables by name, the
x87 code through `x87.h`, and the original's jumps kept as labels named by the original's
addresses, its jump tables as switches, the native drawing's hooks in the middle of
`sky_new` kept where they were. The five matches reach all eleven ways a tank can go
and the sky types 0 to 5 (type 6 is the mountain file's picture, which no recording
picks yet); their traces are the same as the originals'.

*Stage 10: the busiest code still translated.* Counting the calls in the interpreter's
runs of the five matches (`build/eq/pi_*.ent`) put first the graphics library's pixel
reading (4925:0007 `getpixel`, 16 to 20 million calls a match), the keyboard check that
the game makes many times a frame (22f6:0220 `key_check`, 3 to 11 million), and the points
with their colour (49e8:000d `point`, 4acb:0009 `set_colour_fg`, 3f8e:0217 `draw_point`,
1 to 3.5 million). They are in `src/rw_gfx.c`. The library picks the code for the screen
mode from a table in its code segment; the rewrites do the VESA modes and mode X (with
hal.c's native routines in their place where they are on), and send any other mode on to
the translated code as the original's jump does (`jump_any` in `src/rewrite_impl.h`).
`getpixel` and `set_colour_fg` are checked against the original on every call, the
others by the trace. The timer handler (3c69:0000, about a million calls) stays
translated for now: it is an interrupt handler.

*Stage 11: the round shapes.* The effects module (3d80, `src/rw_fx.c`, all 14 functions:
circles, filled round shapes, rings and discs round a centre, each point placed, clipped,
wrapped at the field's sides and drawn by a callback) and the six functions of 3e2e that
use it (the sky put back under smoke, puffs with sounds, and the like) are plain C,
drafted by `tools/rw_from_gen.py` and read over. The original's names are unknown, so they
keep their addresses (`fx_0a4e` and so on). All twenty run in the five matches, and the
traces are the same as the originals'. The "sky helpers" that the call counts listed
(33d2:1543, 1548, 154b, 15ec, 1668) turned out to be places inside `sky_point` that the
interpreter counts as entries; they were rewritten with it in stage 7.

*Stage 12: tanks and the mouse.* The tank shapes and the preview (3ae4, 9 functions), the
tank drawing with its turret and shield (3a22, the 13 of its 15 functions that the
recordings reach) and the mouse code (45f7, the 16 of its 19 that they reach) are plain C
in `src/rw_tank.c`, drafted by `tools/rw_from_gen.py` and read over, with hal.c's hooks
for the bigger pieces kept where the original has them. They keep their addresses as
names. The five with no calls are checked against the original on every call, the rest
by the trace; the computer-player matches don't use the mouse, which the recorded
sessions with a mouse (`tests/mouse.txt` and others) reach, where the build is compared
with the interpreter.

*Stage 13: the keyboard's helpers, boxes and lines, the round.* `src/rw_round.c` holds
the keyboard code's helpers (22f6, 7 functions: the key buffer, a key read and waited
for), the library's filled box (4a7d:0006 `fg_rect`, which picks the screen mode's code
from its table and runs it as the original's jump does), the drawing switch's lines,
boxes and pictures (3f8e, 5 functions) and the round of play (1b5a, 13 functions: the
speed check, a turn's shots, the turn's screen, a fill that calls itself, what follows
the shots). All are checked by the trace: three keyboard helpers that call nothing
change the key buffer's place, so running them twice from the same state, as the check
on every call does, would read a key twice. The keyboard and timer handlers stay
translated (interrupt handlers). `tools/rw_from_gen.py` now writes a jump table's
unknown target as `jump_any`, as the original jumps.

*Stage 14: the C runtime's busiest routines and the menu screens.* `src/rw_crt.c` holds 30
routines of the game's Borland runtime that the recordings reach most (the interrupt
caller that writes "int n; retf" on the stack, `int86`, time and date, stream reading,
the printf engine and `sprintf`, a few floating-point and memory routines), and
`src/rw_menu.c` every function of the menu screens (2124) that the recordings reach (16).
The runtime's own routines call each other with near calls, which
`tools/rw_from_gen.py` now writes as `CALL_NEAR` (also through a pointer), with their
near returns. This starts chunk 9 by rewriting rather than replacing: the routines still
do exactly what Borland's did, so the saved games and settings files stay the same.

*Stage 15: the rest of the C runtime that the recordings reach, and the shop.*
`src/rw_crt2.c` holds 62 more runtime routines (file opening, reading, writing, seeking and
closing through DOS, stream buffers, string and memory helpers, floating point with 80-bit
loads and stores, which `x87.h` now has as `x87_fld_m80` and `x87_fstp_m80`), and
`src/rw_shop.c` every function of the shop's lists (0ecc, 4) and of the shop and players
screens (2dd4, 6) that the recordings reach. All are checked by the trace. One runtime
entry, 0110:2678, stays translated: it is a target of the printf-type scanner's jump table
in the middle of a routine, not a function of its own. The runtime's start-up code, run
once, also stays translated.

*Stage 16: the dialog system and the text drawing.* `src/rw_dialog.c` holds every
function of the dialog and menu system (4029) that the recordings reach (36: dialog
layout, buttons, sliders, edit fields, the mouse in dialogs), and `src/rw_text.c` every
function of the text drawing (4699, 10). The hooks of the bigger pieces (`hal.c`) stay
where the translated code has them, inside the functions, so the 2x dialogs and text of
the big-screen sessions run the same native code as before. All are checked by the trace.

*Stage 17 (three stages' worth): the players, helpers, start-up and more graphics.* 143
functions, every one of 17 parts that the recordings reach: `src/rw_play.c` (the players
2b26, a turn and the status line 29c5, shields 32a1, small tank helpers 1386, what tanks
say 12c5 and 1254), `src/rw_util.c` (the arithmetic of menus and scores 0c07, list helpers
1199, runtime helpers with malloc and free 4f83, the settings file writer 157a),
`src/rw_main.c` (start-up and the main loop 24b1, the title screen 35fd) and
`src/rw_gfx2.c` (low level coordinates 3edc, the graphics library 4c80 and 4adc, effects
with sound 2691, short sound effects 173c). All are checked by the trace.
`tools/rw_from_gen.py` now keeps the label after the stack check where a loop jumps back
to it.

*Stage 18: the rest of what the recordings reach.* 233 functions: `src/rw_crt3.c` the last
reached routines of the runtime (mostly its start-up code, run once) and `src/rw_rest.c`
every remaining function of the other parts that any recording reaches, the menu, mouse
and settings sessions included (each part is headed by its name from `tools/names.txt`).
`tools/rw_from_gen.py` now writes a jump straight into another translated function as
`jump_any`. Left translated: the timer and keyboard interrupt handlers; the mode cases of
the graphics library's dispatchers (4925:0145, 49e8:0177, 4acb:00c8) and the printf-type
scanner's case 0110:2678, which are jump-table targets inside functions that are already
rewritten with those cases inline; 4adc:00b6, which starts inside another function;
0110:309a (`pushf`) and 0110:0c4b (`fbstp`), which the drafting tool does not handle yet.
With this stage every function the recordings run, but those, is plain C; the rest of the
game needs new recordings before it can be checked the same way.

*Stage 19: new recordings, then what they reach.* Two more matches of four computer
players on the poll clock, made with the kinds of computer player the other matches don't
use (Moron, Tosser, Spoiler, Unknown): `tests/ai4_team.txt` plays in two teams with
synchronous play, round-robin order, basic scoring, wrapping walls and the status bar
(`tests/ai4_team.cfg`), and `tests/ai4_rules.txt` plays simultaneously, losers first,
greedy scoring, rubber walls, traces, talking tanks and the free market
(`tests/ai4_rules.cfg`). Both are in `scripts/equivalence.sh` with the same checks as the
other matches, and their frames, sounds and states are in `tests/golden/poll.sha256`
(recorded before any of this stage's rewrites, then unchanged by them). They reach 44
functions no recording ran: teams (3b5c), the turn order (3359), the gauges (3823) and
smaller pieces, now in `src/rw_more.c`, checked by the trace. The settings dialogs' own
controls are still unrecorded: they need a recording that changes values in each dialog.

*Stage 20: the settings dialogs and the shop.* Two more sessions on the poll clock, made
with the help of the game's own screenshots (`--shot-at`): `tests/screens.txt` opens every
settings dialog of the main menu and changes values in each with the mouse (spinners up
and down, boxes ticked twice), then saves; `tests/items.txt` is a player with $1,000,000
against a computer player, who buys weapons and miscellaneous items, looks at Update and
the inventory, sells an item, and on each turn opens the tank control panel, the
inventory, the kibitz box, the update and the tank information, uses batteries,
parachutes, shields, guidance, fuel and contact triggers and changes weapon before firing
(`tests/items.cfg`: the status bar on, 3 rounds). Both have the other matches' checks, with
two differences in `scripts/equivalence.sh`: the main menu makes no sound, so the settings
session's sound logs are empty (and must still be the same), and in the shop session the
native-heap and DOS-heap runs catch the "Earned interest" box being redrawn at different
moments in one stretch of frames, so there the sounds and the last frame must match.
Their checksums were recorded before this stage's rewrites. They reach 65 functions no
recording ran (the extras 18b8, the shop's lists 0ecc, the inventory 3865, the score
screens 3205, the landscape dialog 3d3f and smaller pieces), now in `src/rw_screens.c`,
checked by the trace.

### 9. The C runtime and files

The game's copy of the Borland C runtime (`printf`, strings, file access) gives way to the
host's C library. Saved games and settings files must stay compatible.
Checks: as above, plus loading every saved game and settings file from the recordings and
writing them back gives byte-identical files.

### 10. Data out of the DOS layout

Once no translated function touches a variable (the coverage report says so for every
recording), it moves out of the game's data segment into a C struct, and its accessor
changes to point there. Far pointers become C pointers the same way.
Checks: as above; plus a build with AddressSanitizer and UndefinedBehaviorSanitizer runs
every recording with no reports.

*Stage 21: the first variables move.* 97 words of the data segment now live in native
memory (`mv_store` in `src/mv.c`) while the game's `main()` runs, the ones only rewritten
code uses. `tools/mv_pick.py scan` picks them: every rewrite that names one uses a plain
`DGW`/`SET_DGW`, is checked by the trace and never hands back to the interpreter; no
rewrite reaches near it another way; no function that is still translated names it, or a
table, record or address near it; no other source file names a constant near it; and the
poll clock doesn't watch it. That gave 184. Then every session ran with `--mv-watch`,
which logs any access to the data segment's copy of a moved word by anything but the
rewrites (translated code, the interpreter, the port's native parts, block fills), and
`tools/mv_pick.py drop` took out each word something else touched, with the words next to
it (most likely one table): 87 went, nearly all in two tables that translated code reads
by index. `tools/mv_pick.py apply` turns the rewrites' accesses to the rest into
`MVW`/`SET_MVW` (`src/mv_list.h` lists them by offset; they are not named yet).
They move when `main()` (24b1:001d) starts and move back if it returns. While they are
moved, the data segment's copy is left alone, and what compares runs (the event trace,
the state record, the rewrite trace) sees the moved values at their place
(`mv_view_begin`), so every log stays the same.
Not every translated function has run in a recording yet (356 haven't), so one of them
could still touch a moved word. For that, each memory access checks a map of the data
segment: if anything but the rewrites touches a moved word, the word is given back first
(its value goes back into the data segment, and it stays there), so the game is right
anyway. A test with all 184 moved gave 62 to 83 words back in a session and the same
frames, sounds, states and traces. The check costs about a fifth more processor time when
the game runs flat out (the 120 s mountain match: 4.1 s to 5.0 s); the desktop builds run
at the game's own pace, so it doesn't show there. The Miyoo build doesn't move them.
Checks: `scripts/equivalence.sh` runs every session's recompiled-build runs with
`--mv-watch` and expects the words moved in each run with the rewrites and none given
back, on top of all the comparisons before (the runs with rewrites must give the same
frames, sounds, states and traces as without, and as the interpreter). The checksums in
`tests/golden/poll.sha256` are unchanged.

*Stage 22: more recorded, a fifth of the data segment moved, a cheaper guard.*
A new session on the poll clock, `tests/arsenal.txt` (600 s), has two people at one
keyboard who buy, by clicking the shop's rows, every weapon on both pages but the Missile,
the two nukes and the Tracer, and fire them one after another, round after round
(`tests/arsenal.cfg`: $1,000,000 each, 10 rounds). It has the other matches' checks (the native-heap and DOS-heap runs compared by sounds and last frame, as for the shop session: the "Earned interest" box is redrawn at a different moment in one stretch with the old code alone too), its
checksums were recorded before this stage's rewrites, and it reaches 39 functions no
recording ran (the shot flight effects 162b, weapon effects 2429, 26e5, 27f6, 3086, 30cd
and smaller pieces), now in `src/rw_arsenal.c`, checked by the trace: 838 of 1,155 in C.
The two functions of 30cd that `tools/names.txt` called unused turn out to be reached
through a pointer during play.

The choice of what moves is now made from what the runs do rather than from the code
alone. Every memory access of the rewrites (but the stack's) goes through `mv_rd16()`
and the others (`src/mv.h`), so a moved byte is found at its native copy whatever the
address came from: a fixed offset, a table index or a far pointer; the moved data are
kept at their offsets in a native array (`mv_mem`). `tools/mv_pick.py candidates` lists
the words that may move: not a word that a function that can run while they are moved
names by a fixed offset in DS (those accesses skip the guard, below), nor one near a
constant in the port's own source, nor one the test clock watches; 27,903 of 32,768.
Every session then ran with `--mv-profile` and all of them moved, counting the
rewrites' uses and anything else's touches of each word; `tools/mv_pick.py pick` kept
the 7,085 words (14 KB) that the rewrites used and nothing else touched in any run, as
761 variables and 338 tables (words next to each other that the same function used first),
named in `src/mv_list.h` by the part of the game that uses them (`tools/names.txt`),
whether it is one value or a table, and its offset, with the function that used it
first. What each one means is still unknown for most of them. Every session then ran with
`--mv-watch` and all of them moved: none was given back.

The guard costs much less. The stack's accesses skip it (the stack has a segment of its
own above the data segment, and `mv_start` leaves in place anything the stack segment
could reach), and so do the translated code's accesses at a fixed offset in DS
(`rdd16()` and the others, which `tools/recomp.c` now writes for them; with DS elsewhere
they still check) and the rewrites' own accesses (they find the native copies instead).
The rewrite trace no longer copies the moved data back and forth when it isn't written.
The 120 s mountain match took 3% more processor time than a build with no guard at all
(about a fifth more in stage 21).
Checks: as in stage 21, now with 1,099 variables and tables moved, and the new session.

*Stage 23: the whole data segment moved, real names, the System Menu.* The game's data
segment no longer lives in the DOS memory while `main()` runs: `mv_start()` copies it
into a native array (`mv_mem`, `src/mv.c`), and every memory access of the game finds it
there, whatever segment and offset the address came from: the accessors of `src/cpu.h`
(`rd8` ... `wr32`) send any address in it to the array, for the rewrites, the translated
code, the interpreter and the port's native routines alike. That is 63,520 bytes (offsets
0 to 0xF81F): the rest of the 64 KB window is the start of the stack segment, which keeps
its own accessors and stays where it was. So nothing is given back any more, and the
choice of stages 21 and 22 (which words, profiled per session) is gone with
`tools/mv_pick.py` and `--mv-watch`. What reads the DOS memory directly was looked for in
the source: the comparisons of runs (event trace, state record, rewrite trace) take their
bytes through `mv_bytes()`, the fill of `str_stos` finds the array itself, and the screen
mode list's two raw reads in `hal.c` go through `rd8` now; the rest (the program loader,
the PSP, the BIOS, the heap's own blocks, the code the interpreter decodes) is never in
the data segment. `--rewrite-check` and `SCORCH_NATIVE_CHECK`, which compare all of
memory, run with it in place. The 120 s mountain match takes the same processor time
moved or not, and about 4% more than a build with no check at all.

`src/dg_names.h` names 70 of the game's variables, each from something that shows what it
is (`tools/dg_names.py` checks each against the game's bytes or code): the 46 settings
the settings reader (13b5:0005) stores, by their scorch.cfg keys (`DG_CFG_MAXROUNDS`,
`DG_CFG_INITIAL_CASH`, a dword, ...; two are texts), the item table (48 records of 0x34
bytes, price and bundle as the shop shows them), the game's text table and the item and
computer-player names in it, and what the port's own code already used (the wind, the
aim, the tanks' records, the timer tick count, the keyboard handler's variables, the
graphics library's variables and the screen modes). 812 accesses in the rewrites use the
names; `tools/dg_names.py --check` (run by `scripts/names-check.sh`) compiles them with
the names and with the offsets back in place and finds the same machine code.

A new session on the poll clock, `tests/sysmenu.txt` (80 s), has two people open the
game's System Menu (F1) during play and try Reassign Players, the Sound box, Restore Game
(a file that isn't there, so the error message), New Game, Clear Screen, Mass Kill and
Quit Game. Save Game is greyed out in the shareware version, so saving a game can't be
recorded. Its checksums were recorded before this stage's rewrites; it reaches 19
functions no recording ran (7 of 311b, 6 of 2f86 and single ones elsewhere), now in
`src/rw_sysmenu.c`, checked by the trace: 857 of 1,155 in C. A computer match at 640x480
and 1024x768 with the port's native drawing off reaches only four graphics library entry
points that rewritten dispatchers already cover, so the bigger screen modes have no
session of their own.
Checks: as before, with the new session; every run of the recompiled build with the
rewrites must log that it moved the data segment.

*Stage 24: the host's C library, the tanks' records, one more session.* Chunk 9 starts:
the runtime's string and memory routines that the rewritten code calls most are done by
the host's C library (`src/rw_libc.c`): strlen, strcpy, strcat, strcmp, strchr, stricmp,
memcpy, setmem (which memset calls), tolower and toupper. They work on the game's memory
where it lives (the 1 MB area, the native heap, the moved data segment) with `memchr`,
`memcpy`, `memset`, `memcmp`, `strchr` and `toupper`, and Borland's loops are gone; the
rewrites of stages 14 to 18 stay, as `rwo_crt_*`, for the calls the host can't take (a
string or buffer across the end of a segment or of the moved data segment, in the VGA
window, over a byte whose reading is a look at the test clock, a null pointer) and, for
the two with loops, when an interrupt could fall due inside the loop. What callers can
see stays the original's: the result, the registers, flags and stack bytes left, and
the count of instructions (the fixed test clock is counted in instructions). The runs log
how many calls each did on the host: in the poll clock sessions, over 99.9% of about
568,000 calls. The rest of the runtime (printf and its engine, the streams and files,
time and date, floating point) stays rewritten as Borland's instructions: their exact
instruction counts are part of the fixed test clock's time in the recordings, so they can
be swapped for the host's only when the checks stop counting instructions.

The tanks' records start at 0xD568, not 0xD560 as the state record (`src/main.c`) and
stage 23 had it: the turn routine (29c5:0c62) keeps its tank, a far pointer, in 0x5182,
which always points at 0xD568 + 0xCA * n, and the code finds a tank's record that way. The
three uses stage 23 had named `DG_TANKS` read the word at 0xD560, something else, and are
offsets again. The new names: `DG_CUR_TANK` (0x5182, the tank whose turn it is),
`DG_TANKS`, and the fields `TANK_RED`, `TANK_GREEN`, `TANK_BLUE` (the turn routine sets a
colour from them before it writes the tank's name), `TANK_ANGLE` and `TANK_POWER` (it shows
them after the texts "Angle" and "Power"), `TANK_MAXPOWER` (the players routines work out
1000 times a ratio there and keep the power under it) and `TANK_NAME` (a far pointer; also
in "%s activating %s"). The fields are named where the record is `DG_CUR_TANK`'s or the
argument of those routines, 522 uses with the pointer and the records; the machine code is
the same with the names. The state record keeps its window from 0xD560 so that its logs
still compare with the ones recorded before.

A new session on the poll clock, `tests/ai4_wild.txt` (300 s), is a match of four
computer players (set up as `ai4_rules`) with rules no other session uses
(`tests/ai4_wild.cfg`): sequential play in random order, standard scoring, random walls,
sky and land, falling tanks, a hostile environment, changing and strong wind, extended
edges, suspended dirt, air viscosity, big bomb icons and fast
computers. Its checksums were recorded with stage 23's build. It reaches 8 functions
no recording ran (5 of 3005, one each of 1b5a, 234a and 24b1), now in `src/rw_wild.c`,
checked by the trace: 865 of 1,155 in C. Large explosions are left out: with them the
effects code ran for 100 million instructions without looking at the time, which the
poll clock's sessions must not do. Four other mixes of settings (a plasma sky, flat land,
other walls, scoring and play orders, delays, gravity, low memory) reach nothing more. Of the
290 functions left, 114 are runtime routines the game never calls, and the rest are in
ones and twos across the game: error traps, the saving the shareware version leaves out,
and paths no setting found.
With fast computers or air viscosity (each alone does it, with the translated code alone
too) the computer players aim differently with the native heap and the DOS heap from their
first turns, so those two runs play different matches: for this session the heaps aren't
compared, and its frames, sounds and states are compared with the interpreter's, the
translated code's and the checksums as for every other.
Checks: as before, with the new session.

*Stage 25: checks without instruction counts, printf on the host, direct calls, names.*
The checks no longer count instructions. A function that starts as Borland's C functions
do (a BP frame) is compared on what its caller can see: AX (and DX where it returns a long),
SI, DI, BP, SP, the segments, the memory and the FPU's registers in use; BX, CX, ES, the
flags, the stack below the stack pointer and the number of instructions it ran are its
own. The runtime's helpers that pass values in other registers keep every register but
BX, CX, ES and the flags. The trace compares on a start only the stack bytes a function
reads (`src/rw_args.h`, from `tools/rw_args.py`: its [bp + n] reads, for a helper its
reads through SP), not the caller's dead stack past them, and a helper's AX or DX only
where its code reads them before it sets them (`src/rw_notin.h`). The sessions on the
instruction-counted clock (cover ... weapons, big, pieces, shop_big) run the translated
code alone; the rewrites are checked on the poll clock, where time moves only at looks.

With that, sprintf and vsprintf are done by the host's C library too (`lib_vsprintf`):
Borland's format parsed and each conversion handed to the host's `snprintf`, with %e,
%g, %p, %n and long doubles left to the game's own. Every checked call (--rewrite-check)
runs it and the game's own from the same state and finds the same text. In play it is
off unless `--host-printf` is given: the game reads what Borland's printf leaves on the
stack below it in one place, the weights of a computer player's choice in the shop
(2d09:0165, whose array of 30 its caller in 273c fills only in part), and with the
host's printf, which leaves nothing there, the items session's computer player buys
something else. A fix of that read would change the recordings, so it waits for a
stage that may change them.

The rewrites call the routines the host does as C functions with C arguments
(`src/libc_game.h`, `LIB_CALL`): `tools/lib_calls.py` turned 164 of the 182 call sites
into a direct call, the pushes into the arguments' values; the other 18 have a label or a
read of the flags in the way. Where the caller takes the words off with another call's,
they are still pushed (`LIB_CALL_PUSHED`, 6). For the same uninitialised read the words
and the return address are still written below the stack pointer, where the original
call left them. The library's test for an interrupt due inside its loops (`lib_due`)
missed one already overdue, and now sees it.

New names (`tools/dg_names.py`): `TANK_ITEMS` (+0xB2, a far pointer to a word per item in
`DG_ITEMS` order: the routine that sets a tank up for a game, 2b26:0320, sets each to 0,
99 for the Baby Missile, and the score routine 2b26:0819 counts the items' worth from
them) and `TANK_CASH` (+0xBE, a big number that the same set-up routine sets to
INITIAL_CASH). The score itself is worked out from several of the record's big numbers
and is not named yet.
Checks: as before; every poll clock session's trace, frames, sounds and states are
identical to the translated code's and to the checksums recorded before.

*Stage 26: real C functions, the files and the clock, more names, saving.* The first of
the game's functions are real C functions (`src/game.h`): C arguments, a C result, the
game's data where it lives, and no simulated registers, stack or instruction count.
`src/game_math.c` has the random numbers (r250 and random(n), and Borland's rand(),
which fills their table), the long multiply and float to long; `src/game_io.c` has
Borland's low-level read, write, lseek and close and getdate and gettime, on the port's
own files and clock (`src/dos.c` now does that work in C functions, `dos_file_read` and
the rest, which its INT 21h calls as well), with `_openfd[]`, errno and `_doserrno` kept
as Borland's. The translated code reaches them through thin adapters in
`src/rewrite.c` and `src/rw_crt*.c`, and `tools/lib_calls.py` turned 223 of the
rewrites' calls of the maths ones into direct C calls (`GAME_STACK`: 97 float to long,
94 random, 30 long multiply, 2 rand); a call stays where the flags it leaves are read
after it. For the shop's uninitialised read the direct calls still write their
argument words and return address below the stack pointer. The checks know the new
functions' conventions: an int result in AX only, the long multiply's CX and the flags
its own, no result for getdate and gettime, and the stack below the stack pointer dead
for each. The trace leaves out a helper's AX and DX on its start where its code sets
them before reading them, now also past unconditional jumps, and the registers an
interrupt handler borrows from the code it interrupted.

New names (`tools/dg_names.py`): `TANK_SCORE` (+0xBA: the score routine 2b26:0819
gives that big number as a tank's score, except with SCORING 2, where it is the cash
plus the items' worth) and `TANK_TEAM` (+0x30: the scores screen writes "Team %d" with
it plus one, and 1199:0038 takes the team's record by it).

Save Game is not a full-version feature: the game lets it be used only in the shop,
which is why the System Menu session found it greyed out. A new session on the poll
clock, `tests/savegame.txt` (62 s, set up as `items`), opens the System Menu with F1
in the shop before the first round, saves the game as MYSAVE, buys two items, restores
MYSAVE, leaves the shop and plays on. Its checksums were recorded with stage 25's build.
It reaches 12 functions no session ran; 10 are now rewrites (`src/rw_save.c`: the save
dialog, the saved game's number formatting and writing, a second set of timer and
keyboard interrupt handlers and runtime helpers), checked by the trace: 875 of 1,155
in C. Two stay translated: 0110:2678 is a place inside Borland's printf engine that a
jump table reaches, not a function, and 0110:309a works on the flags register itself
(pushf, popf).
Checks: as before, with the new session.

*Stage 27: more real C functions, the tanks as a C struct, the files by name.* More of
the runtime's helpers are real C functions (`src/game_math.c`): Borland's long
division and remainder (LDIV@, LUDIV@, LUMOD@) and its long shifts (LXLSH@, LXRSH@,
LXURSH@), which the cash, the scores and the interest are worked out with. They give
the 16-bit originals' results also where C's own operators don't say (a shift by 32
or more, the most negative number divided by -1). `tools/lib_calls.py` turned 24 more
calls in the rewrites into direct C calls; the division takes its own arguments off
the stack, so its direct call puts the arguments and the words the original pushes
below the stack pointer, and a division by 0 still goes to the original (which faults).
On the poll clock a division with an interrupt due goes to the original too: its loop
lets the interrupt in at its backward jump, and the runs must take it in the same
place (the first try missed that, and the trace showed the timer's tick count a tick
apart at the end of one function). The registers the helpers leave as their own (BX,
CX, the flags) aren't compared; the compiler's code never reads them after such a
call, and in the runtime's own code `lib_calls.py` checks that before converting.

The round shapes' helpers are real C functions too (`src/game_draw.c`): the aspect
that squashes circles into ellipses (3edc:0019, a scale of the x or of the y offsets
in 16.16 fixed point, worked out with float to long) and a point around a centre
with it (3edc:00ce and 3d80:0a4e, the same code for two centres; 3edc:00a1 sets the
centre first). The shapes' loops call them for every point: 5.6 million calls in the
recorded matches.

The tanks' records are a C struct (`src/tank.h`: `Tank`, 0xCA bytes, packed, its
fields' offsets checked when it compiles). `tools/tank_struct.py` turned the rewrites'
396 accesses that the code shows to be a tank's into field accesses: `TANK_ES->power`
where ES:BX was just loaded with the current tank or a tank argument, `TANK_DS(o)->team`
where BX was just a tank's number times 0xCA. Eleven fields have names (colour, team,
angle, power and its most, the item counts, the name, the score and the cash); the
other words the code uses are `w_XX` by their place, and the 32-bit fields are read in
halves where the 16-bit code does that (`LO16`, `HI16`, `SET_LO16`, `SET_HI16`). The
struct points into the data segment where it lives. `tools/dg_names.py` reads its
evidence from the code with the fields put back as words (`tank_struct.plain`), and
gives the same 79 names.

Opening, creating, deleting, renaming and finding files are C functions on the port's
files (`src/game_io.c` on `src/dos.c`'s `dos_file_open`, `dos_file_create`,
`dos_file_delete`, `dos_file_rename`, `dos_file_attr`, `dos_find_first` and
`dos_find_next`, which its INT 21h calls as well): Borland's `_rtl_open` (with the
handle's flags in `_openfd[]`), its create, `unlink`, `rename`, `_rtl_chmod`,
`findfirst` and `findnext` (into the caller's `ffblk` without touching the DTA). With
read, write, seek and close from stage 26, every file operation under Borland's
buffered streams (fopen, fgets, fprintf and the rest, which stay rewrites of the
original code) is now a C function. `__IOerror` is checked like any leaf rewrite now,
not traced, so a C function's error and the original's give the same trace.

A new session on the poll clock, `tests/ai4_delay.txt` (300 s, four computer players
as in `ai4`), turns on settings no other session uses (`tests/ai4_delay.cfg`): the
sound and flying-sound settings, firing and falling delays, talking tanks with a
delay, flat land, falling tanks that take damage. Its checksums were recorded with
stage 26's build. With SOUND=On the game plays the match without a sound (its sound
logs are empty, which the checks allow for it as for the settings session) and calls
routines no session ran: 6 functions of a 360-pixel-wide unchained VGA mode, reached
through a pointer (3e7e: setting the mode up, points, lines and boxes; stage 28 found
why: the settings file's order, below). Without SOUND=On the same match makes its
sounds and reaches nothing new. They are rewrites now (`src/rw_delay.c`), checked by
the trace: 881 of 1,155 in C, and the recordings run 887 of the 1,155 translated
functions.
Checks: as before, with the new session.

*Stage 28: the settings files, the players and the drawing as C.* The new match of
stage 27 played silent because of the test bench, not the port. The game reads
scorch.cfg one setting at a time in a fixed order (the order 157a:0005 asks for its 49
keys), and its look-up (157a:00d4) reads on from the line after the last setting it
found, going back to the top only at the end of the file. A line written before one
the game read earlier is skipped and keeps the game's default. `tests/ai4_delay.cfg`
had FLY_SOUND after the GRAPHICS_MODE line that the bench writes, so the game skipped
GRAPHICS_MODE and started in its own default mode, 360x480: the script's clicks, made
for 640x480, never started the match, so there was nothing to hear, and the 360-wide
routines of stage 27 were that mode's. This showed in a bisection of the file's lines,
in a dump of the data segment that differed only in the mode (0x6e26: 4, not 6), and
in a run that printed each setting the game found. Three older sessions had lost
settings the same way: `ai4_rules` (INITIAL_CASH, PLAY_ORDER, SCORING, USELESS_ITEMS),
`ai4_team` (ARMS, PLAY_ORDER) and `ai4_wild` (ELASTIC, FALLING_TANKS, CHANGING_WIND).
Their files are now in the game's order, `fresh()` puts the four settings that come
before GRAPHICS_MODE ahead of it, and `tools/cfg_order.py` (run by `equivalence.sh`)
fails if the game would skip any line of a session's file. Their checksums were
recorded again with stage 27's build, and the sounds are compared exactly again for
every session but the settings dialogs. `ai4_delay` now plays its match with 43,309
sound changes. Two sessions are new: `tests/menu_360.txt` (30 s, the title and main
menu in the 360x480 default mode, which keeps those routines recorded) and
`tests/ai4_calm.txt` (the `ai4_wild` match with the settings that file had the game
read before: no walls, falling tanks or changing wind), which keeps five computer-player
routines of module 3005 recorded; with the corrected file, `ai4_wild` no longer reaches them.
With all its settings read, `ai4_rules` plays a different match with the native heap than
with the DOS heap from about 24 s in, with the translated code alone as well, and only
with both its starting cash and its Greedy scoring: the game's own doing, as in
`ai4_wild`, so its two heaps are no longer compared (every frame, sound and state is
still compared with the interpreter's, the translated code's and the golden files).

More of the players' code is real C functions on the tank struct (`src/game_player.c`):
going through the tanks (2b26:1606) and through the tanks in play (2b26:1648), a
tank's fuel (2b26:06e9: ten for each Fuel Tank and what is left of the open one) and
burning it (2b26:0718), and the angle the status line shows (3a22:0ad4). Three more
fields of `Tank` have names: `in_play` (0x18), `side` (0x94) and `fuel` (0xaa). The
three that write through pointers stay traced rather than run twice (the check puts
back only the stack around the call and the data a function owns), and the two with a
loop go to the original on the poll clock when an interrupt is due, as the long
division does: the first run without that had the timer's tick count one apart.

The graphics library's colour (4acb:0009), point (49e8:000d) and pixel read
(4925:0007), the game's point in a colour (3f8e:0217), the library's filled box
(4a7d:0006) and the game's box in a colour (3f8e:011d) are C functions
(`src/game_draw.c`) on the port's native picture (`hal_c_point`, `hal_c_getpixel` and
`hal_c_rect` in `src/hal.c`, the same work as the native routines on arguments). The
rewrites' 419 calls of them through the game's drawing switch (ds:eef4, eef8, ef14)
call the C functions directly where the switch holds the game's routines and the port
draws natively (`POINT_PTR`, `GETPIXEL_PTR`, `BOX_PTR` in `src/rewrite_impl.h`); with
the bigger pieces, the checking mode of the native routines or another screen mode
they make the call as before. They leave DX as the original's code does, because the
traced code they return to can pass it on. Lines (moveto and lineto, 2777:07c1 and
4770:0007, with the library's clipping) stay as they were.

The recordings run 887 of the 1,155 translated functions, as before, and 881 of them are rewritten in C.
Of the 268 that never run, 109 are runtime library code the game doesn't call, 19
are the VESA driver's code for other cards, and most of the rest are error traps,
debug output and dialog routines reached through pointers that no recording has
found a way to.
Checks: as before, with the two new sessions and the settings order check.

*Stage 29: the rest of the drawing as C.* The library's current position and lines
are C functions (`src/game_draw.c`): moveto (2777:07c1), lineto (4770:0007, with the
library's clipping of the line to the clip box, its signed multiply and divide and the
end it leaves as the new position; a line whose division would fault goes to the
original), and the game's lines across and down in a colour (3f8e:00c7, 3f8e:00f2). So
are the saved pictures: the library's getimage and putimage (48bd:000b, 4a0b:0001) and
the game's save and put (3f8e:0168, 3f8e:01dc), which keep the box's width and height
in the buffer's first two words. They draw on the port's native picture through the
same work as the native routines (`line_x`, `line_v`, `getimage_x`, `getimage_v`,
`putimage_x`, `putimage_v` in `src/hal.c`, which now take their inputs as arguments),
and the rewrites' 91 calls through the drawing switch (ds:ef0c, ef10, ef18, ef1c) go
straight to them (`HLINE_PTR`, `VLINE_PTR`, `SAVE_PICTURE_PTR`, `PUT_PICTURE_PTR`).
The pictures' native routines had always left buffers in the native heap to the
original's code (their segments are any number, which the routines took for the
picture's own); the C functions take those buffers, byte by byte as the original
does, so the pictures are C in every recording.

These functions leave the stack below the stack pointer as the original's code does:
their frames, the words they push, the locals they keep their loops' last values in,
the arguments they count down, and in VESA modes the bank switch's calls (4b31:10be and
its two calls of the BIOS window function). It matters because the computer shopper
(2d09:0165) reads a list on the stack that it never fills (the shop bug kept since
stage 26), so what earlier calls left there decides what it buys: with the lines'
leftovers missing, three matches went differently. A temporary check compared every
byte each line and picture call left below the stack with the original's in nine
sessions (over 80,000 calls, the 320x240, 640x480 and 1024x768 modes): all identical.
The colour, point, pixel read and box of stage 28 left fewer words than the original
did (stage 30 closes that).
Checks: as before; the bank switch is now checked by running it twice, like the other
drawing functions, rather than traced.

*Stage 30: the stack exactly as the original leaves it, for all the drawing.* The
colour, point, pixel read and box of stage 28 now leave below the stack pointer what
the original's code leaves: set_colour, point and getpixel their frame's bp; the
game's point (3f8e:0217) its frame and its calls of set_colour and point, their words
and return addresses; the library's filled box (4a7d:0006) its frame, si, di and the
local its mode's loop keeps (the pitch less the box's bytes in Mode X, the bank in
VESA modes); and the game's box (3f8e:011d) its frame, the words its swaps of the
corners go through, si, di and its call of the filled box with the corners in order.
Both ways in leave them: the rewrites' adapters and the calls through the drawing
switch (`POINT_PTR`, `GETPIXEL_PTR`, `BOX_PTR`). With these, every drawing function
done as C leaves the stack as the original does.

The test is now a lasting check (`scripts/stack-check.sh`, run by the full check for
every recording): the port's `--stack-check` traces the game's point, box, lines,
saved pictures and pixel read, has the rewrites call them through their addresses
only, and logs on each return which of the 128 bytes below the stack pointer the call
changed and all 128; the run with the rewrites and the run of the originals are
compared call by call as they run (`tools/stack_cmp.py`, through pipes, so no file
grows), and every byte either call changed must be the same. The functions only these
call (set_colour, point, lineto, moveto, the filled box, getimage, putimage) are
covered through them. Leaving out the point's leftovers makes it fail at once.
Checks: as before, and the stack check on all 16 recordings.

*Stage 31: more recordings.* Of the 268 functions no recording ran, most can't be
reached by playing: about 110 are Borland runtime routines the game never calls, about
30 are the graphics library's paths for VESA cards, other chipsets and modes that the
port's native drawing replaces, about 15 are start-up, the floating point emulator,
the error trap ("### FIREWALL") and debug output, about 15 are bytes the translator
took for functions (inside other code or data), and 10 are behind a switch on a
constant (the falling steps of 1a27, always case 1, and the helpers only they call). Two new sessions play some of what is
left that a player can reach: `tests/inventory.txt` (the battle inventory, every item
clicked in turn, so weapons are chosen, shields turned on and the fuel dialog opened,
its right clicks and Enter key, and the keys of a turn that no other session presses,
with R's question whether to retreat) and `tests/battle_keys.txt` (the same keys on
the game's own settings). They reach 8 more functions (895 of 1,155 reached, 889 of them C), all
now C (`src/rw_record.c`): whether an item is a shield and turning one on from the
inventory (32a1:079c, 32a1:03d4), drawing the shield (3a22:095c), the inventory's
Enter key (3865:0283), the retreat question (3005:0031) and three small helpers
(18b8:00bc, 1f60:0ec1, 234a:0dde). The rest (about 80) are the game's own code
behind settings, keys or states that no session reaches yet (among them the joystick,
the 360x480 mode's other routines, teams and what tanks say); what each needs is not
yet traced.
Checks: as before, on 18 recordings.

*Stage 32: tracing the last 80.* Of the 83 functions of the game's own code that no
recording ran, three more sessions reach 13, now C (`src/rw_record.c`), with 9 C
runtime routines and the error trap's report (1e1b:005f) that they also reach: `tests/quit.txt` leaves the game for DOS (Q after
the System Menu's Quit Game), which runs the game's exit routines (its table of
#pragma exit functions at ds:ca5e: lists, what tanks say, the mountain buffer, the
main menu's text, teams, the timer, the heap) and the runtime's (0ecc:2caa,
1254:004d, 1254:06a5, 234a:0cca, 24b1:133b, 3b5c:09e2, 3c69:0049, 4f83:06a8);
`tests/defense_panel.txt` clicks a grid over the battle's Automatic Defense System
panel (18b8:067f, 18b8:076e, 4029:4c20); `tests/battle_360.txt` opens dialogs in a
battle in the game's own 360x480 mode, whose routines save and put back the picture
under them (3e7e:013e, 3e7e:01a9). The runtime's start-up and exit pieces that quitting
also reaches (0110:0146 to 0110:04a1: the exit table walk, the interrupt vectors and
the DOS exit) stay translated: the DOS exit ends the run, and the translator cut them
into pieces that don't end where a function would. 924 of the 1,155 functions run in
a recording, and 912 are C.

The 70 left, by what refers to them (a search of the translated code for calls and
for its far addresses pushed or stored, and of the data segment for its far address):
10 have nothing that refers to them (0ecc:1a47, 2104:0008, 2124:1a47, 2124:1e47,
24b1:0004, 28e2:004a, 2d09:0275, 3005:0006, 3561:0365, 4025:0004), which shows that
nothing calls them unless an address is computed; 6 are only in tables in the data
segment that the recorded code doesn't take them from (1242:000f and 00f0 at
ds:02ba, 173c:013e at ds:1818, 2429:0004 at ds:1880, the weapon tables, 234a:0d77 at
ds:5080, 4029:5c97 at ds:6ff6, the dialogs' default idle handler); 8 are called only
by others of the 70; and 46 are called from code that runs, under conditions no
session meets. What those conditions are is read from the code for a few (the
joystick read 476f:0001 needs a joystick; 2dd4:163b runs when the final scores
screen is left with Q, seen in a trial run of a whole match that is too long to add)
and not yet traced for the rest.
Checks: as before, on 21 recordings. `tools/rw_from_gen.py` now keeps the jump to a
function's start when the translator placed code before it (0110:231d).

*Stage 33: tracing the 46.* The 46 functions that running code calls only in
situations no session set up were traced from their call sites. Three settings
and a guided shot reach 7, now C (`src/rw_record.c`): `tests/teams_keys.txt`
(tests/sysmenu.txt with TEAM_MODE=Standard and BIOS_KEYBOARD=On: the rankings' team
lines and team totals and order, 2dd4:02f2, 3b5c:0c02, 3b5c:0de6, and a key read
through the BIOS, 476a:0003), `tests/simultaneous.txt` (PLAY_MODE=Simultaneous: a
step of the player setup, 2124:0899) and `tests/guidance.txt` (BOMB_ICON=Small, which
has the round draw the shot through 1b5a:1a3b, and a shot with Vert Guidance, whose
flight routine is 1f60:099c). 931 of the 1,155 functions run in a recording; 919 are
C. The teams session also showed that the lines and saved pictures done as C in stage
29 took a timer tick one step later than the original when one was due during them
(the timer count differed for a moment, then matched again): like the other C
functions with a loop, they now leave a call to the original when a tick is due.

None of the 8 functions called only by others of the 70 ran (each is named below with the function that calls it). What the 39 left need, read from the code at their call sites (what the code tests
is shown; what the setting or item means is inferred where noted):
- A shot with a guidance item or weapon property no session fires: Lazy Boy sets
  1f60:00cf as the shot's flight routine and Horz Guidance 1f60:0c30 through
  3cbc:022c (shown: the item tables at ds:2020 name them; with 3cbc:010c and 01b7,
  called only from 3cbc:022c); 1b5a:273e (a weapon flag, 0x8 at +12 of the shot's
  item); 3cf7:000f and 2429:041e (one weapon's effects); 32a1:0262 (a shot meeting
  one kind of shield, the item at ds:61e0); 1f60:0001 (a shot past the field's edges
  while ds:5154 is 0, inferred to be a wall setting). Guidance is chosen in the
  defense panel and needs a target picked; the sessions tried reach Vert Guidance
  only.
- Teams in screens no session opens, or another team setting: the rankings and
  player dialogs' team controls (2dd4:0927, 2dd4:131d, 2dd4:13dd, 2dd4:163b, with 4029:467d and
  4029:039f, called only from those), the team setup dialog's control (3b5c:053e),
  a team kind 2 (1199:028c, 1199:037c; inferred Corporate) and the TEAM_MODE cases
  of 2b26:1915.
- Simultaneous play with people at the keyboard: each player's keys (3359:000f's
  loop, 22f6:04bb, 3359:02fe) and the player dialog's step 2124:0c11 (PLAY_MODE
  Simultaneous with ds:500c set).
- A joystick: the pointer set to the joystick (ds:6e42) has the mouse code read it
  (476f:0001, 22ed:0005); the port has no game port (src/hal.c, as on a PC with
  none), so these can't run here. 45f7:0097 (from the title, when the pointer
  choice changed) is inferred to belong with them.
- More than 20 screen modes (4029:000c, from the title: MODE_COUNT > 20): the port
  lists modes up to the screen's size, so a big enough screen reaches it (inferred;
  the test runs have a fixed list).
- Controls of dialogs that no session presses or drags: moving a dialog (4029:4a99,
  4029:4bdb, inferred from their clamping to the screen), a control kind of the
  dialog loop (4029:4fcb), list and slider callbacks (0ecc:0d15, 0ecc:1f3d,
  2f86:0157, 2124:10bd and 4029:036f called only from it), the score screen's
  (3205:023f, 3205:0303, with 4029:58e6 called only from it), the defense panel's
  battery control (18b8:019f, inferred), the inventory's second kind of click
  (2104:00ad, with 2104:0098), a play option when ds:5104 is 0 (2880:0385), the
  rankings' last player (2dd4:0128), and the menu item kinds 0 and 7 of 39a1:00ba
  (39a1:0795, 39a1:058c).
- 1b5a:28b4: 1b5a:2a40 queues it as a routine for a tank in play when 2b26:11f6
  says so for that tank (shown; what 2b26:11f6 tests is not traced); 2b26:15a6 is
  called only from it.
The check itself needed two fixes: the menu sessions with teams and simultaneous
play make no sound, so their sound logs are compared as empty, like the settings
session's, and the line's part for 320x240 (4770:0d7e) now has the current position
it sets put back before the original reruns, as lineto had (it showed when the timer
fix above sent some of its lines through the original). tests/guidance.txt goes back
to the shop at its round's end and, like the other shop sessions, catches the
"Earned interest" box redrawn at another moment with the DOS heap: its sounds and
last frame are compared there.
Checks: as before, on 24 recordings.

*Stage 34: game logic as C.* The game's small decisions for players, teams and computer
players are real C functions on the tanks' records and the game's data
(`src/game_logic.c`): whether a tank is a computer player (2b26:06be), a tank's countdown
and setting it (2b26:11f6, 2b26:15e3), whether two tanks fight (2b26:198d: never a tank
itself, everyone with no teams, other teams with Standard or Corporate teams), the pixel
steps along a line that count points near the current tank's colour and that stop a
computer player's line of sight at a tank's colour (2b26:1a20, 331d:0004), whether an item
is a guidance item (1f60:0ec1), a computer player's correction after a shot (3c7b:033c:
power down 10 when the shot ended further away than its target, else up 10, and its angle
2 nearer to 85 to 95 when the target is lower), the step of shark.cpp's computer player (inferred: the Poolshark) with the walls set to
3 or 4 (326d:0241), whether the round goes on for the teams (3b5c:0008) and each team's
number of tanks (3b5c:018c). `Tank` has its first word named: `kind` (0 and 1, inferred to
be people). They leave the stack below the stack pointer and AX and DX as the original's
code does (the second half of `src/game_logic.c`), and so do the players' routines of stage
28 now; `scripts/stack-check.sh` compares all of them call by call with the original's in
every session. Vicious teams (TEAM_MODE 3: whether one team is left, through 2b26:1915,
which no recording reaches), the game's error trap for a team out of range, a pixel the
port doesn't read natively and, for the two team routines' loops, an interrupt due on the
poll clock are left to the original's code.

Found on the way, the game's own and kept: shark.cpp's step works out its distance to its
target from its own place twice (both [bp+6]), so that distance is always 0 and it turns 1
further after any shot that didn't end exactly at its own x; and 3b5c:0008 counts a
team at or above MAXPLAYERS in a stack word it never cleared (the C leaves that word as the
original does).

What stays translated code, and why: a round (1b5a:0b1f, 1b5a:1349 and the falling and
settling of 1b5a), a turn (3359:000f, 3359:03d6, 29c5:0000 and the status line), the
computer players' aiming (326d:000c, 331d:007e, 35c2, 3c7b:0007, 3c7b:00fe, the flight they
try in 1f60:05e9) and the scoring (31a8, on the big numbers of 0c07). Each calls drawing,
sound, the dialogs or the floating point routines that are still translated code, and a C
function can't call those yet: a call leaves the original's frame, return address and
locals on the stack, which the callee and later code read, so it needs a way for C to make
such a call with the frame as the original's (a next step).
Checks: as before, on 24 recordings, with the stack comparison covering the 16 routines.

*Stage 35: C calls the old code.* `src/game_call.h` and `src/game_call.c` are the way a C
function calls the game's translated code and keeps the machine as the original's code
keeps it. The C function builds the original's stack frame (`game_enter`, `game_leave`:
BP, the locals, the saved SI and DI) and keeps its locals there, so the translated code
and the later code read them where they expect. `game_call` pushes the arguments and the
original's return address, calls the function and pops the arguments with the original's
flags. `game_loop_end` stands where the original's loop jumps back: there the port takes
a timer tick that is due, with every register and flag as the original's, so a tick lands
at the same instruction in both. Where the interpreter takes over in the middle (a C
function returns 0) the original's code carries on from that point, since the frame and
the registers are already the original's.

Through it these are real C functions now: a round's turn loop (3359:000f,
`game_round_play`: whose turn, each player's keys or the computer player's step, the round
over, a tank's countdown), the people's keys in simultaneous play (3359:01ee and 3359:02fe:
the six keys each, held keys with the original's timing, the turret, power, firing and
the next weapon), the next computer player's step in simultaneous play (3359:03d6) and the
round's setting up of each tank's countdown (1b5a:2a0e) (`src/game_turn.c`,
`src/game_round.c`). Two places where an earlier version differed from the original: the
tick count was read twice where the original reads it once (one look more on the poll
clock), and a compiled loop passes its back jump on the first entry too, so a tick lands
there in the original. Both are fixed and checked.

A new recording, `tests/simul_people.txt`, has a person against three computer players in
simultaneous play and presses all six of the person's keys through a round. It reaches
3359:02fe and three more functions no recording reached before (2124:0c11, 22f6:04bb,
4029:4fcb). One function was written as C and taken back: setting up one tank's
countdown (1b5a:2a40) keeps a list of routines whose adding, finding and freeing no
recording reaches (no tank gets a countdown in them), so it stays translated code.

Paths in the new C that no recording reaches, checked by reading against the original's
code only: the quit and round-over flags in the turn loop, the ds:50ee path, the loop
that waits for the shots to finish, and a computer player's weapon with none left. The
people's key paths in 3359:000f, 3359:01ee and 3359:02fe all run in the new recording. The stack comparison doesn't list the turn functions: the
dead stack after 3359:03d6 already differs in stage 34 (254 places, the same with and
without the new C), from functions it calls; the new C leaves what stage 34 left.

What stays translated code: a round's step (1b5a:0b1f) and 1b5a:1349, the falling and
settling, the status line and 29c5:0000, the computer players' aiming, and the scoring.
They can now be moved the same way.
The new recording has ai4_rules' settings, and like that one it plays a different match
with the DOS heap, about 30 s in, with the translated code alone too; its heaps aren't
compared, and everything else is.
Checks: as before, on 25 recordings; the stack comparison still matches in every one.

### 11. No simulated processor left

When the coverage report shows no translated function runs in any recording, the
translated code, `cpu`, the segment table and the DOS memory are removed from the desktop
build, and the remaining checks run against the golden files alone.
Checks: as above, on the plain C build; the Windows build on Actions.

## What a computer check cannot show, and what it means here

- **How it feels on your PC**: speed, smoothness and sound on real Windows hardware. The
  logic is checked exactly, but a build is worth one play at the end of chunks 5, 8 and 11.
- **Paths no recording reaches**: listed in each PR's coverage report, never rewritten
  blind. Any left at the end stay translated until a recording covers them.
- **The Miyoo build**: it keeps the translated code throughout unless you ask otherwise,
  so it is never put at risk by this work.
