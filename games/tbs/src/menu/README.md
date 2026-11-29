# Field Menus, Intro & Credits (`games/tbs/src/menu/`)

The Broken Seal's field menu — the icon bar opened by A or Select and its
Psynergy, Djinn, Item, and Status screens — runs as plain nested C calls rather
than a state machine, alongside two standalone resident modules for the title
intro (`title_intro.c`) and ending credits (`credits.c`). For the conceptual
architecture, see
[Dialogue, Menus & Shops](../../../../docs/tbs/ui.md#call-stack-field-menus).

## Call-stack screens

![Isaac opens the field menu in Vale, steps along the icon bar, flips through Status pages, and backs out with B](https://alchemy.pascalpixel.com/guides/menu/menus.gif)

When the player opens the menu, the field engine pauses scene events, hides
actors (except scene events marked to keep running), and calls the menu function
directly — standing on that line until the menu returns. Each screen loops over
a handful of questions (`Whose Psynergy?`, `Which Psynergy?`,
`Use it on whom?`), each polling buttons inside `sySynch(1)`. Party-only actions
(healing, equipping, Djinn swaps) run inside `menu_use.c`, while world-affecting
Psynergy writes a request into `FieldStateWork` and returns so `fdModeRun` casts
it on the field. Cursor memory persists in a heap-allocated `MenuState` so
reopening a character's pack lands where you left off.

## Start-to-close unwind

![Isaac is two prompts deep in the Psynergy screen when pressing Start unwinds every nested window back to the icon row](https://alchemy.pascalpixel.com/guides/menu/menu-start.gif)

No prompt tracks how many layers deep the menu is. A small event watches for
`Start` and raises a single flag; every nested question treats that flag as `B`,
unwinding any depth cleanly back to the icon bar.

## Live-copy Djinn preview and Flint's tutorial

![Isaac picks Standby on Flint in the Djinn screen and sees an exact stat-change preview before confirming](https://alchemy.pascalpixel.com/guides/menu/djinn-standby.gif)

- **Exact stat previews (`menu_djinn_preview.c`):** Rather than estimating how
  changing a Djinni shifts class, stats, and Psynergy, the screen clones the
  character's `UNIT`, applies the real change, calls `gmUnitCalculate`
  ([Game logic & tables](../game/README.md)), renders the stat arrows, and
  restores the copy if canceled.
- **Self-playing Flint tutorial:** When Flint joins, no separate lesson UI
  exists — the real Djinn screen opens and feeds synthetic button presses
  roughly 1.5 seconds apart.

## File map

| File(s)                                                                                                                             | Role                                                                                                                  |
| ----------------------------------------------------------------------------------------------------------------------------------- | --------------------------------------------------------------------------------------------------------------------- |
| `menu.c`                                                                                                                            | Parent translation unit `#include`ing the field menu parts in ROM order                                               |
| `menu_psynergy.c`, `menu_item.c`, `menu_djinn.c`, `menu_djinn_preview.c`, `menu_djinn_figures.c`, `menu_status.c`                   | The four field menu screens (Psynergy + `L`/`R` shortcuts, Item's 6 greyed/active commands, Djinn, 3-page Status)     |
| `menu_use.c`, `menu_shared.c`, `menu_icons.c`, `menu_tables.c`, `menu_strings.c`, `djinn_menu_strings.c`, `menu_tiles.s`, `stubs.s` | Action dispatch, shared prompt helpers, icons, tables, and `menu` module stubs                                        |
| `title_intro.c`, `title_stubs.s`                                                                                                    | Standalone resident module for the pre-Title opening sequence                                                         |
| `credits.c`, `credits_stubs.s`, `credits_background_*.s`                                                                            | Standalone resident module for the ending staff roll (crossfading 128-color battle backgrounds behind scrolling text) |
