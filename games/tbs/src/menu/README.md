# Field Menus, Intro & Credits (`games/tbs/src/menu/`)

Code reference for The Broken Seal's call-stack field menu (Psynergy, Djinn,
Item, Status) and two standalone resident modules: the pre-Title intro
(`title_intro.c`) and ending credits (`credits.c`). For the conceptual
architecture, see
[Dialogue, Menus & Shops](../../../../docs/tbs/ui.md#call-stack-field-menus).

## Key behaviors

![Isaac is two prompts deep in the Psynergy screen when pressing Start unwinds every nested window back to the icon row](https://alchemy.pascalpixel.com/guides/menu/menu-start.gif)

- **Start-to-close unwind:** A small event watching for `Start` sets a flag that
  every nested prompt treats as `B`, unwinding any prompt depth cleanly back to
  the icon bar.
- **Party-only vs. deferred world actions (`menu_use.c`):** Healing, equipping,
  and Djinn swaps run inside the menu; field Psynergies record a request in
  `FieldStateWork` and unwind so `fdModeRun` executes on the field.
- **Live-copy Djinn preview (`menu_djinn_preview.c`):** Clones the character's
  `UNIT`, applies the Djinni change, calls `gmUnitCalculate`
  ([Game logic & tables](../game/README.md)), displays exact stat diffs, and
  restores the clone if canceled.
- **Self-playing Flint tutorial:** Opens the real Djinn screen and feeds
  synthetic button presses ~1.5 s apart.
- **Persistent cursors (`MenuState`):** Kept in a heap slot so reopening a
  character's menu lands on their previous cursor.

## File map

| File(s)                                                                                                                             | Role                                                                                                                  |
| ----------------------------------------------------------------------------------------------------------------------------------- | --------------------------------------------------------------------------------------------------------------------- |
| `menu.c`                                                                                                                            | Parent translation unit `#include`ing the field menu parts in ROM order                                               |
| `menu_psynergy.c`, `menu_item.c`, `menu_djinn.c`, `menu_djinn_preview.c`, `menu_djinn_figures.c`, `menu_status.c`                   | The four field menu screens (Psynergy + `L`/`R` shortcuts, Item's 6 greyed/active commands, Djinn, 3-page Status)     |
| `menu_use.c`, `menu_shared.c`, `menu_icons.c`, `menu_tables.c`, `menu_strings.c`, `djinn_menu_strings.c`, `menu_tiles.s`, `stubs.s` | Action dispatch, shared prompt helpers, icons, tables, and `menu` module stubs                                        |
| `title_intro.c`, `title_stubs.s`                                                                                                    | Standalone resident module for the pre-Title opening sequence                                                         |
| `credits.c`, `credits_stubs.s`, `credits_background_*.s`                                                                            | Standalone resident module for the ending staff roll (crossfading 128-color battle backgrounds behind scrolling text) |
