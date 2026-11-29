# Field Engine (`games/tbs/src/field/`)

`fdModeRun` drives every non-battle scene in The Broken Seal — scheduling the
field's per-tick events, dispatching the 12 prioritized requests, stepping up to
64 actors, tilting the World Map across 160 scanlines, rolling random
encounters, and hosting Tolbi's minigames. For the conceptual model, see
[World, Scenes & Maps](../../../../docs/tbs/world.md).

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
keeps Isaac locked tightly to the camera instead of lagging a tick behind.

Between ticks, `fdModeRun` services requests recorded in `FieldStateWork` in
strict priority order:

1. Exit
2. Engine/scene override (e.g., poison fainting)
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

- **Actors (`ActorsWork`):** 64 active slots mapped from 66 scene actor IDs
  (`0–7` characters, `8–65` placements). Most NPCs select one of 7 stock scripts
  in `movement_scripts.c` (`MovementTypeWanderScript`, etc.); targeting opcodes
  act on the actor's watched actor. See [`../scene/vault.c`](../scene/vault.c)
  for a short custom script (the boy running around Vault's well).
- **Movement, collision & targeting:** `SC_PLAYER` eases acceleration and
  braking smoothly, probes **8 pixels** ahead plus angled side probes (`±22.5°`,
  `±45°`, up to `±67.5°`) to slide along walls (max step-up **8 px**, max
  step-down **12 px**), and matches talk targets within **32 px** (beyond 11 px,
  roughly in front).
- **World Map & map screen:** `world_map_lines.c` (ARM in IWRAM) writes
  per-scanline affine parameters across all 160 lines while streaming four
  512×512 chunks at a time. `R` opens the flat chart (`map_screen_markers.c`),
  scaling each visited area's own World Map coordinates directly onto the chart.
- **Random battles & overworld steps:** `encounter_rules.s` selects one zone per
  7 terrain types on scene load. Every 10 metatiles outside towns restores PP
  and ticks poison.
- **Tolbi minigames:** Standalone modes `MODE_DICE`
  ([`lucky_dice.c`](lucky_dice.c)) and `MODE_SLOTS`
  ([`lucky_wheels.c`](lucky_wheels.c)).

## File map

| File(s)                                                                                                                                                                                                              | Role                                                                                                                                                                                                                                                                                                                                                                                                                                             |
| -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| `field.c`, `field_internal.h`                                                                                                                                                                                        | Core field object: `field_decompress.c`, `field_actors.c`, `field_actor_motion.c`, `field_actor_camera.c`, `field_player_control.c`, `field_map_grid.c`, `field_terrain.c`, `field_tile_animation.c`, `field_sprite_animation.c`, `field_sprite_draw.c`, `field_view.c`, `field_world_map.c`, `field_sprite_viewer.c`                                                                                                                            |
| `field_mode.c`, `field_mode_internal.h`                                                                                                                                                                              | Field mode object: `field_mode_run.c`, `field_mode_walking.c`, `field_mode_cues.c`, `field_mode_actors.c`, `field_mode_targets.c`, `field_mode_encounter.c`, `field_mode_psynergy.c`, `field_mode_items.c`, `field_mode_item_display.c`, `field_mode_treasure_spots.c`, `field_mode_speakers.c`, `field_mode_palette_fade.c`, `field_mode_screen_transition.c`, `field_mode_ground_mask.c`, `field_mode_palette_editor.c`, `field_mode_tables.c` |
| `script_commands.c`, `script_commands_*.c`                                                                                                                                                                           | Blocking/non-blocking C script commands and all TBS field Psynergy implementations                                                                                                                                                                                                                                                                                                                                                               |
| `actor_script.c`, `actor_script_operands.c`, `movement_scripts.c`, `facing.c`                                                                                                                                        | `SC_*` bytecode interpreter, stock movement scripts, and 5-direction facing tables                                                                                                                                                                                                                                                                                                                                                               |
| `actor_update_arm.c`, `world_map_lines.c`, `map_grid_convert.s`, `picture_decode.s`                                                                                                                                  | Hot ARM/IWRAM routines for actor ticks, World Map scanlines, and map/sprite decoding                                                                                                                                                                                                                                                                                                                                                             |
| `scenes.s`, `map_grid_data.c`, `encounter_rules.s`, `encounter_zones.c`, `world_map_encounter_rules.c`, `music_rules.s`, `area_name_rules.s`, `restart_rules.s`, `battle_background_rules.c`, `map_screen_markers.c` | `ScenesWork` (201 scenes), `MapsWork`, and rule tables                                                                                                                                                                                                                                                                                                                                                                                           |
| `lucky_dice.c`, `lucky_wheels.c`, `stubs.s`, `mode_stubs.s`, `lucky_*_stubs.s`                                                                                                                                       | Tolbi minigames and module stub tables                                                                                                                                                                                                                                                                                                                                                                                                           |
