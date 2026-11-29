# Field Engine (`games/tla/src/field/`)

Every town, dungeon, sea voyage, and World Map walk in The Lost Age runs through
one field mode (`fdModeRun` in `field_mode_run.c`), combining a prioritized
event pipeline, 12 field requests, movement-mode scripts, 12 new field
Psynergies, and Contigo's three minigames. For the conceptual model, see
[World, Scenes & Maps](../../../../docs/tla/world.md).

## Event priorities and the twelve requests

![In Daila Felix walks up to the man by the pond, talks to him, and walks on](https://alchemy.pascalpixel.com/tla/guides/field/talk-walk.gif)

Setting up a scene installs these per-tick events (`fdActorMoveWithCarriers` is
new in TLA, bumping `fdActorUpdateAllOnField` up to `+11` so riders track their
carriers on the same tick without lagging behind):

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
(#4)** take priority over **random battles (#5)**: (1) exit, (2) engine/scene
override (poison collapse, rope/tightrope entry), (3) step, (4) push, (5)
battle, (6) `A`, (7) field menu, (8) talk, (9) examine, (10) field Psynergy,
(11) field item, (12) Pause menu.

## Actors, movement modes, and terrain

![Felix walks into a stream in the Kandorean Temple where each water step spawns its own splash actor](https://alchemy.pascalpixel.com/tla/guides/field/wading.gif)

- **80 actor IDs across 64 `ActorsWork` slots:** Party members, villagers,
  chests, footprints, Sand grains, water splashes, and the invisible camera
  target all share one actor table.
- **Movement modes (`fdActorStartMovementModeScript`):** Dedicated leader
  control scripts switch cleanly between walking (`SC_PLAYER`), ropes and
  tightropes, Sand burrowing, Hover, World Map walking, and sailing or flying
  the Lemurian Ship; NPCs pick from 11 stock behaviors.
- **Eased motion, probing, and talk geometry:** Actors accelerate toward their
  target up to top speed and decelerate cleanly when stopping. Each walking tick
  probes 8 pixels ahead and sideways to slide along walls; Felix steps up ≤ 8 px
  and down ≤ 12 px, triggering ledge hops and climbs after >12 blocked ticks.
  Talking matches the nearest actor within 32 px (roughly in front past 11 px).
  Terrain shapes drop TBS's two axis bends, duplicate sample tables with X/Y
  swapped, and add two 3-way step shapes.

## World Map, Lemurian Ship, and random battles

![The World Map outside Daila separated into its tilted affine layers and sprite layer](https://alchemy.pascalpixel.com/tla/guides/field/world-map-layers-3d.gif)

The World Map is flat terrain tilted into perspective by writing a different
affine stretch for each of the GBA's 160 scanlines from IWRAM
(`world_map_lines.c`). Holding `L` pulls the camera back slightly; pressing `R`
opens the flag-driven world map chart (`L`/`R` steps between visited markers,
`Select` zooms out). On board the Lemurian Ship, the ship becomes the leader
actor — sailing reads sea encounter tables while flying disables random battles
entirely.

### Random battles and actor snapshots

![Felix enters a random battle against an Angle Worm in the Kandorean Temple and returns to the exact spot afterward](https://alchemy.pascalpixel.com/tla/guides/overworld/battle-return.gif)

Random encounters fill a distance-based step counter (the same measure that
regenerates PP, recovers standby Djinn, and ticks poison). Entering battle
snapshots all actors, tears down the field cleanly, and rebuilds the scene from
that snapshot on return — using the same path as loading a save. Wild field
Djinn restore their capture cutscene via `fdDjinnRestoreActorAfterBattle`.

## Twelve new field Psynergies

Target lookup checks the scene's cues in strict priority: the faced metatile (or
underfoot metatile for Teleport), then the nearest reachable target, then any
anywhere-matching row. All 12 new casts live in `field_psynergy_*.c` over
`FIELD_EFFECT_STATE` (`include/field/field_psynergy_state.h`): Lash, Pound,
Tremor, Scoop, Cyclone, Parch, Sand (sand ground only), Burst, Grind, Hover,
Teleport, and Blaze.

- **Lash** links ropes across chasms and can trigger full cutscenes when tied:

![Lash cast at the rope at the Shrine of the Sea God ties it to the far post](https://alchemy.pascalpixel.com/tla/guides/field/lash.gif)

- **Pound** drives protruding pillars flush with the terrain:

![Pound cast on a pillar on the Dehkan Plateau drives it into the ground](https://alchemy.pascalpixel.com/tla/guides/field/pound.gif)

- **Cyclone** clears overgrowth and reveals hidden switches or stairs:

![Cyclone cast on a patch of grass at the Kandorean Temple blows it away](https://alchemy.pascalpixel.com/tla/guides/field/cyclone.gif)

- **Scoop** excavates buried treasures and spring tiles:

![Scoop cast under a puddle in Daila digs up a Psy Crystal](https://alchemy.pascalpixel.com/tla/guides/field/scoop.gif)

## Contigo's three minigames

![Super Lucky Dice in Contigo: four dice thrown for a Pair, followed by the Hi-Lo Double Up game](https://alchemy.pascalpixel.com/tla/guides/overworld/super-lucky-dice.gif)

Lucky Dice (`fdLuckyDiceRun`), Lucky Wheels (`fdLuckyWheelsRun`), and the new
Super Lucky Dice (`MODE_SUPER_DICE` / `fdSuperLuckyDiceRun` in `dice_game.c`)
each run as standalone modes launched via `gmMainRoutineRun`, saving and
restoring BG palettes 14–15 around the minigame.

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
