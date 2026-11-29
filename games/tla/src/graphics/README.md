# Graphics Assets (`games/tla/src/graphics/`)

Every image in The Lost Age lives here as an editable indexed PNG alongside
`.tsv` metadata tables compiled into GBA formats by `tools/ags-graphics`. For
GBA indexed color, bit depths, and sprite animation concepts, see
[Graphics & Sound](../../../../docs/tla/assets.md).

## Monsters, sprite sheets, and tileset sharing

![A battle opens on one Wild Wolf: watch its sprite flip between front and back poses as the camera swings around](https://alchemy.pascalpixel.com/tla/guides/graphics/monster.gif)

- **Sprites (`sprite/`):** Vertical 5-direction character strips (e.g.,
  `isaac.png`: 215 × 32×32 poses + `isaac.tsv` animation rows) and enemy
  `battle_*.tsv` tables registered in the **716-row** master table
  `sprite/sprites.tsv` (plus a Japanese variant table; named IDs live in
  `include/sprite_ids.h`, while unnamed rows keep placeholders like `SPR_207`).
- **Monsters (`monster/`):** **105** `8bpp` strips (39–157 colors per strip:
  64×64 front/back pairs drawn at 3/4 scale by default via `sprites.tsv`, 32×32
  small enemies, and dual-sprite `dragon_left.png`/`dragon_right.png` bosses)
  palette-swapped across all **380** enemies.
- **Tilesets & battle backdrops:** **126** map tileset folders plus **72**
  standalone recolor palettes in `tileset/palette/` serve all 301 maps;
  `battle_backgrounds/` holds **82** raw 256×120 128-color bitmaps.

## Directory layout (3,422 PNGs)

| Folder                                                                                              | Contents                                                                                                 |
| --------------------------------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------- |
| `sprite/`                                                                                           | 5-direction character strips (`isaac.png` + `isaac.tsv`), `battle_*.tsv`, and the 716-row `sprites.tsv`  |
| `monster/`                                                                                          | 105 `8bpp` battle strips (64×64 front/back pairs, 32×32 small enemies, two-part bosses) across 380 foes  |
| `tileset/`                                                                                          | 126 map tileset folders (`4bpp` sheets + 14×16-color palettes) plus 72 standalone palettes in `palette/` |
| `battle_backgrounds/`                                                                               | 82 raw 256×120 128-color bitmaps (half-palette so credits crossfade two backdrops at once)               |
| `battle_effects/`, `summon/`, `field_effects/`                                                      | Variable-sized battle effect motes, summon artwork & 3D model textures, and field Psynergy sparks        |
| `font/`, `credits/`                                                                                 | Per-language 16×16 `1bpp` font sheets, proportional width table, `charmap_tla_ja.tsv`, and credits font  |
| `ui/`, `palettes/`, `palette_editor/`                                                               | Window borders, menu icons, cursors, shared palettes, and debug palette editor swatch                    |
| `title/`, `clear/`, `staff_credit/`, `ending/`, `epilogue/`, `lettering/`, `world_map/`, `field/`   | Intro/logo art, Clear Data UI, credits/ending/epilogue screens, World Map, and shared field art          |
| `aqua_rock/`, `aqua_rock_inside/`, `lemuria_palace/`, `trial_road/`, `lucky_dice/`, `lucky_wheels/` | Place- and minigame-specific graphics                                                                    |

Static assets link directly into their owning module; runtime-selected assets
register in the 2,048-row resource directory
([System library](../system/README.md#16-mb-game-pak-modules-and-the-resource-directory)).
