# ☀️ Golden Sun: The Broken Seal

![The Title Screen of Golden Sun: The Broken Seal with the golden sun rising over Mt. Aleph](https://alchemy.pascalpixel.com/story/title.gif)

From the stormy night in Vale to the top of Venus Lighthouse, every scene,
battle, sprite, and line of Golden Sun: The Broken Seal (2001) is here to read
and rebuild. All six retail editions (`tbs-ja`, `tbs-en`, `tbs-de`, `tbs-es`,
`tbs-fr`, `tbs-it`) compile byte-for-byte from this tree.

## Two ideas to meet first

Once two of Camelot's design choices click, the rest of the codebase opens right
up:

1. **Cold-start modes:** Walking around a town, fighting a battle, and playing
   Lucky Dice never live in RAM at the same time. The main routine wipes the
   heap clean before every mode and starts the next one fresh.
2. **One blocking tick function (`sySynch`):** Instead of splitting cutscenes
   and menus into sprawling state machines, foreground C calls `sySynch(1)` in a
   loop while per-tick callbacks move actors, scroll maps, and type dialogue
   behind the scenes.

Start with **[Engine & Runtime](../../docs/tbs/engine.md)** to see both ideas in
action, or jump straight to **[Debugging & Modding](../../docs/tbs/modding.md)**
if you want to edit the game right away.

## Guide by division

1. **[Engine & Runtime](../../docs/tbs/engine.md)** — Power-on, cold-start
   modes, blocking ticks, per-tick events versus actor scripts, scene overlays,
   and safe flash saving.
2. **[RPG Data & Rules](../../docs/tbs/rpg-data.md)** — Index-based item,
   ability, enemy, class, and Djinn tables, unified fighter units, from-scratch
   stat recalculation, and 4,096 game flags.
3. **[World, Scenes & Maps](../../docs/tbs/world.md)** — Walking and collision,
   prioritized field requests, scenes, cues, exits, actors, field Psynergy, and
   the tilted perspective World Map.
4. **[Battle & Effects](../../docs/tbs/battle.md)** — Formations, turn order,
   two-phase enemy AI, decoupled hit playback, zoomed backdrops, and brightness
   canvas effects and summons.
5. **[Dialogue, Menus & Shops](../../docs/tbs/ui.md)** — Animated windows,
   Huffman-compressed dialogue and European grammar, call-stack field menus,
   shops, sanctums, and inns.
6. **[Graphics & Sound](../../docs/tbs/assets.md)** — GBA indexed palettes,
   5-direction sprites, palette-swapped monsters, shared tilesets, area music
   rules, jingle ducking, and the custom audio mixer.
7. **[Debugging & Modding](../../docs/tbs/modding.md)** — Step-by-step recipes
   for editing items, dialogue, sprites, maps, scenes, and music, plus the
   hidden debug menus and test rooms.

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

8 MB ROM · 14 resident modules · 201 scenes across 96 overlays and 71 areas ·
380 formations · 28 Djinn · 16 summons · ~2,100 editable PNGs.
