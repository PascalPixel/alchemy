# ⚓️ Golden Sun: The Lost Age

Every scene, battle, sprite, song, and line of Golden Sun: The Lost Age is here
to read, study, and rebuild from source.

![The Golden Sun: The Lost Age title opening dropping through clouds onto Venus Lighthouse as a gull crosses the valley, revealing The Lost Age and fading through white into the full logo](https://alchemy.pascalpixel.com/tla/story/title.gif)

This is the 2002 sequel, following Felix's party from Venus Lighthouse and
Idejima across the seas of Weyard to Mars Lighthouse. All six retail editions
(`tla-ja`, `tla-en`, `tla-de`, `tla-es`, `tla-fr`, and `tla-it`) compile
byte-for-byte from this tree, covering 325 scenes, 660 battle formations, and
every line of dialogue.

The Lost Age doubles the cartridge to 16 MB and scales up nearly every system.
It adds an eight-member party, 29 summons with software-rendered 3D models, the
Lemurian Ship, Sunshine's Forge, and Super Lucky Dice. Underneath all that new
content, it runs on the exact same engine architecture as The Broken Seal, so
the guides below follow the same seven divisions and point out everything the
sequel changed.

## Two ideas to meet first

Just like the first game, two design choices explain how the whole cartridge
holds together:

1. **Cold-start modes:** Field scenes, battles, and Contigo's three minigames
   never share a heap. Each mode starts clean from scratch and hands its exit or
   outcome back to the main routine.
2. **One blocking tick function (`sySynch`):** Foreground C calls `sySynch(1)`
   in a loop while per-tick callbacks move actors and riding platforms, scroll
   maps, and type dialogue behind the scenes.

Start with **[Engine & Runtime](../../docs/tla/engine.md)** if you are new to
the engine, jump to
**[How The Lost Age Evolved from The Broken Seal](../../docs/tla/sequel.md)** if
you already know the first game, or open **[Debug Mode](../../docs/tla/debug.md)**
to explore Camelot's built-in developer toolkit, boot shortcuts, and source
layout.

## Guide by division

1. **[Engine & Runtime](../../docs/tla/engine.md):** Power-on, five gameplay
   modes, caller-stack ticks, 24 event slots, compressed scene overlays, and
   atomic 12 KB flash saving.
2. **[RPG Data & Rules](../../docs/tla/rpg-data.md):** Expanded item, ability,
   enemy, class, Djinn, and multi-element summon tables, item-unlocked classes,
   eight-member party rules, and 4,096 game flags.
3. **[World, Scenes & Maps](../../docs/tla/world.md):** Walking and height
   collision, carrier-rider actors, 12 new field Psynergies, four-grid maps, the
   Lemurian Ship, and Contigo's minigames.
4. **[Battle & Effects](../../docs/tla/battle.md):** 660 formations,
   eight-member Switch and reserve swap-in, multi-action enemy AI, concurrent
   hit playback, and 2D plus software-rasterized 3D battle effects.
5. **[Dialogue, Menus & Shops](../../docs/tla/ui.md):** Animated windows,
   context-Huffman text compression, paginated eight-member field menus, General
   Stores, and Sunshine's Forge.
6. **[Graphics & Sound](../../docs/tla/assets.md):** GBA indexed palettes,
   5-direction sprites, palette-swapped monsters, shared tilesets, 3D summon
   textures, sequel music tracks, jingle ducking, and the upgraded audio mixer.
7. **[Debug Mode](../../docs/tla/debug.md):** Camelot's built-in retail debug
   menus, boot shortcuts, and test rooms, plus a reference map of where each
   data type lives in the source tree.

## Looking something up

- **[How The Lost Age Evolved from The Broken Seal](../../docs/tla/sequel.md):**
  Side-by-side architecture diff, source proof that TLA forked from Japanese
  TBS, TBS leftovers activated in TLA, and compiler differences.
- **[Codebase Map](src/README.md):** How to find the code behind any line of
  dialogue, a folder-by-folder map of `games/tla/src/`, the 15-module ROM
  layout, and naming conventions.
- **[Places](https://alchemy.pascalpixel.com/tla/places):** Every town, room,
  and dungeon in story order with rendered maps and recorded events.
- **[Glossary](../../docs/tla/glossary.md):** Plain definitions of Golden Sun,
  SGL, studio, and GBA terms.

## Build and cartridge at a glance

```sh
make tla-en          # or tla-ja, tla-de, tla-es, tla-fr, tla-it
make compare-tla-en  # build and verify against rom.sha1
```

A 16 MB ROM split into 15 resident modules, with 325 scenes across 114 overlays
and 97 areas, 660 formations, 72 named Djinn, 29 summons, and about 3,400
editable PNGs.
