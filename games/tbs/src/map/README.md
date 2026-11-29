# Maps & Tilesets (`games/tbs/src/map/`)

A map is the ground a place is drawn on and walked over — 182 map folders listed
in ROM order in [`maps.tsv`](maps.tsv) and referenced by the 186-row `MapsWork`
table in [`resources.s`](resources.s). For how maps drive movement and
collision, see
[World, Scenes & Maps](../../../../docs/tbs/world.md#maps-and-height-based-collision).

## Metatiles and layer priority

![Isaac walks behind a house in Vale: the roof hides him, and he comes out on its other side](https://alchemy.pascalpixel.com/guides/world/behind-roof.gif)

Each map is a 128×128 grid of 16×16-pixel
[metatiles](../../../../docs/tbs/glossary.md#map-and-metatile). Every square is
built from three numbers stored in separate `.tsv` grids:

- **What is drawn (`grid_picture.tsv`):** Indexes a 2×2 tile quad in
  `metatile_tiles.tsv`.
- **What standing there does (`grid_behavior.tsv`):** `0` is plain ground,
  `240+` are universal behaviors (walls, ledges, ladders, searchable jars), and
  lower numbers dispatch into the active scene's cue table
  ([Scenes](../scene/README.md)).
- **How high the ground is (`grid_shape.tsv`):** Picks a per-pixel terrain
  height profile from `shapes.tsv` (flat ground, slopes, steps, bumps) so
  walking reduces to comparing heights.

`grid_actors.tsv` lists metatiles that override an actor's background layer or
OAM priority, letting Isaac duck behind a roof simply by walking into it with no
script code involved.

## One grid, three layers

![Vale in front of the Sanctum split into its ground, walls, actors, and roof layers](https://alchemy.pascalpixel.com/guides/field/layers-3d.gif)

On screen, a town stacks three GBA background layers (ground, walls, roofs),
with actors drawn between them. Inside the `.tsv` files, those three layers sit
side-by-side in one grid whose column offsets, scroll ratios, and independent
drift speeds (such as blowing desert haze) live in `layers.tsv`.

## Per-map `.tsv` layout

| File                                                       | Contents                                                                                                       |
| ---------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------- |
| `grid_picture.tsv`                                         | Metatile appearance indices into `metatile_tiles.tsv`                                                          |
| `grid_behavior.tsv`                                        | Metatile behavior IDs (`0` = plain ground, `240+` = universal behaviors, lower values = scene cue triggers)    |
| `grid_shape.tsv`                                           | Ground height shape indices into `shapes.tsv`                                                                  |
| `grid_actors.tsv`                                          | Metatiles overriding an actor's BG layer or OAM priority (for walking behind roofs)                            |
| `metatile_tiles.tsv`, `shapes.tsv`                         | 2×2 tile definitions and per-pixel terrain height profiles                                                     |
| `spots.tsv`                                                | Candidate coordinates for chests and Psynergy Stones (spawned only if the active scene has a matching cue row) |
| `tileset_anims.tsv`, `blend.tsv`                           | Timer-driven VRAM tile replacement animations and alpha-blend scripts                                          |
| `header.tsv`, `layers.tsv`, `contents.tsv`, `tilesets.tsv` | Map metadata, layer offsets/drift, and referenced palette/tileset resources                                    |

A chest is not baked into the map, or every scene sharing that map would spawn
it; `spots.tsv` only marks candidate tiles, and the field engine spawns a chest
only when the active scene's cues match its behavior ID. Language-specific map
overrides sit beside the base tables (e.g., `grid_picture_es.tsv`).

## Tile animations, World Map chunks, and runtime unpacking

![A spot in Vale beside its tileset, outlining each group of tiles in red at the moment the animation repaints them](https://alchemy.pascalpixel.com/guides/map/tile-animation.gif)

- **Tileset animation (`tileset_anims.tsv`) and blend scripts (`blend.tsv`):**
  Stand still in Vale and water keeps moving without changing a single metatile
  — the game repaints tiles in VRAM on a timer, updating every metatile using
  them at once. Blend scripts animate layer alpha weights the same way.
- **World Map chunks:** Four times a town's grid in each direction, too large to
  unpack whole. Ground is cut into compressed 512×512-pixel squares; only the
  four squares around the party remain unpacked in EWRAM, unpacking at most one
  new square per tick as you walk.
- **Runtime unpacking (`field/map_grid_convert.s`):** Unpacks the three
  compressed planes of `map.grid.lz` in ARM/IWRAM and weaves them into one
  32-bit word per metatile (`metatile_tiles` in the low 16 bits, `behavior` and
  `shape` in the high 16 bits).
- **Folder naming:** Folders are named after the scene or place that uses them
  (`empty_map/` is row 0 of `MapsWork` for the Title, File Screen, and World
  Map; two unnamed maps keep their resource numbers). Map-reading code lives in
  [Field engine](../field/README.md) and tileset PNGs live in
  [Graphics assets](../graphics/README.md).
