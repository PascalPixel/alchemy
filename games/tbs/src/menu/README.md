# Menus

This folder contains The Broken Seal's field menu (Psynergy, Djinn, Item,
Status) along with two standalone resident modules: the **title intro**
(`title_intro.c`) and the **ending credits** (`credits.c`). For the high-level
UI design, see [The menu engine](../../../../docs/tbs/interface.md).

## A screen is code that waits

![Isaac opens the field menu in Vale, steps along the icons to Status, turns pages, and closes back with B](https://alchemy.pascalpixel.com/guides/menu/menus.gif)

![Isaac is two prompts deep in the Psynergy screen when pressing Start unwinds every nested window back to the icon row](https://alchemy.pascalpixel.com/guides/menu/menu-start.gif)

Opening the field menu does not switch game modes: `fdModeRun` hides field
actors, suspends overlay events (unless flagged to keep running), and calls the
menu directly as a blocking C function. Each screen nests prompt calls
(`Whose Psynergy?` → `Which Psynergy?` → `Use on whom?`): `A` calls deeper, `B`
returns up one level, and a small event watching for `Start` sets a flag that
every prompt treats as `B` — unwinding any depth cleanly back to the icon bar.

- **Party-only vs. world actions (`menu_use.c`):** Healing/equipping/Djinn
  changes execute on the spot; field Psynergy (Move, Frost, Reveal) records a
  request in `FieldStateWork` and closes the entire menu so `fdModeRun` runs the
  spell on the field.
- **Live-copy Djinn preview (`menu_djinn_preview.c`):** Rather than estimating
  stat diffs, the Djinn screen clones the character's `UNIT`, applies the real
  change, runs full stat recalculation
  ([The game logic](../game/README.md#unified-unit-records-and-recalculating-stats-from-scratch)),
  displays the arrows, and restores the copy if canceled.
- **Self-playing Flint tutorial:** When Flint demonstrates the Djinn screen, the
  game opens the real screen and injects synthetic button presses ~1.5 s apart.
- **Menu state (`MenuState`):** Stores active windows and per-character cursor
  positions in a heap slot so returning to Garet's items lands where you left
  off.

## File map

| File(s)                                                                                                                             | Role                                                                                                              |
| ----------------------------------------------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------- |
| `menu.c`                                                                                                                            | Parent translation unit `#include`ing the field menu parts in ROM order                                           |
| `menu_psynergy.c`, `menu_item.c`, `menu_djinn.c`, `menu_djinn_preview.c`, `menu_djinn_figures.c`, `menu_status.c`                   | The four field menu screens (Psynergy + `L`/`R` shortcuts, Item's 6 greyed/active commands, Djinn, 3-page Status) |
| `menu_use.c`, `menu_shared.c`, `menu_icons.c`, `menu_tables.c`, `menu_strings.c`, `djinn_menu_strings.c`, `menu_tiles.s`, `stubs.s` | Action dispatch, shared prompt helpers, icons, tables, and stubs                                                  |
| `title_intro.c`, `title_stubs.s`                                                                                                    | Pre-Title opening sequence module                                                                                 |
| `credits.c`, `credits_stubs.s`, `credits_background_*.s`                                                                            | Ending staff roll module (crossfading 128-color battle backgrounds behind scrolling text)                         |
