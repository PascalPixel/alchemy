# The Alchemy Project

Welcome, fellow Adept — this is the guide to how Golden Sun: The Broken Seal and
The Lost Age work from the inside out. Every function, cutscene, sprite, map,
song, and line of dialogue has been reconstructed into readable C, assembly, and
editable assets that compile byte-for-byte into the original retail ROMs.

Both games are remarkable pieces of GBA engineering, and everything here is
separated cleanly by cartridge so every symbol, map, and file path matches the
game you are exploring. Pick a game to begin:

## ☀️ [Golden Sun: The Broken Seal](tbs/README.md)

The 2001 original (8 MB ROM, 6 languages: `ja`, `en`, `de`, `es`, `fr`, `it`).
Start here if you are new to the engine — its smaller scale makes the core
architecture easiest to see.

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

The 2002 sequel (16 MB ROM, 6 languages). Scales the same engine up to an
8-member roster, 325 scenes, 29 summons with software-rendered 3D models, the
Lemurian Ship, Sunshine's Forge, and Super Lucky Dice.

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

Only Nintendo's GBA SDK libraries — the flash save library and MusicPlayer2000
(`m4a`) sound driver — live in [`games/common/`](common/README.md)
([SDK notes](common/sdk/README.md)); all of Camelot's own code lives inside each
game's directory. Underneath, both cartridges rest on two simple ideas: a
cold-start mode switcher (`gmMainRoutineRun`) that wipes RAM clean between
field, battle, and minigames, and a single blocking tick function (`sySynch`)
that lets cutscenes, menus, and spells read top to bottom as plain C.
