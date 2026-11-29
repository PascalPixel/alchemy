# Field Engine (`games/tla/src/field/`)

`fdModeRun` drives every non-battle scene in The Lost Age, adding carrier-rider
physics, step-before-battle request order, 12 new field Psynergies, the Lemurian
Ship, and Super Lucky Dice. For the conceptual model, see
[World, Scenes & Maps](../../../../docs/tla/world.md).

## Event priorities and the twelve requests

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
(#4)** take priority over **random battles (#5)**:

1. Exit
2. Engine/scene override (poison collapse, rope or tightrope entry)
3. Step cue on the current metatile
4. Push into a ledge, ladder, or door (after >12 blocked ticks)
5. Random battle
6. `A` button (resolves to talk, examine, or field menu)
7. Field menu (`Select` or `A` facing nothing)
8. Talk to nearest actor roughly in front
9. Examine metatile ahead
10. Field Psynergy
11. Field item
12. Pause menu (`Start`)

## Actors, movement modes, and World Map

![The World Map outside Daila separated into its tilted affine layers and sprite layer](https://alchemy.pascalpixel.com/tla/guides/field/world-map-layers-3d.gif)

- **80 actor IDs across 64 `ActorsWork` slots:** Party members, NPCs, chests,
  water splashes, Sand grains, and the camera target share one actor table;
  after a wild field Djinni battle, `fdDjinnRestoreActorAfterBattle` restores
  its capture script.
- **Movement modes (`fdActorStartMovementModeScript`):** Dedicated leader
  control scripts switch between walking (`SC_PLAYER`), ropes and tightropes,
  Sand burrowing, Hover, World Map walking, and sailing or flying the Lemurian
  Ship; NPCs select from 11 stock behaviors.
- **Motion, probing, and terrain:** Actors ease acceleration/braking, probe 8 px
  ahead and sideways (`±22.5°`, `±45°`, `±67.5°`) to slide along walls, step up
  ≤ 8 px and down ≤ 12 px, trigger ledge/ladder pushes after >12 blocked ticks,
  and match talk targets within 32 px (roughly in front past 11 px). Terrain
  shapes drop TBS's two axis bends, duplicate sample tables with X/Y swapped,
  and add two 3-way step shapes.
- **World Map & ship (`world_map_lines.c`):** Holding `L` pulls the perspective
  camera back slightly; `R` opens the flag-driven world chart (`L`/`R` cycles
  markers, `Select` zooms out). Sailing reads sea encounter tables while flying
  disables random battles.

## Twelve new field Psynergies (`field_psynergy_*.c`)

Target lookup checks scene cues in strict priority: faced metatile (or underfoot
for Teleport) → nearest reachable actor → any anywhere-matching row. All 12 new
casts share `FIELD_EFFECT_STATE` (`include/field/field_psynergy_state.h`): Lash,
Pound, Tremor, Scoop, Cyclone, Parch, Sand (sand ground only), Burst, Grind,
Hover, Teleport, and Blaze.

- **Lash** links ropes across chasms and can launch cutscenes once tied:

![Lash cast at the rope at the Shrine of the Sea God ties it to the far post](https://alchemy.pascalpixel.com/tla/guides/field/lash.gif)

- **Pound** drives protruding pillars flush with the terrain:

![Pound cast on a pillar on the Dehkan Plateau drives it into the ground](https://alchemy.pascalpixel.com/tla/guides/field/pound.gif)

- **Cyclone** clears overgrowth to reveal hidden switches or stairs:

![Cyclone cast on a patch of grass at the Kandorean Temple blows it away](https://alchemy.pascalpixel.com/tla/guides/field/cyclone.gif)

## Contigo's three minigames

![Super Lucky Dice in Contigo: four dice thrown for a Pair, followed by the Hi-Lo Double Up game](https://alchemy.pascalpixel.com/tla/guides/overworld/super-lucky-dice.gif)

Lucky Dice (`fdLuckyDiceRun`), Lucky Wheels (`fdLuckyWheelsRun`), and the new
Super Lucky Dice (`MODE_SUPER_DICE` / `fdSuperLuckyDiceRun` in `dice_game.c`)
run as standalone modes via `gmMainRoutineRun`, saving and restoring BG palettes
14–15 around the minigame.

## File map

| File(s)                                                                                                           | Role                                                                                                    |
| ----------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------- |
| `field.c`, `field_internal.h`, `field_*.c`                                                                        | Core field object (decompression, sprites, actors, player control, map grid, World Map, terrain, view)  |
| `field_mode.c`, `field_mode_*.c`                                                                                  | `fdModeRun`, setup, walking, requests, cues, encounters, item displays/Reveal, transitions, fades       |
| `script_commands.c`, `script_commands_*.c`                                                                        | Stock behaviors, ropes/tightropes/vines (`script_commands_ropes.c`), and elemental Psynergy dispatch    |
| `field_psynergy.c`, `field_psynergy_*.c`                                                                          | TLA's 12 new field Psynergies over `FIELD_EFFECT_STATE`                                                 |
| `actor_*.c`, `field_effect_*.c`, `map_*.c`, `facing.c`                                                            | Actor/particle helpers (small helpers like `map_metatile_get.c` are also `#include`d into overlays)     |
| `scenes.s`, `map_resources.s`, `map_grid_data.c`, `scene_items.s`, `encounter_*.{s,c}`, `*_rules.{s,c}`           | `ScenesWork` (325 scenes), `MapsWork` (332 rows), per-scene treasure items, and area/music/return rules |
| `world_map_lines.c`, `grid_outline.c`, `map_grid_convert.s`, `draw_map.s`, `lucky_*.c`, `dice_game.c`, `*stubs.s` | ARM/IWRAM routines, Contigo's three minigames, and module stub tables                                   |
