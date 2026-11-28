# Graphics Assets (`games/tbs/src/graphics/`)

Asset inventory for The Broken Seal's 2,103 indexed PNGs and `.tsv` metadata
tables, validated and compiled into GBA formats by `tools/ags-graphics` during
`make`. For GBA indexed color, palettes, bit depths, and sprite/tileset
concepts, see [Graphics & Sound](../../../../docs/tbs/assets.md).

## Directory layout

| Folder                                                                               | Contents                                                                                                                                                                          |
| ------------------------------------------------------------------------------------ | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `sprite/`                                                                            | 5-direction vertical character strips (e.g., `isaac.png`: 210 × 32×32 poses + `isaac.tsv`) and the 512-row master `sprites.tsv`                                                   |
| `monster/`                                                                           | 54 `8bpp` battle strips (typically 12 × 64×64 front/back pairs; two-part sprites for giant bosses like Fusion Dragon), palette-swapped across 165+ enemies                        |
| `tileset/`                                                                           | 69 map tileset folders (512-tile `4bpp` sheets + 14×16-color palettes) plus `palette/` standalone recolor palettes (e.g., Mercury Lighthouse walls across 4 areas and 9 palettes) |
| `battle_backgrounds/`                                                                | 34 raw 256×120 128-color bitmaps (half-palette so credits crossfade two backdrops at once)                                                                                        |
| `battle_effects/`, `field_effects/`                                                  | Variable-sized battle effect motes/graphics and field Psynergy sparks                                                                                                             |
| `font/`, `credits/`                                                                  | Per-language 16×16 `1bpp` font sheets, `glyph_widths.inc`, `charmap_ja.tsv`, and credits font                                                                                     |
| `ui/`, `palettes/`, `palette_editor/`                                                | Window borders, menu icons, cursors, shared palettes, and debug palette editor swatch                                                                                             |
| `title/`, `world_map/`                                                               | Title intro/logo art and World Map graphics                                                                                                                                       |
| `colosso/`, `lamakan_desert/`, `sol_sanctum_statue/`, `lucky_dice/`, `lucky_wheels/` | Place- and minigame-specific graphics                                                                                                                                             |

Static assets link directly into their owning module; dynamically loaded assets
register in the 1,000-row resource directory
([System library](../system/README.md)).
