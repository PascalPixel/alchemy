# Shops, Sanctums, Inns & Forge (`games/tla/src/shop/`)

Code reference for The Lost Age's town counters — weapon/armor/item shops,
General Stores, sanctums, inns, Sunshine's Forge in Yallam, and the item picker
— all invoked as blocking C calls from NPC talk scripts when Felix faces a
keeper across the counter. For conceptual context, see
[Dialogue, Menus & Shops](../../../../docs/tla/ui.md#shops-general-stores-sunshines-forge-and-saving-ui).

## Services, pricing, and Sunshine's Forge

![At Daila's sanctum, choosing Revive highlights downed Jenna, skips healthy allies, and revives Jenna with sparkles](https://alchemy.pascalpixel.com/tla/guides/shop/sanctum.gif)

- **Shop stock & forge recipes ([`shop_tables.c`](shop_tables.c)):** Holds every
  shop's inventory (4 shop voices: Weapon, Armor, Item, General Store — General
  Stores resell global rare artifacts of every equipment category from
  [`../game/`](../game/README.md)) plus Sunshine's Forge recipe tables.
- **Pricing & Game Tickets:** Shops buy at 75% (50% if broken) and repair at
  25%. Cumulative coins spent triggers Game Tickets at deterministic thresholds.
- **Sunshine's Forge (`shop_forge.c`, `mnForgeRun`):** 9 forgeable materials
  roll weighted tables of 4–7 outputs; 11 rusty weapons map deterministically.
  Results roll on drop-off, save in `MainRoutineStateWork`, and become ready to
  purchase once you talk to Yallam's innkeeper.
- **Sanctums & inns (`shop_sanctum.c`, `shop_inn.c`):** `mnSanctumRun` handles
  Revive, Cure Poison, Repel Evil, and Remove Curse through one shared sequence;
  `mnInnCheckIn` bills only living party members.
- **Item picker (`shop_item_picker.c`, `mnItemPickerRun`):** Full-pack drop
  prompt, also reused by Naribwe's fortune teller to inspect one
  unequipped/removable item.

## File map

| File(s)                                                                     | Role                                                                       |
| --------------------------------------------------------------------------- | -------------------------------------------------------------------------- |
| `shop.c`, `shop_internal.h`                                                 | Parent translation unit `#include`ing all `shop_*.c` parts into one object |
| `shop_run.c`, `shop_buy.c`, `shop_sell.c`, `shop_repair.c`, `shop_cursor.c` | `mnShopRun` loop across Buy, Sell, Artifacts, and Repair                   |
| [`shop_tables.c`](shop_tables.c), `shop_stock.c`                            | Master shop stock table and Sunshine's Forge recipe/weight tables          |
| `shop_forge.c`                                                              | `mnForgeRun`: Sunshine's smithy in Yallam                                  |
| `shop_sanctum.c`, `shop_inn.c`, `shop_item_picker.c`, `stubs.s`             | Sanctum, inn, item picker, and jump-table stubs exported to scene overlays |
