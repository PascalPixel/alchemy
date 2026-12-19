# Host utilities used by the ROM build. Run from the repository root.
HOST_CC ?= cc
HOST_CFLAGS ?= -O2
HOST_LDFLAGS ?=
LIBPNG_CONFIG ?= libpng-config
OUT := tools/out
OBJ := $(OUT)/obj
NAMES := graphics audio music text deps overlays header enums list maps check
BINARIES := $(addprefix $(OUT)/ags-,$(NAMES))
# Shared runtime, codecs, and assembly output are linked only where needed.
SHARED := $(addprefix $(OBJ)/shared/,shared.o files.o strings.o)
COMPRESS := $(addprefix $(OBJ)/shared/,compress.o lz.o arena.o)
ASSEMBLY := $(OBJ)/shared/assembly.o
# libpng-config ships with libpng's development package on every system.
ifneq ($(MAKECMDGOALS),clean)
PNG_CFLAGS := $(shell $(LIBPNG_CONFIG) --cflags 2>/dev/null)
PNG_LIBS   := $(shell $(LIBPNG_CONFIG) --ldflags 2>/dev/null)
endif
SOURCES := $(wildcard tools/ags-*/*.c tools/shared/*.c tools/tests/*.c)
OBJECTS := $(patsubst tools/%.c,$(OBJ)/%.o,$(SOURCES))

.PHONY: all test clean dependencies
all: dependencies $(BINARIES)

dependencies:
	@command -v $(LIBPNG_CONFIG) >/dev/null || { echo 'Install the libpng development package (see CONTRIBUTING.md).' >&2; exit 1; }
	@new=tools/compile_flags.txt.$$$$.new; printf '%s\n' -xc -std=c11 $(PNG_CFLAGS) > $$new && \
	  { cmp -s $$new tools/compile_flags.txt && rm $$new || mv $$new tools/compile_flags.txt; }

$(OBJECTS): | dependencies

SIMPLE := deps list maps check header enums
$(foreach name,$(SIMPLE),$(eval $(OUT)/ags-$(name): $(OBJ)/ags-$(name)/ags-$(name).o $(SHARED)))
$(OUT)/ags-check: $(OBJ)/ags-check/declarations.o
$(OUT)/ags-graphics: $(patsubst tools/%.c,$(OBJ)/%.o,$(wildcard tools/ags-graphics/*.c)) $(SHARED) $(COMPRESS) $(ASSEMBLY)
$(OUT)/ags-graphics $(OUT)/test-tools: LDLIBS := $(PNG_LIBS)
$(OUT)/ags-audio: $(OBJ)/ags-audio/ags-audio.o $(SHARED)
$(OUT)/ags-audio: LDLIBS := -lm
$(OUT)/ags-music: $(patsubst tools/%.c,$(OBJ)/%.o,$(wildcard tools/ags-music/*.c)) $(SHARED) $(ASSEMBLY)
$(OUT)/ags-text: $(patsubst tools/%.c,$(OBJ)/%.o,$(wildcard tools/ags-text/*.c)) $(SHARED) $(ASSEMBLY)
$(OUT)/ags-overlays: $(OBJ)/ags-overlays/ags-overlays.o $(SHARED) $(COMPRESS)
$(OUT)/test-tools: $(OBJ)/tests/tests.o $(OBJ)/ags-graphics/graphics.o $(OBJ)/ags-graphics/image.o $(SHARED) $(COMPRESS) $(ASSEMBLY)

$(BINARIES) $(OUT)/test-tools:
	$(HOST_CC) $^ $(HOST_LDFLAGS) $(LDLIBS) -o $@

$(OBJ)/ags-graphics/%.o: CPPFLAGS += $(PNG_CFLAGS)
$(OBJ)/%.o: tools/%.c
	@mkdir -p $(@D)
	$(HOST_CC) $(CPPFLAGS) $(HOST_CFLAGS) -std=c11 -Wall -Wextra -Wpedantic -MMD -MP -c $< -o $@

test: all $(OUT)/test-tools
	$(OUT)/test-tools $(OUT)

clean:
	$(RM) $(BINARIES) $(OUT)/test-tools tools/compile_flags.txt
	$(RM) -r $(OBJ)

-include $(OBJECTS:.o=.d)
