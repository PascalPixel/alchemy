# Windows & Text (`games/tbs/src/window/`)

Every bordered box in The Broken Seal and every line of text typed into it runs
through this folder, from the one-event window engine (`mnWindowSystemUpdate`)
to Huffman decoding, proportional typing, the Pause menu, saving, and shared UI
screens. For the conceptual architecture, see
[Dialogue, Menus & Shops](../../../../docs/tbs/ui.md).

## Window animations and `mnWindowSystemUpdate`

![A villager's dialogue window in Vale zooms open from its centre, displays her portrait, types out her line, and shrinks away on A](https://alchemy.pascalpixel.com/guides/window/window-zoom.gif)

A [window](../../../../docs/tbs/glossary.md#window-and-message) splits cleanly
between hardware layers: its border and fill are tiles on the reserved window
background layer, while its portrait, pointing hand, and field letters are OAM
sprites borrowed until the window closes. Callers only request an open or close
— `mnWindowSystemUpdate` (`window_windows.c`) runs as a single per-tick event
that steps every zooming border, advances up to three active messages, and
draws, so windows keep animating while calling scripts stand still.
`WINDOW_COUNT` is **12** in `tbs-ja` and **8** in international editions.

## Decoding messages and European grammar

![Isaac asks Bilibin's innkeeper for a room: the price blank is filled in alongside Yes/No and Your Coins](https://alchemy.pascalpixel.com/guides/window/message-blanks.gif)

Messages live in [`../../text/`](../../text) (one `.po` file per language) and
are packed on the cartridge with Huffman coding. Before the first glyph appears,
`window_decode.c` unpacks the entire message into a **512-entry 16-bit ring
buffer** (`textBuf`) and expands its placeholders:

```text
You guys are so lucky, {actor_name:2}.
{argument_actor_name:1} takes {argument_signed_number} damage!
```

State blanks read party data directly, while argument blanks consume queued
typed values in caller order — letting translations reorder placeholders freely.
Control codes (`{page_break}`, `{end_wait}`, pauses, color changes) stay in
`textBuf` for the typer. European editions also track `{article_class:N}`
prefixes, trailing `s` (or `s`/`z` in German), and post-sentence capitalization.

## Typing and three text rendering paths

![Isaac talks to Garet's sister in Vale: her portrait appears beside a window typing text letter by letter with a bobbing advance arrow](https://alchemy.pascalpixel.com/guides/window/talk.gif)

Each tick, `window_typing.c` advances the pen according to the message speed
setting without ever calling `sySynch()`. Before typing each line,
`window_measure.c` sums proportional widths from
[`../graphics/`](../graphics/README.md) and widens spaces slightly to justify
the right margin. Letters reach the screen through three distinct paths:

- **Field dialogue:** Each glyph is an OAM sprite on the window, allowing shake
  effects at the cost of sprite slots.
- **Battle log:** Glyphs paint into one shared run of tiles so fighters keep
  their OAM sprites.
- **Instant menu labels:** Glyphs paint directly as tiles into the window.

## Pause menu and saving UI

![Isaac opens the Pause menu by Vale's river, picks Save your quest, chooses slot 1, and sees the save confirmation](https://alchemy.pascalpixel.com/guides/window/save.gif)

`window_settings_menu.c` implements Start's Pause menu (Save, Sleep, and global
Settings — every window shares one palette, so changing the window color retools
all of them at once). `screens_save.c` drives Save and the File Screen slot
list, reading compact summary headers instead of loading full save slots (for
flash write safety, see
[System library](../system/README.md#flash-chip-hardware)).

## File map

| File(s)                                                                                                            | Role                                                                                                                                                                                                                                                                                            |
| ------------------------------------------------------------------------------------------------------------------ | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `window.c`, `window_internal.h`                                                                                    | Core window object: `window_windows.c`, `window_borders.c`, `window_decode.c`, `window_messages.c`, `window_typing.c`, `window_measure.c`, `window_glyphs.c`, `window_text_tiles.c`, `window_icons.c`, `window_sprites.c`, `window_selection.c`, `window_settings_menu.c`, `window_shortcuts.c` |
| `screens.c`, `screens_internal.h`                                                                                  | Shared UI screens: `screens_save.c`, `screens_battle_*.c` (command row, Psynergy/Djinn/Item/Summon menus, targets, status), `screens_party_status.c`, `screens_name_entry.c`, `screens_icon_menu.c`, `screens_joined.c`, `screens_link_timer.c`, `screens_debug.c`                              |
| `message_decode.s`, `glyph_arm.c`, `decompress_4bpp.s`, `expand_opaque.s`                                          | Fast assembly/ARM Huffman decoding and 1bpp-to-4bpp glyph blitting                                                                                                                                                                                                                              |
| `articles.c`, `counted_nouns.c`, `item_genders.c`, `message_speed.c`, `debug_labels.c`, `keyboard*.tsv`, `stubs.s` | European grammar metadata, message speeds, debug labels, name-entry keyboard tilemaps, and stubs                                                                                                                                                                                                |
