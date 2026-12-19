# The Alchemy Project

The Alchemy project is a study of Golden Sun (2001) and Golden Sun: The Lost Age
(2002) for the Game Boy Advance, written from their reconstructed source code.
The source is a clean-room reconstruction, made with LLMs from the retail
cartridges alone, for study and preservation.

Camelot's original source code was never released. Camelot Software Planning
built two connected role-playing games with hand-crafted techniques on a 16.8
MHz handheld with no 3D graphics chip. In the
[reconstruction](../docs/tbs/glossary.md#matching-decompilation), every C
function, cutscene script, sprite, tileset, song, and line of dialogue is a
readable source file, and each of the twelve retail editions (Japanese, English,
German, Spanish, French, and Italian) is verified byte for byte against its
cartridge.

These pages document that source. Every page explains the games from facts in
the code, not from playtesting, and illustrates towns, cutscenes, battles, and
abilities with recordings taken from the games.

## How these pages are organised

The documentation has three parts:

- **Guides:** Seven division guides per game that explain how the game works in
  plain English, illustrated with recordings of the game and links into the C
  source.
- **Places:** An account, in story order, of every town, interior room, and
  dungeon in both games, with rendered maps and recorded events.
- **Codebase and reference:** A folder-by-folder map of the source tree, a
  cross-linked C reference generated directly from the source comments, and a
  glossary of GBA and engine terms.

## ☀️ [Golden Sun: The Broken Seal](tbs/README.md)

The 2001 original (8 MB ROM, six languages). It is the better starting point for
a reader new to the code. Its smaller scale makes Camelot's core design easiest
to see, and every idea in it carries over into the sequel.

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

The 2002 sequel (16 MB ROM, six languages). It scales the same code up to an
eight-member party, 325 scenes, 29 summons with software-rendered 3D models, the
Lemurian Ship, Sunshine's Forge, and Super Lucky Dice.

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

The [shared code](common/README.md) includes the [SDK libraries](common/sdk/README.md),
low-level engine routines and rules the two games use identically. Both games
pack a Djinni into the same list entry, for example, while each keeps the menu
state that places it on screen.

Both cartridges rest on two ideas. A cold-start engine switcher
(`gmMainRoutineRun`) clears RAM between field scenes, battles, and minigames, so
that the engines never interfere with one another. A single blocking tick
function (`slSynch`) lets cutscenes, menus, and spells read top to bottom as
sequential C while animations continue to run.

## Verifying the source

Building the source checks it: each of the twelve editions must come out
identical to its original cartridge, compared by checksum. The
[contributing guide](../CONTRIBUTING.md#building) has the steps for macOS,
Linux, and Windows.
