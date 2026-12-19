# Field Engine (`games/tla/src/field/`)

This page is a guide to the `games/tla/src/field/` folder of the Alchemy
project. Walking through towns, solving dungeon puzzles, sailing the Lemurian
Ship, and playing minigames all run from its code.

Every non-battle scene runs inside `fdEngineRun`, coordinating actors, map
scrolling, dialogue cues, and encounters tick by tick. Over The Broken Seal,
this engine adds carrier-rider physics so that moving platforms carry Felix with
them, and places step and push cues ahead of random battles. It also adds 12 new
field Psynergies alongside the Lemurian Ship and Super Lucky Dice.

The sections below cover the per-tick event stack, the 12 prioritised field
requests, actor movement and World Map sailing, the new field Psynergies,
Contigo's minigames, and a file map. The conceptual model is described in
[World, Scenes & Maps](../../../../docs/tla/world.md).

## Event priorities and the twelve requests

Setting up a scene installs these per-tick events. `fdActorMoveWithCarriers` is
new in TLA, and moves `fdActorUpdateAllOnField` up to `+11` so that riders track
their carriers on the same tick without lagging behind:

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

Between ticks, `fdEngineRun` services the 12 prioritised requests in
`FIELD_STATE` (`RamHeapSlots->fieldState`). The Lost Age reverses TBS's order so
**step cues (#3)** and **pushes (#4)** take priority over **random battles
(#5)**:

1. Exit
2. Engine or scene override (poison collapse, rope, or tightrope entry)
3. Step cue on the current metatile
4. Push into a ledge, ladder, or door (after >12 blocked ticks)
5. Random battle
6. `A` button (resolves to talk, examine, or field menu)
7. Field menu (`Select`, or `A` facing nothing)
8. Talk to nearest actor roughly in front
9. Examine metatile ahead
10. Field Psynergy
11. Field item
12. Pause menu (`Start`)

## Actors, movement modes, and World Map

![The World Map outside Daila separated into its tilted affine layers and sprite layer](https://alchemy.pascalpixel.com/tla/guides/field/world-map-layers-3d.gif)

- **80 actor IDs across 64 `ActorsWork` slots:** Party members, NPCs, chests,
  water splashes, Sand grains, and the camera target all share one actor table.
  After a wild field Djinni battle, `fdDjinnRestoreActorAfterBattle` restores
  its capture script.
- **Movement modes (`fdActorStartMovementModeScript`):** Dedicated leader
  control scripts switch between walking (`SC_PLAYER`), ropes and tightropes,
  Sand burrowing, Hover, World Map walking, and sailing or flying the Lemurian
  Ship. NPCs select from 11 stock behaviours.
- **Motion, probing, and terrain:** Actors ease acceleration and braking while
  probing 8 px ahead and sideways (`±22.5°`, `±45°`, `±67.5°`) to slide along
  walls. They step up ≤ 8 px and down ≤ 12 px, trigger ledge or ladder pushes
  after >12 blocked ticks, and match talk targets within 32 px (roughly in front
  past 11 px). Terrain shapes drop TBS's two axis bends, duplicate sample tables
  with X and Y swapped, and add two 3-way step shapes.
- **World Map and ship (`world_map_lines.c`):** Holding `L` pulls the
  perspective camera back slightly, and `R` opens the flag-driven world chart
  (`L` and `R` cycle markers, while `Select` zooms out). Sailing reads sea
  encounter tables, while flying disables random battles.

## Twelve new field Psynergies (`psynergy/*.c`)

Target lookup checks scene cues in strict priority: first the faced metatile (or
the tile underfoot for Teleport), then the nearest reachable actor, and finally
any anywhere-matching row. All 12 new casts share `FIELD_EFFECT_STATE`
(`include/field/field_psynergy_state.h`): Lash, Pound, Tremor, Scoop, Cyclone,
Parch, Sand (sand ground only), Burst, Grind, Hover, Teleport, and Blaze.

- **Lash** links ropes across chasms and can launch cutscenes once tied:

![Lash cast at the rope at the Shrine of the Sea God ties it to the far post](https://alchemy.pascalpixel.com/tla/guides/field/lash.gif)

- **Pound** drives protruding pillars flush with the terrain:

![Pound cast on a pillar on the Dehkan Plateau drives it into the ground](https://alchemy.pascalpixel.com/tla/guides/field/pound.gif)

- **Cyclone** clears overgrowth to reveal hidden switches or stairs:

![Cyclone cast on a patch of grass at the Kandorean Temple blows it away](https://alchemy.pascalpixel.com/tla/guides/field/cyclone.gif)

## Contigo's three minigames

![Super Lucky Dice in Contigo: four dice thrown for a Pair, followed by the Hi-Lo Double Up game](https://alchemy.pascalpixel.com/tla/guides/overworld/super-lucky-dice.gif)

Lucky Dice (`fdLuckyDiceRun`), Lucky Wheels (`fdLuckyWheelsRun`), and the new
Super Lucky Dice (`ENGINE_SUPER_LUCKY_DICE` via `fdSuperLuckyDiceRun` in
`super_lucky_dice.c`) run as standalone engines through `gmMainRoutineRun`. Each
minigame saves and restores BG palettes 14–15 around its session.

## File map

| File(s)                                                                                                                  | Role                                                                                                          |
| ------------------------------------------------------------------------------------------------------------------------ | ------------------------------------------------------------------------------------------------------------- |
| `field_internal.h`, `field_*.c`                                                                                          | Core field units (decompression, sprites, actors, player control, map grid, World Map, terrain, and view)     |
| `field_animation.h`, `field_movement.h`, `world_map_graphics.h`                                                          | Animation commands, movement probes and World Map tile layout                                                 |
| `field_engine_internal.h`, `field_engine_*.c`                                                                            | `fdEngineRun`, setup, walking, requests, cues, encounters, item displays and Reveal, transitions, and fades   |
| `script_commands_internal.h`, `script_commands/*.c`                                                                      | Stock behaviours, ropes, tightropes, and vines (`script_commands/ropes.c`), and elemental Psynergy dispatch   |
| `djinni_effects.h`, `psynergy_effects.h`, `psynergy_hands.h`                                                             | Djinn encounters, shared particles and hand effects                                                           |
| `weather_sprites.h`                                                                                                      | Sprites used by weather commands                                                                              |
| `field_psynergy_internal.h`, `psynergy/*.c`                                                                              | TLA's 12 new field Psynergies over `FIELD_EFFECT_STATE`                                                       |
| `psynergy/blaze.h`, `psynergy/cyclone.h`, `psynergy/metatile.h`, `psynergy/sway.h`                                       | Blaze and Cyclone state, tile queries and the camera sway of Tremor and Grind                                 |
| `actor_*.c`, `field_effect_*.c`, `map_*.c`, `facing.c`                                                                   | Actor and particle helpers (small helpers like `map_metatile_get.c` are also `#include`d into overlays)       |
| `scenes.tsv`, `../map/resources.tsv`, `world_map_places.tsv`, `scene_items.s`, `encounter_*.{s,c}`, `*_rules.{s,c}`      | `ScenesWork` (325 scenes), `MapsWork` (332 rows), World Map places, treasure items, and area/music/return rules |
| `world_map_lines.c`, `grid_outline.c`, `map_grid_convert.s`, `draw_map.s`, `lucky_*.c`, `super_lucky_dice.c`, `*stubs.s` | ARM and IWRAM routines, Contigo's three minigames, and module stub tables                                     |
