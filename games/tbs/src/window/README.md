# Windows & Text (`games/tbs/src/window/`)

Code reference for The Broken Seal's window engine (`mnWindowSystemUpdate`),
Huffman message decoder, text typer/measurer, Pause menu, saving UI, and shared
battle/menu/debug UI screens. For the conceptual architecture, see
[Dialogue, Menus & Shops](../../../../docs/tbs/ui.md).

## Key implementation details

![Isaac talks to Garet's sister in Vale: her portrait appears beside a window typing text letter by letter with a bobbing advance arrow](https://alchemy.pascalpixel.com/guides/window/talk.gif)

![Isaac opens the Pause menu by Vale's river, picks Save your quest, chooses slot 1, and sees the save confirmation](https://alchemy.pascalpixel.com/guides/window/save.gif)

- **Window limits:** `WINDOW_COUNT` is **12** in `tbs-ja` and **8** in
  international editions; `mnWindowSystemUpdate` (`window_windows.c`) animates
  all boxes and steps up to 3 active messages each tick.
- **Message decoding (`window_decode.c`):** Unpacks Huffman strings from
  [`../../text/`](../../text) into a **512-entry 16-bit ring buffer**
  (`textBuf`), resolving placeholders like `{actor_name:2}`, typed arguments
  like `{argument_signed_number}`, and European grammar tags
  (`{article_class:N}`, trailing `s`/`z`, capitalization) while leaving
  `{page_break}` and `{end_wait}` for the typer.
- **Typing & glyphs (`window_typing.c`, `window_measure.c`):** Measures line
  widths for right-edge justification using proportional widths from
  [`../graphics/`](../graphics/README.md), rendering through OAM sprites (field
  dialogue), a shared tile strip (battle log), or instant window tiles (menu
  labels).
- **Pause & save UI (`window_settings_menu.c`, `screens_save.c`):** Implements
  Save, Sleep, and Settings; File Screen lists slots from compact summary
  headers without loading full saves.

## File map

| File(s)                                                                                                            | Role                                                                                                                                                                                                                                                                                            |
| ------------------------------------------------------------------------------------------------------------------ | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `window.c`, `window_internal.h`                                                                                    | Core window object: `window_windows.c`, `window_borders.c`, `window_decode.c`, `window_messages.c`, `window_typing.c`, `window_measure.c`, `window_glyphs.c`, `window_text_tiles.c`, `window_icons.c`, `window_sprites.c`, `window_selection.c`, `window_settings_menu.c`, `window_shortcuts.c` |
| `screens.c`, `screens_internal.h`                                                                                  | Shared UI screens: `screens_save.c`, `screens_battle_*.c` (command row, Psynergy/Djinn/Item/Summon menus, targets, status), `screens_party_status.c`, `screens_name_entry.c`, `screens_icon_menu.c`, `screens_joined.c`, `screens_link_timer.c`, `screens_debug.c`                              |
| `message_decode.s`, `glyph_arm.c`, `decompress_4bpp.s`, `expand_opaque.s`                                          | Fast assembly/ARM Huffman decoding and 1bpp-to-4bpp glyph blitting                                                                                                                                                                                                                              |
| `articles.c`, `counted_nouns.c`, `item_genders.c`, `message_speed.c`, `debug_labels.c`, `keyboard*.tsv`, `stubs.s` | European grammar metadata, message speeds, debug labels, name-entry keyboard tilemaps, and stubs                                                                                                                                                                                                |
