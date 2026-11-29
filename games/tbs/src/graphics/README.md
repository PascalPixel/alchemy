# Graphics Assets (`games/tbs/src/graphics/`)

Every picture in The Broken Seal is an indexed PNG in this folder — 2,103 images
plus `.tsv` metadata tables compiled into GBA formats by `tools/ags-graphics`
during `make`. Edit a PNG, rebuild, and the new art lands directly in the ROM.
For GBA indexed color, palettes, bit depths, and sprite/tileset concepts, see
[Graphics & Sound](../../../../docs/tbs/assets.md).

## Indexed color and GBA hardware limits

![The title intro fades in from dark red toward each element's true colors by updating palette entries rather than pixels](https://alchemy.pascalpixel.com/guides/graphics/title-fade.gif)

The GBA never stores RGB colors per pixel: images store indices into a 256-entry
background palette or a 256-entry sprite palette (5-bit RGB, 32 levels per
channel). Fades and recolors rewrite palettes without touching pixels, and the
build rejects any PNG color outside the GBA's 15-bit gamut so colors never
silently drift. Simple art uses `4bpp` (one of sixteen 16-color sub-palettes),
while rich art uses `8bpp` (all 256 colors). Pixels pack into 8×8 tiles, and
sprites max out at 64×64 pixels.

## Sprites and 5-direction animations

`sprite/isaac.png` is a vertical strip of 210 poses at 32×32 pixels. Beside it,
`sprite/isaac.tsv` lists animations as frame rows — here is Isaac's walk
(animation 2):

```tsv
2	picture	55	6
2	picture	30	6
2	picture	35	6
2	picture	40	6
2	picture	45	6
2	picture	50	6
2	loop
```

Picture numbers step in fives because each pose is drawn from five directions;
the field engine offsets to the matching facing and horizontally mirrors the
other three, so one animation script works in all eight directions. Every field
or battle figure has a row in the 512-row master table `sprite/sprites.tsv`.

## Monsters and palette sharing

![A battle opens on one Skeleton whose sprite switches between front and back poses as the camera swings around](https://alchemy.pascalpixel.com/guides/graphics/monster.gif)

Monster strips in `monster/` are `8bpp` sheets (39–151 colors per strip,
typically 12 × 64×64 poses stored as six front/back pairs for the swinging
battle camera). Most monsters render at three-quarters scale by default via
`sprites.tsv`, giant bosses like the Fusion Dragon pair two 64×64 sprites 64 px
apart, and just 54 strips serve all 165 enemies through palette swaps (Skeleton,
Bone Fighter, and Skull Warrior share one drawing under three palettes).

## Tilesets and battle backgrounds

![The title intro layers split apart into clouds, mountain, and sun before closing back into the final frame](https://alchemy.pascalpixel.com/guides/graphics/title-intro-layers-3d.gif)

Maps do not own whole tilesets — they reference palettes and 512-tile `4bpp`
sheets individually, allowing 182 maps to share 69 tileset folders and 55
standalone palettes (Mercury Lighthouse's walls appear in four areas under nine
palettes). Battle backdrops in `battle_backgrounds/` are 34 raw 256×120
128-color bitmaps on a zoomable BG layer — capped at 128 colors so the ending
credits can crossfade two backdrops simultaneously inside one 256-color palette.

## Directory layout

| Folder                                                                               | Contents                                                                                                |
| ------------------------------------------------------------------------------------ | ------------------------------------------------------------------------------------------------------- |
| `sprite/`                                                                            | 5-direction vertical character strips (`isaac.png` + `isaac.tsv`) and the 512-row master `sprites.tsv`  |
| `monster/`                                                                           | 54 `8bpp` battle strips (front/back pairs; two-part sprites for giant bosses) across 165 enemies        |
| `tileset/`                                                                           | 69 map tileset folders (`4bpp` sheets + 14×16-color palettes) plus 55 standalone palettes in `palette/` |
| `battle_backgrounds/`                                                                | 34 raw 256×120 128-color bitmaps                                                                        |
| `battle_effects/`, `field_effects/`                                                  | Variable-sized per-frame battle effect graphics and field Psynergy sparks                               |
| `font/`, `credits/`                                                                  | Per-language 16×16 `1bpp` font sheets, `glyph_widths.inc`, `charmap_ja.tsv`, and credits font           |
| `ui/`, `palettes/`, `palette_editor/`                                                | Window borders, menu icons, cursors, shared palettes, and debug palette editor swatch                   |
| `title/`, `world_map/`                                                               | Title intro/logo art (per-language where localized) and World Map graphics                              |
| `colosso/`, `lamakan_desert/`, `sol_sanctum_statue/`, `lucky_dice/`, `lucky_wheels/` | Place- and minigame-specific graphics                                                                   |

Static assets link directly into their owning module; runtime-selected assets
register in the 1,000-row resource directory
([System library](../system/README.md#resource-directory)).
