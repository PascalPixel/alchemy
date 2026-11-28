# Graphics

This folder holds all **3,422 indexed PNGs** and `.tsv` metadata tables for The
Lost Age — every tileset, character strip, monster sprite, battle background,
summon texture, effect graphic, and font glyph. Edit any PNG, run `make`, and
`tools/ags-graphics` validates its palette and re-encodes it straight into the
ROM.

## GBA graphics fundamentals

The GBA uses **indexed color**: images store palette indices while separate
hardware palettes map indices to 15-bit RGB colors (32 levels per channel;
`ags-graphics` rejects non-exact RGB values). Because colors live in the palette
rather than pixel data, fades, Psynergy tints, and enemy recolors never rewrite
tile pixels.

- **Palettes & bit depths:** 256 background colors and 256 sprite colors. `8bpp`
  assets index all 256 entries directly; `4bpp` assets select one of sixteen
  16-color sub-palettes via a 4-bit **palette number** (index `0` is
  transparent).
- **Tiles & sprites:** Pixels are packed into 8×8 tiles; hardware sprites (OAM)
  range up to **64×64 pixels**.

## Sprites, monsters, tilesets, and backgrounds

![A battle opens on a Wild Wolf; its sprite switches between front and back poses as the camera swings around](https://alchemy.pascalpixel.com/tla/guides/graphics/monster.gif)

![The Lost Age intro valley separated into its background layer and flying bird sprite](https://alchemy.pascalpixel.com/tla/guides/graphics/title-intro-layers-3d.gif)

- **Sprites & 5-direction animations (`sprite/`):** Character sheets are
  vertical strips (e.g., `isaac.png` with 215 × 32×32 poses + `isaac.tsv`)
  paired with `.tsv` animation tables (`picture 55 6, picture 30 6, ..., loop`)
  and enemy battle animation tables (`battle_*.tsv`). Indices step by 5 because
  each pose is drawn in 5 directions (S, SE, E, NE, N) and horizontally mirrored
  for the 3 west facings. All drawable figures register in the **716-row**
  `sprite/sprites.tsv` (plus a Japanese variant table; named IDs live in
  `include/sprite_ids.h`, with unnamed rows keeping placeholder IDs such as
  `SPR_207`).
- **Monsters (`monster/`):** **105** 8bpp strips (64×64 front/back pairs for the
  orbiting battle camera, 32×32 small monsters, and two-part
  `dragon_left.png`/`dragon_right.png` bosses), heavily palette-swapped across
  all 380 enemy entries.
- **Tilesets (`tileset/`):** **126** map tileset folders plus `tileset/palette/`
  holding **72** standalone recolor palettes (each providing 14×16-color
  palettes so sub-palettes 14–15 stay reserved for UI windows). Maps combine
  tile sheets and recolor palettes independently.
- **Battle backgrounds (`battle_backgrounds/`):** **82** raw 256×120 bitmaps
  restricted to **128 colors** so two backdrops can occupy VRAM simultaneously
  during credits crossfades.
- **Effects, summons & UI (`battle_effects/`, `summon/`, `field_effects/`,
  `ui/`, `font/`):** Variable-sized battle effects, summon artwork and 3D model
  textures, field Psynergy sparks, window borders/icons (`ui/`, `palettes/`,
  `palette_editor/`), and per-language 16×16 1bpp font sheets with proportional
  widths and `charmap_tla_ja.tsv`.
- **Sequences & place/minigame art:** `title/`, `clear/`, `credits/`,
  `staff_credit/`, `ending/`, `epilogue/`, `lettering/`, `world_map/`, `field/`,
  `aqua_rock/`, `aqua_rock_inside/`, `lemuria_palace/`, `trial_road/`,
  `lucky_dice/`, and `lucky_wheels/`.

Static assets link directly into their owning module; dynamically loaded assets
live in the ROM's [resource directory](../system/README.md#tla-game-pak-notes).
