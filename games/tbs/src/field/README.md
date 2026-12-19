# Field Engine (`games/tbs/src/field/`)

This page is a guide to the `games/tbs/src/field/` folder of the Alchemy
project. The field engine in it runs every non-battle scene in Golden Sun: The
Broken Seal, from walking through towns and dungeons to crossing the World Map.

At the centre of this folder is `fdEngineRun`, which coordinates up to 64 active
actors, wall-sliding physics, height-based terrain, field Psynergy, random
encounters, and Tolbi's Lucky Dice and Lucky Wheels minigames. Whenever Isaac
explores Vale, pushes a pillar in a dungeon, or talks to a villager, this code
is running.

Because so many parts share each frame, the field engine relies on strict event
priorities and a ranked request queue. The sections below cover the tick order,
the behaviour of actors and the World Map, and a full file map. The conceptual
model is described in [World, Scenes & Maps](../../../../docs/tbs/world.md).

## Event priorities and field requests

| Priority offset      | Callback                                                         | Per-tick job                                 |
| -------------------- | ---------------------------------------------------------------- | -------------------------------------------- |
| `+15`                | `fdPaletteFadeUpdate`                                            | Step active palette fades toward target      |
| `+10`                | `fdActorUpdateAllOnField`                                        | Step every actor's `SC_*` script and physics |
| `+5`                 | `fdMapGridUpdateLayerScroll` _(or `fdWorldMapUpdateView`)_       | Follow camera actor and scroll map layers    |
| `+0`                 | `fdActorSystemPlaceSprites` _(or `fdActorSystemProjectSprites`)_ | Submit actor sprites to OAM depth buckets    |
| `+0`                 | `mnWindowSystemUpdate`                                           | Animate windows and type dialogue            |
| `+0` _(if animated)_ | `fdTilesetAnimationUpdate`                                       | Repaint animated map tiles on timers         |
| VBlank pass          | `mnWindowSystemUploadTilemap`                                    | Copy window tilemap to VRAM                  |

Running actors (`+10`) before camera scroll (`+5`) and sprite placement (`+0`)
keeps Isaac locked to the camera instead of lagging a tick behind.

Between ticks, `fdEngineRun` services requests recorded in `FieldStateWork` in
strict priority order:

1. Exit
2. Engine or scene override (e.g., poison fainting)
3. Random battle _(in TBS, checked before step and push)_
4. Step cue on the current metatile
5. Push into a ledge, ladder, or door (after consecutive blocked ticks)
6. `A` button (resolves to talk, examine, or field menu)
7. Field menu (`Select` or `A` facing nothing)
8. Talk to nearest actor roughly in front
9. Examine metatile ahead
10. Field Psynergy
11. Field item
12. Pause menu (`Start`)

## Actors, World Map, encounters, and minigames

![The World Map south of Vale separated into its two tilted affine layers and sprite layer](https://alchemy.pascalpixel.com/guides/field/world-map-layers-3d.gif)

- **Actors (`ActorsWork`):** 64 active slots map from 66 scene actor IDs (`0–7`
  for characters, `8–65` for placements). Most NPCs select one of 7 stock
  scripts in `actor_scripts.c` (`MovementTypeWanderScript`, etc.), and targeting
  opcodes act on the actor's watched actor.
  [`../scene/vault.c`](../scene/vault.c) contains a short custom script (the boy
  running around Vault's well).
- **Movement, collision, and targeting:** `SC_PLAYER` eases acceleration and
  braking, probing **8 pixels** ahead plus angled side probes (`±22.5°`, `±45°`,
  and up to `±67.5°`) so that Isaac slides along walls. It steps up at most **8
  px**, drops at most **12 px**, and matches talk targets within **32 px**
  (beyond 11 px, roughly in front).
- **World Map and map screen:** `world_map_lines.c` (ARM in IWRAM) writes
  per-scanline affine parameters across all 160 lines while streaming four
  512×512 chunks at a time. `R` opens the flat chart (`map_screen_markers.c`),
  scaling each visited area's own World Map coordinates directly onto the chart.
- **Random battles and overworld steps:** `encounter_rules.s` selects one zone
  for each of the 7 terrain types on scene load. Every 10 metatiles outside
  towns restores PP and ticks poison.
- **Tolbi minigames:** Standalone engines `ENGINE_LUCKY_DICE`
  ([`lucky_dice.c`](lucky_dice.c)) and `ENGINE_LUCKY_WHEELS`
  ([`lucky_wheels.c`](lucky_wheels.c)).

## File map

| File(s)                                                                                                                       | Role                                                                                                           |
| ----------------------------------------------------------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------- |
| `field_internal.h`                                                                                                            | Shared field conventions and camera bounds                                                                     |
| `field_animation.h`                                                                                                           | Animation script commands and sprite layers                                                                    |
| `field_actors.c`, `field_actor_motion.c`, `field_actor_camera.c`, `field_player_control.c`                                    | 64-actor table, eased movement, camera tracking, and `SC_PLAYER` collision and wall-sliding                    |
| `field_map_grid.c`, `field_terrain.c`, `field_tile_animation.c`, `field_world_map.c`                                          | Map loading, height shapes, animated tiles, and World Map chunk streaming and view                             |
| `field_decompress.c`, `field_sprite_animation.c`, `field_sprite_draw.c`, `field_view.c`                                       | Field graphics decompression, sprite animation, OAM placement, and sprite viewer                               |
| `field_engine_internal.h`, `field_engine_run.c`, `field_engine_walking.c`                                                     | `fdEngineRun` setup, walking loop, and request dispatcher                                                      |
| `field_engine_cues.c`, `field_engine_actors.c`, `field_engine_targets.c`, `field_engine_encounter.c`                          | Cue table scanning, actor spawning, talk and examine targeting, and random encounters                          |
| `field_engine_psynergy.c`, `field_engine_items.c`, `field_engine_item_display.c`, `field_engine_treasure_spots.c`             | Field Psynergy and item triggers, found-item displays, Reveal sparkles, and chest spots                        |
| `field_engine_speakers.c`, `field_engine_palette_fade.c`, `field_engine_screen_transition.c`, `field_engine_palette_editor.c` | Dialogue portraits, fades, screen transitions, ground mask, and debug palette editor                           |
| `script_commands_internal.h`, `script_commands/*.c`                                                                           | Blocking and non-blocking C script commands and all TBS field Psynergy implementations                         |
| `djinni_effects.h`, `psynergy_effects.h`, `psynergy_hands.h`                                                                  | Djinn encounters, shared particles and hand effects                                                            |
| `actor_scripts.c`, `field_script_commands.c`, `facing.c`                                                                      | `SC_*` bytecode interpreter, stock movement scripts, and 5-direction facing tables                             |
| `actor_update_arm.c`, `world_map_lines.c`, `map_grid_convert.s`, `picture_decode.s`                                           | Hot ARM and IWRAM routines for actor ticks, World Map scanlines, and map and sprite decoding                   |
| `scenes.tsv`, `map_grid_data.c`, `encounter_*.{s,c}`, `music_rules.s`, `*_rules.{s,c}`, `map_screen_markers.c`                | `ScenesWork` (201 scenes), `MapsWork`, and rule tables for areas, encounters, music, restarts, and map markers |
| `lucky_dice.c`, `lucky_wheels.c`, `stubs.s`, `engine_stubs.s`, `lucky_*_stubs.s`                                              | Tolbi minigames and module stub tables                                                                         |
