# The Alchemy Project

The complete reconstructed source code of Golden Sun and Golden Sun: The Lost
Age, two Game Boy Advance RPGs rebuilt into readable C and editable assets that
compile byte-for-byte into all twelve original retail cartridges.

In 2001 and 2002, Camelot Software Planning pushed Nintendo's 16.8 MHz handheld
to its limit with two connected fantasy role-playing games about young Adepts
wielding elemental magic called Psynergy. When a game ships on a cartridge, its
original source code is gone, leaving only raw machine code. Through a
[matching decompilation](../docs/tbs/glossary.md#matching-decompilation), every
C function, cutscene script, sprite, tileset, song, and line of dialogue in both
games has been reconstructed by hand into clean, editable files that rebuild
every retail ROM across all six languages: Japanese, English, German, Spanish,
French, and Italian.

That opens up both games to everyone. Curious players can see how towns,
swinging battle cameras, and towering summons actually work under the hood.
Modders can edit readable C, PNGs, MIDIs, and dialogue tables instead of hex
bytes. And both classics are preserved in a form anyone can study and build on.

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
