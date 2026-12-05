# Graphics Assets (`games/tla/src/graphics/`)

This page is a guide to the `games/tla/src/graphics/` folder of the Alchemy
project, where all 3,190 indexed PNG images, 226 standalone JASC-PAL `.pal`
palettes, and metadata tables that draw Golden Sun: The Lost Age are kept.

Every character sprite, monster sheet, map tileset, battle backdrop, standalone
palette, font, and menu icon sits in this tree in plain form. At build time,
`tools/ags-graphics` compiles each PNG, `.pal`, and sibling `.tsv` table into
native GBA formats, spreading 105 monster strips across 380 enemies and 126
tilesets across 301 maps.

The sections below cover how sprite strips, monster animations, and shared
tilesets are spread across the game, followed by a layout of every asset
subfolder. GBA indexed colour, bit depths, and sprite animation concepts are
explained in [Graphics & Sound](../../../../docs/tla/assets.md).

## Monsters, sprite sheets, and tileset sharing

![A battle opens on one Wild Wolf: watch its sprite flip between front and back poses as the camera swings around](https://alchemy.pascalpixel.com/tla/guides/graphics/monster.gif)

- **Sprites (`sprite/`):** Characters are stored as vertical 5-direction strips,
  such as `isaac.png` (215 poses at 32×32) paired with `isaac.tsv` animation
  rows. Those character strips and enemy `battle_*.tsv` tables register in the
  **716-row** master table `sprite/sprites.tsv`, alongside a Japanese variant
  table. Named IDs are in `include/sprite_ids.h`, while unnamed rows keep
  placeholders such as `SPR_207`.
- **Monsters (`monster/`):** There are **105** `8bpp` battle strips with 39–157
  colours per strip, palette-swapped across all **380** enemies. That set covers
  64×64 front and back pairs (drawn at 3/4 scale by default via `sprites.tsv`),
  32×32 small enemies, and dual-sprite bosses such as `dragon_left.png` and
  `dragon_right.png`.
- **Tilesets and battle backdrops:** **126** map tileset folders and **72**
  standalone recolour palettes in `tileset/palette/` serve all 301 maps.
  `battle_backgrounds/` holds **82** raw 256×120 128-colour bitmaps.

## Directory layout (3,190 PNGs, 226 PALs)

| Folder                                                                                              | Contents                                                                                                    |
| --------------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------------------- |
| `sprite/`                                                                                           | 5-direction character strips (`isaac.png` and `isaac.tsv`), `battle_*.tsv`, and the 716-row `sprites.tsv`   |
| `monster/`                                                                                          | 105 `8bpp` battle strips (64×64 front and back pairs, 32×32 small enemies, two-part bosses) across 380 foes |
| `tileset/`                                                                                          | 126 map tileset folders (`4bpp` sheets and 14×16-colour palettes) plus 72 standalone palettes in `palette/` |
| `battle_backgrounds/`                                                                               | 82 raw 256×120 128-colour bitmaps (half-palette so credits can crossfade two backdrops at once)             |
| `battle_effects/`, `summon/`, `field_effects/`                                                      | Variable-sized battle effect motes, summon artwork and 3D model textures, and field Psynergy sparks         |
| `font/`, `credits/`                                                                                 | Per-language 16×16 `1bpp` font sheets, proportional width table, `charmap_ja.tsv`, and credits font         |
| `ui/`, `palettes/`, `palette_editor/`                                                               | Window borders, menu icons, cursors, shared palettes, and debug palette editor swatch                       |
| `title/`, `clear/`, `staff_credit/`, `ending/`, `epilogue/`, `lettering/`, `world_map/`, `field/`   | Intro and logo art, Clear Data UI, credits, ending, and epilogue screens, World Map, and shared field art   |
| `aqua_rock/`, `aqua_rock_inside/`, `lemuria_palace/`, `trial_road/`, `lucky_dice/`, `lucky_wheels/` | Place- and minigame-specific graphics                                                                       |

Static assets link directly into their owning module. Runtime-selected assets
register in the 2,048-row resource directory
([System library](../system/README.md#16-mb-game-pak-modules-and-the-resource-directory)).
