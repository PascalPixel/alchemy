# Debug Mode

Retail cartridges of Golden Sun: The Lost Age still contain Camelot's built-in
developer toolkit behind a single global flag, along with four hidden boot
starts and twelve test rooms across five scene overlays.

Every asset and table in this repository reconstructs directly into
human-readable C, PNGs, `.po` catalogs, `.tsv` grids, MIDIs, and WAVs that
compile byte-for-byte into the retail ROMs. This guide documents how `DebugMode`
works on the retail cartridge and provides a neutral map of where each data type
lives in the source tree.

## 1. How `DebugMode` is gated

Inside `syInit()` in `games/tla/src/system/system_start_up.c`, boot code clears
one global byte before the main routine starts:

```c
DebugMode = 0;
```

No normal gameplay path ever sets `DebugMode` to a non-zero value; only an
unreachable sprite viewer writes to it. When `DebugMode` is non-zero in memory,
the retail engine activates Camelot's developer hooks across field mode, battle
mode, the main routine, and the sound driver:

- **325-scene selector (`Start + B` on the field):** Lists all 325 scenes by
  internal code (`DELY00`, `WORLD`, `SHOPTEST`, `YAMTEST2`) and entrance ID
  (`mnDebugSceneSelectRun` in `window/`).
- **4,096-flag editor (`Select + B` on the field):** Inspects and toggles every
  bit in `GameFlags` (`mnDebugFlagEditorRun` in `window/`).
- **Live palette editor (`Start + L` on the field):** Edits GBA hardware
  palettes directly (`fdPaletteEditorRun` in `field/`).
- **Movement, boot, and battle tools:** Walk-through-walls (`L`), single-tick
  freeze and step (`Start + Select` via `DebugPaused`), four hidden
  `gmMainRoutineRun` boot starts, battle instant victory, an enemy status
  inspector, a sound test, and 12 test rooms.

See **[Debug mode & test rooms](../../games/tla/src/debug/README.md)** for the
complete button-chord table, debug flags, and Camelot's five test overlays
(`test_scenes.c`, `level.c`, `shop_test.c`, `psynergy_test.c`, and
`psynergy_test_2.c`).

## 2. Where each data type lives

Every game subsystem stores its definitions in plain source files under
`games/tla/`:

- **Core RPG tables (`games/tla/src/game/`):** `item_table.c`,
  `ability_table.c`, `enemy_table.c`, `class_table.c`, `djinn_table.c`,
  `summon_table.c`, and `character_table.c` hold all item, Psynergy, enemy,
  class, Djinn, summon, and character definitions.
- **Shop stock and Sunshine's Forge (`games/tla/src/shop/shop_tables.c`):** A
  single table file covering all town shops, General Stores, the 9 forgeable
  material drop tables, and the 11 rusty weapon conversions.
- **Dialogue and menu text (`games/tla/text/<lang>.po`):** All six retail
  language catalogs (`ja`, `en`, `de`, `es`, `fr`, `it`), preserving placeholder
  tags such as `{actor_name:5}`, `{argument_signed_number}`, `{page_break}`, and
  `{end_wait}`. `tools/ags-text` builds the context-Huffman trees from these
  catalogs.
- **Sprites, monsters, and tilesets (`games/tla/src/graphics/`):** Indexed PNGs
  with exact 15-bit GBA RGB palettes (such as `sprite/isaac.png`,
  `monster/dragon_left.png`, and `tileset/`), paired with `.tsv` animation
  scripts validated strictly by `tools/ags-graphics`.
- **Scenes, NPCs, cues, and cutscenes (`games/tla/src/scene/`):** One overlay
  `.c` file per scene group holding its cue table, exit table
  (`EXIT_FLAG_NONE`), actor table, `scPrepareMap` hook, and blocking `sc*`
  scripts. `games/tla/src/debug/test_scenes.c` (roughly 100 lines) shows the
  minimal overlay structure clearly, and every room is indexed on
  [Places](https://alchemy.pascalpixel.com/tla/places).
- **Maps (`games/tla/src/map/<map>/`):** Plain `.tsv` grids per map folder,
  including `grid_picture.tsv` (tiles), `grid_behavior.tsv` (behaviors),
  `grid_shape.tsv` (terrain flags), `shape_grid.tsv` (ground height shapes),
  `grid_actors.tsv` (roof priority), and `points.tsv` (numbered anchor points
  paired with `field/scene_items.s`).
- **Music and sound effects (`games/tla/src/field/` and `games/tla/sound/`):**
  Area music rules live in `games/tla/src/field/music_rules.s`, special boss
  tracks live in `EncounterBattleMusic` inside
  `games/tla/src/field/battle_music.c`, and MIDI sequences and 8-bit PCM WAV
  samples live in `games/tla/sound/`.

## 3. Verifying a clean build

To build an edition from source and verify its SHA-1 checksum against the
original retail cartridge:

```sh
make compare-tla-en
```

The verified ROM lands in `out/tla-en/tla-en.gba` (swap `en` for `ja`, `de`,
`es`, `fr`, or `it` for the other retail editions).

## Code reference

- **[Debug mode & test rooms (`games/tla/src/debug/`)](../../games/tla/src/debug/README.md):**
  Full `DebugMode` shortcut table, cheats, and the five debug overlays
  (`test_scenes.c`, `level.c`, `shop_test.c`, `psynergy_test.c`, and
  `psynergy_test_2.c`).
