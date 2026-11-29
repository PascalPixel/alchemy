# Graphics Assets (`games/tla/src/graphics/`)

Every picture in The Lost Age is an indexed PNG in this folder — 3,422 images
plus `.tsv` metadata tables compiled into GBA formats by `tools/ags-graphics`
during `make`. Edit a PNG, rebuild, and your picture lands directly in the ROM.
For GBA indexed color, palettes, bit depths, and sprite/tileset concepts, see
[Graphics & Sound](../../../../docs/tla/assets.md).

## Indexed color and GBA hardware limits

![The intro clouds brighten from dark red toward their final colors as palette entries fade without touching pixel data](https://alchemy.pascalpixel.com/tla/guides/graphics/title-fade.gif)

GBA images store palette indices rather than RGB pixels — 256 colors for all
background layers and 256 for all sprites, at 5-bit RGB (32 levels per channel).
Fades and palette swaps never modify pixels, and the build rejects any PNG color
outside the GBA's 15-bit gamut. `4bpp` images select one of sixteen 16-color
sub-palettes, `8bpp` images index all 256 colors, tiles are 8×8, and hardware
sprites cap at 64×64 pixels.

## Sprites and 5-direction animations

Character strips such as `sprite/isaac.png` (215 × 32×32 poses) pair with `.tsv`
animation scripts — here is `sprite/isaac.tsv` animation 2 (walk):

```tsv
2	picture	55	7
2	picture	30	7
2	picture	35	7
2	picture	40	7
2	picture	45	7
2	picture	50	7
2	loop
```

Picture indices jump in fives because each pose has five drawn directions, with
the remaining three horizontally mirrored at runtime. The master table
`sprite/sprites.tsv` holds **716 rows** (plus a Japanese variant table; named
IDs live in `include/sprite_ids.h`, enemy battle animations use names like
`battle_dread_hound.tsv`, and unnamed rows keep placeholders such as `SPR_207`).

## Monsters and palette sharing

![A battle opens on one Wild Wolf whose sprite flips between front and back poses as the camera swings around](https://alchemy.pascalpixel.com/tla/guides/graphics/monster.gif)

Monster sheets in `monster/` are `8bpp` strips (39–157 colors per strip) stored
as front/back pose pairs for the swinging battle camera. Large bosses pair two
64×64 sprites (`dragon_left.png` and `dragon_right.png`), small monsters fit in
32×32, most render at three-quarters scale via `sprites.tsv`, and 105 PNG strips
serve all 380 enemies through palette swaps.

## Tilesets and battle backgrounds

![The title intro's valley and flying bird pulled apart into background and sprite layers before closing back together](https://alchemy.pascalpixel.com/tla/guides/graphics/title-intro-layers-3d.gif)

Maps reference palettes and 512-tile `4bpp` sheets individually so 301 maps
share 126 tileset folders plus **72** standalone recolor palettes in
`tileset/palette/`. Battle backdrops in `battle_backgrounds/` are 82 raw 256×120
128-color bitmaps — capped at 128 colors so the ending credits can crossfade two
backdrops inside one 256-color palette.

## Directory layout

| Folder                                                                                              | Contents                                                                                                 |
| --------------------------------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------- |
| `sprite/`                                                                                           | 5-direction character strips (`isaac.png` + `isaac.tsv`), `battle_*.tsv`, and the 716-row `sprites.tsv`  |
| `monster/`                                                                                          | 105 `8bpp` battle strips (64×64 front/back pairs, 32×32 small enemies, two-part bosses) across 380 foes  |
| `tileset/`                                                                                          | 126 map tileset folders (`4bpp` sheets + 14×16-color palettes) plus 72 standalone palettes in `palette/` |
| `battle_backgrounds/`                                                                               | 82 raw 256×120 128-color bitmaps                                                                         |
| `battle_effects/`, `summon/`, `field_effects/`                                                      | Variable-sized battle effect motes, summon artwork & 3D model textures, and field Psynergy sparks        |
| `font/`, `credits/`                                                                                 | Per-language 16×16 `1bpp` font sheets, proportional width table, `charmap_tla_ja.tsv`, and credits font  |
| `ui/`, `palettes/`, `palette_editor/`                                                               | Window borders, menu icons, cursors, shared palettes, and debug palette editor swatch                    |
| `title/`, `clear/`, `staff_credit/`, `ending/`, `epilogue/`, `lettering/`, `world_map/`, `field/`   | Intro/logo art, Clear Data UI, credits/ending/epilogue screens, World Map, and shared field art          |
| `aqua_rock/`, `aqua_rock_inside/`, `lemuria_palace/`, `trial_road/`, `lucky_dice/`, `lucky_wheels/` | Place- and minigame-specific graphics                                                                    |

Static assets link directly into their owning module; runtime-selected assets
register in the 2,048-row resource directory
([System library](../system/README.md#16-mb-game-pak-modules-and-the-resource-directory)).
