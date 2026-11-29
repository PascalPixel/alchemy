# Windows & Text (`games/tla/src/window/`)

Every bordered box in The Lost Age and every line of text typed into it runs
through this folder: the 12-window UI engine (`mnWindowSystemUpdate` and
`mnWindowSystemUpdateBattle`), the first-order Markov context-Huffman decoder
(`mnMessageDecode`), proportional text measurement, the Pause menu, saving UI,
and shared battle/menu/debug screens. For the conceptual architecture, see
[Dialogue, Menus & Shops](../../../../docs/tla/ui.md).

## Window animations and the two window events

![A guest's window in Daila's inn zooms open from its centre, types two pages of text, and shrinks back away](https://alchemy.pascalpixel.com/tla/guides/window/window-zoom.gif)

A [window](../../../../docs/tla/glossary.md#window-and-message) splits across
hardware layers: its border and fill live on the reserved window background
layer, while its portrait, pointing hand, and field letters are OAM sprites
returned when the window closes. Callers only request a window
(`mnWindowCreate`); `mnWindowSystemUpdate` runs each tick to step
opening/closing zooms, advance open messages, and draw — with
**`WINDOW_COUNT = 12` across all six language editions**. In battle,
`mnWindowSystemUpdateBattle` runs all three steps while
`RamHeapSlots->battleMenuState != 0`, and runs `mnMessageUpdateAll()` alone
otherwise (at 8 characters per tick).

## Context-Huffman decoding and placeholders

![Felix asks Daila's innkeeper for a room: the room price fills in alongside Yes/No and Your Coins](https://alchemy.pascalpixel.com/tla/guides/window/message-blanks.gif)

Text lives in [`../../text/`](../../text) (one `.po` file per language). On the
cartridge, TLA compresses strings with **first-order Markov context-Huffman**
coding: there is a separate Huffman tree for each previous character, so the
character just decoded selects the tree for the next one. `mnMessageDecode`
(`window_decode.c`) unpacks the full message into a **512-entry 16-bit ring
buffer** (`textBuf`) and expands blanks before the first letter appears:

```text
Ah! {actor_name:5}, you're awake!
{argument_actor_name:1} takes {argument_signed_number} damage!
```

State blanks read party data directly, while argument blanks consume queued
typed values in caller order so translations can reorder phrases freely. Control
codes (`{page_break}`, `{end_wait}`, pauses, color switches) stay in `textBuf`
for the typer. European editions also track articles, counted nouns, item
genders, and post-sentence capitalization.

## Typing and three text rendering paths

![Felix talks to the man by the pond in Daila as text types out letter by letter with a bobbing advance arrow](https://alchemy.pascalpixel.com/tla/guides/window/talk.gif)

Each tick, `window_typing.c` advances the pen according to the message speed
setting (or 8 chars/tick in battle) without ever calling `sySynch()`.
`mnTextMeasureDecoded` (`window_measure.c`) sums proportional glyph widths from
[`../graphics/`](../graphics/README.md) to justify lines at the right edge:

- **Field dialogue:** Each letter is an OAM sprite so text can shake, trading
  sprite slots for flexibility.
- **Battle log:** Letters paint into a shared tile strip so fighters keep their
  OAM sprites.
- **Instant menu labels:** Labels paint directly as tiles into their window.

## Pause menu and saving UI

![The Pause menu in Daila opens Save your quest, selects slot 1, and confirms Your game was saved](https://alchemy.pascalpixel.com/tla/guides/window/save.gif)

Start opens the Pause menu (`screens_pause_menu.c`, `window_settings_menu.c`)
for Save, Sleep, and global Settings (all windows share one palette, so
recoloring updates every box at once). Two game flags let restricted scenes
refuse saving with `Cannot save here` or `This is no place for that!`.
`screens_save.c` drives Save and the File Screen slot list from compact summary
headers without reading full save slots (for flash write safety, see
[System library](../system/README.md#saving-and-flash)).

## File map

| File(s)                                                                                                                          | Role                                                                                                                                                                                                                                                                                                                                                                     |
| -------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| `window.c`, `window_internal.h`                                                                                                  | Core window object: `window_windows.c`, `window_borders.c`, `window_decode.c`, `window_messages.c`, `window_typing.c`, `window_measure.c`, `window_glyphs.c`, `window_text_tiles.c`, `window_icons.c`, `window_sprites.c`, `window_selection.c`, `window_settings_menu.c`, `window_shortcuts.c`, `window_debug.c`                                                        |
| `screens.c`, `screens_internal.h`                                                                                                | Shared UI screens: `screens_save.c`, `screens_pause_menu.c`, `screens_battle_*.c` (command row, Psynergy/Djinn/Item/Summon menus, Djinni preview, target cursor, reserve switcher, status), `screens_party_status.c`, `screens_name_entry.c`, `screens_icon_menu.c`, `screens_joined.c`, `screens_link_timer.c`, `screens_debug_destinations.c`, `screens_debug_flags.c` |
| `message_decode.s`, `glyph_arm.c`, `window_spans.c`, `decompress_4bpp*.s`, `expand_*.s`, `lookup_symbol.s`                       | Fast ARM/assembly Huffman decoding, span drawing, and 1bpp-to-4bpp glyph blitting                                                                                                                                                                                                                                                                                        |
| `articles.c`, `counted_nouns.c`, `item_genders.c`, `text_speed.c`, `debug_labels.c`, `keyboard*.tsv`, `progress*.png`, `stubs.s` | European grammar metadata, text speeds, debug labels, localized name-entry keyboards, progress bar graphics, and stubs                                                                                                                                                                                                                                                   |
