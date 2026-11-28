# Field code

This folder contains The Broken Seal's field mode (`fdModeRun`), actors and
bytecode actor scripts, movement and height collision, field Psynergy, the
perspective World Map, random encounters, and Tolbi's Lucky Dice and Lucky
Wheels minigames. For the high-level architecture, see
[Field](../../../../docs/tbs/field.md).

## The field mode serves requests

![In Vault, Isaac walks up to a villager and talks to him; the two face each other and the villager welcomes him](https://alchemy.pascalpixel.com/guides/field/talk-walk.gif)

`fdModeRun` (`field_mode_run.c`) initializes a scene in strict order (load map,
pick encounter zones, clear 64 actors, query scene overlay tables, place
party/NPCs/chests, run `scInit`, fade in) and then runs its walking loop: call
`sySynch(1)`, inspect the leader's position, and dispatch the highest-priority
pending request.

### The field's events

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
ensures Isaac never trails a tick behind the camera.

### The twelve requests

Field requests in `FieldStateWork` are set by `SC_PLAYER` (buttons), `fdModeRun`
(steps/pushes/exits/encounters), or returning scripts/menus, and serviced in
strict priority order:

1. Exit
2. Engine/scene override (e.g., poison fainting)
3. Random battle _(in TBS, before step and push)_
4. Step cue on the current metatile
5. Push into a ledge, ladder, or door (after consecutive blocked ticks)
6. `A` button (resolves to talk, examine, or field menu)
7. Field menu (`Select` or `A` facing nothing)
8. Talk to nearest actor roughly in front
9. Examine metatile ahead
10. Field Psynergy
11. Field item
12. Pause menu (`Start`)

## Actors, movement, and World Map

![The World Map south of Vale separated into its two tilted affine layers and sprite layer](https://alchemy.pascalpixel.com/guides/field/world-map-layers-3d.gif)

- **Actors & actor scripts:** `ActorsWork` holds 64 active slots mapped from 66
  scene actor IDs (`0–7` for the eight characters, `8–65` for placements). Most
  NPCs select one of 7 stock movement scripts (`MovementTypeWanderScript`, etc.)
  in `movement_scripts.c`; targeting opcodes operate on the actor's watched
  actor. See [`../scene/vault.c`](../scene/vault.c) for a short custom script
  (the boy running around Vault's well).
- **Height collision & wall sliding:** Every tick `SC_PLAYER` probes terrain
  height ahead and to either side. Isaac steps up at most **8 px** and down at
  most **12 px**; if straight ahead is blocked, angled probes let him slide
  smoothly along walls.
- **World Map & map screen:** `world_map_lines.c` (ARM in IWRAM) computes
  per-scanline affine transforms for all 160 lines, streaming compressed 512×512
  chunks 4 at a time. Pressing `R` opens the flat map screen
  (`map_screen_markers.c`), scaling each visited area's World Map coordinates
  onto the chart.
- **Random battles:** `encounter_rules.s` picks one zone for each of 7 terrain
  types when a scene loads. Every 10 metatiles outside towns also restores PP
  and ticks poison.
- **Lucky Dice & Lucky Wheels:** Tolbi's two minigames are standalone modes
  (`MODE_DICE` and `MODE_SLOTS`) in [`lucky_dice.c`](lucky_dice.c) and
  [`lucky_wheels.c`](lucky_wheels.c).

## File map

| File(s)                                                                                                                                                                                                              | Role                                                                                                                                                                                                                                                                                                                                                                                                                                                      |
| -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | --------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `field.c`, `field_internal.h`                                                                                                                                                                                        | Core field object including `field_decompress.c`, `field_actors.c`, `field_actor_motion.c`, `field_actor_camera.c`, `field_player_control.c`, `field_map_grid.c`, `field_terrain.c`, `field_tile_animation.c`, `field_sprite_animation.c`, `field_sprite_draw.c`, `field_view.c`, `field_world_map.c`, `field_sprite_viewer.c`                                                                                                                            |
| `field_mode.c`, `field_mode_internal.h`                                                                                                                                                                              | Field mode object including `field_mode_run.c`, `field_mode_walking.c`, `field_mode_cues.c`, `field_mode_actors.c`, `field_mode_targets.c`, `field_mode_encounter.c`, `field_mode_psynergy.c`, `field_mode_items.c`, `field_mode_item_display.c`, `field_mode_treasure_spots.c`, `field_mode_speakers.c`, `field_mode_palette_fade.c`, `field_mode_screen_transition.c`, `field_mode_ground_mask.c`, `field_mode_palette_editor.c`, `field_mode_tables.c` |
| `script_commands.c`, `script_commands_*.c`                                                                                                                                                                           | Blocking/non-blocking C script commands and all TBS field Psynergy implementations                                                                                                                                                                                                                                                                                                                                                                        |
| `actor_script.c`, `actor_script_operands.c`, `movement_scripts.c`, `facing.c`                                                                                                                                        | `SC_*` bytecode interpreter, stock movement scripts, and 5-direction facing tables                                                                                                                                                                                                                                                                                                                                                                        |
| `actor_update_arm.c`, `world_map_lines.c`, `map_grid_convert.s`, `picture_decode.s`                                                                                                                                  | Hot ARM/IWRAM routines for actor ticks, World Map scanlines, and map/sprite decoding                                                                                                                                                                                                                                                                                                                                                                      |
| `scenes.s`, `map_grid_data.c`, `encounter_rules.s`, `encounter_zones.c`, `world_map_encounter_rules.c`, `music_rules.s`, `area_name_rules.s`, `restart_rules.s`, `battle_background_rules.c`, `map_screen_markers.c` | `ScenesWork` (201 scenes), `MapsWork`, and rule tables                                                                                                                                                                                                                                                                                                                                                                                                    |
| `lucky_dice.c`, `lucky_wheels.c`, `stubs.s`, `mode_stubs.s`, `lucky_*_stubs.s`                                                                                                                                       | Tolbi minigames and module stub tables                                                                                                                                                                                                                                                                                                                                                                                                                    |
