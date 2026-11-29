# Debugging & Modding

Because Golden Sun: The Lost Age builds cleanly from readable C, PNGs, `.po`
catalogs, `.tsv` tables, MIDIs, and WAVs, modifying the game or exploring it
with Camelot's built-in developer tools takes minutes. This cookbook walks
through the most common tasks.

## 1. Build and verify your baseline

Before changing anything, confirm you can produce a matching ROM:

```sh
make compare-tla-en
```

The built ROM lands in `out/tla-en/tla-en.gba`. Once you intentionally edit code
or assets, rebuild with `make tla-en` (skipping the retail `rom.sha1` check) and
load `out/tla-en/tla-en.gba` directly in an emulator.

## 2. Turn on Camelot's built-in `DebugMode`

![The TLA debug scene selector opened in Daila, stepping through DELY00, OTMP0008, SHR_M23, V_ENT, WORLD_END, WORLD, UTIL, SHOPTEST, and YAMTEST2](https://alchemy.pascalpixel.com/tla/guides/debug/map-select.gif)

Retail cartridges ship with Camelot's scene selector (all 325 scenes),
4,096-flag editor, live palette editor, walk-through-walls, single-tick
freeze/step (`DebugPaused`), battle instant win, enemy status inspector, sound
test, **four hidden `gmMainRoutineRun` boot starts**, and 12 test rooms behind
one global byte in `games/tla/src/system/system_start_up.c` (line 23):

```c
DebugMode = 0; /* change to 1 to unlock every developer menu and cheat */
```

With `DebugMode` set to `1`:

- **`Start + B`** (field) — Scene selector (all 325 scenes by number, internal
  label, and area name)
- **`Start + L`** (field) — Live hardware palette editor
- **`Select + B`** (field) — 4,096-flag editor
- **Hold `L` while walking** — Walk through walls
- **`Start + Select`** — Freeze and single-tick step (`A`/`B`/`Select`/D-pad
  steps 1 tick, `Start` resumes)
- **`R` / `L` during cutscenes** — Fast-forward script waits (`R` on, `L` off)
- **`R` in battle** (with `FLAG_DEBUG_BATTLE_KEYS` set) — Defeat all enemies
  (`R + Select` defeats party); **`Start` + Status** inspects enemy stats

See **[Debug mode & test rooms](../../games/tla/src/debug/README.md)** for the
full shortcut table and Camelot's five debug overlays.

## 3. Edit an item, enemy, ability, shop, or Sunshine's Forge recipe

All core RPG stats live in plain C arrays under `games/tla/src/game/` and
`games/tla/src/shop/`:

- **Items, abilities, enemies, classes, Djinn, summons, characters:** Edit the
  corresponding `games/tla/src/game/*_table.c` file.
- **Shop stock & Sunshine's Forge weights:** Edit
  `games/tla/src/shop/shop_tables.c` (covers all town shops, General Stores, the
  9 forgeable material drop tables, and the 11 rusty weapon conversions).

To change a display name or description, edit the matching `msgctxt` entry in
`games/tla/text/en.po` (or another language catalog).

## 4. Edit dialogue or menu text

1. Search `games/tla/text/en.po` (or `ja.po`, `de.po`, `es.po`, `fr.po`,
   `it.po`) for the line you want to edit.
2. Preserve placeholder tags (`{actor_name:2}`, `{argument_signed_number}`,
   `{page_break}`, `{end_wait}`).
3. Rebuild with `make tla-en` — `tools/ags-text` recomputes the context-Huffman
   trees automatically.

## 5. Edit a sprite, monster, or tileset PNG

1. Open any PNG under `games/tla/src/graphics/` (for example,
   `sprite/isaac.png`, `monster/dragon_left.png`, or a tileset under
   `tileset/`).
2. Keep the image **indexed** and use exact 15-bit GBA RGB values (each 8-bit
   channel must be a multiple of 8, or match an existing palette entry —
   `tools/ags-graphics` rejects non-exact RGB values).
3. Rebuild with `make tla-en`. Animation scripts live beside character sheets in
   matching `.tsv` files.

## 6. Trace or edit a room's NPCs, cues, and cutscenes

1. Find the room on [Places](https://alchemy.pascalpixel.com/tla/places) or
   search `games/tla/text/en.po` for a line's `Msg*` symbol and grep
   `games/tla/src/scene/`.
2. Open that overlay `.c` file to inspect its **cue table**, **exit table**
   (`EXIT_FLAG_NONE`), **actor table**, `scPrepareMap` hook, and blocking `sc*`
   scripts.
3. For a clean minimal template, start with `games/tla/src/debug/test_scenes.c`
   (~100 lines).

## 7. Edit a map or music rule

- **Maps:** Open a map folder under `games/tla/src/map/` (e.g., `daila/`) and
  edit `grid_picture.tsv` (tiles), `grid_behavior.tsv` (behaviors),
  `grid_shape.tsv` (terrain flags), `shape_grid.tsv` (ground height shapes),
  `grid_actors.tsv` (roof priority), or `points.tsv` (numbered anchor points
  paired with `field/scene_items.s`).
- **Music & SFX:** Area music rules live in `games/tla/src/field/music_rules.s`;
  special boss tracks live in `EncounterBattleMusic`
  (`games/tla/src/field/scene_rules.c`); editable MIDI sequences and 8-bit PCM
  WAV samples live in `games/tla/sound/`.

## Code reference

- **[Debug mode & test rooms (`games/tla/src/debug/`)](../../games/tla/src/debug/README.md)**
  — Full `DebugMode` shortcut table, cheats, and the 5 debug overlays
  (`test_scenes.c`, `level.c`, `shop_test.c`, `psynergy_test.c`,
  `psynergy_test_2.c`).
