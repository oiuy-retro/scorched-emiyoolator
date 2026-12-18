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
4. **Running on GitHub Actions.** The game is not in the repository, so Actions only
   compiles. The replays run in a Claude session, where the game files are at hand.

## The chunks

Each chunk is one pull request, stacked on the one before, with the checks it must pass
written in its description and the run's results in a comment. Nothing in a chunk depends
on someone playing; playing a build is welcome at any point, never required.

### 0. The test bench (no change to the game)

- **Poll clock** (`--test-clock`): in test runs, time moves only when the game looks at it
  (reads the BIOS tick count or the timer, waits for the retrace, calls `delay`), by a
  fixed step each time. The same game logic then sees the same times however many
  instructions it takes. Check: compiled, interpreter, native routines on and off, native
  heap on and off all give identical traces under it (today only some of these pairs do).
- **Game state dump**: name the game's key variables (players, tanks, money, score, wind,
  weapons, the ground's height per column, the round) and write them as text at the end
  of every turn, independent of where they are stored. A rewritten version writes the same
  text from its C structs. Check: identical dumps between every pair above.
- **Full picture log**: a hash of every frame, not only settled ones, and a log of every
  sound the game plays (frequency, start, length).
- **More recordings**: computer-only matches (no input, so no timing questions) at every
  graphics mode and several settings files, plus scripted sessions through the shop,
  every menu and dialog, saving and loading, each weapon and accessory, and every
  terrain and sky type. Target: 90% of the functions that a long computer-only run reaches,
  with a list of the rest and why (error paths, hardware the port never has).
- **Coverage report** (`scripts/coverage.sh`): which translated functions the recordings
  run, so every later chunk can show it only touched functions that are covered.
- **Golden files**: the expected dumps and hashes (no game data, only text and hashes),
  kept in `tests/golden/`, and `scripts/check.sh` that compares a build with them.

Checks for chunk 0 itself: two runs of everything are identical; all pairs above agree;
the coverage list is in the PR.

### 1. Names and modules (no change to the game)

Group the 1155 functions into modules (terrain, tanks, projectile flight, explosions and
falling dirt, weapons, computer players, shop, menus and dialogs, text and fonts, files,
the Borland C runtime) and give each a name, in a map file the recompiler reads. The
translated C changes only in its names.
Check: the generated code is identical apart from names; `scripts/check.sh` passes.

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

## A decision for you

The replays need the game files. The upstream project's release zip on GitHub already
carries the shareware game, so Actions could download it from there and run the whole
replay suite on every push. Without that, I run the replays in my own session for every PR
and post the results; Actions keeps checking that everything compiles and runs the checks
that need no game files. Both work; downloading the game on Actions waits for your yes.
