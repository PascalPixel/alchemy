# Field Menus, Intro & Credits (`games/tla/src/menu/`)

This page is a guide to the `games/tla/src/menu/` folder of the Alchemy project,
where the field menu system, opening intro, and ending credits of Golden Sun:
The Lost Age are all kept.

Opening the menu on the field runs the code here for Psynergy, Djinn, Item, and
Status, all expanded for an eight-member party with four characters per page
plus sorting, reorder, and reference shortcuts. This folder also holds two
standalone resident modules for the pre-Title intro sequence and the ending
credits.

The sections below give implementation notes on the Start-to-close unwind, live
Djinn stat previews, and the self-playing Echo tutorial, followed by a file map
of every source file. The conceptual architecture is described in
[Dialogue, Menus & Shops](../../../../docs/tla/ui.md#call-stack-8-member-field-menus).

## Implementation notes and TLA shortcuts

![Pressing Start two prompts deep inside TLA's Psynergy menu closes every nested window at once](https://alchemy.pascalpixel.com/tla/guides/menu/menu-start.gif)

- **Start-to-close unwind:** A small event watches for `Start` and sets one
  shared unwind flag. Every nested blocking prompt treats that flag as `B`,
  backing out to the icon bar from any depth.
- **Party-only vs. deferred field actions (`menu_use.c`):** Healing, equipping,
  and Djinn swaps run directly inside the menu. World-affecting Psynergy writes
  a request into `FIELD_STATE` and unwinds so `fdEngineRun` casts it on the
  field.
- **Live-copy Djinn preview (`menu_djinn_preview.c`):** Clones the character's
  `UNIT`, applies the actual Djinni change, calls `gmUnitCalculate`
  ([Game logic & tables](../game/README.md)), shows exact stat and class diffs,
  and restores the clone if cancelled.
- **Self-playing Echo tutorial:** When Echo joins near Daila, the real Djinn
  screen opens and feeds synthetic button presses roughly 1.5 seconds apart.
- **8-member pagination and convenience shortcuts:** Character selectors
  paginate four characters per page. Status lets `L` and `R` reorder the active
  front four, Item adds `L + A` sorting and hold-`R` equipped-gear preview, and
  Djinn adds a 7-topic `Select` reference screen. Cursor positions persist per
  character in heap-allocated `MenuState`.

## File map

| File(s)                                                                                              | Role                                                                                                                 |
| ---------------------------------------------------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------------- |
| `menu_internal.h`                                                                                    | Cursor, icon and status panel conventions shared by field menus                                                      |
| `item_state.h`, `psynergy_state.h`                                                                   | Screen layouts within the shared menu heap slot                                                                      |
| `djinn_internal.h`                                                                                   | Djinn tutorial steps and the border tile used in the preview                                                         |
| `menu_psynergy.c`, `menu_item.c`, `menu_status.c`                                                    | Psynergy (`L` and `R` shortcuts), paginated Item (`L + A` sort, hold `R`), and 3-page Status (`L` and `R` reorder)   |
| `menu_djinn.c`, `menu_djinn_preview.c`, `menu_djinn_figures.c`                                       | Djinn screen, seven help topics, stat preview and party figures                                                      |
| `menu_use.c`, `menu_shared.c`, `menu_icons.c`, `menu_tables.c`, `*_strings.c`, `menu_tiles.list.tsv` | Action dispatch, shared prompt helpers, icons, tables, strings, and `stubs.s`                                        |
| `title_intro.c`, `title_stubs.s`                                                                     | Standalone resident module for the pre-Title intro (publisher and Camelot logos, vertical valley pan, logo assembly) |
| `credits.c`, `credits_background_decode.s`, `credits_stubs.s`                                        | Standalone resident module for the ending staff roll, scrolling Book One prologue crawl, and ending image scroll     |
