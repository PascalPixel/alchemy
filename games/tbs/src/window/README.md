# Windows & Text (`games/tbs/src/window/`)

This page is a guide to the `games/tbs/src/window/` folder of the Alchemy
project. Its code draws every dialogue box, proportional text line, save menu,
and shared battle or debug screen in Golden Sun: The Broken Seal.

At its core is the window system in `mnWindowSystemUpdate`, paired with a
Huffman message decoder and a proportional text typer. It also builds the Pause
and Save screens, character name entry, shared battle command menus, and the
debug overlays used across the game's engines.

Whenever a villager's portrait slides up beside a zooming border and text types
out letter by letter, this code does the work without stalling the game loop.
The sections below cover the decoding and typing mechanics, the Pause and Save
UI, and a full file map. The conceptual architecture is described in
[Dialogue, Menus & Shops](../../../../docs/tbs/ui.md).

## How it works, and decoding

![Isaac talks to Garet's sister in Vale: her portrait appears beside a window typing text letter by letter with a bobbing advance arrow](https://alchemy.pascalpixel.com/guides/window/talk.gif)

- **Window capacity (`window_windows.c`):** `WINDOW_COUNT` is **12** in `tbs-ja`
  and **8** in international editions. `mnWindowSystemUpdate` steps border
  zooms, advances up to 3 active messages per tick, and queues the tilemap
  without ever calling `slSynch()`.
- **Message decoding (`window_decode.c`, `message_decode.s`):** Unpacks Huffman
  strings from [`../../text/`](../../text) into a **512-entry 16-bit ring
  buffer** (`textBuf`). As it decodes, it resolves state blanks
  (`{actor_name:2}`), reorderable typed arguments (`{argument_signed_number}`),
  and European grammar metadata (`articles.c`, `counted_nouns.c`,
  `item_genders.c`) while passing control codes (`{page_break}`, `{end_wait}`)
  to the typer.
- **Typing and rendering (`window_typing.c`, `window_measure.c`,
  `glyph_arm.c`):** Justifies lines against proportional widths from
  [`../graphics/`](../graphics/README.md), rendering through OAM sprites on the
  field, a shared sprite-free tile strip in battle, or instant direct-tile blits
  in menus.

## Pause menu and saving UI

![Isaac opens the Pause menu by Vale's river, picks Save your quest, chooses slot 1, and sees the save confirmation](https://alchemy.pascalpixel.com/guides/window/save.gif)

`window_settings_menu.c` implements Save, Sleep, and global Settings (every box
shares one palette). `screens/save.c` drives Save and the File Screen slot list
from compact summary headers without reading full save slots (see
[System library](../system/README.md#flash-chip-hardware) for flash write
safety).

## File map

| File(s)                                                                                    | Role                                                                                        |
| ------------------------------------------------------------------------------------------ | ------------------------------------------------------------------------------------------- |
| `window_internal.h`                                                                        | Window state, layout and drawing helpers                                                    |
| `message_codes.h`, `decoded_text.h`                                                        | Control codes before and after the message decoder expands the text                         |
| `screens/command_row.h`, `screens/battle_menu.h`                                           | Animated command icons and battle list layout                                               |
| `window_windows.c`, `window_borders.c`, `window_icons.c`, `window_sprites.c`               | Window lifecycle, zoom borders, icons, portraits, and cursor sprites                        |
| `window_decode.c`, `window_messages.c`, `window_typing.c`, `window_measure.c`              | Huffman decoding, message queue, per-tick typing, and right-edge justification              |
| `window_glyphs.c`, `window_text_tiles.c`, `window_selection.c`, `window_shortcuts.c`       | Glyph blitting, tile-strip text, list selectors, and shortcut bindings                      |
| `window_settings_menu.c`, `screens/save.c`                                                 | Pause menu settings, Sleep, Save workflow, and File Screen summaries                        |
| `screens_internal.h`, `screens/battle_*.c`                                                 | Shared battle menus (command row, Psynergy, Djinn, Item, Summon, target cursor, and status) |
| `screens/party_status.c`, `screens/name_entry.c`, `screens/icon_menu.c`, `screens/debug.c` | Party status panel, name entry, icon menus, joined and link timers, and debug windows       |
| `message_decode.s`, `glyph_arm.c`, `decompress_4bpp.s`, `expand_*.s`, `tile_expand.inc`    | Fast ARM assembly Huffman decoding and 1bpp-to-4bpp glyph blitting                          |
| `articles.c`, `counted_nouns.c`, `item_genders.c`, `message_speed.c`, `keyboard*.tsv`      | European grammar tables, message speeds, debug labels, name-entry keyboards, and `stubs.s`  |
