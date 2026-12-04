# Windows & Text (`games/tla/src/window/`)

This page is a guide to the `games/tla/src/window/` folder of the Alchemy
project. Every text box, dialogue line, Pause screen, Save menu, and battle
command window in Golden Sun: The Lost Age is drawn by its code.

Whenever a villager talks in Daila, a damage line scrolls in combat, or Start is
pressed to save the quest, this 12-window system handles box zooms,
context-Huffman message decoding (`mnMessageDecode`), and proportional text
typing. Unlike The Broken Seal, The Lost Age keeps all 12 windows active across
every language edition.

The sections below cover the window event hooks, context-Huffman decoding, text
rendering backends, the Pause and Save UI, and a file map of shared battle and
debug screens. The conceptual architecture is described in
[Dialogue, Menus & Shops](../../../../docs/tla/ui.md).

## How it works, and context-Huffman decoding

- **12 windows across all editions (`window_borders.c`):** `WINDOW_COUNT = 12`
  holds across all six language editions. `mnWindowSystemUpdate` animates
  borders and types dialogue on the field without calling `slSynch()`.
- **Battle window event (`mnWindowSystemUpdateBattle`):** While
  `RamHeapSlots->battleMenuState != 0`, this callback runs
  `mnWindowUpdateZooms()`, `mnMessageUpdateAll()`, and
  `mnWindowSpriteUpdateAll()`. Otherwise, it runs `mnMessageUpdateAll()` alone
  at 8 characters per tick.
- **Context-Huffman decoding (`mnMessageDecode` in `window_decode.c`):** Unpacks
  first-order Markov Huffman strings from [`../../text/`](../../text) (one
  Huffman tree per preceding character) into a **512-entry 16-bit ring buffer**
  (`textBuf`). As it decodes, it expands custom names, reorderable typed
  arguments, and European grammar metadata (`articles.c`, `counted_nouns.c`,
  `item_genders.c`) while leaving `{page_break}` and `{end_wait}` for the typer.
- **Typing and glyphs (`window_typing.c`, `mnTextMeasureDecoded`):** Justifies
  lines against proportional glyph widths from
  [`../graphics/`](../graphics/README.md). Text renders through OAM sprites on
  the field, a shared tile strip in battle, or instant direct-tile blits in
  menus.

## Pause menu and saving UI

![The Pause menu in Daila opens Save your quest, selects slot 1, and confirms Your game was saved](https://alchemy.pascalpixel.com/tla/guides/window/save.gif)

`window_settings_menu.c` implements the Pause menu (Save, Sleep, and Settings),
with every box sharing one palette. Two game flags let restricted scenes block
saving (`Cannot save here` or `This is no place for that!`). `screens/save.c`
lists all three slots from compact summary headers without reading full 12 KB
save slots (flash write safety is covered in
[System library](../system/README.md#saving-and-flash)).

## File map

| File(s)                                                                                                | Role                                                                                           |
| ------------------------------------------------------------------------------------------------------ | ---------------------------------------------------------------------------------------------- |
| `window_internal.h`                                                                                    | Shared internal header included by each `window_*.c` translation unit                          |
| `window_windows.c`, `window_borders.c`, `window_icons.c`, `window_sprites.c`                           | Window lifecycle, zoom borders, icons, portraits, and cursor sprites                           |
| `window_decode.c`, `window_messages.c`, `window_typing.c`, `window_measure.c`                          | Context-Huffman decoding, message queue, per-tick typing, and line measurement                 |
| `window_glyphs.c`, `window_text_tiles.c`, `window_selection.c`, `window_shortcuts.c`, `window_debug.c` | Glyph blitting, tile-strip text, selectors, shortcuts, and debug window helpers                |
| `window_settings_menu.c`, `screens/save.c`                                                             | Pause menu, save-lock flag checks, Settings, Save workflow, and File Screen summaries          |
| `screens_internal.h`, `screens/battle_*.c`                                                             | Shared battle menus (command row, Psynergy, Djinn, Item, Summon, preview, reserves, and more)  |
| `screens/party_status.c`, `screens/name_entry.c`, `screens/icon_menu.c`, `screens/debug.c`             | Party status, name entry, icon menus, joined and link timers, and scene and flag debug editors |
| `message_decode.s`, `glyph_arm.c`, `window_spans.c`, `decompress_4bpp.s`, `expand_*.s`, `tile_expand.inc` | Fast ARM and assembly Huffman decoding, span drawing, and 1bpp-to-4bpp glyph blitting          |
| `articles.c`, `counted_nouns.c`, `item_genders.c`, `message_speed.c`, `keyboard*.tsv`, `progress*.png` | European grammar tables, text speeds, localised keyboards, progress bars, and `stubs.s`        |
