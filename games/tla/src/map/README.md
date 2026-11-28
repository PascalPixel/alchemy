# Maps

Each subdirectory here represents one Lost Age map (**301 map folders** listed
in ROM order in [`maps.tsv`](maps.tsv), referenced by the **332-row** `MapsWork`
table in [`../field/map_resources.s`](../field/map_resources.s)). For how maps
interact with movement and collision, see
[Field](../../../../docs/tla/field.md#maps-and-height-based-collision).

## Metatiles and four-grid structure

![Felix walks behind the roof of a house in Daila using metatile actor-priority overrides](https://alchemy.pascalpixel.com/tla/guides/world/behind-roof.gif)

![Daila's screen split into ground, walls and roofs, actors, and window layers](https://alchemy.pascalpixel.com/tla/guides/field/layers-3d.gif)

Unlike _The Broken Seal_'s 3 grids, _The Lost Age_ gives universal terrain flags
their own dedicated byte grid (**4 grids per map**):

| File                                                       | Contents                                                                                                                                              |
| ---------------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------- |
| `grid_picture.tsv`                                         | 128×128 metatile appearance indices into `metatile_tiles.tsv` (3 layers laid side-by-side)                                                            |
| `grid_behavior.tsv`                                        | Metatile behavior IDs (`0` = plain ground, `255` = wall, `242–247` = universal searchable jars/barrels/etc., `1–230` = scene cue triggers)            |
| `grid_shape.tsv`                                           | **TLA terrain flags byte:** wadeable water, hop ledges, ladders, secondary encounter zone                                                             |
| `shape_grid.tsv`                                           | Ground height shape indices into `shapes.tsv` (up to 3 heights per shape)                                                                             |
| `grid_actors.tsv`                                          | Metatiles overriding an actor's BG layer or OAM priority (walking behind roofs)                                                                       |
| `metatile_tiles.tsv`, `shapes.tsv`                         | 2×2 tile definitions and per-pixel terrain height profiles                                                                                            |
| `points.tsv`, `entrances.tsv`, `bounds.tsv`                | Scene part of the map: numbered anchor points (paired with `field/scene_items.s` to spawn up to 16 chests/hidden items), entrances, and camera bounds |
| `animation.tsv`, `blend.tsv`                               | Timer-driven tile animations (maps may also borrow another map's animations) and alpha-blend scripts                                                  |
| `header.tsv`, `layers.tsv`, `contents.tsv`, `tilesets.tsv` | Map metadata, layer offsets/drift, and referenced palette + 4 tileset resources                                                                       |

Where the Japanese edition alters a map, localized tables sit beside the base
files (e.g. `grid_picture_ja.tsv`).

## Tile animations, World Map blocks, and special folders

![A spot in Daila beside its tileset, outlining animated pond tiles in red at the moment they repaint](https://alchemy.pascalpixel.com/tla/guides/map/tile-animation.gif)

- **`world/`:** World Map 512×512 compressed terrain blocks (`world/blocks.tsv`,
  32×32 blocks streamed 4 at a time as the party walks or sails).
- **`default/`:** Fallback World Map metatiles and shared map tables.
- **`empty_map/`:** Empty row 0 of `MapsWork` used by the Title, World Map,
  credits, and debug level room.
- **`unused_test_room/`:** Unreferenced test map retained in the ROM (`maps.tsv`
  row 292).
- Every other folder is named for the first scene in `ScenesWork` that uses it
  (e.g. `daila_flooded/` for `MapsWork` row 9). Map-reading code lives in
  [Field code](../field/README.md) and tileset PNGs live in
  [Graphics](../graphics/README.md).
