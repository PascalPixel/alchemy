# Maps & Tilesets (`games/tbs/src/map/`)

Code and data reference for The Broken Seal's 182 map folders (listed in ROM
order in [`maps.tsv`](maps.tsv) and referenced by the 186-row `MapsWork` table
in [`resources.s`](resources.s)). For how maps interact with movement and
collision, see
[World, Scenes & Maps](../../../../docs/tbs/world.md#maps-and-height-based-collision).

## Per-map `.tsv` layout

![Vale in front of the Sanctum split into its ground, walls, actors, and roof layers](https://alchemy.pascalpixel.com/guides/field/layers-3d.gif)

Each map is a 128×128 grid of 16×16-pixel metatiles. Inside the `.tsv` files,
the three GBA background layers (ground, walls, roofs) sit side-by-side in one
grid whose column offsets and scroll/drift rates live in `layers.tsv`.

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

Language-specific map overrides sit beside the base tables (e.g.,
`grid_picture_es.tsv`).

## Tile animations, World Map chunks, and runtime unpacking

![A spot in Vale beside its tileset, outlining each group of tiles in red at the moment the animation repaints them](https://alchemy.pascalpixel.com/guides/map/tile-animation.gif)

- **Tileset animation:** Waterfalls and rivers repaint tiles in VRAM on timers
  (`tileset_anims.tsv`), updating every metatile using those tiles at once.
- **World Map chunks:** Cut into compressed 512×512-pixel squares; only the 4
  squares around the party remain unpacked in EWRAM (unpacking at most one new
  square per tick).
- **Runtime unpacking (`field/map_grid_convert.s`):** Unpacks the 3 compressed
  planes of `map.grid.lz` in ARM/IWRAM and interleaves them into one 32-bit word
  per metatile (`metatile_tiles` in the low 16 bits, `behavior` and `shape` in
  the high 16 bits).
- **Folder naming:** Folders are named after the scene or place that uses them
  (`empty_map/` is row 0 of `MapsWork` for the Title, File Screen, and World
  Map). Map-reading code lives in [Field engine](../field/README.md) and tileset
  PNGs live in [Graphics assets](../graphics/README.md).
