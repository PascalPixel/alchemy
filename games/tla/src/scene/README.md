# Scene Overlays (`games/tla/src/scene/`)

Code reference for The Lost Age's 114 `-Os` compressed scene overlays covering
all 325 scenes (109 gameplay overlays here plus 5 debug overlays in
[`../debug/`](../debug/README.md)). Open any file (such as [`daila.c`](daila.c))
to inspect its tables and cutscenes; for conceptual background, see
[World, Scenes & Maps](../../../../docs/tla/world.md).

## The 7-stub entry table (`entry.s`)

![Felix climbs the steps to Daila's Sanctum door, fading out of Daila and loading the Sanctum overlay](https://alchemy.pascalpixel.com/tla/guides/front/sanctum-door.gif)

Every overlay links [`entry.s`](entry.s) (or a custom table under `entry/`)
exposing **7 fixed-order stubs** — adding `scPrepareMap` over TBS's 6:

1. `scInit` — Setup before fade-in (restoring ice pillars, positioning story
   NPCs, etc.).
2. `scGetEntrances` — Spawn coordinates, facing, and camera bounds (shared
   doorway names in `include/scene_exits.h`).
3. `scGetExits` — Conditional `(exitId → scene, entrance)` rows, with
   `EXIT_FLAG_NONE` (`-1`) as unconditional fallback.
4. `scGetActorPlacements` — Placed NPC/object table (`actor IDs 8+`).
5. `scGetCues` — Top-down first-match interaction table (`CUE_TALK`, `CUE_STEP`,
   `CUE_EXAMINE`, `PSYNERGY_ON_ACTOR`, `CUE_EXIT`, etc.).
6. `scGetExitRegions` — Map-edge exit checks.
7. `scPrepareMap` _(new in TLA)_ — Runs right after map load and before camera
   setup (never on the World Map) to mutate loaded metatiles or palettes from
   story flags (e.g., Daila clearing Parch-dried puddles or Alhafra recoloring
   tiles once Briggs is caught).

Globals use `BSS_DATA` in C in ROM order (only [`title_bss.s`](title_bss.s) uses
assembly for halfword alignment). Import tables generate from
[`../system/overlay/imports.inc`](../system/overlay/imports.inc).

## Real TLA examples

![Frost cast on a puddle in Daila creates an ice pillar backed by a scene temp flag; entering a house and returning resets the puddle](https://alchemy.pascalpixel.com/tla/guides/scene/log-state.gif)

**Conditional exit chain with `EXIT_FLAG_NONE`** (`lemurian_ship.c`):

```c
SCENE_EXIT_UNLESS(LEMURIAN_SHIP_CABINS_TO_LEMURIAN_SHIP_MAIN_DECK, LemurianShipMainDeck, LEMURIAN_SHIP_MAIN_DECK_FROM_LEMURIAN_SHIP_CABINS, FLAG_LEMURIA_REACHED),
SCENE_EXIT_UNLESS(LEMURIAN_SHIP_CABINS_TO_LEMURIAN_SHIP_MAIN_DECK, LemuriaDock, LEMURIA_DOCK_FROM_LEMURIAN_SHIP_CABINS, FLAG_SHIP_AT_ATTEKA_INLET),
SCENE_EXIT_UNLESS(LEMURIAN_SHIP_CABINS_TO_LEMURIAN_SHIP_MAIN_DECK, AttekaInlet, ATTEKA_INLET_FROM_WORLD_MAP_WEST, EXIT_FLAG_NONE),
```

**Top-down cue rows** (`madra_drawbridge.c`):

```c
{CUE_TALK, ACTOR_EAST_GUARD, FLAG_OSENIA_PASSAGE_GRANTED,
 SCRIPT_REF(scMadraDrawbridgeAskGoingToOsenia)},
{CUE_TALK, ACTOR_EAST_GUARD, CONDITION_ALWAYS,
 MSGNO(MsgMadraMikasallaVillage)},
```

**Door script** (`daila.c`, reading `RamHeapSlots->fieldState`):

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

## UI overlays, `shared/` puzzle helpers, and rooms maps

- **UI overlays:** [`title.c`](title.c) (Title Screen), [`clear.c`](clear.c)
  (`SceneIdClear` — File Screen plus TBS Clear Data link/password import),
  [`lobby.c`](lobby.c) (Battle Arena lobby & track selector), plus credits and
  epilogue scenes.
- **Shared puzzle code (`shared/`):** Compiled into each overlay that includes
  it — single-function `.h` files (`cracked_tile_fall.h`, `pillar_place.h`,
  `pound_sink_target.h`, `dust.h`, `leader_slide_on_ice.h`,
  `scene_freeze_puddle_into_pillar.h`, Mars Lighthouse `beam_*.h`/`flame_*.h`
  over `FLAME_HIT_STATE`) and `.c` files (`slide_on_ice_from_edge.c`,
  `leader_knock_back.c`, `world_map_objects.c`,
  `field_effect_duration_scripts.c`, `scene_entrances_default.c`). Overlays
  placing a shared table after graphics define its `..._SECTION` macro as
  `LATE_DATA`.
- **Multi-scene overlays & rooms maps:** One overlay often drives multiple
  scenes (e.g., [`suhalla_gate.c`](suhalla_gate.c) covers 3 scenes; Daila drives
  2 maps), and `champa_rooms.c` also hosts distant islet houses via entrances
  8–9.
