# ⚓️ Golden Sun: The Lost Age

![The Title Screen of Golden Sun: The Lost Age with the Lemurian Ship at sea](https://alchemy.pascalpixel.com/tla/story/title.gif)

Golden Sun: The Lost Age (2002) is reconstructed byte-for-byte across all six
retail editions (`tla-ja`, `tla-en`, `tla-de`, `tla-es`, `tla-fr`, `tla-it`).

## Two ideas to meet first

The Lost Age doubles the cartridge to 16 MB and scales up almost every system —
an 8-member party, 325 scenes, 29 summons with software-rasterized 3D polygon
models, the Lemurian Ship, Sunshine's Forge, and Super Lucky Dice — on top of
the exact same two core engine ideas:

1. **Cold-start modes (`gmMainRoutineRun`):** Field scenes, battles, and
   Contigo's three minigames never share a heap. Each mode starts clean and
   returns its exit or outcome to the main routine.
2. **One blocking tick function (`sySynch`):** Foreground C calls `sySynch(1)`
   in a loop while up to 24 registered callbacks (`EVENT`) drive actors, moving
   carriers, camera scrolling, and dialogue windows behind the scenes.

Start with **[Engine & Runtime](../../docs/tla/engine.md)**, jump to
**[How The Lost Age Evolved from The Broken Seal](../../docs/tla/sequel.md)** if
you already know the first game, or open
**[Debugging & Modding](../../docs/tla/modding.md)** to make your first edit.

## Guide by division

1. **[Engine & Runtime](../../docs/tla/engine.md)** — Boot, 5 gameplay modes
   (adding Super Lucky Dice), caller-stack `sySynch()`, 24-slot swapped-pass
   events, `RamHeapSlots`, 114 `-Os` 7-stub overlays, and 12 KB copy-on-write
   flash saving.
2. **[RPG Data & Rules](../../docs/tla/rpg-data.md)** — Expanded
   item/ability/enemy/class/Djinn/summon tables (16-bit ability IDs, 13
   multi-element summons, item-class series), unified `UNIT` recalculation,
   8-member roster, and `system_flags.c`.
3. **[World, Scenes & Maps](../../docs/tla/world.md)** — `fdModeRun` (step/push
   before battle), carrier-rider physics, 12 new field Psynergies, 4-grid
   metatiles, movement-mode scripts, the Lemurian Ship, and Contigo's minigames.
4. **[Battle & Effects](../../docs/tla/battle.md)** — 660 formations, 8-member
   Switch and reserve swap-in, two-phase & multi-action enemy AI, build → stage
   → resolve actions, the concurrent playback queue, and 2D + IWRAM 3D polygon
   battle effects.
5. **[Dialogue, Menus & Shops](../../docs/tla/ui.md)** — 12 windows in all 6
   editions, `mnWindowSystemUpdateBattle`, context-Huffman decoding, paginated
   8-member menus with QoL shortcuts, General Stores, and Sunshine's Forge.
6. **[Graphics & Sound](../../docs/tla/assets.md)** — GBA indexed color, 716
   sprite rows, 105 monster strips, 126 tileset folders, 82 battle backgrounds,
   3D summon textures, plus `sySoundPlay` (`700+` BGM, heard-track flags,
   4-player SFX fallback), party-/ship-aware battle music, and the
   528-sample/frame mixer.
7. **[Debugging & Modding](../../docs/tla/modding.md)** — Practical recipes for
   editing items, forge recipes, dialogue, sprites, maps, scenes, and music,
   plus `DebugMode` shortcuts, four hidden boot starts, and five test overlays.

## Looking something up

- **[How The Lost Age Evolved from The Broken Seal](../../docs/tla/sequel.md)**
  — Side-by-side architecture diff, source proof that TLA forked from Japanese
  TBS, TBS leftovers activated in TLA, and codegen differences.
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

16 MB ROM · 15 fixed-address resident modules · 325 scenes across 114 `-Os`
overlays and 97 areas · 660 formations · 72 named Djinn · 29 summons · 3,422
editable PNGs.
