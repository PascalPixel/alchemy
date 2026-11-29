# Field Menus, Intro & Credits (`games/tla/src/menu/`)

This folder implements The Lost Age's paginated 8-member field menu (Psynergy,
Djinn, Item, Status) alongside two standalone resident modules for the pre-Title
intro and ending credits. For the conceptual architecture, see
[Dialogue, Menus & Shops](../../../../docs/tla/ui.md#call-stack-8-member-field-menus).

## Implementation notes and TLA shortcuts

![Pressing Start two prompts deep inside TLA's Psynergy menu closes every nested window at once](https://alchemy.pascalpixel.com/tla/guides/menu/menu-start.gif)

- **Start-to-close unwind:** A small event watches for `Start` and sets one
  shared unwind flag that every nested blocking prompt treats as `B`, backing
  out cleanly to the icon bar from any depth.
- **Party-only vs. deferred field actions (`menu_use.c`):** Healing, equipping,
  and Djinn swaps run inside the menu; world-affecting Psynergy writes a request
  into `FIELD_STATE` and unwinds so `fdModeRun` casts it on the field.
- **Live-copy Djinn preview (`menu_djinn_preview.c`):** Clones the character's
  `UNIT`, applies the Djinni change for real, calls `gmUnitCalculate`
  ([Game logic & tables](../game/README.md)), displays exact stat/class diffs,
  and restores the clone if canceled.
- **Self-playing Echo tutorial:** When Echo joins near Daila, the real Djinn
  screen opens and feeds synthetic button presses roughly 1.5 seconds apart.
- **8-member pagination & QoL shortcuts:** Selectors paginate 4 characters per
  page; Status lets `L`/`R` reorder the active front four; Item adds `L + A`
  sorting and hold-`R` equipped-gear preview; Djinn adds a 7-topic `Select`
  reference screen. Cursor positions persist per character in heap-allocated
  `MenuState`.

## File map

| File(s)                                                                                       | Role                                                                                                             |
| --------------------------------------------------------------------------------------------- | ---------------------------------------------------------------------------------------------------------------- |
| [`menu.c`](menu.c), `menu_internal.h`                                                         | Parent translation unit `#include`ing the field menu parts in ROM order                                          |
| `menu_psynergy.c`, `menu_item.c`, `menu_status.c`                                             | Psynergy (`L`/`R` shortcuts), paginated Item (`L + A` sort, hold `R`), and 3-page Status (`L`/`R` party reorder) |
| `menu_djinn.c`, `menu_djinn_preview.c`                                                        | Djinn screen (`Select` 7-topic help) and live-copy stat preview                                                  |
| `menu_use.c`, `menu_shared.c`, `menu_icons.c`, `menu_tables.c`, `*_strings.c`, `menu_tiles.s` | Action dispatch, shared prompt helpers, icons, tables, strings, and `stubs.s`                                    |
| `title_intro.c`, `title_intro_tables.c`, `logo.c`, `title_stubs.s`                            | Standalone resident module for the pre-Title intro (publisher/Camelot logos, vertical valley pan, logo assembly) |
| `credits.c`, `credits_background_*.s`, `ending_image_*.s`, `credits_stubs.s`                  | Standalone resident module for the ending staff roll, scrolling Book One prologue crawl, and ending image scroll |
