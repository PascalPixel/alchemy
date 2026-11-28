# Scenes

Each `.c` file in this directory builds into a compressed **scene overlay**
covering one place or a group of related places (96 overlays across 201 scenes
in The Broken Seal, including the 3 debug overlays in
[`../debug/`](../debug/README.md)). Open any file (such as [`vale.c`](vale.c))
to find its data tables and C scripts.

## The entry table

![Isaac climbs the steps to Vale's Sanctum door, fading out of Vale and loading the Sanctum overlay](https://alchemy.pascalpixel.com/guides/front/sanctum-door.gif)

Every overlay links [`entry.s`](entry.s) at its start, exposing 6 fixed-order
stubs queried by the field engine:

1. `scInit` — Custom setup before fade-in (restoring pushed pillars, hiding
   story NPCs, or redirecting to another scene).
2. `scGetEntrances` — Spawn coordinates, facing, and camera bounds (used by
   rooms maps to isolate side-by-side interiors).
3. `scGetExits` — Conditional `(exitId → scene, entrance)` rows.
4. `scGetActorPlacements` — Placed NPC/object table (`actor IDs 8+`; skipped
   rows keep their IDs so numbering never shifts).
5. `scGetCues` — Top-down first-match interaction table (`CUE_TALK`, `CUE_STEP`,
   `CUE_EXAMINE`, `PSYNERGY_ON_ACTOR`, etc.).
6. `scGetExitRegions` — Map-edge exit checks.

Because each entry is a C function rather than a static table pointer, a scene
can return different tables depending on story flags (Vale chooses among three
cue tables as the story progresses).

## How a cue is chosen

![In Vault's mayor's house after Kalay, talking to the mayor once plays his welcome; talking again falls through to his warning](https://alchemy.pascalpixel.com/guides/map/talk-twice.gif)

The field scans the cue table top to bottom and runs the **first matching row**
(each flag condition means "active until this flag is set", or
`CONDITION_ALWAYS`). Vault's mayor needs no state variable — setting the welcome
flag lets the second talk fall through automatically:

```c
{ CUE_TALK, ACTOR_MAYOR, FLAG_VAULT_REVISIT_ISAAC_WELCOMED_BACK, SCRIPT_REF(scLogRoomsBWelcomeIsaacBack) },
{ CUE_TALK, ACTOR_MAYOR, CONDITION_ALWAYS, SCRIPT_REF(scLogRoomsBWarnOfThievesRevenge) },
```

_(Exception: examine cues match regardless of flag condition so opened chests
still report `"but the chest was empty."`)_

**Exit and door-script examples** (`vale.c`):

```c
SCENE_EXIT(VALE_TO_COTTAGE_ROOMS_A_NORTH, CottageRoomsA, COTTAGE_ROOMS_A_FROM_VALE_NORTH),
```

```c
static void scValeEnterJennasGrandparentsHouse(void)
{
    sySoundPlay(SE_DOOR_OPEN);
    fdMapGridAnimateMetatiles(ValeGrandparentsDoorOpens, 49, 69);
    fdActorWalkTo(ACTOR_PARTY_LEADER, 326, 1126);
    syImportScriptSetExitRequest(VALE_TO_COTTAGE_ROOMS_A_NORTH);
}
```

## State that cleans itself up

![In Kolima Forest, Isaac rolls a log into the river, returns from a battle to find it still there, then leaves and re-enters to find it reset on the bank](https://alchemy.pascalpixel.com/guides/scene/log-state.gif)

Out of the 4,096 game flags, two 256-flag ranges clear automatically for
puzzles:

- **Scene temp flags** wipe every time the party enters a scene (e.g., Kolima
  Forest's rolled log).
- **Area temp flags** wipe only when entering a _different_
  [area](../../../../docs/tbs/glossary.md#scene-and-area) (e.g., Vale's pushed
  pillar survives entering houses and resets on exiting to the World Map).
- Battles wipe neither range; each scene `#define`s local names for the temp
  flags it uses at the top of its file.

## Non-place scenes and Clear Data passwords

The Title ([`title.c`](title.c)), File Screen
([`file_screen.c`](file_screen.c)), and Battle Arena
([`battle_arena.c`](battle_arena.c)) are ordinary scene overlays in
`ScenesWork`.

### Clear Data passwords

To transfer a cleared TBS party into _The Lost Age_ without a link cable,
`file_screen.c` generates three password sizes: **Bronze** (levels, Djinn, 1
byte of story flags, Psynergy items), **Silver** (adds base stats), and **Gold**
(replaces Psynergy items with full inventories and coins).

The encoder appends a **CRC-16**, XORs every preceding byte with the final byte
(avalanching single-bit edits), splits the bits into 6-bit symbols, inserts a
checksum symbol (sum of the previous 9) every 9 symbols, and adds each symbol's
position offset. International editions omit look-alikes (`I`, `l`, `1`, `O`,
`o`, `0`); Japanese uses hiragana.

## Shared overlay code and rooms maps

- **Code shared across overlays (`shared/`):** Because only one overlay is ever
  loaded in EWRAM, shared `.c` helpers in `shared/` are `#include`d and compiled
  into every overlay that uses them.
- **Rooms maps & multi-scene overlays:** Building interiors of one architectural
  style sit side-by-side on shared maps (`cottage_rooms_a.c`, `log_rooms_b.c`,
  etc.) separated by entrance camera bounds. Related areas share one overlay
  (e.g., `crossbone_isle.c`), and different story states can pair two overlays
  with one map (e.g., Vault before and after the thieves).
