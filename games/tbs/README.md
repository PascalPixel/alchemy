# ☀️ Golden Sun: The Broken Seal

Golden Sun: The Broken Seal (2001) is reconstructed in full across all six
retail editions (`tbs-ja`, `tbs-en`, `tbs-de`, `tbs-es`, `tbs-fr`, `tbs-it`): an
8 MB GBA ROM built from 14 fixed-address resident modules, 96 compressed scene
overlays across 201 scenes and 71 areas, 380 enemy formations, 28 Djinn, 16
summons, and 2,103 editable PNGs.

## Build

```sh
make tbs-en          # or tbs-ja, tbs-de, tbs-es, tbs-fr, tbs-it
make compare-tbs-en  # build and verify against rom.sha1
```

## Guide by division

Read top-to-bottom for the full engine architecture, or jump straight to the
subsystem you care about:

1. **[Engine & Runtime](../../docs/tbs/engine.md)** — Boot, `gmMainRoutineRun`'s
   mode loop, `sySynch()`'s blocking tick loop, 20-slot events, bump heaps, 96
   overlays, and copy-on-write flash saving.
2. **[RPG Data & Rules](../../docs/tbs/rpg-data.md)** — Index-based
   item/ability/enemy/class/Djinn tables, unified 332-byte `UNIT` records,
   from-scratch stat recalculation, class derivation, and 4,096 game flags.
3. **[World, Scenes & Maps](../../docs/tbs/world.md)** — `fdModeRun`, the 12
   prioritized field requests, scenes/areas/cues/exits, 64 actors and bytecode
   `SC_*` scripts, height-based metatile collision, field Psynergy, and the
   perspective World Map.
4. **[Battle & Effects](../../docs/tbs/battle.md)** — Turn order, enemy AI,
   build → stage → resolve actions, the concurrent playback queue, zoomed battle
   backgrounds, and 128×128 battle effects & summons.
5. **[Dialogue, Menus & Shops](../../docs/tbs/ui.md)** — Shared
   `mnWindowSystemUpdate` window engine, Huffman text compression and European
   grammar, 3 text backends, call-stack field menus, and shops/sanctums/inns.
6. **[Graphics & Sound](../../docs/tbs/assets.md)** — GBA indexed color,
   5-direction sprites, palette-swapped monsters, tilesets, `ags-graphics`, plus
   `sySoundPlay`, 8 m4a players, rule-based music, jingle ducking, and the
   352-sample/frame IWRAM mixer.
7. **[Debugging & Modding](../../docs/tbs/modding.md)** — Hands-on recipes for
   editing items, dialogue, sprites, maps, scenes, and music, plus `DebugMode`
   and Camelot's test rooms.

## Reference & exploration

- **[Codebase Map](src/README.md)** — Folder-by-folder map of `games/tbs/src/`,
  build pipeline, ROM layout, and C/naming conventions.
- **[Places](https://alchemy.pascalpixel.com/tbs/places)** — Every town, room,
  and dungeon in story order with rendered maps and events.
- **[Unused](https://alchemy.pascalpixel.com/tbs/unused)** — Every unused
  function, table row, and room left on the retail cartridge.
- **[Glossary](../../docs/tbs/glossary.md)** — Concise definitions of Golden
  Sun, SGL, and GBA terms used throughout the source.
