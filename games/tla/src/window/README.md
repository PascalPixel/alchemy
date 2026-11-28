# Windows & Text (`games/tla/src/window/`)

Code reference for The Lost Age's 12-window UI engine (`mnWindowSystemUpdate`
and `mnWindowSystemUpdateBattle`), context-Huffman message decoder
(`mnMessageDecode`), text typer/measurer, Pause menu, saving UI, and shared
battle/menu/debug screens. For the conceptual architecture, see
[Dialogue, Menus & Shops](../../../../docs/tla/ui.md).

## Key implementation details

- **12 windows across all editions:** `WINDOW_COUNT = 12` in all six language
  releases (`window_borders.c`).
- **Battle window event (`mnWindowSystemUpdateBattle`):** Runs
  `mnWindowUpdateZooms()`, `mnMessageUpdateAll()`, and
  `mnWindowSpriteUpdateAll()` while `RamHeapSlots->battleMenuState != 0`, and
  runs `mnMessageUpdateAll()` alone otherwise (typing at 8 characters/tick).
- **Context-Huffman decoding (`mnMessageDecode` in `window_decode.c`):** Unpacks
  strings from [`../../text/`](../../text) into a 512-entry 16-bit ring buffer
  (`textBuf`), filling custom names, typed arguments, and European grammar tags
  (articles, counted nouns, item genders, capitalization).
- **Typing & glyphs (`window_typing.c`, `window_measure.c`):**
  `mnTextMeasureDecoded` measures lines for right-edge justification using
  proportional widths from [`../graphics/`](../graphics/README.md).
- **Pause & save UI (`screens_pause_menu.c`, `window_settings_menu.c`,
  `screens_save.c`):** Two game flags allow restricted scenes to block saving
  with `Cannot save here` or `This is no place for that!`.

## File map

| File(s)                                                                                                                          | Role                                                                                                                                                                                                                                                                                                                                                                     |
| -------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| `window.c`, `window_internal.h`                                                                                                  | Core window object: `window_windows.c`, `window_borders.c`, `window_decode.c`, `window_messages.c`, `window_typing.c`, `window_measure.c`, `window_glyphs.c`, `window_text_tiles.c`, `window_icons.c`, `window_sprites.c`, `window_selection.c`, `window_settings_menu.c`, `window_shortcuts.c`, `window_debug.c`                                                        |
| `screens.c`, `screens_internal.h`                                                                                                | Shared UI screens: `screens_save.c`, `screens_pause_menu.c`, `screens_battle_*.c` (command row, Psynergy/Djinn/Item/Summon menus, Djinni preview, target cursor, reserve switcher, status), `screens_party_status.c`, `screens_name_entry.c`, `screens_icon_menu.c`, `screens_joined.c`, `screens_link_timer.c`, `screens_debug_destinations.c`, `screens_debug_flags.c` |
| `message_decode.s`, `glyph_arm.c`, `window_spans.c`, `decompress_4bpp*.s`, `expand_*.s`, `lookup_symbol.s`                       | Fast ARM/assembly Huffman decoding, span drawing, and 1bpp-to-4bpp glyph blitting                                                                                                                                                                                                                                                                                        |
| `articles.c`, `counted_nouns.c`, `item_genders.c`, `text_speed.c`, `debug_labels.c`, `keyboard*.tsv`, `progress*.png`, `stubs.s` | European grammar metadata, text speeds, debug labels, localized name-entry keyboards, progress bar graphics, and stubs                                                                                                                                                                                                                                                   |
