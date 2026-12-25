# Scorched Earth eMiYoolator
#
#   make                 desktop build (SDL2) with the recompiled game: build/host/scorch
#   make interp          desktop build, interpreter only: build/host/scorch-interp
#   make miyoo           ARM build for the Miyoo Mini (run inside the toolchain
#                        container, or use scripts/build-miyoo.sh): build/miyoo/scorch
#   make recompile       regenerate build/gen/*.c from $(EXE)
#   make GAME=folder     desktop build with the game folder's files built in, so
#                        the program runs on its own (see scripts/build-windows.sh
#                        for one self-contained scorch.exe)
#
# The game's code is translated from the user's own SCORCH.EXE at build time;
# nothing derived from it is part of the sources.

EXE ?= Original_EXE/SCORCH.EXE

RUNTIME := machine mv interp decode ops fpu dos bios vga pit kbd mouse ui script main hwmap hal settings gamemenu nheap rewrite rw_land rw_dirt rw_mtn rw_sky rw_shot rw_explode rw_gfx rw_fx rw_tank rw_round rw_crt rw_menu rw_crt2 rw_shop rw_dialog rw_text rw_play rw_util rw_main rw_gfx2 rw_crt3 rw_rest rw_more rw_screens rw_arsenal rw_sysmenu rw_libc rw_wild rw_save game_math game_io game_draw game_player game_logic game_call game_turn game_round rw_delay rw_record \
	embedded
GEN_FONT := build/gen/vgafont.c

CFLAGS_COMMON := -std=gnu99 -O2 -g -Wall -Wextra -Wno-unused-parameter -fno-strict-aliasing \
	-D_FILE_OFFSET_BITS=64 -Isrc

HOST_CC ?= cc
# compiler for the build's own tools (the recompiler, the file embedder)
BUILD_CC ?= cc
# desktop builds: the game's heap in host memory (src/nheap.c); HOST_DEFS=-DNHEAP_CHECK
# makes a slower test build that reports any address outside a heap block
HOST_DEFS ?=
HOST_CFLAGS = $(CFLAGS_COMMON) -DNATIVE_HEAP $(HOST_DEFS) $(shell sdl2-config --cflags)
HOST_LIBS = $(shell sdl2-config --libs) -lm -lpthread

MIYOO_CC ?= arm-linux-gnueabihf-gcc
MIYOO_CFLAGS := $(CFLAGS_COMMON) -mcpu=cortex-a7 -mfpu=neon-vfpv4 -mfloat-abi=hard \
	-DPLATFORM_MIYOO
MIYOO_LIBS := -lm -ldl -lpthread

# the game files built into the desktop program (GAME=folder), or none
GAME ?=
ifneq ($(GAME),)
HOST_DATA := build/host/gamedata.o
else
HOST_DATA := build/host/embedded_none.o
endif

HOST_RT := $(patsubst %,build/host/%.o,$(RUNTIME)) build/host/vgafont.o build/host/platform_sdl.o $(HOST_DATA)
MIYOO_RT := $(patsubst %,build/miyoo/%.o,$(RUNTIME)) build/miyoo/vgafont.o build/miyoo/platform_miyoo.o \
	build/miyoo/embedded_none.o

# generated game code (one file per x86 code segment) and its index
# (plain C from tools/recomp.c; -g0 keeps the build quick)
GEN_OPT := -O2 -g0
GEN_SRC = $(sort $(wildcard build/gen/seg_*.c)) build/gen/index.c
HOST_GEN = $(patsubst build/gen/%.c,build/host/gen/%.o,$(GEN_SRC))
MIYOO_GEN = $(patsubst build/gen/%.c,build/miyoo/gen/%.o,$(GEN_SRC))

.PHONY: all host interp miyoo recompile gen clean tools test-nheap

all: host

host: build/host/scorch

interp: build/host/scorch-interp

miyoo: build/miyoo/scorch

tools: build/tools/recomp

build/host/scorch-interp: $(HOST_RT) build/host/compiled_none.o
	$(HOST_CC) -o $@ $^ $(HOST_LIBS)

build/host/scorch: $(HOST_RT) $(HOST_GEN)
	$(HOST_CC) -o $@ $(HOST_RT) $(HOST_GEN) $(HOST_LIBS)

build/miyoo/scorch: $(MIYOO_RT) $(MIYOO_GEN)
	$(MIYOO_CC) -o $@ $(MIYOO_RT) $(MIYOO_GEN) $(MIYOO_LIBS)

# checks for the native heap that need no game files (tests/nheap_test.c)
test-nheap: build/host/nheap_test
	./build/host/nheap_test

build/host/nheap_test: tests/nheap_test.c src/nheap.c src/nheap.h src/cpu.h
	@mkdir -p $(dir $@)
	$(HOST_CC) $(CFLAGS_COMMON) -DNATIVE_HEAP -Isrc -o $@ tests/nheap_test.c src/nheap.c

build/host/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(HOST_CC) $(HOST_CFLAGS) -MMD -c -o $@ $<

build/miyoo/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(MIYOO_CC) $(MIYOO_CFLAGS) -MMD -c -o $@ $<

build/host/vgafont.o: $(GEN_FONT)
	@mkdir -p $(dir $@)
	$(HOST_CC) $(HOST_CFLAGS) -c -o $@ $<

build/miyoo/vgafont.o: $(GEN_FONT)
	@mkdir -p $(dir $@)
	$(MIYOO_CC) $(MIYOO_CFLAGS) -c -o $@ $<

build/host/gen/%.o: build/gen/%.c src/cpu.h src/ops.h src/insn.h src/gen.h
	@mkdir -p $(dir $@)
	$(HOST_CC) $(HOST_CFLAGS) $(GEN_OPT) -c -o $@ $<

build/miyoo/gen/%.o: build/gen/%.c src/cpu.h src/ops.h src/insn.h src/gen.h
	@mkdir -p $(dir $@)
	$(MIYOO_CC) $(MIYOO_CFLAGS) $(GEN_OPT) -c -o $@ $<

# the user's game files, from their folder (never part of the sources)
build/gen/gamedata.c: $(wildcard $(GAME)/*) tools/embed.c
	@mkdir -p build/tools build/gen
	$(BUILD_CC) -O2 -o build/tools/embed tools/embed.c
	build/tools/embed $@ "$(GAME)"

build/host/gamedata.o: build/gen/gamedata.c src/embedded.h
	@mkdir -p $(dir $@)
	$(HOST_CC) $(HOST_CFLAGS) -O0 -g0 -c -o $@ $<

$(GEN_FONT): build/fonts.bin scripts/bin2c.py
	@mkdir -p $(dir $@)
	python3 -I scripts/bin2c.py $< $@

build/fonts.bin:
	scripts/make-fonts.sh

# the recompiler is a host tool sharing the decoder
build/tools/recomp: tools/recomp.c src/decode.c src/insn.h src/cpu.h src/hal_list.h src/rewrite_list.h
	@mkdir -p $(dir $@)
	$(BUILD_CC) $(CFLAGS_COMMON) -o $@ tools/recomp.c src/decode.c

# regenerate when the exe, the entry list or the recompiler changed
# (tools/names.txt names the functions and parts of the game: names only)
build/gen/index.c: $(EXE) $(wildcard tools/entries.txt) tools/names.txt tools/recomp.c src/decode.c src/insn.h src/hal_list.h src/rewrite_list.h
	$(MAKE) build/tools/recomp
	@mkdir -p build/gen
	rm -f build/gen/seg_*.c build/gen/index.c
	build/tools/recomp $(EXE) build/gen $(wildcard tools/entries.txt) --names tools/names.txt

gen: build/gen/index.c

recompile:
	rm -f build/gen/index.c
	$(MAKE) gen

clean:
	rm -rf build/host build/miyoo build/tools build/gen/seg_*.c build/gen/index.c

-include $(wildcard build/host/*.d build/miyoo/*.d)
