# Scene Overlays (`games/tla/src/scene/`)

Compressed scene overlays script every town, dungeon, cutscene, and menu-like
field screen in Golden Sun: The Lost Age.

Each C file here compiles with `-Os` into a compressed overlay. Together, these
109 gameplay overlays and the 5 debug overlays in
[`../debug/`](../debug/README.md) cover all 325 scenes of the game. Open any
file such as [`daila.c`](daila.c) to read its NPCs, exits, interaction cues, and
cutscenes directly in C.

Next up is the 7-stub entry table (including TLA's new `scPrepareMap` hook),
real exit, cue, and door script examples, and notes on auto-clearing temp flags,
shared puzzle code, and UI overlays. For conceptual context, see
[World, Scenes & Maps](../../../../docs/tla/world.md).

## The 7-stub entry table (`entry.s`)

![Felix climbs the steps to Daila's Sanctum door, fading out of Daila and loading the Sanctum overlay](https://alchemy.pascalpixel.com/tla/guides/front/sanctum-door.gif)

Every overlay links [`entry.s`](entry.s) (or a custom table under `entry/`) to
expose **7 fixed-order stubs**, adding `scPrepareMap` over TBS's 6:

1. **`scInit`:** Setup before fade-in, such as restoring ice pillars or
   positioning story NPCs.
2. **`scGetEntrances`:** Spawn coordinates, facing, and camera bounds. Paired
   doorways share one number across scenes in `include/scene_exits.h`: exit `a`
   of one scene enters entrance `b` of the other, and exit `b` leads back to
   `a`.
3. **`scGetExits`:** Conditional `(exitId → scene, entrance)` rows, with
   `EXIT_FLAG_NONE` (`-1`) as an unconditional fallback.
4. **`scGetActorPlacements`:** Placed NPC and object table (`actor IDs 8+`).
   Skipped conditional rows keep their IDs so numbering never shifts.
5. **`scGetCues`:** Top-down first-match interaction table (`CUE_TALK`,
   `CUE_STEP`, `CUE_EXAMINE`, `PSYNERGY_ON_ACTOR`, `CUE_EXIT`, and similar
   triggers).
6. **`scGetExitRegions`:** Map-edge exit checks.
7. **`scPrepareMap` _(new in TLA)_:** Runs **right after** map load and before
   camera setup (never on the World Map) to mutate loaded metatiles or palettes
   from story flags. For example, Daila clears Parch-dried puddles here, and
   Alhafra recolors four palette entries once Briggs is caught.

Globals use `BSS_DATA` in C in ROM order (only [`title_bss.s`](title_bss.s) uses
assembly for halfword alignment). Import tables generate from
[`../system/overlay/imports.inc`](../system/overlay/imports.inc).

## Real TLA cue, exit, and script examples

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

## Auto-clearing temp flags, `shared/` helpers, and UI overlays

![Frost cast on a puddle in Daila creates an ice pillar backed by a scene temp flag; entering a house and returning resets the puddle](https://alchemy.pascalpixel.com/tla/guides/scene/log-state.gif)

- **Temp flags:** Two 256-flag ranges reset automatically. **Scene temp flags**
  wipe on every scene entry, so Daila's Frost pillar melts when you step indoors
  and return. **Area temp flags** wipe only on leaving the area, so a Scooped
  spot stays dug until you step out to the World Map. Battles wipe neither.
- **UI overlays:** [`title.c`](title.c) runs the Title Screen,
  [`clear.c`](clear.c) (`SceneIdClear`) handles the File Screen plus TBS Clear
  Data link and password import, and [`lobby.c`](lobby.c) runs the Battle Arena
  lobby and track selector. Credits and epilogue scenes also live here.
- **Shared puzzle code (`shared/`):** These helpers compile into each overlay
  that includes them. Single-function `.h` files cover `cracked_tile_fall.h`,
  `pillar_place.h`, `pound_sink_target.h`, `dust.h`, `leader_slide_on_ice.h`,
  `scene_freeze_puddle_into_pillar.h`, and the Mars Lighthouse `beam_*.h` and
  `flame_*.h` helpers over `FLAME_HIT_STATE`. Shared `.c` files cover
  `slide_on_ice_from_edge.c`, `leader_knock_back.c`, `world_map_objects.c`,
  `field_effect_duration_scripts.c`, and `scene_entrances_default.c`. Overlays
  placing a shared table after graphics define its `..._SECTION` macro as
  `LATE_DATA`.
- **Multi-scene overlays and rooms maps:** One overlay often drives multiple
  scenes (for example, [`suhalla_gate.c`](suhalla_gate.c) covers 3 scenes and
  Daila drives 2 maps). `champa_rooms.c` also hosts distant islet houses via
  entrances 8–9, using entrance camera bounds to keep neighboring rooms out of
  view.
