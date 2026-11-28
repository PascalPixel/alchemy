# The Alchemy Project

The Alchemy Project is a matching decompilation of both Game Boy Advance Golden
Sun games — every function, table, cutscene, sprite, map, sound sample, and
dialogue catalog reconstructed into readable C, assembly, and editable assets
that rebuild the original retail cartridges byte-for-byte.

Everything in this documentation is divided cleanly by game so code symbols,
file links, maps, and numbers always match the cartridge you are exploring. Pick
a game to begin:

## ☀️ [Golden Sun: The Broken Seal](tbs/README.md)

The 2001 original (8 MB ROM, 6 retail languages): 14 resident modules, 201
scenes across 96 compressed overlays, 380 enemy formations, 28 Djinn, 16
summons, and 2,103 editable PNGs.

- **Start here:** [Engine & Runtime](../docs/tbs/engine.md) ·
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

The 2002 sequel (16 MB ROM, 6 retail languages): 15 resident modules, 325 scenes
across 114 compressed overlays, an 8-member roster, 660 formations, 72 named
Djinn, 29 summons (with an IWRAM 3D polygon rasterizer), the Lemurian Ship,
Sunshine's Forge, and 3,422 editable PNGs.

- **Start here:** [Engine & Runtime](../docs/tla/engine.md) ·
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

Both games share common C headers, build templates, and Nintendo's GBA SDK flash
and MusicPlayer2000 (`m4a`) sound libraries under
[`games/common/`](common/README.md) ([SDK notes](common/sdk/README.md)). Every
subsystem uses the same core engine architecture: a coarse mode switcher
(`gmMainRoutineRun`), a single blocking tick function (`sySynch`),
priority-ordered per-tick callbacks (`EVENT`), and compressed per-scene overlays
unpacked into EWRAM on demand.
