# Shared Code (`games/common/`)

This page is a guide to the `games/common/` folder of the Alchemy project. It
holds only files that are **100% identical across both Golden Sun cartridges**
with no `#ifdef GAME_TBS` branching:

- **Build & C infrastructure headers (`games/common/`):** freestanding
  [`stddef.h`](stddef.h), compile-time [`static_assert.h`](static_assert.h), and
  edition-selection helpers [`features.h`](features.h).
- **Reconstructed SDK libraries ([`sdk/`](sdk/README.md)):** the Flash save
  routines (`sdk/flash/`) and MusicPlayer2000 (`m4a`) sound driver
  (`sdk/sound/`), plus hardware register and sound-driver assembly definitions.
- **Byte-identical low-level engine primitives (`engine/`):**
  - `engine/rom_start.c` — cartridge power-on jump (`RomStart` → `slEntry`),
  - `engine/move_to_front.inc` — ARM move-to-front LZ queue macros shared by the
    tagged LZ and 4bpp window tile decoders,
  - `engine/background_decode.inc` — ARM bit-command decoder shared by the
    battle-background and credits decoders,
  - `engine/blitter_color_fragments.s` — ARM canvas color-clamping blitter
    fragments.

All game-specific and diverging Camelot code stays inside `games/tbs/` or
`games/tla/` so both snapshots can be studied side by side without conditional
spaghetti.

Each edition compiles `games/common/` into its own object files under
`out/<edition>/obj/games/common/`, and each game's linker script places them at
that cartridge's exact ROM addresses. Because the build searches `games/common`
after `games/<game>/include`, game source files include shared headers directly
(`#include "features.h"`, `#include "sdk/flash.h"`,
`#include "sdk/sound_driver.h"`).
