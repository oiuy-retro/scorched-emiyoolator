#!/bin/sh
# One self-contained scorch.exe for Windows: the recompiled game, SDL2, the
# fonts and your game files all inside, nothing else to copy. Run it in an
# MSYS2 "MINGW64" shell, with these packages:
#   pacman -S make python mingw-w64-x86_64-gcc mingw-w64-x86_64-SDL2
#
#   scripts/build-windows.sh [GAME_FOLDER]     (default: Original_EXE)
#
# The game folder is your copy of Scorched Earth 1.5 (SCORCH.EXE and the
# .MTN and TALK files). The result is dist/scorch.exe. Do not share it: it
# holds the game. On first start it writes the game's files to
# %APPDATA%\Scorched eMiYoolator, where the game keeps its settings
# (SCORCH.CFG), saves and the display settings. A "game" folder or a
# SCORCH.EXE next to scorch.exe still wins, as before.
set -eu

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
SRC="$(cd "${1:-$ROOT/Original_EXE}" && pwd)"
[ -f "$SRC/SCORCH.EXE" ] || { echo "no SCORCH.EXE in $SRC" >&2; exit 1; }
command -v sdl2-config >/dev/null || { echo "install mingw-w64-x86_64-SDL2 (MINGW64 shell)" >&2; exit 1; }

# the fonts come from DOSBox (scripts/make-fonts.sh); a missing file stops here
[ -f "$ROOT/build/fonts.bin" ] || make -C "$ROOT" build/fonts.bin

make -C "$ROOT" gen EXE="$SRC/SCORCH.EXE"
rm -f "$ROOT/build/gen/gamedata.c"
make -C "$ROOT" -j"$(nproc)" host GAME="$SRC" \
	HOST_LIBS="-static $(sdl2-config --static-libs) -lm -lpthread -lwinmm -lshell32 -mwindows"
mkdir -p "$ROOT/dist"
strip -o "$ROOT/dist/scorch.exe" "$ROOT/build/host/scorch.exe"

# only Windows' own DLLs may be left
if objdump -p "$ROOT/dist/scorch.exe" | grep "DLL Name" | grep -viE \
	'(kernel32|user32|gdi32|winmm|imm32|ole32|oleaut32|shell32|setupapi|version|advapi32|msvcrt|ucrtbase|api-ms-win-[a-z0-9-]*|cfgmgr32|dinput8|hid|rpcrt4|uuid)\.dll'; then
	echo "dist/scorch.exe still needs the DLLs above" >&2
	exit 1
fi
echo "built dist/scorch.exe ($(wc -c < "$ROOT/dist/scorch.exe") bytes)"
