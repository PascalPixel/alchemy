# Debugging & Modding

Because Golden Sun: The Broken Seal builds cleanly from readable C, PNGs, `.po`
catalogs, `.tsv` tables, MIDIs, and WAVs, modifying the game or exploring it
with Camelot's built-in developer tools takes minutes. This cookbook walks
through the most common tasks.

## 1. Build and verify your baseline

Before changing anything, confirm you can produce a matching ROM:

```sh
make compare-tbs-en
```

The built ROM lands in `out/tbs-en/tbs-en.gba`. Once you intentionally edit code
or assets, rebuild with `make tbs-en` (skipping the retail `rom.sha1` check) and
load `out/tbs-en/tbs-en.gba` directly in an emulator.

## 2. Turn on Camelot's built-in `DebugMode`

![The TBS debug scene selector opened in Vale, stepping through SPWV00, PLOGV00, WORLD, UTIL, TITLE, MENU, and GET_ITEM](https://alchemy.pascalpixel.com/guides/debug/map-select.gif)

Retail cartridges ship with Camelot's scene selector, 4,096-flag editor, live
palette editor, walk-through-walls, single-tick freeze/step (`DebugPaused`),
instant battle win, enemy status inspector, sound test, and 10 debug rooms
behind one global byte in `games/tbs/src/system/system_start_up.c` (line 29):

```c
DebugMode = 0; /* change to 1 to unlock every developer menu and cheat */
```

With `DebugMode` set to `1`:

- **`Start + B`** (field) — Scene selector (all 201 scenes by internal code)
- **`Start + L`** (field) — Live hardware palette editor
- **`Select + B`** (field) — 4,096-flag editor
- **Hold `L` while walking** — Walk through walls
- **`Start + Select`** — Freeze and single-tick step (`A`/`B`/`Select`/D-pad
  steps 1 tick, `Start` resumes)
- **`R` / `L` during cutscenes** — Fast-forward script waits (`R` on, `L` off)
- **`R` in battle** (with `FLAG_DEBUG_BATTLE_KEYS` set) — Defeat all enemies
  (`R + Select` defeats party); **`Start` + Status** inspects enemy stats

See **[Debug mode & test rooms](../../games/tbs/src/debug/README.md)** for the
full shortcut table and Camelot's three debug overlays.

## 3. Edit an item, enemy, ability, or shop

All core RPG stats live in plain C designated-initializer arrays under
`games/tbs/src/game/`:

- **Items:** Edit a row in `games/tbs/src/game/item_table.c` (price,
  attack/defense, equip mask, unleash, element).
- **Psynergy & weapon unleashes:** Edit `games/tbs/src/game/ability_table.c`.
- **Enemies:** Edit `games/tbs/src/game/enemy_table.c` (stats, XP, coins, drops,
  8-move AI).
- **Classes, Djinn, summons, characters:** Edit `class_table.c`,
  `djinn_table.c`, `summon_table.c`, or `character_table.c`.
- **Shop inventories:** Edit a town's row in `games/tbs/src/shop/shop_stock.c`.

To change an item or spell's _name_ or description, edit the matching `msgctxt`
entry in `games/tbs/text/en.po` (or another language catalog).

## 4. Edit dialogue or menu text

1. Search `games/tbs/text/en.po` (or `ja.po`, `de.po`, `es.po`, `fr.po`,
   `it.po`) for the line you want to change.
2. Preserve placeholder tags such as `{actor_name:1}`,
   `{argument_signed_number}`, `{page_break}`, and `{end_wait}`.
3. Rebuild with `make tbs-en` — `tools/ags-text` re-encodes the Huffman tables
   automatically.

## 5. Edit a sprite, monster, or tileset PNG

1. Open any PNG under `games/tbs/src/graphics/` (for example,
   `sprite/isaac.png`, `monster/skeleton.png`, or a tileset under `tileset/`).
2. Keep the image **indexed** and use exact 15-bit GBA RGB values (each 8-bit
   channel must be a multiple of 8, or match an existing palette entry —
   `tools/ags-graphics` validates every color strictly).
3. Rebuild with `make tbs-en`. Animation timings live beside character sheets in
   matching `.tsv` files (e.g., `sprite/isaac.tsv`).

## 6. Trace or edit a room's NPCs, cues, and cutscenes

1. Find the room on [Places](https://alchemy.pascalpixel.com/tbs/places) or
   search `games/tbs/text/en.po` for a line's `Msg*` symbol and grep
   `games/tbs/src/scene/`.
2. Open that overlay `.c` file to inspect its **cue table** (`CUE_TALK`,
   `CUE_STEP`, `CUE_EXAMINE`, `PSYNERGY_ON_*`), **exit table**, **actor table**,
   and blocking `sc*` cutscene scripts.
3. For a clean minimal template, read `games/tbs/src/debug/test_scenes.c` (under
   130 lines).

## 7. Edit a map or music rule

- **Maps:** Open a map folder under `games/tbs/src/map/` (e.g., `vale/`) and
  edit `grid_picture.tsv` (tiles), `grid_behavior.tsv` (wall/ladder/cue
  triggers), `grid_shape.tsv` (ground height shapes), `grid_actors.tsv` (roof
  priority overrides), or `spots.tsv` (chests and Psynergy Stones, e.g.:
  `column	row	subject	edition` / `24	55	100`).
- **Music & SFX:** Area music rules live in `games/tbs/src/field/music_rules.s`
  (first matching rule wins); special boss themes live in
  `games/tbs/src/field/battle_music.c`; editable MIDI sequences and 8-bit PCM
  WAV samples live in `games/tbs/sound/`.

## Code reference

- **[Debug mode & test rooms (`games/tbs/src/debug/`)](../../games/tbs/src/debug/README.md)**
  — Full `DebugMode` shortcut table, cheats, and the 3 debug overlays
  (`test_scenes.c`, `level.c`, `test.c`).
