# Golden Sun: The Broken Seal ☀️ (tbs) and The Lost Age ⚓️ (tla), in six
# languages each: ja en de es fr it. `make tbs-en` builds one edition into
# out/tbs-en/tbs-en.gba; `make compare-tbs-en` also checks it against
# rom.sha1. Every rule the ROM is built by is in this file.

ifneq ($(words $(CURDIR)),1)
$(error The checkout path "$(CURDIR)" contains a space, which make cannot build from: move or rename it so the path has none)
endif

GAMES    := tbs tla
LANGS    := ja en de es fr it
EDITIONS := $(foreach game,$(GAMES),$(addprefix $(game)-,$(LANGS)))
TBS      := $(filter tbs-%,$(EDITIONS))
TLA      := $(filter tla-%,$(EDITIONS))

# UBFIX uses anonymous unions that the original compilers cannot parse.
# Modern builds enable it automatically. BUGFIX adds the gameplay fixes.
ifneq ($(filter 1,$(UBFIX) $(BUGFIX)),)
override MODERN := 1
BUGFIX_FLAG := $(if $(filter 1,$(BUGFIX)),-DBUGFIX=1)
endif
OUT_DIR = out/$(if $(SHIFT),shift-$(SHIFT)/)$(if $(LINKING),linking/)$(if $(MODERN),modern/)$(if $(DEBUG),debug/)$(if $(BUGFIX_FLAG),bugfix/)

# make SHIFT=n builds the shift test (below), which never matches rom.sha1.
ifneq ($(and $(SHIFT),$(filter compare%,$(MAKECMDGOALS))),)
$(error SHIFT builds the shift test, which never matches rom.sha1: compare takes no SHIFT)
endif
# make MODERN=1 builds with a modern GCC (MODERN_CC), which never matches rom.sha1.
ifneq ($(and $(MODERN),$(filter compare%,$(MAKECMDGOALS))),)
$(error MODERN builds with a modern GCC, which never matches rom.sha1: compare takes no MODERN)
endif
# make DEBUG=1 passes -g, which changes GCC 2.96 loop scheduling on ~15 files.
ifneq ($(and $(DEBUG),$(filter compare%,$(MAKECMDGOALS))),)
$(error DEBUG passes -g to GCC 2.96, which changes codegen on a few files: compare takes no DEBUG)
endif

SHA1SUM := $(shell { command -v sha1sum || command -v shasum; } 2>/dev/null)
ifndef EDITION
CPUS := $(shell sysctl -n hw.ncpu 2>/dev/null || nproc 2>/dev/null || getconf _NPROCESSORS_ONLN 2>/dev/null || echo 4)
JOBS ?= $(CPUS)
SHA1 := $(SHA1SUM) -c
endif
MAKEFLAGS += --no-print-directory
.SUFFIXES:
.DELETE_ON_ERROR:
# Keep every file the build makes, overlay ELFs and objects included, as pret
# keeps its intermediates: a debugger or a size report can read them.
.SECONDARY:

.DEFAULT_GOAL := all
# Plain make builds and checks all twelve editions, one job a core.
.PHONY: help all compare $(EDITIONS) $(addprefix compare-,$(EDITIONS)) compare-tbs compare-tla compare-editions clean
all:
	@$(MAKE) -j$(JOBS) $(if $(MODERN),$(EDITIONS),compare-editions)

help:
	@printf '%s\n' \
	  'make                    build all twelve editions and check each against rom.sha1' \
	  'make bootstrap          build the tools into tools/out; alchemy-gcc installs the compilers' \
	  'make tbs-en             build one edition: tbs or tla, then ja en de es fr it' \
	  'make compare-tbs-en     build one edition and check it against rom.sha1' \
	  'make compare-tbs        the six ☀️ editions' \
	  'make compare-editions   all twelve editions' \
	  'make modern             build all twelve editions with arm-none-eabi-gcc (MODERN_CC) into out/modern/' \
	  'make test               test the C build tools and the format' \
	  'make test-deps          check scene and battle effect header dependencies' \
	  'make test-fakematches   check marker kinds and counts in each game' \
	  'make test-shift         verify shifted ROM symbols for both English editions' \
	  'make test-incremental   recompile unchanged code and check that no image relinks' \
	  'make format             format all C in games/ and tools/ with clang-format-20' \
	  'make test-linking       add a row to the scene, resource and map lists and link: every name follows' \
	  'make test-objects       check PIC RAM-copied kernels and IWRAM-resident relocations' \
	  'make test-headers       check every C header compiles standalone and is guarded against double include' \
	  'make test-interfaces    check cross-file symbol types (LTO) and missing prototypes' \
	  'make SHIFT=4 tbs-en     the shift test: everything after the header moves 4 bytes' \
	  'make UBFIX=1 tbs-en     use modern GCC with undefined behaviour fixes' \
	  'make BUGFIX=1 tbs-en    apply game fixes too, in out/modern/bugfix/' \
	  'make test-fixes         link with and without optional game fixes' \
	  'make DEBUG=1 tbs-en     build with DWARF debug info into out/debug/ (combine with MODERN=1 for DWARF-5)' \
	  'make size               print ROM, IWRAM, EWRAM and tightest overlay budgets (SIZE_EDITION=tla-en)' \
	  'make compile_commands.json  write clangd compilation database (COMPDB_EDITION=tla-en)'

# Each edition builds in its own make, so its variables below are set once;
# the tools are built first, once. GNU Make 3.81, macOS's make,
# busy-waits when a parallel make waits for a job, so there each edition
# builds serially while the editions still build side by side.
SERIAL := $(if $(filter 3.%,$(MAKE_VERSION)),-j1)
$(EDITIONS): $(if $(MODERN),tools,bootstrap) lists
	@$(MAKE) $(SERIAL) -f Makefile EDITION=$@ rom

$(addprefix compare-,$(EDITIONS)): compare-%: %
	@grep -F ' out/$*/$*.gba' rom.sha1 | $(SHA1) -

compare-tbs: $(addprefix compare-,$(TBS))
compare-tla: $(addprefix compare-,$(TLA))
compare-editions: compare-tbs compare-tla
compare: compare-tbs-en

# make modern: all twelve editions built and linked with MODERN_CC
# (arm-none-eabi-gcc) into out/modern/<edition>/<edition>.gba; modern-tbs and
# modern-tla for one game's six. Does not require alchemy-gcc.
ifndef EDITION
.PHONY: modern modern-tbs modern-tla
modern-tbs: $(addprefix modern-,$(TBS))
modern-tla: $(addprefix modern-,$(TLA))
modern: modern-tbs modern-tla
modern-%: tools lists
	@$(MAKE) $(SERIAL) -f Makefile EDITION=$* MODERN=1 rom
endif

clean:
	rm -rf out
	rm -f $(LISTS) $(TABLES) $(MAPS)
	find games -type f \( $(foreach suffix,$(ASSET_SUFFIXES),-name '*.$(suffix)' -o -name '*.$(suffix).d' -o) -false \) -delete

# --- Tools ---------------------------------------------------------------

TOOLS    := tools/out
COMPILER := tools/alchemy-gcc

XGCC   := $(COMPILER)/xgcc -B$(COMPILER)/
CC1    := $(COMPILER)/cc1
CPP    := $(COMPILER)/cpp0
AGBCC  := $(COMPILER)/old_agbcc
ARMCC  := $(COMPILER)/gcc2952_arm
CCAS   := $(COMPILER)/as
CCASFLAGS := -marm7tdmi
PREFIX := arm-none-eabi-
AS      := $(PREFIX)as
LD      := $(PREFIX)ld
OBJCOPY := $(PREFIX)objcopy
OBJDUMP := $(PREFIX)objdump
NM      := $(PREFIX)nm
LIBGCC  := $(COMPILER)/libgcc.a

AGSGFX  := $(TOOLS)/ags-graphics
WAV2AGS := $(TOOLS)/ags-audio
MID2AGS := $(TOOLS)/ags-music
PO2AGS  := $(TOOLS)/ags-text
SCANINC := $(TOOLS)/ags-deps
OVLPACK := $(TOOLS)/ags-overlays
GBAFIX  := $(TOOLS)/ags-header
ENUMS   := $(TOOLS)/ags-enums

# --- Assets --------------------------------------------------------------
# A picture or table is built beside its source, in every edition the same:
# games/.../NAME.FORM[.CODEC] from NAME.png, or from NAME.tsv for a table
# form. ags-graphics reads the form and codec from the file name it writes.

PICTURE_FORMS := 1bpp 4bpp 4bpp16x16 4bpp16x32 4bpp32x8 4bpp32x16 4bpp32x32 4bpp64x64 \
                 8bpp 8bpp8x16 8bpp16x16 8bpp64x64 bitmap font gbapal glyphs icon4 icons pictures strips
TABLE_FORMS   := blocks delta0 delta1 delta2 icons4 parts plane script table
CODECS        := lz plz mtf d7 hlz
FORMS         := $(PICTURE_FORMS) $(TABLE_FORMS)
ASSET_SUFFIXES := $(FORMS) $(foreach form,$(FORMS),$(addprefix $(form).,$(CODECS))) \
                  $(addprefix bitmaps.,$(CODECS)) bin grid.lz scene.lz tilemap.lz collision.lz sprites spriteblocks

# Every file an encoder reads is a prerequisite: a compressed asset's packer
# patch (NAME_patch.tsv, W3) where it has one, and whatever else a recipe
# reads (a part list's parts, a sprite bank's sprites), which ags-graphics
# lists in NAME.FORM[.CODEC].d beside what it writes, as a compiler's -MMD.
.SECONDEXPANSION:
PATCH := $$$$(wildcard $$$$*_patch.tsv)

$(foreach form,$(PICTURE_FORMS),$(eval %.$(form): %.png $$(AGSGFX) ; $$(AGSGFX) $$< $$@))
$(foreach form,$(PICTURE_FORMS),$(foreach codec,$(CODECS),$(eval %.$(form).$(codec): %.png $(PATCH) $$(AGSGFX) ; $$(AGSGFX) $$< $$@)))
%.gbapal: %.pal $(AGSGFX) ; $(AGSGFX) $< $@
$(foreach codec,$(CODECS),$(eval %.gbapal.$(codec): %.pal $(PATCH) $$(AGSGFX) ; $$(AGSGFX) $$< $$@))
# A map's grid is three tables, one number a square: picture, behavior, shape.
%/map.grid.lz: %/grid_picture.tsv %/grid_behavior.tsv %/grid_shape.tsv $$(wildcard $$*/grid_picture_patch.tsv $$*/grid_actors.tsv) $(AGSGFX) ; $(AGSGFX) $< $@
$(foreach lang,$(LANGS),$(eval %/map_$(lang).grid.lz: %/grid_picture_$(lang).tsv %/grid_behavior_$(lang).tsv %/grid_shape_$(lang).tsv $$$$(wildcard $$$$*/grid_picture_$(lang)_patch.tsv $$$$*/grid_actors_$(lang).tsv) $$(AGSGFX) ; $$(AGSGFX) $$< $$@))
# A map's scene is three tables: its points, entrances and bounds.
%/scene.scene.lz: %/points.tsv %/entrances.tsv %/bounds.tsv $(AGSGFX) ; $(AGSGFX) $< $@
%/scene_ja.scene.lz: %/points_ja.tsv %/entrances_ja.tsv %/bounds_ja.tsv $(AGSGFX) ; $(AGSGFX) $< $@
$(foreach form,$(TABLE_FORMS),$(eval %.$(form): %.tsv $$(AGSGFX) ; $$(AGSGFX) $$< $$@))
$(foreach form,$(TABLE_FORMS),$(foreach codec,$(CODECS),$(eval %.$(form).$(codec): %.tsv $(PATCH) $$(AGSGFX) ; $$(AGSGFX) $$< $$@)))
# A sprite bank is one table for every edition: an edition's bank, sprites_ja,
# draws NAME_ja.png and reads NAME_ja.tsv wherever a sprite has them.
$(foreach form,sprites spriteblocks,$(eval %.$(form): %.tsv $$(AGSGFX) ; $$(AGSGFX) $$< $$@))
$(foreach form,sprites spriteblocks,$(foreach lang,$(LANGS),$(eval %/sprites_$(lang).$(form): %/sprites.tsv $$(AGSGFX) ; $$(AGSGFX) $$< $$@)))

# An animation whose pictures differ in size, so that no one sheet holds them:
# NAME.bitmaps.CODEC from NAME_00.png, NAME_01.png and on, each picture's
# pixels in turn.
PICTURE_RUN := $$$$(wildcard $$$$*_[0-9][0-9].png)
$(foreach codec,$(CODECS),$(eval %.bitmaps.$(codec): %_00.png $(PICTURE_RUN) $(PATCH) $$(AGSGFX) ; $$(AGSGFX) $$< $$@))

# A background's tile map as the screen shows it, a grid of tile numbers with
# its flips and palettes in two tables beside it where it has them, and the
# world map's collision tiles as the game reads them.
%.tilemap.lz: %.tsv $$(wildcard $$*.flip.tsv $$*.palette.tsv $$*_patch.tsv) $(AGSGFX) ; $(AGSGFX) $< $@
%.collision.lz: %.tsv $$(wildcard $$*_patch.tsv) $(AGSGFX) ; $(AGSGFX) $< $@

# Sound samples: NAME.pcm8.bin from NAME.pcm8.wav.
%.pcm8.bin: %.pcm8.wav $(WAV2AGS) ; $(WAV2AGS) $< $@

# --- One edition ---------------------------------------------------------

ifdef EDITION
GAME  := $(word 1,$(subst -, ,$(EDITION)))
LANG  := $(word 2,$(subst -, ,$(EDITION)))
# make SHIFT=n tbs-en is the shift test: everything after the header moves n
# bytes (a multiple of 4), built into out/shift-n/ so out/<edition> is untouched.
# make test-linking builds with LINKING=1, into out/linking/, as the shift test
# builds into its own folder; make modern builds with MODERN=1, into out/modern/.
# make DEBUG=1 builds with DWARF debug info (-g) into out/debug/ (or
# out/modern/debug/) so .elf and overlay .elf files carry full source/line
# debug info for gdb/addr2line. Under MODERN=1 the .gba stays byte-identical.
BUILD := $(OUT_DIR)$(EDITION)
ROM   := $(BUILD)/$(EDITION).gba
ELF   := $(BUILD)/$(EDITION).elf
DEBUG_FLAG := $(if $(DEBUG),-g)

UPPER_tbs := TBS
UPPER_tla := TLA
UPPER_ja := JA
UPPER_en := EN
UPPER_de := DE
UPPER_es := ES
UPPER_fr := FR
UPPER_it := IT
DEFINE := $(UPPER_$(GAME))_EDITION_$(UPPER_$(LANG))

# The Game Pak's last address: objcopy fills the image to it with zeros.
ROM_END_tbs := 0x08800000
ROM_END_tla := 0x09000000

# Two include paths: the game's own, then games/common for shared code
# such as "sdk/flash.h" and "window/target_track.h". A header names its
# bank folder in its path, as pret's do (#include "field/actor.h").
INCLUDES := -Igames/$(GAME)/include -Igames/common

# Game C: alchemy-gcc's GCC of July 2000, one option set per game;
# ⚓️'s overlays swap -O2 for -Os below, by file and place in the build.
# Under MODERN=1, every C file goes through MODERN_CC (arm-none-eabi-gcc) and
# links into a complete ROM in out/modern/<edition>/<edition>.gba. Keep -Werror
# to stable frontend/type diagnostics rather than optimizer heuristics that vary
# across GCC versions.
MODERN_CC ?= arm-none-eabi-gcc
ifdef MODERN
LIBGCC := $(shell $(MODERN_CC) -mthumb -mthumb-interwork -mcpu=arm7tdmi -mabi=apcs-gnu -print-libgcc-file-name)
CFLAGS := -mcpu=arm7tdmi -mabi=apcs-gnu -O2 -fno-toplevel-reorder -std=gnu89 \
          -ffreestanding -nostdinc -fno-zero-initialized-in-bss -fno-tree-loop-distribute-patterns \
          -fno-unwind-tables -fno-asynchronous-unwind-tables \
          -DMODERN=1 $(BUGFIX_FLAG) -Wall -Wextra -Wno-sign-compare -Wno-unused-parameter \
          -Wno-missing-field-initializers -Wno-pointer-sign -fdiagnostics-plain-output \
          -Werror=implicit-int -Werror=missing-parameter-type \
          -Werror=implicit-function-declaration -Werror=return-type \
          -Werror=incompatible-pointer-types -Werror=int-conversion \
          -Werror=discarded-qualifiers -Werror=cast-function-type \
          -Werror=sequence-point -Werror=uninitialized -Wno-error=maybe-uninitialized \
          -Werror=unused-function -Werror=overflow \
          $(DEBUG_FLAG) $(INCLUDES) -D$(DEFINE)=1 -I$(BUILD)
else
CFLAGS_tbs := -O2 -mthumb -mthumb-interwork -nostdinc -fcall-used-r4
CFLAGS_tla := -O2 -mthumb -nostdinc -fcall-used-r4 -mtune=gba
CFLAGS := $(CFLAGS_$(GAME)) $(DEBUG_FLAG) $(INCLUDES) -D$(DEFINE)=1 -I$(BUILD)
endif

# The sound and flash libraries: pret's old_agbcc. ARM C: GCC 2.95.2.
CPPFLAGS_ARM := -lang-c -nostdinc '-Acpu(arm)' '-Amachine(arm)' -D__CHAR_UNSIGNED__ -D__OPTIMIZE__ \
                -D__ARM_ARCH_4T__ -D__APCS_32__ -D__ARMEL__ -Darm_elf -D__ELF__
CPPFLAGS_AGBCC := $(CPPFLAGS_ARM) $(INCLUDES) -D__GNUC__=2 -D__GNUC_MINOR__=9 \
                  -D__GNUC_PATCHLEVEL__=0 -D__THUMBEL__ -Dthumb -D__thumb__ -D$(DEFINE)=1 -I$(BUILD)
CPPFLAGS_ARMCC := $(CPPFLAGS_ARM) $(INCLUDES) \
                  -D__GNUC__=2 -D__GNUC_MINOR__=95 -D__GNUC_PATCHLEVEL__=2 -Darm -D__arm__ -D$(DEFINE)=1 -I$(BUILD)
SOUND_C := $(addprefix games/common/sdk/sound/,sound.c tables.c driver.c) \
           games/tla/src/sound/sdk/player_work_copy.c \
           games/tla/src/sound/sdk/midi_key_to_freq_work_copy.c
FLASH_C := $(addprefix games/common/sdk/flash/,flash.c sst.c atmel.c program_flash_sector.c)
ARM_C   := games/common/engine/rom_start.c games/tbs/src/window/glyph_arm.c games/tbs/src/window/window_spans.c \
           games/tbs/src/field/actor_update_arm.c games/tbs/src/field/world_map_lines.c \
           games/tla/src/window/glyph_arm.c games/tla/src/window/window_spans.c \
           games/tla/src/field/grid_outline.c games/tla/src/field/world_map_lines.c \
           games/tla/src/system/sl_mul_arm.c

ASFLAGS := -mcpu=arm7tdmi -mthumb-interwork
EDITION_ASFLAGS := --defsym $(DEFINE)=1 -I$(BUILD) $(ASFLAGS) $(DEBUG_FLAG) $(if $(MODERN),--defsym MODERN=1) $(if $(SHIFT),--defsym ROM_SHIFT=$(SHIFT))

OVERLAY_STREAM := games/$(GAME)/src/system/overlay/overlays.list
# The linker script: games/$(GAME)/ld_script.ld, run through the C
# preprocessor for the edition as its C is, once for the main image and once
# for each overlay (-DOVERLAY -DOVERLAY_<name>). The overlays are the names its
# overlay.ld tests; each image links the objects its script names, in order.
# An overlay has no number here: that is its row in the resource directory.
OVERLAY_LD := games/$(GAME)/src/system/overlay/overlay.ld
OVERLAY_NAMES := $(shell sed -n 's/^\#\(el\)*if defined(OVERLAY_\([A-Za-z0-9]*\))$$/\2/p' $(OVERLAY_LD))
ifdef MODERN
LD_CPP := $(MODERN_CC) -E -P -x assembler-with-cpp -nostdinc -Igames/$(GAME)/include -Igames/common -D$(DEFINE)=1 -DMODERN=1 $(if $(SHIFT),-DROM_SHIFT=$(SHIFT))
else
LD_CPP := $(CPP) -P -lang-asm -nostdinc -Igames/$(GAME)/include -Igames/common -D$(DEFINE)=1 $(if $(SHIFT),-DROM_SHIFT=$(SHIFT))
endif
LD_CPP += $(BUGFIX_FLAG)
LD_HEADERS := $(addprefix games/$(GAME)/include/,config.h edition.h fixes.h) games/common/features.h
LD_SCRIPT := $(BUILD)/ld/main.ld
LD_NO_WARN_RWX := $(shell $(LD) --help 2>/dev/null | grep -q -- --no-warn-rwx-segments && echo --no-warn-rwx-segments)
LDFLAGS := --no-warn-mismatch $(LD_NO_WARN_RWX) -T $(LD_SCRIPT)
OVERLAY_SCRIPT = --no-warn-mismatch $(LD_NO_WARN_RWX) -T $(BUILD)/ld/overlay_$*.ld
# A script is rewritten only when its text changes, so an edit that leaves an
# image's script as it was relinks nothing; its stamp records when it last ran,
# and a script that has gone missing runs its stamp's recipe again.
if_missing = $(if $(wildcard $(1)),,FORCE)
update_if_changed = { cmp -s $(1) $(2) && rm $(1) || mv $(1) $(2); }
sh_val = '$(subst ','\'',$($(1)))'

BASE_CFLAGS := $(CFLAGS)
OVERLAY_CFLAGS := $(if $(or $(filter tla,$(GAME)),$(MODERN)),$(subst -O2,-Os,$(CFLAGS)),$(CFLAGS))

# Build-configuration and compiler fingerprints: each stamp runs on every
# build and updates its fingerprint only when flags or tool binaries change,
# so unchanged builds stay idle while flag edits or compiler updates rebuild
# affected objects and links.
ifeq ($(filter check-headers print-size write-compile-commands,$(MAKECMDGOALS)),)
ifdef MODERN
CC_BINS := $(wildcard \
	$(shell command -v $(firstword $(MODERN_CC)) 2>/dev/null) \
	$(shell $(MODERN_CC) -print-prog-name=cc1 2>/dev/null) \
	$(shell $(MODERN_CC) -print-prog-name=as 2>/dev/null))
else
CC_BINS    := $(COMPILER)/xgcc $(CC1) $(CPP) $(CCAS)
AGBCC_BINS := $(CPP) $(AGBCC) $(CCAS)
ARMCC_BINS := $(CPP) $(ARMCC) $(CCAS)
endif
AS_BIN     := $(wildcard $(shell command -v $(firstword $(AS)) 2>/dev/null))
LD_CPP_BIN := $(wildcard $(shell command -v $(firstword $(LD_CPP)) 2>/dev/null))
LD_BIN     := $(wildcard $(shell command -v $(firstword $(LD)) 2>/dev/null))

$(BUILD)/flags/%: $(BUILD)/flags/%.stamp ;
$(BUILD)/flags/cc.stamp: FORCE
	@mkdir -p $(@D)
ifdef MODERN
	@{ printf 'MODERN=1\nMODERN_CC=%s\nBASE_CFLAGS=%s\nOVERLAY_CFLAGS=%s\nSOUND_C=%s\nFLASH_C=%s\nARM_C=%s\n' \
	     $(call sh_val,MODERN_CC) $(call sh_val,BASE_CFLAGS) $(call sh_val,OVERLAY_CFLAGS) \
	     $(call sh_val,SOUND_C) $(call sh_val,FLASH_C) $(call sh_val,ARM_C); \
	   $(MODERN_CC) --version; \
	   $(if $(CC_BINS),$(SHA1SUM) $(CC_BINS);) } > $@.new
else
	@{ printf 'XGCC=%s\nBASE_CFLAGS=%s\nOVERLAY_CFLAGS=%s\nCCAS=%s\nCCASFLAGS=%s\nDEBUG=%s\nSOUND_C=%s\nFLASH_C=%s\nARM_C=%s\n' \
	     $(call sh_val,XGCC) $(call sh_val,BASE_CFLAGS) $(call sh_val,OVERLAY_CFLAGS) \
	     $(call sh_val,CCAS) $(call sh_val,CCASFLAGS) $(call sh_val,DEBUG) \
	     $(call sh_val,SOUND_C) $(call sh_val,FLASH_C) $(call sh_val,ARM_C); \
	   $(if $(CC_BINS),$(SHA1SUM) $(CC_BINS);) } > $@.new
endif
	@$(call update_if_changed,$@.new,$(@:.stamp=))
	@touch $@
$(BUILD)/flags/agbcc.stamp: FORCE
	@mkdir -p $(@D)
	@{ printf 'CPP=%s\nCPPFLAGS_AGBCC=%s\nAGBCC=%s\nDEBUG_FLAG=%s\nCCAS=%s\nCCASFLAGS=%s\n' \
	     $(call sh_val,CPP) $(call sh_val,CPPFLAGS_AGBCC) $(call sh_val,AGBCC) \
	     $(call sh_val,DEBUG_FLAG) $(call sh_val,CCAS) $(call sh_val,CCASFLAGS); \
	   $(if $(AGBCC_BINS),$(SHA1SUM) $(AGBCC_BINS);) } > $@.new
	@$(call update_if_changed,$@.new,$(@:.stamp=))
	@touch $@
$(BUILD)/flags/armcc.stamp: FORCE
	@mkdir -p $(@D)
	@{ printf 'CPP=%s\nCPPFLAGS_ARMCC=%s\nARMCC=%s\nDEBUG=%s\nCCAS=%s\nCCASFLAGS=%s\n' \
	     $(call sh_val,CPP) $(call sh_val,CPPFLAGS_ARMCC) $(call sh_val,ARMCC) \
	     $(call sh_val,DEBUG) $(call sh_val,CCAS) $(call sh_val,CCASFLAGS); \
	   $(if $(ARMCC_BINS),$(SHA1SUM) $(ARMCC_BINS);) } > $@.new
	@$(call update_if_changed,$@.new,$(@:.stamp=))
	@touch $@
$(BUILD)/flags/as.stamp: FORCE
	@mkdir -p $(@D)
	@{ printf 'AS=%s\nASFLAGS=%s\nEDITION_ASFLAGS=%s\n' \
	     $(call sh_val,AS) $(call sh_val,ASFLAGS) $(call sh_val,EDITION_ASFLAGS); \
	   $(if $(AS_BIN),$(SHA1SUM) $(AS_BIN);) } > $@.new
	@$(call update_if_changed,$@.new,$(@:.stamp=))
	@touch $@
$(BUILD)/flags/ld_cpp.stamp: FORCE
	@mkdir -p $(@D)
	@{ printf 'LD_CPP=%s\n' $(call sh_val,LD_CPP); \
	   $(if $(LD_CPP_BIN),$(SHA1SUM) $(LD_CPP_BIN);) } > $@.new
	@$(call update_if_changed,$@.new,$(@:.stamp=))
	@touch $@
$(BUILD)/flags/ld.stamp: FORCE
	@mkdir -p $(@D)
	@{ printf 'LD=%s\nLDFLAGS=%s\nLD_NO_WARN_RWX=%s\n' \
	     $(call sh_val,LD) $(call sh_val,LDFLAGS) $(call sh_val,LD_NO_WARN_RWX); \
	   $(if $(LD_BIN),$(SHA1SUM) $(LD_BIN);) \
	   $(if $(LIBGCC),$(SHA1SUM) $(LIBGCC);) } > $@.new
	@$(call update_if_changed,$@.new,$(@:.stamp=))
	@touch $@
ifdef MODERN
$(BUILD)/flags/interfaces.stamp: FORCE
	@mkdir -p $(@D)
	@{ printf 'MODERN_CC=%s\nINTERFACE_CFLAGS=%s\nOVERLAY_INTERFACE_CFLAGS=%s\nARM_C=%s\n' \
	     $(call sh_val,MODERN_CC) $(call sh_val,INTERFACE_CFLAGS) $(call sh_val,OVERLAY_INTERFACE_CFLAGS) $(call sh_val,ARM_C); \
	   $(MODERN_CC) --version; \
	   $(if $(CC_BINS),$(SHA1SUM) $(CC_BINS);) } > $@.new
	@$(call update_if_changed,$@.new,$(@:.stamp=))
	@touch $@
endif
endif

$(BUILD)/ld/main.ld: $(BUILD)/ld/main.stamp ;
$(BUILD)/ld/main.stamp: games/$(GAME)/ld_script.ld $(LD_HEADERS) $(BUILD)/flags/ld_cpp $(LD_CPP_BIN) $(call if_missing,$(BUILD)/ld/main.ld)
	@mkdir -p $(@D)
	new=$(@:.stamp=.ld).$$$$.new; $(LD_CPP) $< -o $$new && $(call update_if_changed,$$new,$(@:.stamp=.ld))
	@touch $@
$(BUILD)/ld/overlay_%.ld: $(BUILD)/ld/overlay_%.stamp ;
$(BUILD)/ld/overlay_%.stamp: games/$(GAME)/ld_script.ld $(OVERLAY_LD) $(LD_HEADERS) $(BUILD)/flags/ld_cpp $(LD_CPP_BIN) $$(call if_missing,$(BUILD)/ld/overlay_$$*.ld)
	@mkdir -p $(@D)
	new=$(@:.stamp=.ld).$$$$.new; $(LD_CPP) -DOVERLAY -DOVERLAY_$* $< -o $$new && $(call update_if_changed,$$new,$(@:.stamp=.ld))
	@touch $@
.PHONY: FORCE
FORCE:
# The objects each script names, first mention first, as make variables.
$(BUILD)/objects.mk: $(LD_SCRIPT) $(OVERLAY_NAMES:%=$(BUILD)/ld/overlay_%.ld)
	@new=$@.$$$$.new; awk -v overlays='$(OVERLAY_NAMES)' ' \
	  BEGIN { print "# Written by the Makefile from the linker script: do not edit." } \
	  function emit() { \
	    if (cur == "") return; \
	    print cur " :=" list; \
	    if (cur == "MAIN_OBJS") print "OVERLAYS := " overlays; \
	    split("", seen); list = "" \
	  } \
	  FNR == 1 { \
	    emit(); \
	    if (FILENAME ~ /\/main\.ld$$/) cur = "MAIN_OBJS"; \
	    else { cur = FILENAME; sub(/.*\/overlay_/, "OVERLAY_OBJS_", cur); sub(/\.ld$$/, "", cur) } \
	  } \
	  { s = $$0; \
	    while (match(s, /\*\/games\/[^"( ]*\.o/)) { \
	      obj = substr(s, RSTART + 2, RLENGTH - 4); \
	      if (!seen[obj]++) list = list " \\\n\t$$(BUILD)/obj/" obj ".o"; \
	      s = substr(s, RSTART + RLENGTH) \
	    } \
	  } \
	  END { emit() }' $^ > $$new && $(call update_if_changed,$$new,$@)
OVERLAY_DEPS = $(BUILD)/ld/overlay_$*.ld
ifeq ($(filter check-headers,$(MAKECMDGOALS)),)
include $(BUILD)/objects.mk

# The source an object is built from: NAME.c, NAME.s or NAME.mid.
source = $(firstword $(wildcard $(1).c $(1).s $(1).mid))
OVERLAY_OBJS := $(foreach name,$(OVERLAYS),$(OVERLAY_OBJS_$(name)))
OBJS := $(sort $(MAIN_OBJS) $(OVERLAY_OBJS))
# ⚓️'s overlays are built for size: C linked only into overlays takes -Os.
# Under MODERN=1, ☀️'s overlays also take -Os so the tightest scenes stay inside OverlayArea.
ifneq ($(or $(filter tla,$(GAME)),$(MODERN)),)
$(filter-out $(MAIN_OBJS),$(OVERLAY_OBJS)): CFLAGS := $(OVERLAY_CFLAGS)
endif
SRCS := $(foreach object,$(OBJS:$(BUILD)/obj/%.o=%),$(call source,$(object)))

# The overlays' packed streams go into the main image through one source,
# so it is assembled once the overlays are linked against the main image.
STREAM := $(BUILD)/obj/$(OVERLAY_STREAM).o
LINKED := $(filter-out $(STREAM),$(MAIN_OBJS))

$(BUILD)/deps.mk: $(BUILD)/objects.mk $(SCANINC) $(SRCS)
	$(SCANINC) $@ $(BUILD) $(BUILD)/obj $(INCLUDES) -I$(BUILD) -G enums/ -G text/ -G overlays/ -- $(SRCS)
# Read once the object list is: the scan needs its sources.
ifneq ($(wildcard $(BUILD)/objects.mk),)
include $(BUILD)/deps.mk
-include $(wildcard $(addsuffix .d,$(filter $(addprefix %.,$(ASSET_SUFFIXES)),$(DEPENDENCIES))))
endif
endif

# check-headers: compile every header for this edition standalone and included
# twice to enforce self-contained includes and idempotent include guards.
HEADER_CC := $(if $(MODERN),$(MODERN_CC) -mthumb $(CFLAGS) -Werror,$(XGCC) $(CFLAGS))
.PHONY: check-headers
check-headers: $(BUILD)/text/msg_ids.h
	@bad=0; count=0; \
	for hdr in $$(find games/$(GAME)/include games/$(GAME)/src games/common -name '*.h' | sort); do \
	  count=$$((count + 1)); \
	  printf '#include "%s/%s"\n#include "%s/%s"\n' "$(CURDIR)" "$$hdr" "$(CURDIR)" "$$hdr" | \
	    $(HEADER_CC) -fsyntax-only -x c - || bad=$$((bad + 1)); \
	done; \
	if [ "$$bad" -ne 0 ]; then \
	  printf 'test-headers: %s: %d of %d headers failed\n' "$(EDITION)" "$$bad" "$$count"; exit 1; \
	fi; \
	printf 'test-headers: %s: %d headers: OK\n' "$(EDITION)" "$$count"

# check-interfaces: compile the main image's and overlays' C with MODERN_CC
# using -flto -Wmissing-prototypes, link with -Wlto-type-mismatch to check
# cross-file function and object types (main-vs-main, overlay-vs-main, within
# multi-file overlays, and the scene-entry contract), and hold both main C and
# overlays to their reviewed prototype ceilings.
ifdef MODERN
MAIN_C := $(filter %.c,$(foreach object,$(MAIN_OBJS:$(BUILD)/obj/%.o=%),$(call source,$(object))))
INTERFACE_OBJS := $(patsubst %.c,$(BUILD)/interfaces/obj/%.o,$(MAIN_C))
INTERFACE_WARNS := $(INTERFACE_OBJS:.o=.warn)
INTERFACE_CFLAGS := $(BASE_CFLAGS) -O0 -flto -Wmissing-prototypes
OVERLAY_ALL_OBJS := $(sort $(foreach ovl,$(OVERLAYS),$(OVERLAY_OBJS_$(ovl))))
OVERLAY_C := $(filter %.c,$(foreach object,$(OVERLAY_ALL_OBJS:$(BUILD)/obj/%.o=%),$(call source,$(object))))
OVERLAY_INTERFACE_OBJS := $(patsubst %.c,$(BUILD)/interfaces/ovl/%.o,$(OVERLAY_C))
OVERLAY_INTERFACE_WARNS := $(OVERLAY_INTERFACE_OBJS:.o=.warn)
OVERLAY_INTERFACE_CFLAGS := $(BASE_CFLAGS) -O0 -flto -Wmissing-prototypes
-include $(INTERFACE_OBJS:.o=.d) $(OVERLAY_INTERFACE_OBJS:.o=.d)

$(BUILD)/interfaces/obj/%.o: %.c $(BUILD)/text/msg_ids.h $(BUILD)/flags/interfaces $(CC_BINS)
	@mkdir -p $(@D)
	@$(MODERN_CC) $(if $(filter $(ARM_C),$<),-marm,-mthumb) -mthumb-interwork $(INTERFACE_CFLAGS) -MMD -MP -MF $(@:.o=.d) -c -o $@ $< 2>$(@:.o=.warn) || { cat $(@:.o=.warn) >&2; rm -f $(@:.o=.warn); exit 1; }

$(BUILD)/interfaces/ovl/%.o: %.c $(BUILD)/text/msg_ids.h $(BUILD)/flags/interfaces $(CC_BINS)
	@mkdir -p $(@D)
	@$(MODERN_CC) -mthumb -mthumb-interwork $(OVERLAY_INTERFACE_CFLAGS) -MMD -MP -MF $(@:.o=.d) -c -o $@ $< 2>$(@:.o=.warn) || { cat $(@:.o=.warn) >&2; rm -f $(@:.o=.warn); exit 1; }

OVL_INTRA_LOGS :=
define OVERLAY_INTRA_RULE
OVL_C_$(1) := $$(filter %.c,$$(foreach object,$$(OVERLAY_OBJS_$(1):$$(BUILD)/obj/%.o=%),$$(call source,$$(object))))
ifneq ($$(word 2,$$(OVL_C_$(1))),)
OVL_INTRA_LOGS += $$(BUILD)/interfaces/ovl-check/$(1).log
$$(BUILD)/interfaces/ovl-check/$(1).log: $$(patsubst %.c,$$(BUILD)/interfaces/ovl/%.o,$$(OVL_C_$(1)))
	@mkdir -p $$(@D)
	@$$(MODERN_CC) -mthumb -mthumb-interwork -mcpu=arm7tdmi -mabi=apcs-gnu -O0 -flto -nostdlib \
	  -Wl,--unresolved-symbols=ignore-all -Wl,-e,0 -Wlto-type-mismatch \
	  -fdiagnostics-plain-output -o $$(@:.log=.elf) $$^ \
	  2>$$@ || { cat $$@ >&2; rm -f $$@; exit 1; }
endif
endef
$(foreach ovl,$(OVERLAYS),$(eval $(call OVERLAY_INTRA_RULE,$(ovl))))

INTERFACE_TYPE_MAX_tbs := 0
INTERFACE_TYPE_MAX_tla := 0
INTERFACE_PROTO_MAX_tbs :=
INTERFACE_PROTO_MAX_tla :=

.PHONY: check-interfaces
check-interfaces: $(INTERFACE_OBJS) $(OVERLAY_INTERFACE_OBJS) $(OVL_INTRA_LOGS)
	@mkdir -p $(BUILD)/interfaces
	@$(MODERN_CC) -mthumb -mthumb-interwork -mcpu=arm7tdmi -mabi=apcs-gnu -O0 -flto -nostdlib \
	  -Wl,--unresolved-symbols=ignore-all -Wl,-e,0 -Wlto-type-mismatch \
	  -fdiagnostics-plain-output -o $(BUILD)/interfaces/main.elf $(INTERFACE_OBJS) \
	  2>$(BUILD)/interfaces/lto.log || { cat $(BUILD)/interfaces/lto.log >&2; exit 1; }
	@$(MODERN_CC) -mthumb -mthumb-interwork -mcpu=arm7tdmi -mabi=apcs-gnu -O0 -flto -nostdlib \
	  -Wl,--unresolved-symbols=ignore-all -Wl,--allow-multiple-definition -Wl,-e,0 -Wlto-type-mismatch \
	  -fdiagnostics-plain-output -o $(BUILD)/interfaces/all.elf $(INTERFACE_OBJS) $(OVERLAY_INTERFACE_OBJS) \
	  2>$(BUILD)/interfaces/ovl-lto.log || { cat $(BUILD)/interfaces/ovl-lto.log >&2; exit 1; }
	@awk -v ed="$(EDITION)" -v max="$(INTERFACE_TYPE_MAX_$(GAME))" -v show="$(SHOW_INTERFACES)" \
	  -v main_list="$(MAIN_C)" \
	  -v entry_list="scInit scGetEntrances scGetExitRegions scGetExits scGetActorPlacements scGetCues scPrepareMap" ' \
	  BEGIN { \
	    k = split(main_list, m, " "); for (i = 1; i <= k; i++) is_main[m[i]] = 1; \
	    k = split(entry_list, e, " "); for (i = 1; i <= k; i++) is_entry[e[i]] = 1; \
	  } \
	  function path_of(line,    p) { \
	    if (!match(line, /^[^:]+/)) return ""; \
	    p = substr(line, 1, RLENGTH); \
	    while (sub(/^\.\.\//, "", p)) {} \
	    sub(/^.*\/games\//, "games/", p); \
	    return p; \
	  } \
	  function flush_block() { \
	    if (!in_diag) return; \
	    if (keep && !(cur_sym in seen)) { seen[cur_sym] = 1; n++ } \
	    if (keep) out = out blk; \
	    in_diag = 0; blk = ""; keep = 0; cur_sym = ""; \
	  } \
	  FNR == 1 { flush_block(); is_combined = (FILENAME ~ /\/ovl-lto\.log$$/) } \
	  /\[-Wlto-type-mismatch\]/ { \
	    flush_block(); \
	    in_diag = 1; blk = $$0 "\n"; cur_sym = ""; \
	    if (match($$0, /type of '\''[^'\'']+'\''/)) cur_sym = substr($$0, RSTART + 9, RLENGTH - 10); \
	    p = path_of($$0); \
	    keep = !is_combined || (cur_sym in is_entry) || (p in is_main) || (p ~ /^games\/[^\/]+\/include\//); \
	    next \
	  } \
	  in_diag && /: note: / { \
	    blk = blk $$0 "\n"; \
	    p = path_of($$0); \
	    if ((p in is_main) || (p ~ /^games\/[^\/]+\/include\//)) keep = 1; \
	    next \
	  } \
	  { flush_block() } \
	  END { \
	    flush_block(); \
	    n += 0; \
	    if (n > max || show) printf "%s", out; \
	    if (n > max) { \
	      printf "test-interfaces: %s: %d cross-file type mismatches (ceiling %d): FAILED\n", ed, n, max; exit 1 \
	    } \
	    printf "test-interfaces: %s: %d cross-file type mismatches across main and overlays (ceiling %d)\n", ed, n, max \
	  }' $(BUILD)/interfaces/lto.log $(BUILD)/interfaces/ovl-lto.log $(OVL_INTRA_LOGS)
	@awk -v ed="$(EDITION)" -v build="$(BUILD)" -v spec="$(INTERFACE_PROTO_MAX_$(GAME))" -v show="$(SHOW_INTERFACES)" ' \
	  BEGIN { \
	    k = split(spec, pairs, " "); \
	    for (i = 1; i <= k; i++) { split(pairs[i], kv, "="); lim[kv[1]] = kv[2] + 0 } \
	  } \
	  /\[-Wmissing-prototypes\]/ { \
	    f = FILENAME; sub("^" build "/interfaces/(obj|ovl)/", "", f); \
	    if (f ~ /^games\/common\//) subsys = "common"; \
	    else if (match(f, /^games\/[^\/]+\/src\/[^\/]+\//)) { \
	      subsys = substr(f, 1, RLENGTH - 1); sub(/^.*\//, "", subsys) \
	    } else subsys = "other"; \
	    cnt[subsys]++; total++; \
	    lines[subsys] = lines[subsys] $$0 "\n"; next \
	  } \
	  /: warning: / { other++; other_lines = other_lines $$0 "\n" } \
	  END { \
	    bad = 0; \
	    for (s in cnt) { \
	      m = (s in lim) ? lim[s] : 0; \
	      if (cnt[s] > m || show) printf "%s", lines[s]; \
	      if (cnt[s] > m) { \
	        printf "test-interfaces: %s: %s has %d missing prototypes (ceiling %d): FAILED\n", ed, s, cnt[s], m; bad = 1 \
	      } \
	    } \
	    if (other > 0) { \
	      printf "%s", other_lines; \
	      printf "test-interfaces: %s: %d unexpected compiler warnings across main and overlays: FAILED\n", ed, other; bad = 1 \
	    } \
	    printf "test-interfaces: %s: %d missing prototypes across main and overlays: %s\n", ed, total + 0, bad ? "FAILED" : "OK"; \
	    if (bad) exit 1 \
	  }' $(INTERFACE_WARNS) $(OVERLAY_INTERFACE_WARNS)
endif

.PHONY: rom elf
rom: $(ROM)
elf: $(ELF)

$(ROM): $(ELF) $(GBAFIX)
	$(OBJCOPY) -O binary --pad-to $(ROM_END_$(GAME)) $< $@
	$(GBAFIX) $@ --silent

# objects.mk is a prerequisite because it holds the link order: an object list
# change that only moves objects must still relink.
$(ELF): $(LINKED) $(STREAM) $(LIBGCC) $(LD_SCRIPT) $(BUILD)/objects.mk $(BUILD)/flags/ld
	$(LD) -Map $(BUILD)/$(EDITION).map $(LDFLAGS) -o $@ $(LINKED) $(STREAM) $(LIBGCC)

# The main image without its overlays: the addresses they link against.
$(BUILD)/symbols.elf: $(LINKED) $(LIBGCC) $(LD_SCRIPT) $(BUILD)/objects.mk $(BUILD)/flags/ld
	$(LD) --unresolved-symbols=ignore-all $(LDFLAGS) -o $@ $(LINKED) $(LIBGCC)

# Only the external symbols can affect an overlay. Keep the ELF symbol
# attributes (in particular ARM/Thumb) and ignore changes to code and locals.
$(BUILD)/exports.elf: $(BUILD)/exports.stamp ;
$(BUILD)/exports.stamp: $(BUILD)/symbols.elf $(call if_missing,$(BUILD)/exports.elf)
	$(OBJCOPY) --extract-symbol --discard-all --strip-debug $< $@.new
	@$(call update_if_changed,$@.new,$(@:.stamp=.elf))
	@touch $@

# An overlay's import table: a stub for each main-image routine
# its code calls and does not define, copied from the game's list of them,
# imports.inc, in the list's order. The overlay's script places it as
# "*/imports.o". It is rewritten when the overlay's objects or its script
# change, so an object leaving the overlay takes its calls' stubs with it.
IMPORT_LIST := games/$(GAME)/src/system/overlay/imports.inc
# The stub macros the list includes.
STUB_MACROS := games/$(GAME)/src/system/stub.inc
OVERLAY_IMPORTS = $(BUILD)/overlays/$*/imports.o
$(BUILD)/overlays/%/imports.s: $$(OVERLAY_OBJS_$$*) $$(OVERLAY_DEPS) $(IMPORT_LIST)
	@mkdir -p $(@D)
	$(NM) -g $(OVERLAY_OBJS_$*) | \
	awk 'NR == FNR { if ($$1 == "U") calls[$$2] = 1; else if (NF == 3 && $$2 != "U") own[$$3] = 1; next } \
	     $$1 == "stub" { name = $$2; sub(/,$$/, "", name); if (!(name in calls) || (name in own)) next } \
	     { print }' - $(IMPORT_LIST) > $@
$(BUILD)/overlays/%/imports.o: $(BUILD)/overlays/%/imports.s $(STUB_MACROS) $(BUILD)/flags/as $(AS_BIN)
	$(AS) $(EDITION_ASFLAGS) -o $@ $<

# Each overlay needs the external names its objects leave unresolved and
# the names used by its linker script (including the bounds in ASSERT).
# Reuse the list when a main-image edit moves a symbol.
$(BUILD)/libgcc.nm: $(LIBGCC)
	$(NM) -g $< > $@

$(BUILD)/overlays/%/needs: $$(OVERLAY_OBJS_$$*) $$(OVERLAY_IMPORTS) $$(OVERLAY_DEPS) $(BUILD)/libgcc.nm
	$(NM) -g $(OVERLAY_OBJS_$*) $(OVERLAY_IMPORTS) > $@.nm
	@awk 'FILENAME != ARGV[3] { if (NF == 2) need[$$2] = 1; else if (NF == 3) own[$$3] = 1; next } \
	      { gsub(/"[^"]*"/, " "); gsub(/[^a-zA-Z0-9_]/, " "); for (i = 1; i <= NF; i++) need[$$i] = 1 } \
	      END { for (name in need) if (!(name in own)) print name }' $@.nm $(BUILD)/libgcc.nm $(OVERLAY_DEPS) > $@

$(BUILD)/overlays/%.symbols.elf: $(BUILD)/overlays/%.symbols.stamp ;
$(BUILD)/overlays/%.symbols.stamp: $(BUILD)/exports.elf $(BUILD)/overlays/%/needs $$(call if_missing,$(BUILD)/overlays/$$*.symbols.elf)
	$(OBJCOPY) --strip-all --keep-symbols=$(BUILD)/overlays/$*/needs $< $@.new
	@$(call update_if_changed,$@.new,$(@:.stamp=.elf))
	@touch $@

# An overlay links at 0x2008000, then is packed as Camelot's packer did.
$(BUILD)/overlays/%.elf: $$(OVERLAY_OBJS_$$*) $$(OVERLAY_IMPORTS) $$(OVERLAY_DEPS) $(BUILD)/overlays/%.symbols.elf $(LIBGCC) $(BUILD)/flags/ld
	$(LD) -n $(OVERLAY_SCRIPT) -Map $(@:.elf=.map) -R $(@:.elf=.symbols.elf) -o $@ $(OVERLAY_OBJS_$*) $(OVERLAY_IMPORTS) $(LIBGCC)

$(BUILD)/overlays/%.lz: $(BUILD)/overlays/%.elf $(OVLPACK)
	$(OBJCOPY) -O binary $< $(@:.lz=.bin)
	$(OVLPACK) $(@:.lz=.bin) $@

# The edition's messages. Japanese glyphs follow the editable font map.
CHARMAP := $(if $(filter ja,$(LANG)),games/$(GAME)/src/graphics/font/charmap_ja.tsv)
# ags-text rewrites a file only when its contents change, so a .po edit
# recompiles only what it affects; the stamp records when it last ran.
$(BUILD)/text/messages.inc $(BUILD)/text/msg_ids.h: $(BUILD)/text/stamp ;
$(BUILD)/text/stamp: games/$(GAME)/text/$(LANG).po $(PO2AGS) $(CHARMAP) $(call if_missing,$(BUILD)/text/messages.inc) $(call if_missing,$(BUILD)/text/msg_ids.h)
	@mkdir -p $(@D)
	$(PO2AGS) $< $(@D)/messages.inc $(if $(CHARMAP),--charmap $(CHARMAP))
	$(PO2AGS) $< $(@D)/msg_ids.h --header --as-value
	@touch $@

# A header's enum constants for the assembly tables that name its ids:
# a .s file includes enums/NAME.inc for include/NAME.h, and
# enums/src/NAME.inc for a header kept beside its sources, src/NAME.h.
$(BUILD)/enums/%.inc: $(BUILD)/enums/%.stamp ;
$(BUILD)/enums/src/%.stamp: games/$(GAME)/src/%.h $(ENUMS) $$(call if_missing,$(BUILD)/enums/src/$$*.inc)
	@mkdir -p $(@D)
	$(ENUMS) $< $(@:.stamp=.inc)
	@touch $@
$(BUILD)/enums/%.stamp: games/$(GAME)/include/%.h $(ENUMS) $$(call if_missing,$(BUILD)/enums/$$*.inc)
	@mkdir -p $(@D)
	$(ENUMS) $< $(@:.stamp=.inc)
	@touch $@

# --- Objects -------------------------------------------------------------

# C objects keep their timestamp if all bytes (including relocations) agree.
# ags-deps attaches their headers to the compile stamp. The stamp advances
# even on a comment-only edit, so the next make need not compile again.
$(BUILD)/obj/%.o: $(BUILD)/obj/%.o.stamp ;
finish_compile = @obj=$(@:.stamp=); $(call update_if_changed,$$obj.new,$$obj) && touch $$obj.stamp

ifdef MODERN
ROM_START_C := games/common/engine/rom_start.c
INTERWORK_C := $(filter-out $(ROM_START_C),$(ARM_C)) $(SOUND_C) $(FLASH_C)

$(BUILD)/obj/%.o.stamp: %.c $(BUILD)/flags/cc $(CC_BINS) $$(call if_missing,$(BUILD)/obj/$$*.o)
	@mkdir -p $(@D)
	$(MODERN_CC) $(if $(filter $(ARM_C),$<),-marm,-mthumb) \
	    $(if $(or $(filter $(INTERWORK_C),$<),$(and $(filter tbs,$(GAME)),$(if $(filter $(ROM_START_C),$<),,1))),-mthumb-interwork,-mno-thumb-interwork) \
	    $(CFLAGS) $(if $(filter $(SOUND_C) $(FLASH_C),$<),,-fcall-used-r4) -c -o $(@:.stamp=.new) $<
	$(finish_compile)
else
$(BUILD)/obj/%.o.stamp: %.c $(BUILD)/flags/cc $(CC_BINS) $$(call if_missing,$(BUILD)/obj/$$*.o)
	@mkdir -p $(@D)
	$(XGCC) $(CFLAGS) -S -o $(@:.o.stamp=.s) $<
ifdef DEBUG
	@awk 'NR == FNR { if (/^\.LC[0-9]+:/) def[substr($$1, 1, length($$1) - 1)] = 1; next } \
	      /^\t\.section\t/ { dbg = ($$2 ~ /^\.debug_/) } \
	      dbg && /^\t\.4byte\t\.LC[0-9]+$$/ && !($$2 in def) { print "\t.4byte\t0"; next } \
	      { print }' $(@:.o.stamp=.s) $(@:.o.stamp=.s) > $(@:.o.stamp=.s).tmp && mv $(@:.o.stamp=.s).tmp $(@:.o.stamp=.s)
endif
	$(CCAS) $(CCASFLAGS) -mthumb -mthumb-interwork -o $(@:.stamp=.new) $(@:.o.stamp=.s)
	$(finish_compile)

$(addprefix $(BUILD)/obj/,$(SOUND_C:.c=.o.stamp) $(FLASH_C:.c=.o.stamp)): $(BUILD)/obj/%.o.stamp: %.c $(BUILD)/flags/agbcc $(AGBCC_BINS) $$(call if_missing,$(BUILD)/obj/$$*.o)
	@mkdir -p $(@D)
	$(CPP) $(CPPFLAGS_AGBCC) $< $(@:.o.stamp=.i)
	$(AGBCC) $(@:.o.stamp=.i) -dumpbase $(<F) -mthumb-interwork $(if $(filter $(FLASH_C),$<),-O,-O2) $(DEBUG_FLAG) -o $(@:.o.stamp=.s)
	$(CCAS) $(CCASFLAGS) -mthumb -mthumb-interwork -o $(@:.stamp=.new) $(@:.o.stamp=.s)
	$(finish_compile)

$(addprefix $(BUILD)/obj/,$(ARM_C:.c=.o.stamp)): $(BUILD)/obj/%.o.stamp: %.c $(BUILD)/flags/armcc $(ARMCC_BINS) $$(call if_missing,$(BUILD)/obj/$$*.o)
	@mkdir -p $(@D)
	$(CPP) $(CPPFLAGS_ARMCC) $< $(@:.o.stamp=.i)
	$(ARMCC) $(@:.o.stamp=.i) -dumpbase $(<F) -O2 $(if $(DEBUG),-quiet -g) -mthumb-interwork -fomit-frame-pointer -fcall-used-r4 -o $(@:.o.stamp=.s)
	$(CCAS) $(CCASFLAGS) -mthumb-interwork -o $(@:.stamp=.new) $(@:.o.stamp=.s)
	$(finish_compile)
endif

$(BUILD)/obj/%.o: %.s $(BUILD)/flags/as $(AS_BIN)
	@mkdir -p $(@D)
	$(AS) $(EDITION_ASFLAGS) -o $@ $<

# The linking test (make test-linking) assembles the three lists that number
# the scenes, the resources (the overlays among them) and the maps from copies
# with one row more in the middle: the middle scene's row and the middle map's
# row again under the name LinkingTest, and an unused resource of that name,
# which falls before the overlays' rows. Nothing else differs from the
# edition's build, so an image that links has taken every number from the lists.
ifdef LINKING
MAP_LIST := games/$(GAME)/src/map/resources
$(BUILD)/obj/$(MAP_LIST).o: $(MAP_LIST).s $(BUILD)/flags/as $(AS_BIN) Makefile
	@mkdir -p $(@D)
	awk 'NR == FNR { if ($$1 == "map") rows++; next } { print } \
	     $$1 == "map" && ++row == int(rows / 2) { sub(/map [A-Za-z0-9_]*,/, "map LinkingTest,"); print }' $< $< > $(@:.o=.s)
	$(AS) $(EDITION_ASFLAGS) -o $@ $(@:.o=.s)
$(BUILD)/obj/games/$(GAME)/src/field/scenes.o: games/$(GAME)/src/field/scenes.s $(BUILD)/flags/as $(AS_BIN) Makefile
	@mkdir -p $(@D)
	awk 'NR == FNR { if ($$1 == "scene") rows++; next } { print } \
	     $$1 == "scene" && ++row == int(rows / 2) { sub(/scene [A-Za-z0-9_]*,/, "scene LinkingTest,"); print }' $< $< > $(@:.o=.s)
	$(AS) $(EDITION_ASFLAGS) -o $@ $(@:.o=.s)
$(BUILD)/obj/games/$(GAME)/src/system/resource_directory.o: games/$(GAME)/src/system/resource_directory.s $(BUILD)/flags/as $(AS_BIN) Makefile
	@mkdir -p $(@D)
	awk 'NR == FNR { if ($$1 ~ /resource$$/) rows++; next } { print } \
	     $$1 ~ /resource$$/ && ++row == int(rows / 2) { print "\tresource LinkingTest, 0" }' $< $< > $(@:.o=.s)
	$(AS) $(EDITION_ASFLAGS) -o $@ $(@:.o=.s)
endif

# write-compile-commands: emit compile_commands.json for clangd/LSP tools using
# this edition's MODERN=1 compile flags (per-file ARM/Thumb and -O2/-Os).
OVERLAY_ONLY_C := $(patsubst $(BUILD)/obj/%.o,%.c,$(filter-out $(MAIN_OBJS),$(OVERLAY_OBJS)))
.PHONY: write-compile-commands
write-compile-commands: $(BUILD)/objects.mk $(BUILD)/text/msg_ids.h
	@printf '%s\n' "$(filter %.c,$(SRCS))" | awk -v dir="$(CURDIR)" -v cc="$(MODERN_CC)" -v build="$(BUILD)" \
	     -v game="$(GAME)" -v cflags="$(CFLAGS)" \
	     -v arm_list="$(ARM_C)" -v interwork_list="$(INTERWORK_C)" \
	     -v rom_start="$(ROM_START_C)" -v sdk_list="$(SOUND_C) $(FLASH_C)" \
	     -v ovl_list="$(OVERLAY_ONLY_C)" ' \
	  function fill(s, a,   n, i, tmp) { n = split(s, tmp, " "); for (i = 1; i <= n; i++) a[tmp[i]] = 1 } \
	  function esc(s) { gsub(/\\/, "\\\\", s); gsub(/"/, "\\\"", s); return s } \
	  BEGIN { \
	    fill(arm_list, arm); fill(interwork_list, interwork); fill(sdk_list, sdk); fill(ovl_list, ovl); \
	    print "["; first = 1 \
	  } \
	  { \
	    for (i = 1; i <= NF; i++) { \
	      f = $$i; if (f !~ /\.c$$/) continue; \
	      isa = (f in arm) ? "-marm" : "-mthumb"; \
	      iw = ((f in interwork) || (game == "tbs" && f != rom_start)) ? "-mthumb-interwork" : "-mno-thumb-interwork"; \
	      cf = cflags; \
	      if (f in ovl) sub(/-O2/, "-Os", cf); \
	      r4 = (f in sdk) ? "" : " -fcall-used-r4"; \
	      obj = build "/obj/" f; sub(/\.c$$/, ".o", obj); \
	      cmd = cc " " isa " " iw " " cf r4 " -c -o " obj " " f; \
	      if (!first) printf ",\n"; first = 0; \
	      printf "  {\"directory\": \"%s\", \"file\": \"%s\", \"command\": \"%s\"}", esc(dir), esc(f), esc(cmd) \
	    } \
	  } \
	  END { print "\n]" }' > compile_commands.json
	@printf 'compile_commands.json: %s (%d C files)\n' "$(EDITION)" "$$(printf '%s\n' $(filter %.c,$(SRCS)) | wc -l | tr -d ' ')"

# print-size: report ROM, IWRAM, EWRAM and tightest scene overlay headroom.
.PHONY: print-size
print-size: $(ELF)
	@printf '=== Memory budget: %s (%s) ===\n' "$(EDITION)" "$(BUILD)"
	@$(OBJDUMP) -h $(ELF) | awk -v rom_end="$$(($(ROM_END_$(GAME))))" ' \
	  function hex(s,   i, c, v) { \
	    v = 0; s = tolower(s); \
	    for (i = 1; i <= length(s); i++) { c = index("0123456789abcdef", substr(s, i, 1)); if (c > 0) v = v * 16 + (c - 1) } \
	    return v \
	  } \
	  $$2 ~ /^(\.rom_|\.iwram_|ewram$$|iwram)/ { sz[$$2] = hex($$3); vma[$$2] = hex($$4); lma[$$2] = hex($$5) } \
	  END { \
	    rom_used = (lma[".rom_tail"] + sz[".rom_tail"]) - 134217728; \
	    rom_tot = rom_end - 134217728; \
	    rom_code = sz[".rom_start"] + sz[".iwram_resident"] + sz[".rom_main"] + sz[".iwram_mixer"]; \
	    printf "  ROM:        %9d / %9d B (%6.2f%%)  free %9d B  (code+ro %d B, tail %d B)\n", \
	      rom_used, rom_tot, 100.0 * rom_used / rom_tot, rom_tot - rom_used, rom_code, sz[".rom_tail"]; \
	    iw_low = (vma["iwram"] + sz["iwram"]) - 50331648; \
	    iw_low_cap = vma[".iwram_mixer"] - 50331648; \
	    iw_hi = sz[".iwram_mixer"] + sz["iwram_high"]; \
	    printf "  IWRAM low:  %9d / %9d B (%6.2f%%)  free %9d B  (before .iwram_mixer at 0x%08x)\n", \
	      iw_low, iw_low_cap, 100.0 * iw_low / iw_low_cap, iw_low_cap - iw_low, vma[".iwram_mixer"]; \
	    printf "  IWRAM high: %9d / %9d B (%6.2f%%)  (.iwram_mixer %d B + iwram_high %d B)\n", \
	      iw_hi, 32768 - iw_low_cap, 100.0 * iw_hi / (32768 - iw_low_cap), sz[".iwram_mixer"], sz["iwram_high"]; \
	    ew = sz["ewram"]; \
	    printf "  EWRAM:      %9d / %9d B (%6.2f%%)  free %9d B\n", \
	      ew, 262144, 100.0 * ew / 262144, 262144 - ew \
	  }'
	@bounds=$$($(NM) -t d $(ELF) | awk '$$3 == "OverlayArea" { a = $$1 + 0 } $$3 == "MapGridMetatileBuffer" { b = $$1 + 0 } END { print a, b - a }'); \
	base=$${bounds%% *}; cap=$${bounds##* }; \
	printf '  Overlays (budget %d B at 0x%08x, 10 tightest):\n' "$$cap" "$$base"; \
	for elf in $(OVERLAYS:%=$(BUILD)/overlays/%.elf); do \
	  name=$${elf##*/}; name=$${name%.elf}; \
	  $(OBJDUMP) -h "$$elf" | awk -v name="$$name" -v base="$$base" -v cap="$$cap" ' \
	    function hex(s,   i, c, v) { \
	      v = 0; s = tolower(s); \
	      for (i = 1; i <= length(s); i++) { c = index("0123456789abcdef", substr(s, i, 1)); if (c > 0) v = v * 16 + (c - 1) } \
	      return v \
	    } \
	    $$2 == ".text" { tsz = hex($$3); tend = hex($$4) + tsz } \
	    $$2 == ".bss"  { bsz = hex($$3); bend = hex($$4) + bsz } \
	    END { \
	      end = (bend > tend ? bend : tend); used = end - base; free = cap - used; \
	      printf "%9d  %-36s %6d B (.text %6d, .bss %5d)  %5.1f%%  free %6d B\n", \
	        free, name, used, tsz, bsz, 100.0 * used / cap, free \
	    }'; \
	done | sort -n | head -n 10 | sed 's/^ *[0-9-]*  /    /'

$(BUILD)/obj/%.o: %.mid $(MID2AGS) $(BUILD)/flags/as $(AS_BIN)
	@mkdir -p $(@D)
	$(MID2AGS) $< $(@:.o=.s)
	$(AS) $(ASFLAGS) -o $@ $(@:.o=.s)
endif

ifndef EDITION
# --- Toolchain -------------------------------------------------------------
# The compilers, the assembler and libgcc are alchemy-gcc's, built beside this
# folder and installed into tools/alchemy-gcc, as pret installs agbcc into a
# decompilation's tools/agbcc (CONTRIBUTING.md, Building):
#   git clone https://github.com/PascalPixel/alchemy-gcc ../alchemy-gcc
#   make -C ../alchemy-gcc install

.PHONY: bootstrap compilers tools test
bootstrap: tools compilers
compilers: $(COMPILER)/xgcc $(CC1) $(CPP) $(AGBCC) $(ARMCC) $(CCAS) $(LIBGCC)
$(COMPILER)/xgcc $(CC1) $(CPP) $(AGBCC) $(ARMCC) $(CCAS) $(LIBGCC):
	@printf '%s is missing: build alchemy-gcc beside this folder and install it with make -C ../alchemy-gcc install (CONTRIBUTING.md, Building)\n' '$@' >&2; exit 1

# --- Lists -----------------------------------------------------------------
# Packed files placed in order have a list.tsv or NAME.list.tsv beside them,
# and wide link-time tables (scenes, map resources, world map places) live in
# .tsv files; ags-list writes their .s, in every edition the same, before an
# edition is built.
LISTS  := $(patsubst %.tsv,%.s,$(shell find games -name list.tsv -o -name '*.list.tsv'))
TABLES := games/tbs/src/field/scenes.s games/tla/src/field/scenes.s \
          games/tbs/src/map/resources.s games/tla/src/map/resources.s \
          games/tla/src/field/world_map_places.s
MAPS   := games/tbs/src/map/maps.s games/tla/src/map/maps.s
.PHONY: lists
lists: $(LISTS) $(TABLES) $(MAPS)
$(TOOLS)/ags-list $(TOOLS)/ags-maps: | tools ;
$(LISTS) $(TABLES): %.s: %.tsv $(TOOLS)/ags-list
	$(TOOLS)/ags-list $< $@
# Every map of the field has its tables in its own folder, and maps.tsv
# beside the folders gives their order;
# ags-maps writes maps.s from them.
$(MAPS): %/maps.s: %/maps.tsv $$(wildcard $$*/*/header.tsv $$*/*/layers.tsv $$*/*/contents.tsv $$*/*/spots.tsv $$*/*/tilesets.tsv $$*/*/placed.tsv $$*/../graphics/tileset/*/packed.tsv) $(TOOLS)/ags-maps
	$(TOOLS)/ags-maps $* $@

# --- Tools and tests -------------------------------------------------------

tools:
	$(MAKE) -f tools/Makefile

# Markdown is the docs (docs/ and one README.md a folder under games/, which
# ags-check holds to that name) and, anywhere else, only the root's README.md
# and CONTRIBUTING.md.
MARKDOWN_OUTSIDE_DOCS = git ls-files '*.md' ':!docs/' ':!games/' | tr '\n' ' '

test: tools format-check test-fakematches
	$(MAKE) -f tools/Makefile test
	git ls-files games tools | $(TOOLS)/ags-check
	@test "$$($(MARKDOWN_OUTSIDE_DOCS))" = 'CONTRIBUTING.md README.md ' || { printf 'Markdown outside docs/ and games/ is README.md and CONTRIBUTING.md alone: %s\n' "$$($(MARKDOWN_OUTSIDE_DOCS))"; exit 1; }

# Keep a reviewed count in the tree. Lower it when a site goes away. A
# temporary cannot replace a dead site, even when the total stays the same.
.PHONY: test-fakematches
test-fakematches:
	@git grep -n FAKEMATCH -- 'games/*.c' 'games/*.h' | \
	  awk -F / 'BEGIN { total["tbs"]=15; temp["tbs"]=1; total["tla"]=23; temp["tla"]=3 } \
	    { game=$$2; seen[game]++; \
	      if (gsub(/FAKEMATCH/, "FAKEMATCH") != 1 || !(game in total) || $$0 !~ /\/\/ FAKEMATCH\((dead|temporary)\): /) { print; bad++ } \
	      if ($$0 ~ /FAKEMATCH\(temporary\)/) temporary[game]++ } \
	    END { for (game in total) { \
	      print "test-fakematches: " game ": " seen[game]+0 " sites, " temporary[game]+0 " temporary"; \
	      if (seen[game] != total[game] || temporary[game] != temp[game]) { \
	        print game ": expected " total[game] " sites, " temp[game] " temporary. Review changed sites and lower counts for removals."; bad++ } \
	    } exit bad != 0 }'

# ags-deps follows includes through the overlay's shared .c parts. Check
# these boundaries against the real graph, including indirect includes.
.PHONY: test-deps
test-deps: tbs-en tla-en
	@for game in $(GAMES); do \
	  awk -v game=$$game ' \
	    $$1 ~ /\/src\/scene\/[^\/]+\.o\.stamp:$$/ { \
	      scenes++; for (i=2; i<=NF; i++) { \
	        if ($$i ~ /\/debug\/debug\.h$$/) { print $$1, $$i; bad++ } \
	        if ($$i ~ /\/battle\/battle\.h$$/) battles++; \
	        if ($$i ~ /\/graphics\/graphics\.h$$/) graphics++; \
	      } } \
	    $$1 ~ /\/src\/battle_effect\/effects\/[^\/]+\.o\.stamp:$$/ { \
	      effects++; for (i=2; i<=NF; i++) \
	        if ($$i ~ /\/(menu\/menu|window\/screens|debug\/debug|shop\/shop|field\/script)\.h$$/) { print $$1, $$i; bad++ } } \
	    END { print "test-deps:", game, scenes+0, "scenes,", effects+0, "effects,", battles+0, "scene battle.h imports,", graphics+0, "graphics.h imports"; \
	      if (bad || !scenes || !effects || battles>3 || graphics>(game=="tbs" ? 2 : 1)) exit 1 }' \
	    out/$$game-en/deps.mk || exit 1; \
	done

# The header stays put. Linked symbols after it move by four, except for
# compressed overlays whose sizes change as the addresses inside them move.
.PHONY: test-shift
test-shift: tbs-en tla-en
	$(MAKE) SHIFT=4 tbs-en tla-en
	@for game in $(GAMES); do \
	  old=out/$$game-en/$$game-en; new=out/shift-4/$$game-en/$$game-en; \
	  $(NM) -g -t d --defined-only $$old.elf > $$old.shift-nm && \
	  $(NM) -g -t d --defined-only $$new.elf > $$new.shift-nm && \
	  awk -v game=$$game -v rom=$$((0x08000000)) -v limit=$$((0x0a000000)) 'NR == FNR { \
	      if ($$1 >= rom && $$1 < limit && $$3 !~ /^Overlay[A-Z]/) was[$$3]=$$1; next } \
	    { now[$$3]=$$1 } \
	    END { for (name in was) { \
	      shift = was[name] < rom+192 ? 0 : 4; \
	      if (!(name in now) || now[name] != was[name]+shift) { print game, name, "expected", was[name]+shift, "got", now[name]; bad++ } \
	      if (shift) moved++; \
	    } if (bad || !moved || !("RomStart" in was) || !("StubsSystem" in was)) exit 1; \
	      print "test-shift:", game, moved, "ROM symbols moved by 4" }' $$old.shift-nm $$new.shift-nm || exit 1; \
	done
	@# The Game Pak header is the only fixed part of either game's ROM.
	@if git grep -nEi '0x0?8[0-9a-f]{6}([^0-9a-f]|$$)' -- 'games/*.c' 'games/*.h' ':!games/*/include/system/rom_header.h'; then \
	  echo "test-shift: check literal Game Pak addresses above"; exit 1; \
	fi

# Treat one main source, one overlay source and the export table as new for
# this invocation. Recompiling and selecting each overlay's imports must
# leave the linkers idle when all three inputs still have the same bytes.
# Also check that an updated compiler binary or changed compile flags
# invalidates existing objects.
.PHONY: test-incremental
test-incremental: compare-tbs-en compare-tla-en
	@for game in $(GAMES); do \
	  $(MAKE) -s $(SERIAL) EDITION=$$game-en -o out/$$game-en/deps.mk \
	    -o out/$$game-en/flags/ld.stamp \
	    -W games/$$game/src/battle/battle_ability.c \
	    -W games/$$game/src/scene/title.c \
	    -W out/$$game-en/exports.elf \
	    LD=false rom || exit 1; \
	  echo "test-incremental: $$game-en: unchanged objects and imports, no relinks: OK"; \
	done
	@rm -rf out/fingerprint-test
	@$(MAKE) -s $(SERIAL) EDITION=tbs-en OUT_DIR=out/fingerprint-test/ \
	  out/fingerprint-test/tbs-en/obj/games/tbs/src/battle/battle_ability.o
	@touch -r out/fingerprint-test/tbs-en/obj/games/tbs/src/battle/battle_ability.o.stamp out/fingerprint-test/marker
	@sleep 1
	@$(MAKE) -s $(SERIAL) EDITION=tbs-en OUT_DIR=out/fingerprint-test/ \
	  out/fingerprint-test/tbs-en/obj/games/tbs/src/battle/battle_ability.o
	@if [ out/fingerprint-test/tbs-en/obj/games/tbs/src/battle/battle_ability.o.stamp -nt out/fingerprint-test/marker ]; then \
	  rm -rf out/fingerprint-test; \
	  echo "test-incremental: unchanged flags triggered spurious recompile: FAILED"; exit 1; \
	fi
	@$(MAKE) -s $(SERIAL) EDITION=tbs-en OUT_DIR=out/fingerprint-test/ \
	  -W $(CC1) out/fingerprint-test/tbs-en/obj/games/tbs/src/battle/battle_ability.o
	@if [ ! out/fingerprint-test/tbs-en/obj/games/tbs/src/battle/battle_ability.o.stamp -nt out/fingerprint-test/marker ]; then \
	  rm -rf out/fingerprint-test; \
	  echo "test-incremental: compiler update left object up to date: FAILED"; exit 1; \
	fi
	@touch -r out/fingerprint-test/tbs-en/obj/games/tbs/src/battle/battle_ability.o.stamp out/fingerprint-test/marker
	@sleep 1
	@$(MAKE) -s $(SERIAL) EDITION=tbs-en OUT_DIR=out/fingerprint-test/ \
	  CFLAGS_tbs="-O2 -mthumb -mthumb-interwork -nostdinc -fcall-used-r4 -DFINGERPRINT_TEST=1" \
	  out/fingerprint-test/tbs-en/obj/games/tbs/src/battle/battle_ability.o
	@if [ ! out/fingerprint-test/tbs-en/obj/games/tbs/src/battle/battle_ability.o.stamp -nt out/fingerprint-test/marker ]; then \
	  rm -rf out/fingerprint-test; \
	  echo "test-incremental: flag change left object up to date: FAILED"; exit 1; \
	fi
	@rm -rf out/fingerprint-test
	@echo "test-incremental: flag and compiler fingerprints: OK"

# make test-linking: the tree links itself. A scene's, a resource's, an
# overlay's or a map's number is its row in games/<game>/src/field/scenes.tsv,
# src/system/resource_directory.s or the map list, and everything that refers
# to one names it, so the linker fills the number in. The test builds
# LINKING_EDITION again into out/linking/ with one row more in the middle of
# each list and no other change, and reads both images. First their symbols:
# the image links, every SceneId, ResourceId, MapResource, OverlayId and
# MapIndex name is still there, each one after a new row is one more than it
# was and each one before it is what it was, and every overlay has moved.
# Then their bytes, read back to names through those symbols (linking_rows):
# every scene's row of the scene table still names the overlay and the map it
# named, and every overlay's row of the directory still holds its own image.
# It edits no tracked file, and the ROM comparison does not run it. What it
# cannot see is a number written bare where no row macro pastes a name.
LINKING_EDITION ?= tla-en
LINKING_WAS := out/$(LINKING_EDITION)/$(LINKING_EDITION)
LINKING_NOW := out/linking/$(LINKING_EDITION)/$(LINKING_EDITION)
# The rows of image $(1), an ELF: "scene NAME OVERLAY MAP" for each row of
# ScenesWork, and "overlay NAME own" for each overlay whose row of the directory
# holds the address of Overlay and NAME run together. A number no name has reads "?".
linking_rows = $(NM) -t d $(1).elf > $(1).names && $(OBJCOPY) -O binary $(1).elf $(1).image && \
	awk '$$3 == "RomStart" { rom = $$1 } \
	     $$3 == "ScenesWork" { sc = $$1 } \
	     $$3 == "ResourceDirectoryTable" { dir = $$1 } \
	     $$3 ~ /^SceneId[A-Z0-9]/ && $$1 >= sc_rows { sc_rows = $$1 + 1 } \
	     $$3 ~ /^(Resource|Overlay)Id[A-Z0-9]/ && $$1 >= dir_rows { dir_rows = $$1 + 1 } \
	     END { print sc - rom, sc_rows * 8, dir - rom, dir_rows * 4 }' $(1).names | \
	{ read sc_off sc_len dir_off dir_len && \
	  { od -An -v -t u2 -j $$sc_off -N $$sc_len $(1).image | sed 's/^/scenes /'; \
	    od -An -v -t u4 -j $$dir_off -N $$dir_len $(1).image | sed 's/^/directory /'; }; } | \
	awk 'NR == FNR { if ($$3 ~ /^SceneId[A-Z0-9]/) scene[$$1 + 0] = substr($$3, 8); \
	                 else if ($$3 ~ /^OverlayId[A-Z0-9]/) overlay[$$1 + 0] = substr($$3, 10); \
	                 else if ($$3 ~ /^MapIndex[A-Z0-9]/) map[$$1 + 0] = substr($$3, 9); \
	                 else if ($$3 ~ /^Overlay[A-Z0-9]/) image[substr($$3, 8)] = $$1 + 0; next } \
	     function named(names, number) { return number in names ? names[number] : "?" } \
	     $$1 == "scenes" { for (i = 2; i <= NF; i++) cell[cells++] = $$i } \
	     $$1 == "directory" { for (i = 2; i <= NF; i++) word[words++] = $$i } \
	     END { for (row = 0; row * 4 < cells; row++) \
	             print "scene", named(scene, row), named(overlay, cell[row * 4]), named(map, cell[row * 4 + 2]); \
	           for (row = 0; row < words; row++) if (row in overlay) \
	             print "overlay", overlay[row], (word[row] == image[overlay[row]] ? "own" : "?") }' $(1).names - > $(1).rows
.PHONY: test-linking
test-linking: $(LINKING_EDITION)
	@$(MAKE) $(SERIAL) -f Makefile EDITION=$(LINKING_EDITION) LINKING=1 elf
	@{ $(NM) -t d $(LINKING_WAS).elf | sed "s/^/was /"; $(NM) -t d $(LINKING_NOW).elf | sed "s/^/now /"; } | \
	awk '$$3 != "A" || $$4 !~ /^(SceneId|ResourceId|MapResource|OverlayId|MapIndex)[A-Z0-9]/ { next } \
	     $$1 == "was" { was[$$4] = $$2 + 0; next } { now[$$4] = $$2 + 0 } \
	     END { if (!("SceneIdLinkingTest" in now) || !("ResourceIdLinkingTest" in now) || !("MapIndexLinkingTest" in now)) { \
	             print "test-linking: the new rows have no numbers"; exit 1 } \
	           scene = now["SceneIdLinkingTest"]; resource = now["ResourceIdLinkingTest"]; map = now["MapIndexLinkingTest"]; \
	           empty = was["ResourceIdEmptyMap"]; \
	           for (name in was) { \
	             if (name ~ /^SceneId[A-Z0-9]/) step = was[name] >= scene; \
	             else if (name ~ /^(Resource|Overlay)Id[A-Z0-9]/) step = was[name] >= resource; \
	             else if (name ~ /^MapIndex[A-Z0-9]/) step = was[name] >= map; \
	             else step = (was[name] + empty >= resource) - (empty >= resource); \
	             if (!(name in now)) { print "test-linking: " name " is gone"; bad++ } \
	             else if (now[name] != was[name] + step) { bad++; \
	               print "test-linking: " name " was " was[name] ", is " now[name] ", should be " was[name] + step } \
	             else if (name ~ /^OverlayId[A-Z0-9]/ && !step) { bad++; print "test-linking: the new resource is not before " name } \
	             else if (step) moved++; else stayed++ } \
	           if (bad || !moved) { print "test-linking: FAILED"; exit 1 } \
	           print "test-linking: scene " scene ", resource " resource " and map " map " added, " moved " names moved by one, " stayed " stayed: OK" }'
	@$(call linking_rows,$(LINKING_WAS)) && $(call linking_rows,$(LINKING_NOW)) && \
	grep -v '^scene LinkingTest ' $(LINKING_NOW).rows | cmp -s - $(LINKING_WAS).rows && ! grep -q '?' $(LINKING_WAS).rows || { \
	  grep -v '^scene LinkingTest ' $(LINKING_NOW).rows | diff $(LINKING_WAS).rows - | head -20; grep '?' $(LINKING_WAS).rows | head -20; \
	  echo "test-linking: a scene's overlay or map, or an overlay's image, is not its own: FAILED"; exit 1; }
	@awk '{ rows[$$1]++ } END { print "test-linking: " rows["scene"] " scenes name the overlay and the map they named, " \
	      rows["overlay"] " overlays hold their own images: OK" }' $(LINKING_WAS).rows

# Modern builds enable UBFIX. Check the additional BUGFIX paths independently.
FIX_EDITIONS ?= tbs-en tla-en
.PHONY: test-fixes
test-fixes:
	$(MAKE) UBFIX=1 BUGFIX=0 $(FIX_EDITIONS)
	$(MAKE) BUGFIX=1 $(FIX_EDITIONS)
	@for edition in $(FIX_EDITIONS); do \
	  image=$$edition/$$edition.gba; \
	  test -s out/modern/$$image && test -s out/modern/bugfix/$$image || exit 1; \
	  if cmp -s out/modern/$$image out/modern/bugfix/$$image; then \
	    echo "test-fixes: $$edition: BUGFIX changed no bytes"; exit 1; \
	  fi; \
	  echo "test-fixes: $$edition: linked both variants"; \
	done

# make test-objects: check the relocation invariants of RAM-copied kernels and
# IWRAM-resident code. Pure PIC assembly kernels may only emit R_ARM_V4BX;
# RAM-copied ARM C kernels must not make direct external calls or pull in
# libgcc/libc helpers; and .iwram_resident objects must only branch within
# IWRAM (never slow ROM or libgcc).
OBJECTS_EDITIONS ?= tbs-en tla-en
PIC_KERNELS_tbs := src/system/decompress_byte_lz.o src/system/decompress_halfword_lz.o \
                   src/system/decompress_tagged_lz.o src/battle_effect/blitter_template.o \
                   src/window/expand_masked.o src/window/expand_opaque.o
PIC_KERNELS_tla := $(PIC_KERNELS_tbs) src/battle/color_scale_kernel.o
ARM_C_KERNELS_tbs := src/window/glyph_arm.o src/window/window_spans.o \
                     src/field/actor_update_arm.o src/field/world_map_lines.o
ARM_C_KERNELS_tla := src/window/glyph_arm.o src/window/window_spans.o \
                     src/field/grid_outline.o src/field/world_map_lines.o
.PHONY: test-objects
test-objects: $(OBJECTS_EDITIONS)
	@for edition in $(OBJECTS_EDITIONS); do \
	  game=$${edition%%-*}; dir=$(OUT_DIR)$$edition; bad=0; pic=0; armc=0; iwram=0; \
	  if [ "$$game" = "tbs" ]; then \
	    pic_list="$(PIC_KERNELS_tbs)"; armc_list="$(ARM_C_KERNELS_tbs)"; \
	  else \
	    pic_list="$(PIC_KERNELS_tla)"; armc_list="$(ARM_C_KERNELS_tla)"; \
	  fi; \
	  for rel in $$pic_list; do \
	    obj="$$dir/obj/games/$$game/$$rel"; pic=$$((pic + 1)); \
	    bad_rel=$$($(OBJDUMP) -r "$$obj" | awk '/R_ARM_/ && $$2 != "R_ARM_V4BX" { print }'); \
	    if [ -n "$$bad_rel" ]; then \
	      printf 'test-objects: %s: unexpected relocation in PIC kernel:\n%s\n' "$$obj" "$$bad_rel"; bad=1; \
	    fi; \
	  done; \
	  for rel in $$armc_list; do \
	    obj="$$dir/obj/games/$$game/$$rel"; armc=$$((armc + 1)); \
	    bad_rel=$$($(OBJDUMP) -r "$$obj" | awk '$$2 ~ /^R_ARM_(CALL|THM_CALL|JUMP24)$$/ || ($$2 ~ /^R_ARM_/ && $$3 ~ /^(__|memcpy$$|memset$$|memmove$$)/) { print }'); \
	    if [ -n "$$bad_rel" ]; then \
	      printf 'test-objects: %s: disallowed external/libgcc relocation in RAM-copied C kernel:\n%s\n' "$$obj" "$$bad_rel"; bad=1; \
	    fi; \
	  done; \
	  iwram_objs=$$(awk '/\.iwram_resident/ { on = 1; next } on && /> IWRAM AT>ROM/ { on = 0 } on { while (match($$0, /\*\/games\/[^"( ]*\.o/)) { o = substr($$0, RSTART + 2, RLENGTH - 2); if (!seen[o]++) print o; $$0 = substr($$0, RSTART + RLENGTH) } }' "$$dir/ld/main.ld"); \
	  $(NM) -t d "$$dir/$$edition.elf" > "$$dir/$$edition.iwram.names"; \
	  for rel in $$iwram_objs; do \
	    obj="$$dir/obj/$$rel"; iwram=$$((iwram + 1)); \
	    bad_rel=$$($(OBJDUMP) -r "$$obj" | awk 'NR == FNR { if (NF == 3) addr[$$3] = $$1 + 0; next } \
	      $$2 ~ /^R_ARM_(CALL|JUMP24|PC24|THM_CALL)$$/ { t = $$3; sub(/\+.*$$/, "", t); \
	        if (t ~ /^\./) next; \
	        if (!(t in addr) || addr[t] < 50331648 || addr[t] >= 50364416) print $$0 " (outside IWRAM)" }' "$$dir/$$edition.iwram.names" -); \
	    if [ -n "$$bad_rel" ]; then \
	      printf 'test-objects: %s: branch leaves IWRAM:\n%s\n' "$$obj" "$$bad_rel"; bad=1; \
	    fi; \
	  done; \
	  rm -f "$$dir/$$edition.iwram.names"; \
	  if [ "$$bad" -ne 0 ]; then exit 1; fi; \
	  printf 'test-objects: %s: %d PIC kernels, %d ARM C kernels, %d IWRAM objects: OK\n' "$$edition" "$$pic" "$$armc" "$$iwram"; \
	done

# make test-headers: compile every header standalone (and included twice) with
# MODERN_CC so headers stay self-contained and properly guarded.
HEADERS_EDITIONS ?= tbs-en tla-en
.PHONY: test-headers
test-headers: tools
	@for edition in $(HEADERS_EDITIONS); do \
	  $(MAKE) $(SERIAL) -f Makefile EDITION=$$edition MODERN=1 check-headers || exit 1; \
	done

# make test-interfaces: verify cross-file symbol types (GCC LTO), missing
# prototypes, and zero unexpected warnings across main and overlays.
INTERFACES_EDITIONS ?= tbs-en tla-en
.PHONY: test-interfaces $(addprefix interfaces-,$(EDITIONS))
test-interfaces: $(addprefix interfaces-,$(INTERFACES_EDITIONS))
$(addprefix interfaces-,$(EDITIONS)): interfaces-%: tools lists
	@$(MAKE) $(SERIAL) -f Makefile EDITION=$* MODERN=1 check-interfaces

# make compile_commands.json: generate a clangd/LSP compilation database for
# COMPDB_EDITION (defaults to tla-en) using MODERN=1 flags.
COMPDB_EDITION ?= tla-en
.PHONY: compile_commands.json
compile_commands.json: tools lists
	@$(MAKE) $(SERIAL) -f Makefile EDITION=$(COMPDB_EDITION) MODERN=1 write-compile-commands

# make size: print ROM, IWRAM, EWRAM and tightest scene overlay headroom for
# SIZE_EDITION (defaults to tla-en; honors MODERN=1 and DEBUG=1).
SIZE_EDITION ?= tla-en
.PHONY: size
size: $(if $(MODERN),modern-$(SIZE_EDITION),$(SIZE_EDITION))
	@$(MAKE) $(SERIAL) -f Makefile EDITION=$(SIZE_EDITION) print-size

# All C in games/ and tools/ is as clang-format 20 writes it: earlier versions
# read a cast such as (Sint32)&x as a bitwise and, whatever .clang-format's
# TypeNames say. Without clang-format-20 installed both targets say so and are
# skipped.
CLANG_FORMAT ?= $(shell { command -v clang-format-20 || (test -x /opt/homebrew/opt/llvm@20/bin/clang-format && echo /opt/homebrew/opt/llvm@20/bin/clang-format); } 2>/dev/null || echo clang-format-20)
FORMATTED = $(shell git ls-files 'games/*.c' 'games/*.h' 'tools/*.c' 'tools/*.h')
run_clang_format = @if command -v $(CLANG_FORMAT) >/dev/null; then \
  $(CLANG_FORMAT) $(1) $(FORMATTED); \
else echo "$@: $(CLANG_FORMAT) not found, skipped"; fi
.PHONY: format format-check
format:
	$(call run_clang_format,-i)
format-check:
	$(call run_clang_format,--dry-run -Werror)
endif
