# Field Menus, Intro & Credits (`games/tla/src/menu/`)

Code reference for The Lost Age's paginated 8-member field menu (Psynergy,
Djinn, Item, Status) and two standalone resident modules: the pre-Title intro
(`title_intro.c`) and the ending credits / Book One prologue crawl
(`credits.c`). For the conceptual architecture, see
[Dialogue, Menus & Shops](../../../../docs/tla/ui.md#call-stack-8-member-field-menus).

## Key behaviors and TLA shortcuts

![Pressing Start two prompts deep inside TLA's Psynergy menu closes every nested window at once](https://alchemy.pascalpixel.com/tla/guides/menu/menu-start.gif)

![Felix opens the Djinn screen and previews setting Echo on Standby, showing live recalculated HP, PP, and Attack changes before confirming](https://alchemy.pascalpixel.com/tla/guides/menu/djinn-standby.gif)

- **Start-to-close unwind:** Pressing `Start` from any nested prompt sets the
  shared unwind flag so every prompt closes cleanly back to the icon bar.
- **Live-copy Djinn preview (`menu_djinn_preview.c`):** Clones the character's
  `UNIT`, applies the Djinni change, calls `gmUnitCalculate`
  ([Game logic & tables](../game/README.md)), displays stat/class diffs, and
  restores the clone if canceled.
- **Self-playing Echo tutorial:** Opens the real Djinn screen and injects
  synthetic button presses.
- **8-member & QoL shortcuts:** Item and party selectors paginate 4 members per
  page; Status lets `L`/`R` reorder the active front four; Item adds `L + A`
  sorting and hold-`R` equipped-gear preview; Djinn adds a 7-topic reference
  screen on `Select`.

## File map

| File(s)                                                                                                                                                       | Role                                                                                                                                                                                                   |
| ------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| `menu.c`, `menu_internal.h`                                                                                                                                   | Parent translation unit `#include`ing the field menu parts in ROM order                                                                                                                                |
| `menu_psynergy.c`, `menu_item.c`, `menu_djinn.c`, `menu_djinn_preview.c`, `menu_status.c`                                                                     | The four field menu screens and live-copy Djinni change preview                                                                                                                                        |
| `menu_use.c`, `menu_shared.c`, `menu_icons.c`, `menu_tables.c`, `menu_strings.c`, `djinn_menu_strings.c`, `status_panel_strings.c`, `menu_tiles.s`, `stubs.s` | Party-only vs. deferred-field dispatch, shared prompt helpers, icons, tables, and `menu` module stubs                                                                                                  |
| `title_intro.c`, `title_intro_tables.c`, `logo.c`, `title_stubs.s`                                                                                            | Standalone resident module for the pre-Title intro (publisher/Camelot logos, vertical valley pan, logo assembly)                                                                                       |
| `credits.c`, `credits_background_*.s`, `ending_image_*.s`, `credits_stubs.s`                                                                                  | Standalone resident module for the ending staff roll (crossfading 128-color battle backgrounds), the scrolling Book One prologue crawl (`Ages ago, or so the stories...`), and the ending image scroll |
