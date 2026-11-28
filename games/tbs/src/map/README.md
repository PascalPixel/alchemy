# Maps

Each subdirectory here represents one Broken Seal map (**182 folders** listed in
ROM order in [`maps.tsv`](maps.tsv), referenced by the **186-row** `MapsWork`
table in [`resources.s`](resources.s)). For how maps interact with movement and
collision, see
[Field](../../../../docs/tbs/field.md#maps-and-height-based-collision).

## Metatiles and three-layer grids

![Isaac walks behind a house roof in Vale using metatile actor-priority overrides](https://alchemy.pascalpixel.com/guides/world/behind-roof.gif)

![Vale in front of the Sanctum split into its ground, walls, actors, and roof layers](https://alchemy.pascalpixel.com/guides/field/layers-3d.gif)

A map is a 128×128 grid of 16×16-pixel
[metatiles](../../../../docs/tbs/glossary.md#map-and-metatile). On screen,
ground, walls, and roofs render on three separate GBA background layers; inside
the `.tsv` files, those three layers sit side-by-side in one grid whose column
starts and scroll/drift rates are given in `layers.tsv`.

| File                                                       | Contents                                                                                                                    |
| ---------------------------------------------------------- | --------------------------------------------------------------------------------------------------------------------------- |
| `grid_picture.tsv`                                         | Metatile appearance indices into `metatile_tiles.tsv`                                                                       |
| `grid_behavior.tsv`                                        | Metatile behavior IDs (`0` = plain ground, `240+` = universal walls/ledges/ladders/jars, lower values = scene cue triggers) |
| `grid_shape.tsv`                                           | Ground height shape indices into `shapes.tsv`                                                                               |
| `grid_actors.tsv`                                          | Metatiles overriding an actor's BG layer or OAM priority (for walking behind roofs)                                         |
| `metatile_tiles.tsv`, `shapes.tsv`                         | 2×2 tile definitions and per-pixel terrain height profiles (flat, slopes, steps, bumps)                                     |
| `spots.tsv`                                                | Candidate coordinates for chests and Psynergy Stones (spawned only if the active scene has a matching cue row)              |
| `tileset_anims.tsv`, `blend.tsv`                           | Timer-driven VRAM tile replacement animations and alpha-blend scripts                                                       |
| `header.tsv`, `layers.tsv`, `contents.tsv`, `tilesets.tsv` | Map metadata, layer offsets/drift, and referenced palette/tileset resources                                                 |

Where a language edition alters a map, localized tables sit beside the base
files (e.g. `grid_picture_es.tsv`).

## Tile animations, World Map chunks, and loading

![A spot in Vale beside its tileset, outlining each group of tiles in red at the moment the animation repaints them](https://alchemy.pascalpixel.com/guides/map/tile-animation.gif)

- **Tileset animation:** Waterfalls and rivers animate by repainting tiles in
  VRAM on timers (`tileset_anims.tsv`), updating every metatile using those
  tiles simultaneously.
- **World Map chunks:** The World Map is 4× larger in each dimension and cut
  into compressed 512×512-pixel squares; only the 4 squares around the party
  stay unpacked in EWRAM (unpacking at most one new square per tick).
- **Runtime unpacking:** When arriving in a scene, `field/map_grid_convert.s`
  (ARM in IWRAM) unpacks the 3 compressed planes of `map.grid.lz` and
  interleaves them into one 32-bit word per metatile (`metatile_tiles` in the
  low 16 bits, `behavior` and `shape` in the high 16 bits).
- **Folder naming:** Folders are named after the scene or place that uses them
  (`empty_map/` is row 0 of `MapsWork` for the Title, File Screen, and World
  Map). Map-reading code lives in [Field code](../field/README.md) and tileset
  PNGs live in [Graphics](../graphics/README.md).
