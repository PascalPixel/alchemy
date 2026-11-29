# Field Menus, Intro & Credits (`games/tbs/src/menu/`)

This folder implements The Broken Seal's call-stack field menu (Psynergy, Djinn,
Item, Status) alongside two standalone resident modules for the title intro and
ending credits. For the conceptual architecture, see
[Dialogue, Menus & Shops](../../../../docs/tbs/ui.md#call-stack-field-menus).

## Implementation notes

![Isaac is two prompts deep in the Psynergy screen when pressing Start unwinds every nested window back to the icon row](https://alchemy.pascalpixel.com/guides/menu/menu-start.gif)

- **Start-to-close unwind:** A small event watches for `Start` and raises one
  flag that every nested blocking prompt treats as `B`, unwinding any prompt
  depth back to the icon bar without tracking depth.
- **Party-only vs. deferred field actions (`menu_use.c`):** Healing, equipping,
  and Djinn swaps run inside the menu; field Psynergy writes a request into
  `FieldStateWork` and unwinds so `fdModeRun` casts it on the field.
- **Live-copy Djinn preview (`menu_djinn_preview.c`):** Clones the character's
  `UNIT`, applies the Djinni change for real, calls `gmUnitCalculate`
  ([Game logic & tables](../game/README.md)), renders exact stat/class arrows,
  and restores the clone if canceled.
- **Self-playing Flint tutorial:** Opens the real Djinn screen and feeds
  synthetic button presses roughly 1.5 seconds apart.
- **Persistent cursors (`MenuState`):** Heap-allocated state preserves each
  character's last cursor position across reopenings; scene actors hide and
  unmarked overlay events pause while open.

## File map

| File(s)                                                                          | Role                                                                                            |
| -------------------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------- |
| [`menu.c`](menu.c)                                                               | Parent translation unit `#include`ing the field menu parts in ROM order                         |
| `menu_psynergy.c`, `menu_item.c`, `menu_status.c`                                | Psynergy (`L`/`R` shortcuts), Item (6 greyed/active commands), and 3-page Status screens        |
| `menu_djinn.c`, `menu_djinn_preview.c`, `menu_djinn_figures.c`                   | Djinn screen, live-copy stat preview, and character Djinn figures                               |
| `menu_use.c`, `menu_shared.c`, `menu_icons.c`, `menu_tables.c`, `menu_strings.c` | Action dispatch, shared prompt helpers, icons, tables, strings, `menu_tiles.s`, and `stubs.s`   |
| `title_intro.c`, `title_stubs.s`                                                 | Standalone resident module for the pre-Title opening sequence                                   |
| `credits.c`, `credits_stubs.s`, `credits_background_*.s`                         | Standalone resident module for the ending staff roll (crossfading 128-color battle backgrounds) |
