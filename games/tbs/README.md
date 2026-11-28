# The Broken Seal

![The Broken Seal title screen: clouds and Mt. Aleph scroll past the sun and its lens flares as the logo settles in](https://alchemy.pascalpixel.com/story/title.gif)

Golden Sun: The Broken Seal (2001) is reconstructed in full across all six
retail editions (`tbs-ja` through `tbs-it`): **8 MB ROM**, **14 resident
modules**, **201 scenes** across **96 overlays** and **71 areas**, **380 enemy
formations**, and **~2,100 editable PNGs**.

## Start with two core ideas

Camelot built the GBA engine in a distinctive Saturn-era style. Once two ideas
click, the entire codebase opens up:

1. **[The main routine](../../docs/tbs/system.md#the-main-routine):** A single
   top-level loop (`gmMainRoutineRun`) runs one complete gameplay mode at a time
   — field mode, battle mode, Lucky Dice, or Lucky Wheels — wiping the heap and
   event list completely between modes.
2. **[Waiting and events](../../docs/tbs/system.md#waiting-and-events):** There
   is no inverted top-level frame loop. The tick loop lives inside a blocking
   function, `sySynch(n)`, which runs `n` game ticks (invoking up to 20
   registered per-tick `EVENT` callbacks each tick) and returns to the next line
   of C.

## Divisions

- **[The system library](../../docs/tbs/system.md)** — Boot, `gmMainRoutineRun`,
  `sySynch()`, events, memory pools, overlays,
  [saving](../../docs/tbs/system.md#saving), [sound](src/sound/README.md),
  [graphics](src/graphics/README.md),
  [the Game Pak](src/system/README.md#the-game-pak), and
  [debug scenes](src/debug/README.md).
- **[The field engine](../../docs/tbs/field.md)** — Towns, dungeons, the World
  Map, cues, scripts, actors, maps, field Psynergy, and
  [Lucky Dice and Lucky Wheels](src/field/README.md).
- **[The battle engine](../../docs/tbs/battle.md)** — Formations, turns, enemy
  AI, action staging/resolution, concurrent battle effects, and
  [the game logic](src/game/README.md) (units, items, Djinn, classes).
- **[The menu engine](../../docs/tbs/interface.md)** — Animated windows,
  Huffman-compressed messages, field menus, Pause menu, shops, sanctums, and
  inns.

## Reference and browsing

- **[Source guide](src/README.md)** — How to find any feature in
  `games/tbs/src/` starting from in-game text, plus the folder map.
- **[Places](https://alchemy.pascalpixel.com/tbs/places)** — Every town and
  dungeon in story order, with maps and script recordings.
- **[Unused](https://alchemy.pascalpixel.com/tbs/unused)** — Cut content
  preserved on the cartridge.
- **[Glossary](../../docs/tbs/glossary.md)** — Concise definitions of every
  engine and game term.
- **[Build it yourself](../README.md#build-it-yourself)** — Build and verify any
  edition locally (e.g. `make compare-tbs-en`).
