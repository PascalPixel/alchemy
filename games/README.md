# The Alchemy Project

A clean matching decompilation of Golden Sun and Golden Sun: The Lost Age, built
using nothing but the retail ROMs and done entirely by LLMs for study and
preservation, with a companion wiki explaining both games from facts in the code
and live recordings.

Camelot's original source code was never released. In 2001 and 2002, Camelot
Software Planning built two connected Game Boy Advance RPGs using inventive
hand-crafted techniques on a 16.8 MHz handheld with no 3D graphics chip. Through
a [matching decompilation](../docs/tbs/glossary.md#matching-decompilation),
every C function, cutscene script, sprite, tileset, song, and line of dialogue
in both cartridges has been reconstructed into clean, readable source files that
compile back byte-for-byte into all twelve original retail releases across
Japanese, English, German, Spanish, French, and Italian.

These pages are the companion guide to that reconstructed source code. Instead
of guessing how the games behave from playtesting, every page explains them from
facts in the code and illustrates towns, cutscenes, battles, and abilities with
recordings captured straight from the games.

## How this site is organized

There are three ways to wander through Alchemy, depending on what you feel like
doing:

- **Guides:** Seven division guides per game that explain how the game works in
  plain English, illustrated with live recordings of the game and links into the
  real C source.
- **Places:** A story-ordered tour of every town, interior room, and dungeon in
  both games, complete with rendered maps and recorded events.
- **Codebase and reference:** A folder-by-folder map of the source tree, a
  cross-linked C reference generated straight from the source comments, and a
  glossary for unfamiliar GBA and engine terms.

## ☀️ [Golden Sun: The Broken Seal](tbs/README.md)

The 2001 original (8 MB ROM, six languages). Start here if you are new to the
code. Its smaller scale makes Camelot's core design easiest to see, and every
idea you learn here carries straight into the sequel.

- **Guides:** [The system library](../docs/tbs/engine.md) ·
  [RPG Data & Rules](../docs/tbs/rpg-data.md) ·
  [World, Scenes & Maps](../docs/tbs/world.md) ·
  [Battle & Effects](../docs/tbs/battle.md) ·
  [Dialogue, Menus & Shops](../docs/tbs/ui.md) ·
  [Graphics & Sound](../docs/tbs/assets.md) · [Debug Mode](../docs/tbs/debug.md)
- **Explore:** [Codebase Map](tbs/src/README.md) ·
  [Places](https://alchemy.pascalpixel.com/tbs/places) ·
  [Glossary](../docs/tbs/glossary.md)

## ⚓️ [Golden Sun: The Lost Age](tla/README.md)

The 2002 sequel (16 MB ROM, six languages). It scales the exact same code up to
an eight-member party, 325 scenes, 29 summons with software-rendered 3D models,
the Lemurian Ship, Sunshine's Forge, and Super Lucky Dice.

- **Guides:** [The system library](../docs/tla/engine.md) ·
  [RPG Data & Rules](../docs/tla/rpg-data.md) ·
  [World, Scenes & Maps](../docs/tla/world.md) ·
  [Battle & Effects](../docs/tla/battle.md) ·
  [Dialogue, Menus & Shops](../docs/tla/ui.md) ·
  [Graphics & Sound](../docs/tla/assets.md) · [Debug Mode](../docs/tla/debug.md)
- **Explore:**
  [How The Lost Age Evolved from The Broken Seal](../docs/tla/sequel.md) ·
  [Codebase Map](tla/src/README.md) ·
  [Places](https://alchemy.pascalpixel.com/tla/places) ·
  [Glossary](../docs/tla/glossary.md)

## Shared across both cartridges

Only reconstructed flash and MusicPlayer2000 (`m4a`) routines matching the
libraries linked into both cartridges live in
[`games/common/`](common/README.md) ([SDK notes](common/sdk/README.md)). All of
Camelot's own code stays inside each game's directory.

Underneath, both cartridges rest on two clean ideas. A cold-start engine
switcher (`gmMainRoutineRun`) wipes RAM clean between field scenes, battles, and
minigames so engines never tangle with each other. And a single blocking tick
function (`sySynch`) lets cutscenes, menus, and spells read top to bottom as
straightforward C while animations keep running behind the scenes.

## Build it yourself

Five commands give you all twelve retail ROMs built from source and verified
against their original checksums:

```bash
git clone https://github.com/PascalPixel/alchemy
git clone https://github.com/PascalPixel/alchemy-gcc
make -C alchemy-gcc install
cd alchemy
make
```

See the [repository README](../README.md#build) for the quick prerequisite
packages on macOS, Linux, and Windows.
