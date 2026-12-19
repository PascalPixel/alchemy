# Scene Overlays (`games/tla/src/scene/`)

This page is a guide to the `games/tla/src/scene/` folder of the Alchemy
project. Its compressed scene overlays script every town, dungeon, cutscene, and
menu-like field screen in Golden Sun: The Lost Age.

Each C file here compiles with `-Os` into a compressed overlay. Together, these
109 gameplay overlays and the 5 debug overlays in
[`../debug/`](../debug/README.md) cover all 325 scenes of the game. Any file,
such as [`daila.c`](daila.c), gives its NPCs, exits, interaction cues, and
cutscenes directly in C.

The sections below cover the 7-stub entry table (including TLA's new
`scPrepareMap` hook), real exit, cue, and door script examples, and notes on
auto-clearing temp flags, shared puzzle code, and UI overlays. Conceptual
context is given in [World, Scenes & Maps](../../../../docs/tla/world.md).

## The 7-stub entry table (`entry.s`)

![Felix climbs the steps to Daila's Sanctum door, fading out of Daila and loading the Sanctum overlay](https://alchemy.pascalpixel.com/tla/guides/front/sanctum-door.gif)

Every overlay links [`entry.s`](entry.s) (or a custom table under `entry/`) to
expose **7 fixed-order stubs**, adding `scPrepareMap` over TBS's 6:

1. **`scInit`:** Setup before fade-in, such as restoring ice pillars or
   positioning story NPCs.
2. **`scGetEntrances`:** Spawn coordinates, facing, and camera bounds. Each
   scene numbers its own doors. For example, door 7 in flooded Daila leads to
   entrance 1 in the Sanctum. Leaving through door 1 brings Felix back to
   entrance 7.
3. **`scGetExits`:** Conditional `(exitId → scene, entrance)` rows, with
   `EXIT_FLAG_NONE` (`-1`) as an unconditional fallback.
4. **`scGetActorPlacements`:** Placed NPC and object table (`actor IDs 8+`).
   Skipped conditional rows keep their IDs so numbering never shifts.
5. **`scGetCues`:** Top-down first-match interaction table (`CUE_TALK`,
   `CUE_STEP`, `CUE_EXAMINE`, `PSYNERGY_ON_ACTOR`, `CUE_EXIT`, and similar
   triggers).
6. **`scGetExitRegions`:** Map-edge exit checks.
7. **`scPrepareMap` _(new in TLA)_:** Runs **immediately after** map load and
   before camera setup (never on the World Map) to mutate loaded metatiles or
   palettes from story flags. For example, Daila clears Parch-dried puddles
   here, and Alhafra recolours four palette entries once Briggs is caught.

Globals use `BSS_DATA` in C in ROM order. Import tables generate from
[`../system/overlay/imports.inc`](../system/overlay/imports.inc).

## Finding a doorway

Look up both ends in the location headers under
[`include/scene/exits/`](../../include/scene/exits/). The village and Sanctum
numbers above both live in [`daila.h`](../../include/scene/exits/daila.h).
[`daila.c`](daila.c) also includes
[`world_map.h`](../../include/scene/exits/world_map.h) for the other end of
each road out of town. Keep both includes when editing those routes.
[`scene_exits.h`](../../include/scene_exits.h) covers the default entrance
and the title, file menu and credits screens.

## Real TLA cue, exit, and script examples

**Conditional exit chain with `EXIT_FLAG_NONE`** (`lemurian_ship.c`):

```c
SCENE_EXIT_UNLESS(LEMURIAN_SHIP_CABINS_LEMURIAN_SHIP_MAIN_DECK, LemurianShipMainDeck, LEMURIAN_SHIP_MAIN_DECK_LEMURIAN_SHIP_CABINS, FLAG_LEMURIA_REACHED),
SCENE_EXIT_UNLESS(LEMURIAN_SHIP_CABINS_LEMURIAN_SHIP_MAIN_DECK, LemuriaDock, LEMURIA_DOCK_LEMURIAN_SHIP_CABINS, FLAG_SHIP_AT_ATTEKA_INLET),
SCENE_EXIT_UNLESS(LEMURIAN_SHIP_CABINS_LEMURIAN_SHIP_MAIN_DECK, AttekaInlet, ATTEKA_INLET_WORLD_MAP_WEST, EXIT_FLAG_NONE),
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
    slSoundPlay(SE_MAP_EXIT);
    fdActorSetAnimationById(MainRoutineStateWork.leaderActorId, ANIM_WALK);
    fdActorCenterAndWalk(MainRoutineStateWork.leaderActorId, 2, -6);
    fdScriptWait(10);
    slImportScriptSetExitRequest(state->stepCue);
    fdScriptFinishScreenTransition();
    fdScriptWaitTransitionTicks();
    fdScriptEnd();
}
```

## Auto-clearing temp flags, `shared/` helpers, and UI overlays

![Frost cast on a puddle in Daila creates an ice pillar backed by a scene temp flag; entering a house and returning resets the puddle](https://alchemy.pascalpixel.com/tla/guides/scene/log-state.gif)

- **Temp flags:** Two 256-flag ranges reset automatically. **Scene temp flags**
  wipe on every scene entry, so Daila's Frost pillar melts when Felix steps
  indoors and returns. **Area temp flags** wipe only on leaving the area, so a
  Scooped spot stays dug until Felix steps out to the World Map. Battles wipe
  neither.
- **UI overlays:** [`title.c`](title.c) runs the Title Screen,
  [`clear.c`](clear.c) (`SceneIdClear`) handles the File Screen plus TBS Clear
  Data link and password import, and [`lobby.c`](lobby.c) runs the Battle Arena
  lobby and track selector. Credits and epilogue scenes are also kept here.
- **Shared puzzle code (`shared/`):** These helpers compile into each overlay
  that includes them. Shared `.c` helpers cover `cracked_tile_fall.c`,
  `pillar_place.c`, `pound_sink_target.c`, `dust.c`, `leader_slide_on_ice.c`,
  `scene_freeze_puddle_into_pillar.c`, `slide_on_ice_from_edge.c`,
  `leader_knock_back.c`, `world_map_objects.c`,
  `field_effect_duration_scripts.c`, `scene_entrances_default.c`, and the Mars
  Lighthouse `beam_*.c` and `flame_*.c` helpers over `FLAME_HIT_STATE`. Overlays
  placing a shared table after graphics define its `..._SECTION` macro as
  `LATE_DATA`.
- **Multi-scene overlays and rooms maps:** One overlay often drives multiple
  scenes (for example, [`suhalla_gate.c`](suhalla_gate.c) covers 3 scenes and
  Daila drives 2 maps). `champa_rooms.c` also hosts distant islet houses via
  entrances 8–9, using entrance camera bounds to keep neighbouring rooms out of
  view.
