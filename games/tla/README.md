# The Lost Age

![The Lost Age title screen: the logo fades in from white over the valley and lighthouse](https://alchemy.pascalpixel.com/tla/story/title.gif)

Golden Sun: The Lost Age (2002) is reconstructed in full across all six retail
editions (`tla-ja` through `tla-it`): **16 MB ROM**, **15 resident modules**,
**325 scenes** across **114 overlays** and **97 areas**, **660 enemy
formations**, **29 summons**, and **~3,400 editable PNGs**.

It builds directly on [The Broken Seal](../tbs/README.md)'s engine, expanding it
with an 8-member party (4 active + 4 reserve), the sailing/flying Lemurian Ship,
13 multi-element summons with IWRAM 3D software-rasterized models, 12 new field
Psynergies, Sunshine's forge, and Super Lucky Dice.

## Start with two core ideas

Once two architectural patterns click, the entire codebase opens up:

1. **[The main routine](../../docs/tla/system.md#the-main-routine):** A single
   top-level loop (`gmMainRoutineRun`) runs one complete gameplay mode at a time
   — field mode, battle mode, Lucky Dice, Lucky Wheels, or Super Lucky Dice —
   wiping the heap and event list completely between modes.
2. **[Waiting and events](../../docs/tla/system.md#waiting-and-events):** There
   is no inverted top-level frame loop. The tick loop lives inside a blocking
   function, `sySynch(n)`, which runs `n` game ticks (invoking up to 24
   registered per-tick `EVENT` callbacks each tick) and returns to the next line
   of C.

## Divisions

- **[The system library](../../docs/tla/system.md)** — Boot, `gmMainRoutineRun`,
  `sySynch()`, 24-slot events, `RamHeapSlots`, 114 overlays,
  [12 KB saving](../../docs/tla/system.md#saving), [sound](src/sound/README.md),
  [graphics](src/graphics/README.md),
  [the Game Pak](src/system/README.md#tla-game-pak-notes), and
  [debug scenes](src/debug/README.md).
- **[The field engine](../../docs/tla/field.md)** — Towns, dungeons, the
  Lemurian Ship & World Map, cues, scripts, actors & carrier riders, 4-grid
  maps, 12 new field Psynergies, and
  [Contigo's three minigames](src/field/README.md).
- **[The battle engine](../../docs/tla/battle.md)** — 660 formations, 8-member
  Switch & reserve rules, multi-action enemy AI, concurrent battle effects with
  3D summon models, and [game logic](src/game/README.md).
- **[The menu engine](../../docs/tla/interface.md)** — 12-window UI engine,
  context-Huffman messages, paginated 8-member field menus, Pause menu, shops,
  General Stores, sanctums, inns, and Sunshine's forge.

## Reference and browsing

- **[How the two games relate](../../docs/tla/sequel.md)** — Side-by-side
  comparison of engine differences plus what the compiled code reveals about how
  _The Lost Age_ branched from the Japanese _Broken Seal_.
- **[Places](https://alchemy.pascalpixel.com/tla/places)** — Every town and
  dungeon in story order, with maps and script recordings.
- **[Glossary](../../docs/tla/glossary.md)** — Concise definitions of every
  engine and game term.
- **[Build it yourself](../README.md#build-it-yourself)** — Build and verify any
  edition locally (e.g. `make compare-tla-en`).
