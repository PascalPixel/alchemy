# Field Menus, Intro & Credits (`games/tla/src/menu/`)

The Lost Age's paginated 8-member field menu — the icon bar opened by A or
Select and its Psynergy, Djinn, Item, and Status screens — runs as plain nested
C calls rather than a state machine, alongside two standalone resident modules
for the pre-Title intro (`title_intro.c`) and ending credits / Book One prologue
crawl (`credits.c`). For the conceptual architecture, see
[Dialogue, Menus & Shops](../../../../docs/tla/ui.md#call-stack-8-member-field-menus).

## Call-stack 8-member screens and TLA shortcuts

![Felix opens the field menu in Daila, moves along the icon row to Status, and closes back out with B](https://alchemy.pascalpixel.com/tla/guides/menu/menus.gif)

Opening the field menu pauses scene events, hides actors (except scene events
flagged to keep running), and calls the menu function directly on the C call
stack. Party-only actions run inside `menu_use.c`, while world-affecting
Psynergy leaves a request in `FIELD_STATE` and returns so `fdModeRun` casts it
on the field. Cursor positions persist per character in heap-allocated
`MenuState`.

For an 8-member party, TLA paginates selectors 4 members per page and adds four
quality-of-life shortcuts: `L`/`R` on Status reorders the active front four,
`L + A` sorts a character's pack in Item, holding `R` in Item previews equipped
gear, and `Select` in Djinn opens a 7-topic reference help screen.

## Start-to-close unwind

![Pressing Start two prompts deep inside TLA's Psynergy menu closes every nested window at once](https://alchemy.pascalpixel.com/tla/guides/menu/menu-start.gif)

No prompt tracks its call depth: a small event watches for `Start` and sets one
shared unwind flag that every nested prompt treats as `B`, backing out cleanly
to the icon bar from any depth.

## Live-copy Djinn preview and Echo's tutorial

![Felix opens the Djinn screen and previews setting Echo on Standby, showing live recalculated HP, PP, and Attack changes before confirming](https://alchemy.pascalpixel.com/tla/guides/menu/djinn-standby.gif)

- **Exact stat previews (`menu_djinn_preview.c`):** Clones the character's
  `UNIT`, applies the Djinni change for real, calls `gmUnitCalculate`
  ([Game logic & tables](../game/README.md)), displays the exact stat arrows and
  class shift, and restores the clone if canceled.
- **Self-playing Echo tutorial:** When Echo joins near Daila, the real Djinn
  screen opens and feeds synthetic button presses roughly 1.5 seconds apart.

## File map

| File(s)                                                                                                                                                       | Role                                                                                                                                                                                                   |
| ------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| `menu.c`, `menu_internal.h`                                                                                                                                   | Parent translation unit `#include`ing the field menu parts in ROM order                                                                                                                                |
| `menu_psynergy.c`, `menu_item.c`, `menu_djinn.c`, `menu_djinn_preview.c`, `menu_status.c`                                                                     | The four field menu screens and live-copy Djinni change preview                                                                                                                                        |
| `menu_use.c`, `menu_shared.c`, `menu_icons.c`, `menu_tables.c`, `menu_strings.c`, `djinn_menu_strings.c`, `status_panel_strings.c`, `menu_tiles.s`, `stubs.s` | Party-only vs. deferred-field dispatch, shared prompt helpers, icons, tables, and `menu` module stubs                                                                                                  |
| `title_intro.c`, `title_intro_tables.c`, `logo.c`, `title_stubs.s`                                                                                            | Standalone resident module for the pre-Title intro (publisher/Camelot logos, vertical valley pan, logo assembly)                                                                                       |
| `credits.c`, `credits_background_*.s`, `ending_image_*.s`, `credits_stubs.s`                                                                                  | Standalone resident module for the ending staff roll (crossfading 128-color battle backgrounds), the scrolling Book One prologue crawl (`Ages ago, or so the stories...`), and the ending image scroll |
