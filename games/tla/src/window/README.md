# Windows

This folder implements The Lost Age's 12-window animation and typing engine
(`mnWindowSystemUpdate` and `mnWindowSystemUpdateBattle`), context-Huffman
message decoder (`mnMessageDecode`), text typer/measurer, Pause menu, saving UI,
and shared battle/menu/debug screens. For the high-level architecture, see
[The menu engine](../../../../docs/tla/interface.md).

## Windows

![Slowed-down view of an inn guest's window in Daila growing from its center, typing two pages of dialogue, and shrinking back to its center](https://alchemy.pascalpixel.com/tla/guides/window/window-zoom.gif)

A [window](../../../../docs/tla/glossary.md#window-and-message) combines tiles
on the UI background layer (border and fill) with sprites or tile strips owned
by the window (glyphs, portrait, cursor hand). Unlike _The Broken Seal_ (where
international editions dropped from 12 to 8), _The Lost Age_ keeps
`WINDOW_COUNT = 12` across all six language editions.

- **Field window event (`mnWindowSystemUpdate` in `window_borders.c`):** Runs
  once per tick to step all opening/closing window zooms, advance typing for up
  to 3 active messages, and update window sprites while foreground code blocks
  in `sySynch(1)`.
- **Battle window event (`mnWindowSystemUpdateBattle`):** In battle, steps
  window zooms and window sprites only while
  `RamHeapSlots->battleMenuState != 0`, while continuing to advance active
  battle messages (at a fixed 8 characters/tick) even when menu redraws are
  inactive.

## Decoding a message

![Felix asks Daila's innkeeper for a room; the night's price is dynamically filled into the sentence beside Yes/No and Your Coins](https://alchemy.pascalpixel.com/tla/guides/window/message-blanks.gif)

All localized text lives in [`../../text/`](../../text) (`en.po`, `ja.po`,
`de.po`, `es.po`, `fr.po`, `it.po`), compressed on the cartridge with
**context-sensitive Huffman coding**. Before typing begins, `mnMessageDecode`
(`window_decode.c`) decompresses the full message into a **512-entry 16-bit ring
buffer** (`textBuf`), filling dynamic placeholders:

```text
You guys are so lucky, {actor_name:2}.
{argument_actor_name:1} takes {argument_signed_number} damage!
```

- **State placeholders** pull values directly from game state (such as a
  character's custom name).
- **Typed arguments** pop caller-supplied values by type so translations can
  reorder blanks freely.
- **European grammar tags** (`{article_class:N}`, counted nouns, item genders,
  sentence capitalization) handle articles and agreement in German, French,
  Spanish, and Italian.
- **Control codes** (`{page_break}`, `{end_wait}`, pauses, color changes) remain
  in `textBuf` for the typer.

## Typing and text rendering backends

![Felix talks to the man by the pond in Daila: a window opens at the top of the screen, types two pages with a bobbing advance arrow, and closes](https://alchemy.pascalpixel.com/tla/guides/window/talk.gif)

Each tick, `window_typing.c` and `window_measure.c` (`mnTextMeasureDecoded`)
measure lines for right-edge justification and advance the pen by proportional
glyph widths (from [Graphics](../graphics/README.md)). Letters reach the screen
through three backends:

- **Field dialogue:** One OAM sprite per glyph (supports shaking letters,
  limited by OAM budget).
- **Battle log:** Painted into a shared tile strip (static, consumes zero
  sprites).
- **Static menu labels:** Painted as tiles directly into the window
  instantaneously.

## Saving and shared screens

![Felix opens the Pause menu in Daila, picks Save your quest, chooses slot 1, and confirms the 12 KB atomic flash write](https://alchemy.pascalpixel.com/tla/guides/runtime/save.gif)

Pressing `Start` opens the Pause menu (`screens_pause_menu.c`,
`window_settings_menu.c`, `screens_save.c`): Save, Sleep, and Settings (Window
Color, Message Speed, Idle Sleep). Two game flags allow restricted scenes to
block saving with `Cannot save here` or `This is no place for that!`. The File
Screen lists all three slots from their compact summary headers without reading
full 12 KB saves ([Saving](../../../../docs/tla/system.md#saving)).

## File map

| File(s)                                                                                                                          | Role                                                                                                                                                                                                                                                                                                                                                                         |
| -------------------------------------------------------------------------------------------------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `window.c`, `window_internal.h`                                                                                                  | Core window object including `window_windows.c`, `window_borders.c`, `window_decode.c`, `window_messages.c`, `window_typing.c`, `window_measure.c`, `window_glyphs.c`, `window_text_tiles.c`, `window_icons.c`, `window_sprites.c`, `window_selection.c`, `window_settings_menu.c`, `window_shortcuts.c`, `window_debug.c`                                                   |
| `screens.c`, `screens_internal.h`                                                                                                | Shared screens: `screens_save.c`, `screens_pause_menu.c`, `screens_battle_*.c` (command row, Psynergy/Djinn/Item/Summon menus, Djinni preview, target cursor, reserve-member switcher, status), `screens_party_status.c`, `screens_name_entry.c`, `screens_icon_menu.c`, `screens_joined.c`, `screens_link_timer.c`, `screens_debug_destinations.c`, `screens_debug_flags.c` |
| `message_decode.s`, `glyph_arm.c`, `window_spans.c`, `decompress_4bpp*.s`, `expand_*.s`, `lookup_symbol.s`                       | Fast ARM/assembly Huffman decoding, span drawing, and 1bpp-to-4bpp glyph blitting                                                                                                                                                                                                                                                                                            |
| `articles.c`, `counted_nouns.c`, `item_genders.c`, `text_speed.c`, `debug_labels.c`, `keyboard*.tsv`, `progress*.png`, `stubs.s` | European grammar metadata, text speeds, debug labels, localized name-entry keyboards, progress bar graphics, and stubs                                                                                                                                                                                                                                                       |
