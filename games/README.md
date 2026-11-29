# The Alchemy Project

Welcome, fellow Adept, to the guide to how Golden Sun: The Broken Seal and
Golden Sun: The Lost Age work from the inside out.

Alchemy is a complete
[matching decompilation](../docs/tbs/glossary.md#matching-decompilation) of both
Game Boy Advance cartridges. Every C function, cutscene script, sprite, tileset,
song, and line of dialogue has been reconstructed into clean, editable files
that compile byte-for-byte into the original retail ROMs across all six
languages they shipped in: Japanese, English, German, Spanish, French, and
Italian.

This lets you explore how Camelot built two of the most ambitious games on the
Game Boy Advance, make mods directly from readable source, and preserve both
cartridges in a form anyone can study and build on.

These pages are the companion guide to the codebase. They explain both games
from the moment the console powers on through walking around towns, fighting
battles, casting Psynergy, opening shops, and even playing Lucky Wheels. They
are fascinating games with distinctive engineering, and everything here is
separated cleanly by cartridge so every symbol, map, and file path matches the
game you are exploring.

## How this site is organized

There are three ways to wander through Alchemy, depending on what you feel like
doing:

- **Guides:** Seven division guides per game that explain how the engine works
  in plain English, illustrated with live recordings of the game and links into
  the real C source.
- **Places:** A story-ordered tour of every town, interior room, and dungeon in
  both games, complete with rendered maps and recorded events.
- **Codebase and reference:** A folder-by-folder map of the source tree, a
  cross-linked C reference generated straight from the source comments, a
  glossary for unfamiliar GBA and engine terms, and a catalog of unused content
  left on the retail cartridge.

## ☀️ [Golden Sun: The Broken Seal](tbs/README.md)

The 2001 original (8 MB ROM, six languages). Start here if you are new to the
engine. Its smaller scale makes Camelot's core design easiest to see, and every
idea you learn here carries straight into the sequel.

- **Guides:** [Engine & Runtime](../docs/tbs/engine.md) ·
  [RPG Data & Rules](../docs/tbs/rpg-data.md) ·
  [World, Scenes & Maps](../docs/tbs/world.md) ·
  [Battle & Effects](../docs/tbs/battle.md) ·
  [Dialogue, Menus & Shops](../docs/tbs/ui.md) ·
  [Graphics & Sound](../docs/tbs/assets.md) ·
  [Debugging & Modding](../docs/tbs/modding.md)
- **Explore:** [Codebase Map](tbs/src/README.md) ·
  [Places](https://alchemy.pascalpixel.com/tbs/places) ·
  [Unused](https://alchemy.pascalpixel.com/tbs/unused) ·
  [Glossary](../docs/tbs/glossary.md)

## ⚓️ [Golden Sun: The Lost Age](tla/README.md)

The 2002 sequel (16 MB ROM, six languages). It scales the exact same engine up
to an eight-member party, 325 scenes, 29 summons with software-rendered 3D
models, the Lemurian Ship, Sunshine's Forge, and Super Lucky Dice.

- **Guides:** [Engine & Runtime](../docs/tla/engine.md) ·
  [RPG Data & Rules](../docs/tla/rpg-data.md) ·
  [World, Scenes & Maps](../docs/tla/world.md) ·
  [Battle & Effects](../docs/tla/battle.md) ·
  [Dialogue, Menus & Shops](../docs/tla/ui.md) ·
  [Graphics & Sound](../docs/tla/assets.md) ·
  [Debugging & Modding](../docs/tla/modding.md)
- **Explore:**
  [How The Lost Age Evolved from The Broken Seal](../docs/tla/sequel.md) ·
  [Codebase Map](tla/src/README.md) ·
  [Places](https://alchemy.pascalpixel.com/tla/places) ·
  [Glossary](../docs/tla/glossary.md)

## Shared across both cartridges

Only Nintendo's GBA SDK libraries live in [`games/common/`](common/README.md):
the flash save library and the MusicPlayer2000 (`m4a`) sound driver
([SDK notes](common/sdk/README.md)). All of Camelot's own code stays inside each
game's directory.

Underneath, both cartridges rest on two clean ideas. A cold-start mode switcher
(`gmMainRoutineRun`) wipes RAM clean between field scenes, battles, and
minigames so modes never tangle with each other. And a single blocking tick
function (`sySynch`) lets cutscenes, menus, and spells read top to bottom as
straightforward C while animations keep running behind the scenes.

## Build it yourself

Three commands give you all twelve retail ROMs built from source and verified
against their original checksums:

```bash
git clone --recurse-submodules https://github.com/PascalPixel/alchemy
cd alchemy
make
```

See the [repository README](../README.md#build) for the quick prerequisite
packages on macOS, Linux, and Windows.
