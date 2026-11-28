# Menus

This folder contains The Lost Age's paginated 8-member field menu (Psynergy,
Djinn, Item, Status) along with two standalone resident modules: the **title
intro** (`title_intro.c`) and the **ending credits / prologue crawl**
(`credits.c`). For the high-level UI design, see
[The menu engine](../../../../docs/tla/interface.md).

## Call-stack screens and Start-to-close unwinding

![Felix opens the field menu in Daila, steps along the icons to Status, opens the Status screen, and backs out with B](https://alchemy.pascalpixel.com/tla/guides/menu/menus.gif)

![Pressing Start two prompts deep inside TLA's Psynergy menu closes every nested window at once](https://alchemy.pascalpixel.com/tla/guides/menu/menu-start.gif)

Opening the field menu does not switch game modes: `fdModeRun` hides field
actors, suspends overlay events (unless flagged to keep running), and calls the
menu directly as a blocking C function. Each screen nests prompt calls
(`Whose Psynergy?` → `Which Psynergy?` → `Use on whom?`): `A` calls deeper, `B`
returns up one level, and pressing `Start` sets a shared unwind flag that every
prompt treats as `B` — unwinding any depth cleanly back to the icon row.

![Felix opens the Djinn screen and previews setting Echo on Standby, showing live recalculated HP, PP, and Attack changes before confirming](https://alchemy.pascalpixel.com/tla/guides/menu/djinn-standby.gif)

- **Party-only vs. world actions (`menu_use.c`):** Healing, equipping, and Djinn
  changes execute inside the menu; field Psynergy (Move, Frost, Lash, Scoop)
  records a request in `FIELD_STATE` and closes every window so `fdModeRun` runs
  the spell on the field.
- **Live-copy Djinn preview (`menu_djinn_preview.c`):** Rather than estimating
  stat diffs, the Djinn screen clones the character's `UNIT`, applies the real
  change, runs full stat recalculation
  ([Game logic](../game/README.md#unified-unit-records-and-recalculating-stats-from-scratch)),
  displays the arrows, and restores the copy if canceled.
- **Self-playing Echo tutorial:** When Echo demonstrates the Djinn screen, the
  game opens the real screen and injects synthetic button presses.
- **8-member & quality-of-life additions:** Item and party selectors paginate 4
  characters per page; on the **Status** screen's party row, `L` and `R` reorder
  party members (the first 4 fight in front); **Item** adds `L + A` inventory
  sorting and hold-`R` equipped-gear preview; and **Djinn** adds a 7-topic
  reference menu on `Select`.

## File map

| File(s)                                                                                                                                                       | Role                                                                                                                                                                                                   |
| ------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| `menu.c`, `menu_internal.h`                                                                                                                                   | Parent translation unit `#include`ing the field menu parts in ROM order                                                                                                                                |
| `menu_psynergy.c`, `menu_item.c`, `menu_djinn.c`, `menu_djinn_preview.c`, `menu_status.c`                                                                     | The four field menu screens and live-copy Djinni change preview                                                                                                                                        |
| `menu_use.c`, `menu_shared.c`, `menu_icons.c`, `menu_tables.c`, `menu_strings.c`, `djinn_menu_strings.c`, `status_panel_strings.c`, `menu_tiles.s`, `stubs.s` | Action dispatch, shared prompt helpers, icons, tables, and `menu` module stubs                                                                                                                         |
| `title_intro.c`, `title_intro_tables.c`, `logo.c`, `title_stubs.s`                                                                                            | Standalone resident module for the pre-Title intro (publisher/Camelot logos, vertical valley pan, logo assembly)                                                                                       |
| `credits.c`, `credits_background_*.s`, `ending_image_*.s`, `credits_stubs.s`                                                                                  | Standalone resident module for the ending staff roll (crossfading 128-color battle backgrounds), the scrolling Book One prologue crawl (`Ages ago, or so the stories...`), and the ending image scroll |
