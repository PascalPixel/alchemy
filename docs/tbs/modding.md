# Debugging & Modding

Golden Sun: The Broken Seal builds from readable C, PNGs, `.po` catalogs, `.tsv`
tables, MIDIs, and WAVs, so modifying the game or exploring it with Camelot's
developer tools takes minutes.

Because every asset compiles straight from human-readable source files, you do
not need hex editors, pointer calculators, or external ROM-hacking tools to make
clean changes. You can flip one byte to unlock Camelot's hidden debug menus,
rebalance an item or enemy in a C struct, rewrite dialogue in a `.po` file, or
redraw a character sprite in an image editor and rebuild a playable GBA ROM
right away.

This cookbook walks through the seven most common tasks, starting from verifying
your clean baseline build.

## 1. Build and verify your baseline

Before changing anything, confirm you can produce a matching ROM:

```sh
make compare-tbs-en
```

The built ROM lands in `out/tbs-en/tbs-en.gba`. Once you intentionally edit code
or assets, rebuild with `make tbs-en` (which skips the retail `rom.sha1` check)
and load `out/tbs-en/tbs-en.gba` directly in an emulator.

## 2. Turn on Camelot's built-in `DebugMode`

Retail cartridges still carry Camelot's developer toolkit: a scene selector, a
4,096-flag editor, a live palette editor, walk-through-walls, single-tick freeze
and step (`DebugPaused`), instant battle victory, an enemy status inspector, a
sound test, and 10 debug rooms. Everything sits behind one global byte
initialized inside `syInit()` in `games/tbs/src/system/system_start_up.c`:

```c
DebugMode = 0; /* change to 1 to unlock every developer menu and cheat */
```

Once enabled, button chords like `Start + B` (scene selector), `Select + B`
(flag editor), `Start + L` (palette editor), and `Start + Select` (single-tick
step) work immediately in any scene. See
**[Debug mode & test rooms](../../games/tbs/src/debug/README.md)** for the
complete button-chord table, debug flags, and Camelot's three test overlays.

## 3. Edit an item, enemy, ability, or shop

All core RPG stats live in plain C designated-initializer arrays under
`games/tbs/src/game/`:

- **Items:** Edit a row in `games/tbs/src/game/item_table.c` (price, attack,
  defense, equip mask, unleash, element).
- **Psynergy and weapon unleashes:** Edit `games/tbs/src/game/ability_table.c`.
- **Enemies:** Edit `games/tbs/src/game/enemy_table.c` (stats, XP, coins, drops,
  and 8-move AI).
- **Classes, Djinn, summons, and characters:** Edit `class_table.c`,
  `djinn_table.c`, `summon_table.c`, or `character_table.c`.
- **Shop inventories:** Edit a town's row in `games/tbs/src/shop/shop_stock.c`.

To change an item or spell's _name_ or description, edit the matching `msgctxt`
entry in `games/tbs/text/en.po` (or another language catalog).

## 4. Edit dialogue or menu text

1. Search `games/tbs/text/en.po` (or `ja.po`, `de.po`, `es.po`, `fr.po`, or
   `it.po`) for the line you want to change.
2. Keep placeholder tags intact, such as `{actor_name:1}`,
   `{argument_signed_number}`, `{page_break}`, and `{end_wait}`.
3. Rebuild with `make tbs-en`. `tools/ags-text` re-encodes the Huffman tables
   automatically.

## 5. Edit a sprite, monster, or tileset PNG

1. Open any PNG under `games/tbs/src/graphics/`, such as `sprite/isaac.png`,
   `monster/skeleton.png`, or a tileset under `tileset/`.
2. Keep the image **indexed** and use exact 15-bit GBA RGB values. Each 8-bit
   channel must be a multiple of 8 or match an existing palette entry, because
   `tools/ags-graphics` validates every color strictly.
3. Rebuild with `make tbs-en`. Animation timings live beside character sheets in
   matching `.tsv` files (for example, `sprite/isaac.tsv`).

## 6. Trace or edit a room's NPCs, cues, and cutscenes

1. Find the room on [Places](https://alchemy.pascalpixel.com/tbs/places), or
   search `games/tbs/text/en.po` for a line's `Msg*` symbol and grep
   `games/tbs/src/scene/`.
2. Open that overlay `.c` file to inspect its **cue table** (`CUE_TALK`,
   `CUE_STEP`, `CUE_EXAMINE`, `PSYNERGY_ON_*`), **exit table**, **actor table**,
   and blocking `sc*` cutscene scripts.
3. For a clean minimal template, read `games/tbs/src/debug/test_scenes.c` (under
   130 lines).

## 7. Edit a map or music rule

- **Maps:** Open a map folder under `games/tbs/src/map/` (such as `vale/`) and
  edit `grid_picture.tsv` (tiles), `grid_behavior.tsv` (wall, ladder, and cue
  triggers), `grid_shape.tsv` (ground height shapes), `grid_actors.tsv` (roof
  priority overrides), or `spots.tsv` (chests and Psynergy Stones):

  ```tsv
  column	row	subject	edition
  24	55	100
  ```

- **Music and SFX:** Area music rules live in
  `games/tbs/src/field/music_rules.s` (first matching rule wins), and special
  boss themes live in `games/tbs/src/field/battle_music.c`. Editable MIDI
  sequences and 8-bit PCM WAV samples live in `games/tbs/sound/`.

## Code reference

- **[Debug mode & test rooms (`games/tbs/src/debug/`)](../../games/tbs/src/debug/README.md):**
  Full `DebugMode` shortcut table, cheats, and the three debug overlays
  (`test_scenes.c`, `level.c`, and `test.c`).
