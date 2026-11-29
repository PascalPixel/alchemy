# ⚓️ Golden Sun: The Lost Age

![The Golden Sun: The Lost Age title logo fades in from white over the valley and Venus Lighthouse](https://alchemy.pascalpixel.com/tla/story/title.gif)

From Venus Lighthouse and Idejima across the seas of Weyard to Mars Lighthouse,
every scene, battle, sprite, and line of Golden Sun: The Lost Age (2002) is here
to read and rebuild. All six retail editions (`tla-ja`, `tla-en`, `tla-de`,
`tla-es`, `tla-fr`, `tla-it`) compile byte-for-byte from this tree.

## Two ideas to meet first

The Lost Age doubles the cartridge to 16 MB and scales up almost every system —
an 8-member party, 325 scenes, 29 summons with software-rendered 3D models, the
Lemurian Ship, Sunshine's Forge, and Super Lucky Dice — on top of the exact same
two engine ideas:

1. **Cold-start modes:** Field scenes, battles, and Contigo's three minigames
   never share a heap. Each mode starts clean and hands its exit or outcome back
   to the main routine.
2. **One blocking tick function (`sySynch`):** Foreground C calls `sySynch(1)`
   in a loop while per-tick callbacks move actors and riding platforms, scroll
   maps, and type dialogue behind the scenes.

Start with **[Engine & Runtime](../../docs/tla/engine.md)**, jump to
**[How The Lost Age Evolved from The Broken Seal](../../docs/tla/sequel.md)** if
you already know the first game, or open
**[Debugging & Modding](../../docs/tla/modding.md)** to make your first edit.

## Guide by division

1. **[Engine & Runtime](../../docs/tla/engine.md)** — Power-on, five gameplay
   modes, caller-stack ticks, 24 event slots, compressed scene overlays, and
   atomic 12 KB flash saving.
2. **[RPG Data & Rules](../../docs/tla/rpg-data.md)** — Expanded item, ability,
   enemy, class, Djinn, and multi-element summon tables, item-unlocked classes,
   8-member party rules, and 4,096 game flags.
3. **[World, Scenes & Maps](../../docs/tla/world.md)** — Walking and height
   collision, carrier-rider actors, 12 new field Psynergies, 4-grid maps, the
   Lemurian Ship, and Contigo's minigames.
4. **[Battle & Effects](../../docs/tla/battle.md)** — 660 formations, 8-member
   Switch and reserve swap-in, multi-action enemy AI, concurrent hit playback,
   and 2D + software-rasterized 3D battle effects.
5. **[Dialogue, Menus & Shops](../../docs/tla/ui.md)** — Animated windows,
   context-Huffman text compression, paginated 8-member field menus, General
   Stores, and Sunshine's Forge.
6. **[Graphics & Sound](../../docs/tla/assets.md)** — GBA indexed palettes,
   5-direction sprites, palette-swapped monsters, shared tilesets, 3D summon
   textures, sequel music tracks, jingle ducking, and the upgraded audio mixer.
7. **[Debugging & Modding](../../docs/tla/modding.md)** — Step-by-step recipes
   for editing items, forge recipes, dialogue, sprites, maps, scenes, and music,
   plus the hidden debug menus, boot shortcuts, and test rooms.

## Looking something up

- **[How The Lost Age Evolved from The Broken Seal](../../docs/tla/sequel.md)**
  — Side-by-side architecture diff, source proof that TLA forked from Japanese
  TBS, TBS leftovers activated in TLA, and compiler differences.
- **[Codebase Map](src/README.md)** — How to find the code behind any line of
  dialogue, folder-by-folder map of `games/tla/src/`, 15-module ROM layout, and
  naming conventions.
- **[Places](https://alchemy.pascalpixel.com/tla/places)** — Every town, room,
  and dungeon in story order with rendered maps and events.
- **[Glossary](../../docs/tla/glossary.md)** — Compact definitions of Golden
  Sun, SGL, 2000-era studio, and GBA terms.

## Build & cartridge at a glance

```sh
make tla-en          # or tla-ja, tla-de, tla-es, tla-fr, tla-it
make compare-tla-en  # build and verify against rom.sha1
```

16 MB ROM · 15 resident modules · 325 scenes across 114 overlays and 97 areas ·
660 formations · 72 named Djinn · 29 summons · ~3,400 editable PNGs.
