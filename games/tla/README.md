# ⚓️ Golden Sun: The Lost Age

Golden Sun: The Lost Age (2002) is reconstructed in full across all six retail
editions (`tla-ja`, `tla-en`, `tla-de`, `tla-es`, `tla-fr`, `tla-it`): a 16 MB
GBA ROM built from 15 fixed-address resident modules, 114 compressed scene
overlays across 325 scenes and 97 areas, an 8-member party, 660 enemy
formations, 72 named Djinn, 29 summons (with an IWRAM 3D software polygon
rasterizer), the Lemurian Ship, Sunshine's Forge, and 3,422 editable PNGs.

## Build

```sh
make tla-en          # or tla-ja, tla-de, tla-es, tla-fr, tla-it
make compare-tla-en  # build and verify against rom.sha1
```

## Guide by division

Read top-to-bottom for the full engine architecture, or jump straight to the
subsystem you care about:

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
   metatiles, movement-mode scripts, the Lemurian Ship, and Contigo's three
   minigames.
4. **[Battle & Effects](../../docs/tla/battle.md)** — 660 formations, 8-member
   Switch and reserve swap-in, multi-action enemy AI, build → stage → resolve
   actions, the concurrent playback queue, and 2D + IWRAM 3D polygon battle
   effects.
5. **[Dialogue, Menus & Shops](../../docs/tla/ui.md)** — 12 windows in all 6
   editions, `mnWindowSystemUpdateBattle`, context-Huffman decoding, paginated
   8-member menus with QoL shortcuts, General Stores, and Sunshine's Forge.
6. **[Graphics & Sound](../../docs/tla/assets.md)** — GBA indexed color, 716
   sprite rows, 105 monster strips, 126 tileset folders, 82 battle backgrounds,
   3D summon textures, plus `sySoundPlay` (`700+` BGM, heard-track flags, SFX
   player fallback), party-/ship-aware battle music, and the 528-sample/frame
   mixer.
7. **[Debugging & Modding](../../docs/tla/modding.md)** — Hands-on recipes for
   editing items, forge recipes, dialogue, sprites, maps, scenes, and music,
   plus `DebugMode`, four hidden boot starts, and Camelot's five test overlays.

## Reference & exploration

- **[How The Lost Age Evolved from The Broken Seal](../../docs/tla/sequel.md)**
  — Side-by-side architecture diff, source proof that TLA forked from Japanese
  TBS, TBS leftovers activated in TLA, and codegen differences.
- **[Codebase Map](src/README.md)** — Folder-by-folder map of `games/tla/src/`,
  15-module ROM layout, `-O2` vs `-Os` compilation, and C/naming conventions.
- **[Places](https://alchemy.pascalpixel.com/tla/places)** — Every town, room,
  and dungeon in story order with rendered maps and events.
- **[Glossary](../../docs/tla/glossary.md)** — Concise definitions of Golden
  Sun, SGL, and GBA terms used throughout the source.
