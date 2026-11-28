# Graphics

This folder holds all **2,103 indexed PNGs** and `.tsv` metadata tables for The
Broken Seal — every tileset, character strip, monster sprite, battle background,
effect graphic, and font glyph. Edit any PNG, run `make`, and
`tools/ags-graphics` validates its palette and re-encodes it straight into the
ROM.

## GBA graphics fundamentals

![The title intro fades in from dark red to full color by stepping hardware palette entries](https://alchemy.pascalpixel.com/guides/graphics/title-fade.gif)

The GBA uses **indexed color**: images store palette indices while separate
hardware palettes map indices to 15-bit RGB colors (32 levels per channel;
`ags-graphics` rejects non-exact RGB values). Because colors live in the palette
rather than pixel data, fades, Psynergy tints, and enemy recolors never touch
tiles.

- **Palettes & bit depths:** 256 background colors and 256 sprite colors. `8bpp`
  assets index all 256 entries directly; `4bpp` assets select one of sixteen
  16-color sub-palettes via a 4-bit **palette number** (index `0` is
  transparent).
- **Tiles & sprites:** Pixels are packed into 8×8 tiles; hardware sprites (OAM)
  range up to **64×64 pixels**.

## Sprites, monsters, tilesets, and backgrounds

![A battle opens on a Skeleton; its sprite swaps between front and back poses as the camera swings around](https://alchemy.pascalpixel.com/guides/graphics/monster.gif)

![The title intro separated into its cloud, mountain, and sun background layers](https://alchemy.pascalpixel.com/guides/graphics/title-intro-layers-3d.gif)

- **Sprites & 5-direction animations (`sprite/`):** Character sheets are
  vertical strips (e.g. `isaac.png`: 210 pictures of 32×32) paired with `.tsv`
  animation tables (`picture 55 6, picture 30 6, ..., loop`). Indices step by 5
  because each pose is drawn in 5 directions (S, SE, E, NE, N) and horizontally
  mirrored for the 3 west facings. All drawable figures register in the 512-row
  `sprite/sprites.tsv`.
- **Monsters (`monster/`):** 54 8bpp strips (typically 12 × 64×64 pictures = 6
  poses drawn front and back for the orbiting battle camera), heavily
  palette-swapped across 165+ enemies (e.g. Skeleton / Bone Fighter / Skull
  Warrior). Giant bosses like Fusion Dragon split across two side-by-side 64×64
  sprites.
- **Tilesets (`tileset/`):** 69 tileset folders plus `palette/`, providing
  14×16-color palettes (reserving sub-palettes 14–15 for UI) and 512-tile 4bpp
  sheets. Maps mix tile sheets and recolor palettes independently (Mercury
  Lighthouse's walls appear in 4 areas under 9 palettes).
- **Battle backgrounds (`battle_backgrounds/`):** 34 raw 256×120 bitmaps
  restricted to **128 colors** so two backdrops can occupy VRAM simultaneously
  during credits crossfades.
- **Other folders:** `battle_effects/`, `field_effects/`, `font/` (16×16 1bpp
  sheets + `glyph_widths.inc` + `charmap_ja.tsv`), `ui/`, `palettes/`,
  `palette_editor/`, `title/`, `credits/`, `world_map/`, `colosso/`,
  `lamakan_desert/`, `sol_sanctum_statue/`, `lucky_dice/`, and `lucky_wheels/`.

Static assets link directly into their owning module; dynamically loaded assets
live in the ROM's [resource directory](../system/README.md#the-game-pak).
