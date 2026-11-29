# Debug Mode

Retail cartridges of Golden Sun: The Broken Seal still contain Camelot's
built-in developer toolkit behind a single global flag, along with ten test
rooms across three scene overlays.

Every asset and table in this repository reconstructs directly into human-readable
C, PNGs, `.po` catalogs, `.tsv` grids, MIDIs, and WAVs that compile byte-for-byte
into the retail ROMs. This guide documents how `DebugMode` works on the retail
cartridge and provides a neutral map of where each data type lives in the source
tree.

## 1. How `DebugMode` is gated

Inside `syInit()` in `games/tbs/src/system/system_start_up.c`, boot code clears
one global byte before the main routine starts:

```c
DebugMode = 0;
```

No normal gameplay path ever sets `DebugMode` to a non-zero value; only an
unreachable sprite viewer writes to it. When `DebugMode` is non-zero in memory,
the retail engine activates Camelot's developer hooks across field mode, battle
mode, and the sound driver:

- **Scene selector (`Start + B` on the field):** Lists all 201 scenes by
  internal code (`SPWV00`, `PLOGV00`, `WORLD`, `TITLE`, `GET_ITEM`, `MENU`) and
  entrance ID (`mnDebugSceneSelectRun` in `window/screens_debug.c`).
- **4,096-flag editor (`Select + B` on the field):** Inspects and toggles every
  bit in `GameFlags` (`mnDebugFlagEditorRun` in `window/screens_debug.c`).
- **Live palette editor (`Start + L` on the field):** Edits GBA hardware
  palettes directly (`fdPaletteEditorRun` in
  `field/field_mode_palette_editor.c`).
- **Movement and timing tools:** Walk-through-walls (`L`), single-tick freeze
  and step (`Start + Select` via `DebugPaused`), cutscene fast-forward, battle
  instant victory, an enemy status inspector, a sound test, and 10 test rooms.

See **[Debug mode & test rooms](../../games/tbs/src/debug/README.md)** for the
complete button-chord table, debug flags, and Camelot's three test overlays
(`test_scenes.c`, `level.c`, and `test.c`).

## 2. Where each data type lives

Every game subsystem stores its definitions in plain source files under
`games/tbs/`:

- **Core RPG tables (`games/tbs/src/game/`):**
  - `item_table.c`: Items (price, attack, defense, equip mask, unleash, element).
  - `ability_table.c`: Psynergy and weapon unleashes.
  - `enemy_table.c`: Enemies (stats, XP, coins, drops, and 8-move AI).
  - `class_table.c`, `djinn_table.c`, `summon_table.c`, and
    `character_table.c`: Classes, Djinn, summons, and base character rows.
- **Shop inventories (`games/tbs/src/shop/shop_stock.c`):** Per-town weapon,
  armor, and item lists.
- **Dialogue and menu text (`games/tbs/text/<lang>.po`):** All six retail
  language catalogs (`ja`, `en`, `de`, `es`, `fr`, `it`), preserving placeholder
  tags such as `{actor_name:1}`, `{argument_signed_number}`, `{page_break}`, and
  `{end_wait}`. `tools/ags-text` builds the Huffman tables from these catalogs.
- **Sprites, monsters, and tilesets (`games/tbs/src/graphics/`):** Indexed PNGs
  with exact 15-bit GBA RGB palettes (such as `sprite/isaac.png`,
  `monster/skeleton.png`, and `tileset/`), paired with animation timing tables
  (for example, `sprite/isaac.tsv`) validated strictly by `tools/ags-graphics`.
- **Scenes, NPCs, cues, and cutscenes (`games/tbs/src/scene/`):** One overlay
  `.c` file per scene group holding its cue table (`CUE_TALK`, `CUE_STEP`,
  `CUE_EXAMINE`, `PSYNERGY_ON_*`), exit table, actor table, and blocking `sc*`
  cutscene scripts. `games/tbs/src/debug/test_scenes.c` (under 130 lines) shows
  the minimal overlay structure clearly, and every room is indexed on
  [Places](https://alchemy.pascalpixel.com/tbs/places).
- **Maps (`games/tbs/src/map/<map>/`):** Plain `.tsv` grids per map folder,
  including `grid_picture.tsv` (tiles), `grid_behavior.tsv` (wall, ladder, and
  cue triggers), `grid_shape.tsv` (ground height shapes), `grid_actors.tsv`
  (roof priority overrides), and `spots.tsv` (chests and Psynergy Stones):

  ```tsv
  column	row	subject	edition
  24	55	100
  ```

- **Music and sound effects (`games/tbs/src/field/` and `games/tbs/sound/`):**
  Area music rules live in `games/tbs/src/field/music_rules.s` (first matching
  rule wins), special boss themes live in `games/tbs/src/field/battle_music.c`,
  and MIDI sequences and 8-bit PCM WAV samples live in `games/tbs/sound/`.

## 3. Verifying a clean build

To build an edition from source and verify its SHA-1 checksum against the
original retail cartridge:

```sh
make compare-tbs-en
```

The verified ROM lands in `out/tbs-en/tbs-en.gba` (swap `en` for `ja`, `de`,
`es`, `fr`, or `it` for the other retail editions).

## Code reference

- **[Debug mode & test rooms (`games/tbs/src/debug/`)](../../games/tbs/src/debug/README.md):**
  Full `DebugMode` shortcut table, cheats, and the three debug overlays
  (`test_scenes.c`, `level.c`, and `test.c`).
