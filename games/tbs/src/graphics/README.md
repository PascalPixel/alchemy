# Graphics Assets (`games/tbs/src/graphics/`)

Every image in The Broken Seal lives here as an editable indexed PNG alongside
`.tsv` metadata tables compiled into GBA formats by `tools/ags-graphics`. For
GBA indexed color, bit depths, and sprite animation concepts, see
[Graphics & Sound](../../../../docs/tbs/assets.md).

## Monsters, sprite sheets, and tileset sharing

![A battle opens on one Skeleton: watch its sprite switch between front and back poses as the camera swings around](https://alchemy.pascalpixel.com/guides/graphics/monster.gif)

- **Sprites (`sprite/`):** Vertical 5-direction character strips (e.g.,
  `isaac.png`: 210 × 32×32 poses + `isaac.tsv` animation rows) registered in the
  **512-row** master table `sprite/sprites.tsv`.
- **Monsters (`monster/`):** **54** `8bpp` strips (39–151 colors per strip,
  typically 12 × 64×64 front/back pairs rendered at 3/4 scale by default via
  `sprites.tsv`; giant bosses like Fusion Dragon pair two 64×64 sprites 64 px
  apart) palette-swapped across all **165** enemies.
- **Tilesets & battle backdrops:** **69** map tileset folders plus **55**
  standalone recolor palettes in `tileset/palette/` serve all 182 maps;
  `battle_backgrounds/` holds **34** raw 256×120 128-color bitmaps.

## Directory layout (2,103 PNGs)

| Folder                                                                               | Contents                                                                                                |
| ------------------------------------------------------------------------------------ | ------------------------------------------------------------------------------------------------------- |
| `sprite/`                                                                            | 5-direction character strips (`isaac.png` + `isaac.tsv`) and the 512-row master `sprites.tsv`           |
| `monster/`                                                                           | 54 `8bpp` battle strips (front/back pairs; two-part sprites for giant bosses) across 165 enemies        |
| `tileset/`                                                                           | 69 map tileset folders (`4bpp` sheets + 14×16-color palettes) plus 55 standalone palettes in `palette/` |
| `battle_backgrounds/`                                                                | 34 raw 256×120 128-color bitmaps (half-palette so credits crossfade two backdrops at once)              |
| `battle_effects/`, `field_effects/`                                                  | Variable-sized per-frame battle effect graphics and field Psynergy sparks                               |
| `font/`, `credits/`                                                                  | Per-language 16×16 `1bpp` font sheets, `glyph_widths.inc`, `charmap_ja.tsv`, and credits font           |
| `ui/`, `palettes/`, `palette_editor/`                                                | Window borders, menu icons, cursors, shared palettes, and debug palette editor swatch                   |
| `title/`, `world_map/`                                                               | Title intro/logo art (localized where needed) and World Map graphics                                    |
| `colosso/`, `lamakan_desert/`, `sol_sanctum_statue/`, `lucky_dice/`, `lucky_wheels/` | Place- and minigame-specific graphics                                                                   |

Static assets link directly into their owning module; runtime-selected assets
register in the 1,000-row resource directory
([System library](../system/README.md#resource-directory)).
