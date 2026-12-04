# Maps & Tilesets (`games/tbs/src/map/`)

This page is a guide to the `games/tbs/src/map/` folder of the Alchemy project,
where every town, dungeon, house interior, and outdoor path in Golden Sun: The
Broken Seal is stored as tab-separated map data.

This folder holds 182 map directories, each storing its tile layouts, terrain
heights, and treasure locations in open `.tsv` grids. All of them are listed in
ROM order in [`maps.tsv`](maps.tsv) and wired into the game through the 186-row
`MapsWork` table in [`resources.tsv`](resources.tsv).

When Isaac walks behind a Vale roofline, climbs a staircase, or watches a
waterfall rush past, those rules come from these tables. The sections below
cover how three GBA layers fit into one grid, plus tile animations, World Map
chunks, and runtime unpacking. How maps drive movement and height collision is
described in
[World, Scenes & Maps](../../../../docs/tbs/world.md#maps-and-height-based-collision).

## Three layers in one `.tsv` grid

![Vale in front of the Sanctum split into its ground, walls, actors, and roof layers](https://alchemy.pascalpixel.com/guides/field/layers-3d.gif)

Each map is a 128×128 grid of 16×16-pixel
[metatiles](../../../../docs/tbs/glossary.md#map-and-metatile). Inside the
`.tsv` files, the three GBA background layers (ground, walls, and roofs) sit
side by side in one grid. Their column offsets, scroll ratios, and independent
drift rates, such as that of blowing desert haze, live in `layers.tsv`.

| File                                                       | Contents                                                                                                       |
| ---------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------- |
| `grid_picture.tsv`                                         | Metatile appearance indices into `metatile_tiles.tsv`                                                          |
| `grid_behavior.tsv`                                        | Metatile behaviour IDs (`0` = plain ground, `240+` = universal behaviours, lower values = scene cue triggers)  |
| `grid_shape.tsv`                                           | Ground height shape indices into `shapes.tsv`                                                                  |
| `grid_actors.tsv`                                          | Metatiles overriding an actor's BG layer or OAM priority (for walking behind roofs with no script code)        |
| `metatile_tiles.tsv`, `shapes.tsv`                         | 2×2 tile definitions and per-pixel terrain height profiles                                                     |
| `spots.tsv`                                                | Candidate coordinates for chests and Psynergy Stones (spawned only if the active scene has a matching cue row) |
| `tileset_anims.tsv`, `blend.tsv`                           | Timer-driven VRAM tile replacement animations and alpha-blend scripts                                          |
| `header.tsv`, `layers.tsv`, `contents.tsv`, `tilesets.tsv` | Map metadata, layer offsets and drift, and referenced palette and tileset resources                            |

Chests live in `spots.tsv` rather than the tile grid so multiple scenes sharing
one map can carry different treasure. Language-specific overrides sit beside the
base files (e.g., `grid_picture_es.tsv`).

## Tile animations, World Map chunks, and runtime unpacking

![A spot in Vale beside its tileset: watch the red outline mark each group of tiles at the moment the animation repaints it](https://alchemy.pascalpixel.com/guides/map/tile-animation.gif)

- **Tileset animation (`tileset_anims.tsv`) and blend scripts (`blend.tsv`):**
  Waterfalls and rivers repaint VRAM tiles on timers without altering metatiles,
  updating every square that uses those tiles at once. Blend scripts step layer
  alpha weights on timers the same way.
- **World Map chunks:** The World Map spans four times a town's grid in each
  direction, cut into compressed 512×512-pixel squares. Only the four squares
  around the party stay unpacked in EWRAM, unpacking at most one new square per
  tick.
- **Runtime unpacking (`field/map_grid_convert.s`):** Unpacks the three
  compressed planes of `map.grid.lz` with ARM code in IWRAM and weaves them into
  one 32-bit word per metatile. Each word packs `metatile_tiles` in the low 16
  bits and `behavior` and `shape` in the high 16 bits.
- **Folder naming:** Folders are named after the scene or place that uses them.
  `empty_map/` is row 0 of `MapsWork` for the Title, File Screen, and World Map,
  and two unnamed maps keep their resource numbers. Map-reading code lives in
  [Field engine](../field/README.md) and tileset PNGs live in
  [Graphics assets](../graphics/README.md).
