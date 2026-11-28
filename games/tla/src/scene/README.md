# Scenes

Each `.c` file in this directory builds (with `-Os`) into a compressed **scene
overlay** covering one or more places (**114 overlays** across **325 scenes** in
The Lost Age, including the 5 debug overlays in
[`../debug/`](../debug/README.md)). Open any file (such as [`daila.c`](daila.c))
to find its data tables and C scripts.

## TLA overlay structure (7-stub entry table)

![Felix climbs the steps to Daila's Sanctum door, fading out of Daila and loading the Sanctum overlay](https://alchemy.pascalpixel.com/tla/guides/front/sanctum-door.gif)

Every overlay links [`entry.s`](entry.s) (or a custom table under `entry/` if
its entry functions have custom names), exposing **7 fixed-order stubs** —
adding `scPrepareMap` over _The Broken Seal_'s 6:

1. `scInit` — Setup before fade-in (restoring ice pillars, positioning story
   NPCs, etc.).
2. `scGetEntrances` — Spawn coordinates, facing, and camera bounds (paired
   exits/entrances share doorway names in `include/scene_exits.h`).
3. `scGetExits` — Conditional `(exitId → scene, entrance)` rows, adding
   `EXIT_FLAG_NONE` (`-1`) as an unconditional fallback.
4. `scGetActorPlacements` — Placed NPC/object table (`actor IDs 8+`).
5. `scGetCues` — Top-down first-match interaction table (`CUE_TALK`, `CUE_STEP`,
   `CUE_EXAMINE`, `PSYNERGY_ON_ACTOR`, `CUE_EXIT`, etc.).
6. `scGetExitRegions` — Map-edge exit checks.
7. `scPrepareMap` _(new in TLA)_ — Runs right after map load and before camera
   setup (never on the World Map). Used to mutate loaded metatiles or palettes
   from story flags (e.g., Daila clearing Parch-dried puddles or Alhafra
   recoloring tiles once Briggs is caught).

Globals are declared in C via `BSS_DATA` in ROM order (only
[`title_bss.s`](title_bss.s) uses assembly because its globals start on a
halfword boundary). Import tables are generated at build time from
[`../system/overlay/imports.inc`](../system/overlay/imports.inc).

## Real TLA examples

![Frost cast on a puddle in Daila creates an ice pillar backed by a scene temp flag; entering a house and returning resets the puddle](https://alchemy.pascalpixel.com/tla/guides/scene/log-state.gif)

**Conditional exit chain with `EXIT_FLAG_NONE`** (`lemurian_ship.c`):

```c
SCENE_EXIT_UNLESS(LEMURIAN_SHIP_CABINS_TO_LEMURIAN_SHIP_MAIN_DECK, LemurianShipMainDeck, LEMURIAN_SHIP_MAIN_DECK_FROM_LEMURIAN_SHIP_CABINS, FLAG_LEMURIA_REACHED),
SCENE_EXIT_UNLESS(LEMURIAN_SHIP_CABINS_TO_LEMURIAN_SHIP_MAIN_DECK, LemuriaDock, LEMURIA_DOCK_FROM_LEMURIAN_SHIP_CABINS, FLAG_SHIP_AT_ATTEKA_INLET),
SCENE_EXIT_UNLESS(LEMURIAN_SHIP_CABINS_TO_LEMURIAN_SHIP_MAIN_DECK, AttekaInlet, ATTEKA_INLET_FROM_WORLD_MAP_WEST, EXIT_FLAG_NONE),
```

**Top-down cue rows** (`madra_drawbridge.c` — guard asks about Osenia until
`FLAG_OSENIA_PASSAGE_GRANTED` is set, then falls through to a single message):

```c
{CUE_TALK, ACTOR_EAST_GUARD, FLAG_OSENIA_PASSAGE_GRANTED,
 SCRIPT_REF(scMadraDrawbridgeAskGoingToOsenia)},
{CUE_TALK, ACTOR_EAST_GUARD, CONDITION_ALWAYS,
 MSGNO(MsgMadraMikasallaVillage)},
```

**Door script** (`daila.c` — reads `RamHeapSlots->fieldState`, walks the leader,
sets exit request):

```c
void scDailaEnterDoor(void)
{
    FIELD_STATE *state = RamHeapSlots->fieldState;

    fdScriptStart();
    fdScriptEndLastingPsynergy(0);
    fdActorSetSpeed(MainRoutineStateWork.leaderActorId, 0.5);
    fdActorSetSpritePriority(MainRoutineStateWork.leaderActorId, 2);
    fdActorGetById(MainRoutineStateWork.leaderActorId)->motionFlags = 0;
    sySoundPlay(SE_MAP_EXIT);
    fdActorSetAnimationById(MainRoutineStateWork.leaderActorId, ANIM_WALK);
    fdActorCenterAndWalk(MainRoutineStateWork.leaderActorId, 2, -6);
    fdScriptWait(10);
    syImportScriptSetExitRequest(state->stepCue);
    fdScriptFinishScreenTransition();
    fdScriptWaitTransitionTicks();
    fdScriptEnd();
}
```

## Non-place scenes, `shared/` helpers, and rooms maps

- **UI overlays:** [`title.c`](title.c) (Title Screen), [`clear.c`](clear.c)
  (`SceneIdClear` — File Screen plus TBS Clear Data link/password import),
  [`lobby.c`](lobby.c) (Battle Arena lobby & track selector), plus the credits
  and epilogue scenes.
- **Shared puzzle code (`shared/`):** Because only one overlay is loaded in
  EWRAM at a time, reusable puzzle mechanics are compiled into each overlay that
  includes them — as single-function `.h` files (cracked Jupiter Lighthouse
  floors `cracked_tile_fall.h`, pillars `pillar_place.h`/`pound_sink_target.h`,
  `dust.h`, `leader_slide_on_ice.h`, `scene_freeze_puddle_into_pillar.h`, Mars
  Lighthouse flame throwers `beam_*.h`/`flame_*.h` over `FLAME_HIT_STATE`) and
  larger `.c` files (`slide_on_ice_from_edge.c`, `leader_knock_back.c`,
  `world_map_objects.c`, `field_effect_duration_scripts.c`,
  `scene_entrances_default.c`). Overlays placing a shared table after graphics
  define its `..._SECTION` macro as `LATE_DATA`.
- **Multi-scene overlays & rooms maps:** One overlay often serves multiple
  scenes (e.g., [`suhalla_gate.c`](suhalla_gate.c) covers 3 scenes; Daila drives
  2 maps), and rooms maps can host distant interiors (`champa_rooms.c` also
  holds islet houses via entrances 8–9).
