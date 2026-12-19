# Scene Overlays (`games/tbs/src/scene/`)

This page is a guide to the `games/tbs/src/scene/` folder of the Alchemy
project. Every town, dungeon, cutscene, and menu screen in Golden Sun: The
Broken Seal gets its local logic from a compressed scene overlay in it.

Each C file here compiles into a standalone overlay that unpacks on demand when
the party walks through a door or changes area. Together, the 93 gameplay
overlays in this folder and the 3 debug overlays in
[`../debug/`](../debug/README.md) cover all 201 scenes in the game. Any file,
such as [`vale.c`](vale.c), gives a town's NPCs, triggers, and cutscenes in one
continuous reading.

Look up each end of a door in its own region under
[`include/scene/exits/`](../../include/scene/exits/). For example,
[`vale.c`](vale.c) uses [Vale](../../include/scene/exits/vale.h),
[the Sanctum](../../include/scene/exits/sanctum.h) and
[Sol Sanctum](../../include/scene/exits/sol_sanctum.h).
[`scene_exits.h`](../../include/scene_exits.h) holds the default entrance
and the entrances shared by the title, file menu and other overlays.

The sections below describe the six-stub entry table every overlay shares, give
cue and door script examples from the source, explain how temporary flags reset
between areas, and trace how Clear Data passwords are encoded. Conceptual
context is given in [World, Scenes & Maps](../../../../docs/tbs/world.md).

## The 6-stub entry table (`entry.s`)

![Isaac climbs the steps to Vale's Sanctum door, fading out of Vale and loading the Sanctum overlay](https://alchemy.pascalpixel.com/guides/front/sanctum-door.gif)

Every overlay links [`entry.s`](entry.s) at its start, exposing 6 fixed-order C
functions queried by the field engine. An overlay can return different tables
dynamically by story flag when needed, as Vale does when choosing among three
cue tables:

1. `scInit`: Custom setup before fade-in, such as restoring pushed pillars,
   hiding story NPCs, or redirecting scenes.
2. `scGetEntrances`: Spawn coordinates, facing, and camera bounds (isolating
   interiors on rooms maps).
3. `scGetExits`: Conditional `(exitId → scene, entrance)` rows.
4. `scGetActorPlacements`: Placed NPC and object rows (`actor IDs 8+`). Skipped
   rows keep their indices so IDs never shift.
5. `scGetCues`: Top-down first-match interaction table (`CUE_TALK`, `CUE_STEP`,
   `CUE_EXAMINE`, `PSYNERGY_ON_ACTOR`, and more).
6. `scGetExitRegions`: Map-edge exit checks.

## Cue, exit, and script examples

Cues match top to bottom ("active until flag is set", or `CONDITION_ALWAYS`).
Examine cues always match so opened chests report `"but the chest was empty."`:

```c
/* Vault's mayor: setting the welcome flag lets a second talk fall through */
{ CUE_TALK, ACTOR_MAYOR, FLAG_VAULT_REVISIT_ISAAC_WELCOMED_BACK, SCRIPT_REF(scLogRoomsBWelcomeIsaacBack) },
{ CUE_TALK, ACTOR_MAYOR, CONDITION_ALWAYS, SCRIPT_REF(scLogRoomsBWarnOfThievesRevenge) },
```

```c
/* Exit row and door script in vale.c */
SCENE_EXIT(VALE_TO_COTTAGE_ROOMS_A_NORTH, CottageRoomsA, COTTAGE_ROOMS_A_VALE_NORTH),

static void scValeEnterJennasGrandparentsHouse(void)
{
    slSoundPlay(SE_DOOR_OPEN);
    fdMapGridAnimateMetatiles(ValeGrandparentsDoorOpens, 49, 69);
    fdActorWalkTo(ACTOR_PARTY_LEADER, 326, 1126);
    slImportScriptSetExitRequest(VALE_TO_COTTAGE_ROOMS_A_NORTH);
}
```

## Auto-clearing temp flags, shared helpers, and non-place scenes

![In Kolima Forest, Isaac rolls a log into the river, returns from a battle to find it still there, then leaves and re-enters to find it reset on the bank](https://alchemy.pascalpixel.com/guides/scene/log-state.gif)

- **Temp flags:** Each scene `#define`s local names at the top of its `.c` file
  for the 256 scene-temp flags (cleared on every scene load) and 256 area-temp
  flags (cleared when entering a different area). Battles clear neither range.
- **Shared overlay code (`shared/`):** Because only one overlay resides in EWRAM
  at a time, helpers in `shared/` are `#include`d into each overlay that uses
  them.
- **Rooms maps and multi-scene overlays:** Same-style interiors share one rooms
  map (`cottage_rooms_a.c`, `log_rooms_b.c`) separated by camera bounds. Related
  dungeons share one overlay (`crossbone_isle.c`), and different story phases
  can pair two overlays with one map.
- **Non-place scenes:** [`title.c`](title.c), [`file_screen.c`](file_screen.c),
  and [`battle_arena.c`](battle_arena.c) are ordinary overlays in `ScenesWork`.

### Clear Data passwords (`file_screen.c`)

To carry a cleared TBS save into _The Lost Age_ without a link cable,
`file_screen.c` packs save data into three tiers. **Bronze** stores levels,
Djinn, 1 byte of story flags, and a Psynergy-item bitmask. **Silver** adds base
stats. **Gold** drops the separate Psynergy-item bitmask in favour of all 15
inventory slots per character, stack quantities, and coins. Every tier is
encoded in five steps:

1. Append a **CRC-16** over the payload bytes.
2. XOR every preceding byte with the final byte so changing any single character
   avalanches the whole payload.
3. Split the bitstream into **6-bit symbols**.
4. Insert a checksum symbol (sum of the previous 9 symbols) after every 9
   symbols, and add each symbol's position offset.
5. Map symbols onto an alphabet that omits look-alikes (`I`, `l`, `1`, `O`, `o`,
   and `0`). Japanese editions use hiragana instead.
