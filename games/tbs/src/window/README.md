# Windows

This folder implements The Broken Seal's window animation and typing event
(`mnWindowSystemUpdate`), Huffman message decoder, text typer/measurer, Pause
menu, saving UI, and shared UI screens borrowed by battles, menus, and debug
tools. For the high-level architecture, see
[The menu engine](../../../../docs/tbs/interface.md).

## Windows

![Slowed-down view of a dialogue box in Vale growing from its center to full size, displaying text, and shrinking back to its center on close](https://alchemy.pascalpixel.com/guides/window/window-zoom.gif)

A [window](../../../../docs/tbs/glossary.md#window-and-message) combines tiles
on the UI background layer (border and fill) with sprites or tile strips owned
by the window (glyphs, portrait, cursor hand). `WINDOW_COUNT` is **12** in the
Japanese edition (`tbs-ja`) and **8** in the five international editions.

One per-tick event (`mnWindowSystemUpdate` in `window_windows.c`) steps all
opening/closing animations, advances typing for up to 3 active messages, and
prepares the UI tilemap for VBlank upload — which is why dialogue continues
animating while foreground code blocks in `sySynch(1)`.

## Decoding a message

![Isaac asks Bilibin's innkeeper for a room; the night's price is dynamically filled into the sentence beside Yes/No and Your Coins](https://alchemy.pascalpixel.com/guides/window/message-blanks.gif)

All localized text lives in [`../../text/`](../../text) (`en.po`, `ja.po`,
`de.po`, `es.po`, `fr.po`, `it.po`), compressed on the cartridge with Huffman
coding. Before typing begins, `window_decode.c` decompresses the full message
into a **512-entry 16-bit ring buffer** (`textBuf`), filling dynamic
placeholders:

```text
You guys are so lucky, {actor_name:2}.
{argument_actor_name:1} takes {argument_signed_number} damage!
```

- **State placeholders** pull values directly from game state (such as a
  character's custom name).
- **Typed arguments** pop caller-supplied values by type so translations can
  reorder blanks freely.
- **European grammar tags** (`{article_class:N}`, trailing `s`/`z` checks,
  sentence capitalization) handle gendered articles and grammar in German,
  French, Spanish, and Italian.
- **Control codes** (`{page_break}`, `{end_wait}`, pauses, color changes) remain
  in `textBuf` for the typer.

## Typing and text rendering backends

![Isaac talks to Garet's sister in Vale: her portrait appears beside a window typing text letter by letter with a bobbing advance arrow](https://alchemy.pascalpixel.com/guides/window/talk.gif)

Each tick, `window_typing.c` and `window_measure.c` measure each line for
right-edge justification and advance the pen by proportional glyph widths (from
[Graphics](../graphics/README.md)). Letters reach the screen via three backends:

- **Field dialogue:** One OAM sprite per glyph (supports shaking letters,
  limited by OAM budget).
- **Battle log:** Painted into a shared tile strip (static, consumes zero
  sprites).
- **Static menu labels:** Painted as tiles directly into the window
  instantaneously.

## Saving and shared screens

![Isaac opens the Pause menu by Vale's river, picks Save your quest, chooses slot 1, and sees the save confirmation](https://alchemy.pascalpixel.com/guides/window/save.gif)

Start opens the Pause menu (`window_settings_menu.c`, `screens_save.c`): Save,
Sleep, and Settings (Window Color, Message Speed, Idle Sleep). The File Screen
lists all three slots from their compact summary headers without reading full
saves ([Saving](../system/README.md#saving)).

## File map

| File(s)                                                                                                            | Role                                                                                                                                                                                                                                                                                                     |
| ------------------------------------------------------------------------------------------------------------------ | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `window.c`, `window_internal.h`                                                                                    | Core window object including `window_windows.c`, `window_borders.c`, `window_decode.c`, `window_messages.c`, `window_typing.c`, `window_measure.c`, `window_glyphs.c`, `window_text_tiles.c`, `window_icons.c`, `window_sprites.c`, `window_selection.c`, `window_settings_menu.c`, `window_shortcuts.c` |
| `screens.c`, `screens_internal.h`                                                                                  | Shared screens: `screens_save.c`, `screens_battle_*.c` (command row, Psynergy/Djinn/Item/Summon menus, targets, status), `screens_party_status.c`, `screens_name_entry.c`, `screens_icon_menu.c`, `screens_joined.c`, `screens_link_timer.c`, `screens_debug.c`                                          |
| `message_decode.s`, `glyph_arm.c`, `decompress_4bpp.s`, `expand_opaque.s`                                          | Fast assembly/ARM Huffman decoding and 1bpp-to-4bpp glyph blitting                                                                                                                                                                                                                                       |
| `articles.c`, `counted_nouns.c`, `item_genders.c`, `message_speed.c`, `debug_labels.c`, `keyboard*.tsv`, `stubs.s` | European grammar metadata, speeds, debug labels, name-entry keyboards, and stubs                                                                                                                                                                                                                         |
