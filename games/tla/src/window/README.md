# Windows & Text (`games/tla/src/window/`)

This folder implements The Lost Age's 12-window UI engine, context-Huffman
message decoder (`mnMessageDecode`), proportional text typer, Pause and Save UI,
and shared battle/debug screens. For the conceptual architecture, see
[Dialogue, Menus & Shops](../../../../docs/tla/ui.md).

## Engine mechanics and context-Huffman decoding

- **12 windows across all editions (`window_borders.c`):** `WINDOW_COUNT = 12`
  in all six language editions; `mnWindowSystemUpdate` animates borders and
  types dialogue on the field without calling `sySynch()`.
- **Battle window event (`mnWindowSystemUpdateBattle`):** Runs
  `mnWindowUpdateZooms()`, `mnMessageUpdateAll()`, and
  `mnWindowSpriteUpdateAll()` while `RamHeapSlots->battleMenuState != 0`, and
  runs `mnMessageUpdateAll()` alone otherwise (at 8 characters per tick).
- **Context-Huffman decoding (`mnMessageDecode` in `window_decode.c`):** Unpacks
  first-order Markov Huffman strings from [`../../text/`](../../text) (one
  Huffman tree per preceding character) into a **512-entry 16-bit ring buffer**
  (`textBuf`), expanding custom names, reorderable typed arguments, and European
  grammar metadata (`articles.c`, `counted_nouns.c`, `item_genders.c`) while
  leaving `{page_break}` and `{end_wait}` for the typer.
- **Typing & glyphs (`window_typing.c`, `mnTextMeasureDecoded`):** Justifies
  lines against proportional glyph widths from
  [`../graphics/`](../graphics/README.md), rendering through OAM sprites on the
  field, a shared tile strip in battle, or instant direct-tile blits in menus.

## Pause menu and saving UI

![The Pause menu in Daila opens Save your quest, selects slot 1, and confirms Your game was saved](https://alchemy.pascalpixel.com/tla/guides/window/save.gif)

`screens_pause_menu.c` and `window_settings_menu.c` implement Save, Sleep, and
global Settings (every box shares one palette). Two game flags let restricted
scenes block saving (`Cannot save here` / `This is no place for that!`).
`screens_save.c` lists all three slots from compact summary headers without
reading full 12 KB save slots (see
[System library](../system/README.md#saving-and-flash) for flash write safety).

## File map

| File(s)                                                                                                    | Role                                                                                    |
| ---------------------------------------------------------------------------------------------------------- | --------------------------------------------------------------------------------------- |
| `window.c`, `window_internal.h`                                                                            | Parent translation unit `#include`ing the `window_*.c` parts below in ROM order         |
| `window_windows.c`, `window_borders.c`, `window_icons.c`, `window_sprites.c`                               | Window lifecycle, zoom borders, icons, portraits, and cursor sprites                    |
| `window_decode.c`, `window_messages.c`, `window_typing.c`, `window_measure.c`                              | Context-Huffman decoding, message queue, per-tick typing, and line measurement          |
| `window_glyphs.c`, `window_text_tiles.c`, `window_selection.c`, `window_shortcuts.c`, `window_debug.c`     | Glyph blitting, tile-strip text, selectors, shortcuts, and debug window helpers         |
| `screens_pause_menu.c`, `window_settings_menu.c`, `screens_save.c`                                         | Pause menu, save-lock flag checks, Settings, Save workflow, and File Screen summaries   |
| `screens.c`, `screens_internal.h`, `screens_battle_*.c`                                                    | Shared battle menus (command row, Psynergy/Djinn/Item/Summon, preview, reserves, etc.)  |
| `screens_party_status.c`, `screens_name_entry.c`, `screens_icon_menu.c`, `screens_debug_*.c`               | Party status, name entry, icon menus, joined/link timers, scene/flag debug editors      |
| `message_decode.s`, `glyph_arm.c`, `window_spans.c`, `decompress_4bpp*.s`, `expand_*.s`, `lookup_symbol.s` | Fast ARM/assembly Huffman decoding, span drawing, and 1bpp-to-4bpp glyph blitting       |
| `articles.c`, `counted_nouns.c`, `item_genders.c`, `text_speed.c`, `keyboard*.tsv`, `progress*.png`        | European grammar tables, text speeds, localized keyboards, progress bars, and `stubs.s` |
