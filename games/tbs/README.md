# ☀️ Golden Sun: The Broken Seal

![The Title Screen of Golden Sun: The Broken Seal with the golden sun rising over Mt. Aleph](https://alchemy.pascalpixel.com/story/title.gif)

Golden Sun: The Broken Seal (2001) is reconstructed byte-for-byte across all six
retail editions (`tbs-ja`, `tbs-en`, `tbs-de`, `tbs-es`, `tbs-fr`, `tbs-it`).

## Two ideas to meet first

Once two of Camelot's design choices click, the rest of the codebase opens right
up:

1. **Cold-start modes (`gmMainRoutineRun`):** Walking around a town, fighting a
   battle, and playing Lucky Dice never live in RAM at the same time. Every mode
   starts from a wiped heap and ends cleanly back at the main routine.
2. **One blocking tick function (`sySynch`):** Instead of splitting cutscenes
   and menus into sprawling state machines, foreground C calls `sySynch(1)` in a
   loop while registered per-tick callbacks (`EVENT`) move actors, scroll maps,
   and type dialogue behind the scenes.

Start with **[Engine & Runtime](../../docs/tbs/engine.md)** to see both ideas in
action, or jump straight to **[Debugging & Modding](../../docs/tbs/modding.md)**
if you want to edit the game right away.

## Guide by division

1. **[Engine & Runtime](../../docs/tbs/engine.md)** — Boot, `gmMainRoutineRun`'s
   mode loop, `sySynch()`'s blocking tick loop, events vs. actor scripts,
   overlays, and atomic flash saving.
2. **[RPG Data & Rules](../../docs/tbs/rpg-data.md)** — Index-based
   item/ability/enemy/class/Djinn tables, unified 332-byte `UNIT` records,
   from-scratch stat recalculation, and 4,096 game flags.
3. **[World, Scenes & Maps](../../docs/tbs/world.md)** — `fdModeRun`, 12
   prioritized field requests, scenes/areas/cues/exits, 64 actors, height-based
   metatile collision, field Psynergy, and the perspective World Map.
4. **[Battle & Effects](../../docs/tbs/battle.md)** — Formations, two-phase
   enemy AI, build → stage → resolve actions, the concurrent playback queue,
   zoomed backdrops, and 128×128 battle effects & summons.
5. **[Dialogue, Menus & Shops](../../docs/tbs/ui.md)** — Shared
   `mnWindowSystemUpdate` windows, Huffman text compression and European
   grammar, 3 text backends, call-stack field menus, and shops/sanctums/inns.
6. **[Graphics & Sound](../../docs/tbs/assets.md)** — GBA indexed color,
   5-direction sprites, palette-swapped monsters, tilesets, `ags-graphics`, plus
   `sySoundPlay`, 8 m4a players, rule-based music, jingle ducking, and the
   352-sample/frame IWRAM mixer.
7. **[Debugging & Modding](../../docs/tbs/modding.md)** — Practical recipes for
   editing items, dialogue, sprites, maps, scenes, and music, plus `DebugMode`
   shortcuts and test rooms.

## Looking something up

- **[Codebase Map](src/README.md)** — How to find the code behind any line of
  dialogue, folder-by-folder map of `games/tbs/src/`, build layout, and naming
  conventions.
- **[Places](https://alchemy.pascalpixel.com/tbs/places)** — Every town, room,
  and dungeon in story order with rendered maps and events.
- **[Unused](https://alchemy.pascalpixel.com/tbs/unused)** — Every unused
  function, table row, and room left on the retail cartridge.
- **[Glossary](../../docs/tbs/glossary.md)** — Compact definitions of Golden
  Sun, SGL, 2000-era studio, and GBA terms.

## Build & cartridge at a glance

```sh
make tbs-en          # or tbs-ja, tbs-de, tbs-es, tbs-fr, tbs-it
make compare-tbs-en  # build and verify against rom.sha1
```

8 MB ROM · 14 fixed-address resident modules · 201 scenes across 96 compressed
overlays and 71 areas · 380 formations · 28 Djinn · 16 summons · 2,103 editable
PNGs.
