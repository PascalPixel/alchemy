# Maps & Tilesets (`games/tla/src/map/`)

A map in The Lost Age is a folder of four open `.tsv` grids — 301 map folders
listed in ROM order in [`maps.tsv`](maps.tsv) and referenced by the 332-row
`MapsWork` table in [`../field/map_resources.s`](../field/map_resources.s). For
how maps drive movement and height collision, see
[World, Scenes & Maps](../../../../docs/tla/world.md#four-grid-maps-and-height-based-collision).

## Metatiles and four-grid `.tsv` layout

![Felix walks behind a house roof on Daila's rise as grid_actors.tsv updates his priority automatically](https://alchemy.pascalpixel.com/tla/guides/world/behind-roof.gif)

Unlike The Broken Seal's three-grid maps, TLA splits universal terrain flags
into their own byte grid (**4 grids per 128×128 map**), alongside
`grid_actors.tsv` for walking behind roofs with zero script code:

| File                                                       | Contents                                                                                                                                   |
| ---------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------ |
| `grid_picture.tsv`                                         | 128×128 metatile appearance indices into `metatile_tiles.tsv` (3 layers laid side-by-side)                                                 |
| `grid_behavior.tsv`                                        | Metatile behavior IDs (`0` = plain ground, `255` = wall, `242–247` = universal searchable jars/barrels/etc., `1–230` = scene cue triggers) |
| `grid_shape.tsv`                                           | **TLA terrain flags byte:** wadeable water, hop ledges, ladders, secondary encounter zone                                                  |
| `shape_grid.tsv`                                           | Ground height shape indices into `shapes.tsv` (up to 3 heights per shape)                                                                  |
| `grid_actors.tsv`                                          | Metatiles overriding an actor's BG layer or OAM priority (walking behind roofs)                                                            |
| `metatile_tiles.tsv`, `shapes.tsv`                         | 2×2 tile definitions and per-pixel terrain height profiles                                                                                 |
| `points.tsv`, `entrances.tsv`, `bounds.tsv`                | Numbered anchor points (paired with `field/scene_items.s` to spawn up to 16 chests/hidden items), entrances, and camera bounds             |
| `animation.tsv`, `blend.tsv`                               | Timer-driven tile animations (maps may borrow another map's animations) and alpha-blend scripts                                            |
| `header.tsv`, `layers.tsv`, `contents.tsv`, `tilesets.tsv` | Map metadata, layer offsets/drift, and referenced palette + 4 tileset resources                                                            |

Japanese-only map variants sit beside base files (e.g., `grid_picture_ja.tsv`).

## One grid, three layers

![Daila's screen split into ground, walls and roofs, actors, and window layers](https://alchemy.pascalpixel.com/tla/guides/field/layers-3d.gif)

Three hardware background layers stack vertically on screen while sitting
side-by-side inside `grid_picture.tsv`. Each row of `layers.tsv` sets a layer's
starting column block, scroll ratio, and independent drift rate.

## Tile animations, World Map blocks, and special folders

![A spot in Daila beside its tileset, outlining animated pond tiles in red at the moment they repaint](https://alchemy.pascalpixel.com/tla/guides/map/tile-animation.gif)

- **`animation.tsv` & `blend.tsv`:** Water ponds and torches repaint VRAM tiles
  on timers without modifying metatiles; maps without their own table can borrow
  another map's animations.
- **`world/`:** World Map 512×512 compressed terrain blocks (`world/blocks.tsv`,
  32×32 blocks streamed 4 at a time — at most 1 new block unpacked per tick as
  the party walks or sails).
- **`default/`:** Fallback World Map metatiles and shared map tables.
- **`empty_map/`:** Empty row 0 of `MapsWork` used by the Title, World Map,
  credits, and debug level room.
- **`unused_test_room/`:** Unreferenced test map retained in the ROM (`maps.tsv`
  row 292).
- Every other folder is named for the first scene in `ScenesWork` that uses it
  (e.g., `daila_flooded/` for `MapsWork` row 9). Map-reading code lives in
  [Field engine](../field/README.md) and tileset PNGs live in
  [Graphics assets](../graphics/README.md).
