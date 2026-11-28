# Field Engine (`games/tla/src/field/`)

Code reference for The Lost Age's field mode (`fdModeRun`), event priorities
(adding `fdActorMoveWithCarriers`), the 12 prioritized field requests,
movement-mode scripts, 12 new field Psynergies, World Map & Lemurian Ship,
encounters, and Contigo's three minigames. For the conceptual model, see
[World, Scenes & Maps](../../../../docs/tla/world.md).

## Event priorities and field requests

| Priority offset      | Callback                                                         | Per-tick job                                       |
| -------------------- | ---------------------------------------------------------------- | -------------------------------------------------- |
| `+15`                | `fdPaletteFadeUpdate`                                            | Step active palette fades toward target            |
| `+11`                | `fdActorUpdateAllOnField`                                        | Step every actor's `SC_*` script and physics       |
| `+10`                | `fdActorMoveWithCarriers`                                        | Carry riding actors along with their carrier actor |
| `+5`                 | `fdMapGridUpdateLayerScroll` _(or `fdWorldMapUpdateView`)_       | Follow camera actor and scroll map layers          |
| `+0`                 | `fdActorSystemPlaceSprites` _(or `fdActorSystemProjectSprites`)_ | Submit actor sprites to OAM depth buckets          |
| `+0`                 | `mnWindowSystemUpdate`                                           | Animate windows and type dialogue                  |
| `+0` _(if animated)_ | `fdTilesetAnimationUpdate`                                       | Repaint animated map tiles on timers               |
| VBlank pass          | `mnWindowSystemUploadTilemap`                                    | Copy window tilemap to VRAM                        |

Between ticks, `fdModeRun` services the 12 prioritized requests in `FIELD_STATE`
(`RamHeapSlots->fieldState`) — reversing TBS so **step cues (#3)** and **pushes
(#4)** precede **random battles (#5)**: (1) exit, (2) engine/scene override
(poison, rope entry), (3) step, (4) push, (5) battle, (6) `A`, (7) field menu,
(8) talk, (9) examine, (10) field Psynergy, (11) field item, (12) Pause menu.

## TLA-specific field mechanics

![The World Map outside Daila separated into its tilted affine layers and sprite layer](https://alchemy.pascalpixel.com/tla/guides/field/world-map-layers-3d.gif)

![Lash cast at the rope at the Shrine of the Sea God](https://alchemy.pascalpixel.com/tla/guides/field/lash.gif)

![Pound cast on a pillar on the Dehkan Plateau drives it into the ground](https://alchemy.pascalpixel.com/tla/guides/field/pound.gif)

![Cyclone cast on a patch of grass at the Kandorean Temple blows it away](https://alchemy.pascalpixel.com/tla/guides/field/cyclone.gif)

![Scoop cast under a puddle in Daila digs up a Psy Crystal](https://alchemy.pascalpixel.com/tla/guides/field/scoop.gif)

![Super Lucky Dice in Contigo: four dice thrown for a Pair, followed by the Hi-Lo Double Up game](https://alchemy.pascalpixel.com/tla/guides/overworld/super-lucky-dice.gif)

- **80 actor IDs & Djinni capture restoration:** 80 IDs cover the 8 characters,
  scene placements, and treasure spots mapped into 64 `ActorsWork` slots. After
  fighting a wild field Djinni, setup runs `fdDjinnRestoreActorAfterBattle`.
- **Movement modes (`fdActorStartMovementModeScript`):** Dedicated leader
  scripts handle walking (`SC_PLAYER`), ropes/tightropes, Sand burrowing, Hover,
  World Map travel, and sailing/flying the Lemurian Ship. NPCs choose from 11
  stock behaviors.
- **12 new field Psynergies (`field_psynergy_*.c`):** Lash, Pound, Tremor,
  Scoop, Cyclone, Parch, Sand, Burst, Grind, Hover, Teleport, and Blaze share
  `FIELD_EFFECT_STATE` (`include/field/field_psynergy_state.h`) and resolve
  targets through scene cue rows (Sand works only on sand).
- **Updated terrain shapes:** Drops TBS's two axis bends, duplicates sample
  tables with X/Y swapped, and adds two 3-way step shapes; Felix steps up ≤ 8 px
  and down ≤ 12 px, triggering pushes after >12 blocked ticks.
- **World Map & map screen:** Holding `L` zooms out slightly; sailing uses sea
  encounter tables while flying disables encounters. `R` opens the flag-driven
  marker chart (`L`/`R` cycles visited locations, `Select` zooms out).
- **Contigo minigames:** `MODE_SUPER_DICE` (`fdSuperLuckyDiceRun` in
  `dice_game.c`), `lucky_dice.c`, and `lucky_wheels.c` — all three save and
  restore BG palettes 14–15.

## File map

| File(s)                                                                                                                                        | Role                                                                                                                                                                     |
| ---------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| `field.c`, `field_internal.h`                                                                                                                  | Core field object (`field_*.c` parts in ROM order: decompression, sprites, actors, player control, map grid, World Map, tile animation/terrain, view, sprite viewer)     |
| `field_mode.c`, `field_mode_*.c`                                                                                                               | `fdModeRun`, setup, walking, requests, cues, encounters, treasure spots (`scene_items.s`), item display & Reveal sparkles, transitions, fades, speakers, script commands |
| `script_commands.c`, `script_commands_*.c`                                                                                                     | Stock behaviors, ropes/tightropes/vines (`script_commands_ropes.c`), and elemental Psynergy dispatch (`script_commands_psynergy_dispatch.c`)                             |
| `field_psynergy.c`, `field_psynergy_*.c`                                                                                                       | TLA's 12 new field Psynergies                                                                                                                                            |
| `actor_*.c`, `field_effect_*.c`, `map_*.c`, `facing.c`                                                                                         | Actor/particle helpers (small helpers like `map_metatile_get.c` and `actor_set_sprite_priority.c` are also `#include`d directly into scene overlays)                     |
| `scenes.s`, `map_resources.s`, `map_grid_data.c`, `scene_items.s`, `encounter_*.{s,c}`, `music_rules.s`, `area_name_rules.s`, `return_rules.s` | `ScenesWork` (325 scenes), `MapsWork` (332 rows), per-scene treasure items, and rule tables                                                                              |
| `world_map_lines.c`, `grid_outline.c`, `map_grid_convert.s`, `draw_map.s`, `lucky_*.c`, `dice_game.c`, `*stubs.s`                              | ARM/IWRAM routines, Contigo's three minigames, and module stub tables                                                                                                    |
