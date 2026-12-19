# Field Menus, Intro & Credits (`games/tbs/src/menu/`)

This page is a guide to the `games/tbs/src/menu/` folder of the Alchemy project.
Its code drives the field menu for Psynergy, Djinn, Items, and Status alongside
the opening title sequence and ending credits.

When `Select` or `A` is pressed in an open spot on the field, this folder's
call-stack menu opens over the map. From it, the player can cast healing
Psynergy, swap Djinn, manage gear, or inspect character stats. Two standalone
resident modules also live alongside it here: one for the pre-Title opening
sequence and one for the ending credits.

The sections below cover how the menu unwinds nested prompts on a single `Start`
press, previews live Djinn stat changes, and runs the self-playing Flint
tutorial, followed by the full file map. The conceptual architecture is
described in
[Dialogue, Menus & Shops](../../../../docs/tbs/ui.md#call-stack-field-menus).

## Implementation notes

![Isaac is two prompts deep in the Psynergy screen when pressing Start unwinds every nested window back to the icon row](https://alchemy.pascalpixel.com/guides/menu/menu-start.gif)

- **Start-to-close unwind:** A small event watches for `Start` and raises one
  flag that every nested blocking prompt treats as `B`, unwinding any prompt
  depth back to the icon bar without tracking depth.
- **Party-only vs. deferred field actions (`menu_use.c`):** Healing, equipping,
  and Djinn swaps run inside the menu. Field Psynergy writes a request into
  `FieldStateWork` and unwinds so `fdEngineRun` casts it on the field.
- **Live-copy Djinn preview (`menu_djinn_preview.c`):** Clones the character's
  `UNIT`, actually applies the Djinni change, calls `gmUnitCalculate`
  ([Game logic & tables](../game/README.md)), renders exact stat and class
  arrows, and restores the clone if cancelled.
- **Self-playing Flint tutorial:** Opens the real Djinn screen and feeds
  synthetic button presses roughly 1.5 seconds apart.
- **Persistent cursors (`MenuState`):** Heap-allocated state preserves each
  character's last cursor position across reopenings. While the menu is open,
  scene actors hide and unmarked overlay events pause.

## File map

| File(s)                                                                          | Role                                                                                                 |
| -------------------------------------------------------------------------------- | ---------------------------------------------------------------------------------------------------- |
| `menu_internal.h`                                                                | Cursor, icon and status panel conventions shared by field menus                                      |
| `item_state.h`, `psynergy_state.h`, `status_state.h`                             | Screen layouts within the shared menu heap slot                                                      |
| `djinn_internal.h`                                                               | Djinn tutorial steps and the border tile used in the preview                                         |
| `menu_psynergy.c`, `menu_item.c`, `menu_status.c`                                | Psynergy (`L` and `R` shortcuts), Item (6 greyed-out and active commands), and 3-page Status screens |
| `menu_djinn.c`, `menu_djinn_preview.c`, `menu_djinn_figures.c`                   | Djinn screen, live-copy stat preview, and character Djinn figures                                    |
| `menu_use.c`, `menu_shared.c`, `menu_icons.c`, `menu_tables.c`, `menu_strings.c` | Action dispatch, shared prompt helpers, icons, tables, strings, `menu_tiles.list.tsv`, and `stubs.s` |
| `title_intro.c`, `title_stubs.s`                                                 | Standalone resident module for the pre-Title opening sequence                                        |
| `credits.c`, `credits_stubs.s`, `credits_background_*.s`                         | Standalone resident module for the ending staff roll (crossfading 128-colour battle backgrounds)     |
