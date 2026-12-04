# Graphics Assets (`games/tbs/src/graphics/`)

This page is a guide to the `games/tbs/src/graphics/` folder of the Alchemy
project, where every sprite, monster, tileset, battle backdrop, and UI graphic
in Golden Sun: The Broken Seal lives as an indexed PNG, and every standalone
palette as a JASC-PAL `.pal` file.

Alongside those 1,967 images and 137 standalone palettes sit plain-text `.tsv`
metadata tables describing animation frames, sprite sizes, and layouts. At build
time, `tools/ags-graphics` compiles everything into native GBA tile and palette
formats. Everything seen on screen, from Isaac's walking frames to the Fusion
Dragon boss sprite, begins as a file in this tree.

The sections below show how the game packs character strips, palette-swaps
monsters, and reuses tilesets across 182 maps, followed by a complete folder
breakdown. GBA indexed colour, bit depths, and sprite animation concepts are
explained in [Graphics & Sound](../../../../docs/tbs/assets.md).

## Monsters, sprite sheets, and tileset sharing

![A battle opens on one Skeleton: watch its sprite switch between front and back poses as the camera swings around](https://alchemy.pascalpixel.com/guides/graphics/monster.gif)

- **Sprites (`sprite/`):** Vertical 5-direction character strips (e.g.,
  `isaac.png` with 210 × 32×32 poses plus `isaac.tsv` animation rows) registered
  in the **512-row** master table `sprite/sprites.tsv`.
- **Monsters (`monster/`):** **54** `8bpp` strips (39–151 colours per strip,
  typically 12 × 64×64 front and back pairs rendered at 3/4 scale by default via
  `sprites.tsv`) are palette-swapped across all **165** enemies. Giant bosses
  such as Fusion Dragon pair two 64×64 sprites 64 px apart.
- **Tilesets and battle backdrops:** **69** map tileset folders plus **55**
  standalone recolour palettes in `tileset/palette/` serve all 182 maps.
  `battle_backgrounds/` holds **34** raw 256×120 128-colour bitmaps.

## Directory layout (1,967 PNGs, 137 PALs)

| Folder                                                                               | Contents                                                                                                    |
| ------------------------------------------------------------------------------------ | ----------------------------------------------------------------------------------------------------------- |
| `sprite/`                                                                            | 5-direction character strips (`isaac.png` + `isaac.tsv`) and the 512-row master `sprites.tsv`               |
| `monster/`                                                                           | 54 `8bpp` battle strips (front and back pairs, plus two-part sprites for giant bosses) across 165 enemies   |
| `tileset/`                                                                           | 69 map tileset folders (`4bpp` sheets + 14×16-colour palettes) plus 55 standalone palettes in `palette/`    |
| `battle_backgrounds/`                                                                | 34 raw 256×120 128-colour bitmaps (half-palette so credits crossfade two backdrops at once)                 |
| `battle_effects/`, `field_effects/`                                                  | Variable-sized per-frame battle effect graphics and field Psynergy sparks                                   |
| `font/`, `credits/`                                                                  | Per-language 16×16 `1bpp` font sheets, glyph width tables (`text*.tsv`), `charmap_ja.tsv`, and credits font |
| `ui/`, `palettes/`, `palette_editor/`                                                | Window borders, menu icons, cursors, shared palettes, and debug palette editor swatch                       |
| `title/`, `world_map/`                                                               | Title intro and logo art (localised where needed) and World Map graphics                                    |
| `colosso/`, `lamakan_desert/`, `sol_sanctum_statue/`, `lucky_dice/`, `lucky_wheels/` | Place- and minigame-specific graphics                                                                       |

Static assets link directly into their owning module. Runtime-selected assets
register in the 1,000-row resource directory
([System library](../system/README.md#resource-directory)).
