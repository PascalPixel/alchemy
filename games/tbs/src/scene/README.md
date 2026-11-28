# Scene Overlays (`games/tbs/src/scene/`)

Code reference for The Broken Seal's 96 compressed scene overlays covering all
201 scenes (93 gameplay overlays here plus 3 debug overlays in
[`../debug/`](../debug/README.md)). Open any file (such as [`vale.c`](vale.c))
to inspect its tables and cutscenes; for conceptual background, see
[World, Scenes & Maps](../../../../docs/tbs/world.md).

## The 6-stub entry table (`entry.s`)

![Isaac climbs the steps to Vale's Sanctum door, fading out of Vale and loading the Sanctum overlay](https://alchemy.pascalpixel.com/guides/front/sanctum-door.gif)

Every overlay links [`entry.s`](entry.s) at its start, exposing 6 fixed-order C
functions queried by the field engine (returning different tables dynamically by
story flag when needed, as Vale does across three cue tables):

1. `scInit` — Custom setup before fade-in (restoring pushed pillars, hiding
   story NPCs, or redirecting scenes).
2. `scGetEntrances` — Spawn coordinates, facing, and camera bounds (isolating
   interiors on rooms maps).
3. `scGetExits` — Conditional `(exitId → scene, entrance)` rows.
4. `scGetActorPlacements` — Placed NPC/object rows (`actor IDs 8+`; skipped rows
   keep their indices so IDs never shift).
5. `scGetCues` — Top-down first-match interaction table (`CUE_TALK`, `CUE_STEP`,
   `CUE_EXAMINE`, `PSYNERGY_ON_ACTOR`, etc.).
6. `scGetExitRegions` — Map-edge exit checks.

## Cue, exit, and script examples

Cues match top to bottom ("active until flag is set", or `CONDITION_ALWAYS`;
examine cues always match so opened chests report `"but the chest was empty."`):

```c
/* Vault's mayor: setting the welcome flag lets a second talk fall through */
{ CUE_TALK, ACTOR_MAYOR, FLAG_VAULT_REVISIT_ISAAC_WELCOMED_BACK, SCRIPT_REF(scLogRoomsBWelcomeIsaacBack) },
{ CUE_TALK, ACTOR_MAYOR, CONDITION_ALWAYS, SCRIPT_REF(scLogRoomsBWarnOfThievesRevenge) },
```

```c
/* Exit row and door script in vale.c */
SCENE_EXIT(VALE_TO_COTTAGE_ROOMS_A_NORTH, CottageRoomsA, COTTAGE_ROOMS_A_FROM_VALE_NORTH),

static void scValeEnterJennasGrandparentsHouse(void)
{
    sySoundPlay(SE_DOOR_OPEN);
    fdMapGridAnimateMetatiles(ValeGrandparentsDoorOpens, 49, 69);
    fdActorWalkTo(ACTOR_PARTY_LEADER, 326, 1126);
    syImportScriptSetExitRequest(VALE_TO_COTTAGE_ROOMS_A_NORTH);
}
```

## Auto-clearing temp flags, shared helpers, and non-place scenes

![In Kolima Forest, Isaac rolls a log into the river, returns from a battle to find it still there, then leaves and re-enters to find it reset on the bank](https://alchemy.pascalpixel.com/guides/scene/log-state.gif)

- **Temp flags:** Each scene `#define`s local names at the top of its `.c` file
  for the 256 scene-temp flags (cleared every scene load) and 256 area-temp
  flags (cleared when entering a different area; battles clear neither).
- **Shared overlay code (`shared/`):** Because only one overlay resides in EWRAM
  at a time, helpers in `shared/` are `#include`d into each overlay that uses
  them.
- **Rooms maps & multi-scene overlays:** Same-style interiors share one rooms
  map (`cottage_rooms_a.c`, `log_rooms_b.c`) separated by camera bounds; related
  dungeons share one overlay (`crossbone_isle.c`); different story phases can
  pair two overlays with one map.
- **Non-place scenes:** [`title.c`](title.c), [`file_screen.c`](file_screen.c),
  and [`battle_arena.c`](battle_arena.c) are ordinary overlays in `ScenesWork`.
- **Clear Data passwords (`file_screen.c`):** Generates **Bronze** (levels,
  Djinn, 1 byte of story flags, Psynergy items), **Silver** (+ base stats), and
  **Gold** (full inventories & coins) transfer strings for _The Lost Age_.
  Appends a CRC-16, XORs prior bytes with the final byte, splits into 6-bit
  symbols with a 9-symbol checksum and position offset, and omits look-alikes
  (`I`, `l`, `1`, `O`, `o`, `0`; Japanese uses hiragana).
