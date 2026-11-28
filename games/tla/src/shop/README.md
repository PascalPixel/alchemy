# Shops

This folder implements The Lost Age's town counters — weapon/armor/item shops,
**General Stores**, sanctums, inns, **Sunshine's Forge** in Yallam, and the item
picker — all invoked as blocking C calls from NPC talk scripts when Felix faces
a keeper across the counter (talking from the side plays gossip instead). For
the high-level UI design, see
[The menu engine](../../../../docs/tla/interface.md).

## Shops, sanctums, inns, and Sunshine's Forge

![Felix talks to Daila's shopkeeper across the counter and buys an Herb, dropping coins from 500 to 490](https://alchemy.pascalpixel.com/tla/guides/shop/shop.gif)

![At Daila's sanctum, choosing Revive highlights downed Jenna, skips healthy allies, and revives Jenna with sparkles](https://alchemy.pascalpixel.com/tla/guides/shop/sanctum.gif)

- **Data-driven shops & General Stores (`shop_tables.c`, `shop_stock.c`):**
  Every shop is one row listing its kind, ordinary stock, and rare stock — open
  `shop_tables.c` to inspect or edit inventories and forge recipes. Four shop
  voices (Weapon, Armor, Item, General Store) share `mnShopRun`, each offsetting
  into its own identically ordered dialogue block. General Stores resell global
  rare artifacts of _every_ equipment category.
- **Global rare-item counters:** Artifacts are tracked globally
  ([Game logic](../game/README.md)) rather than per shop, so an artifact sold in
  one town appears for repurchase in any matching shop or General Store
  elsewhere.
- **Pricing & Game Tickets:** Shops buy at 75% (50% if broken) and repair at
  25%. Total coins spent feeds a deterministic hidden counter that awards a Game
  Ticket each time it crosses the next threshold.
- **Sanctums (`shop_sanctum.c`):** `mnSanctumRun` runs Revive, Cure Poison,
  Repel Evil, and Remove Curse through one shared light-show sequence, differing
  only in status check and cost.
- **Inns (`shop_inn.c`):** `mnInnCheckIn` bills per living party member; downed
  members are neither charged nor healed.
- **Sunshine's Forge (`shop_forge.c`):** `mnForgeRun` handles Sunshine's smithy
  in Yallam. Handing over one of 9 forgeable materials rolls a weighted recipe
  table of 4–7 outputs in `shop_tables.c` (11 rusty weapons map
  deterministically). The result is rolled on drop-off, stored in
  `MainRoutineStateWork`, and made ready to buy once you talk to Yallam's
  innkeeper.
- **Item picker (`shop_item_picker.c`):** `mnItemPickerRun` handles the
  full-pack treasure drop prompt and is also reused by Naribwe's fortune teller
  to inspect one unequipped/removable item.

## File map

| File(s)                                                                     | Role                                                                       |
| --------------------------------------------------------------------------- | -------------------------------------------------------------------------- |
| `shop.c`, `shop_internal.h`                                                 | Parent translation unit `#include`ing all `shop_*.c` parts into one object |
| `shop_run.c`, `shop_buy.c`, `shop_sell.c`, `shop_repair.c`, `shop_cursor.c` | `mnShopRun` loop across Buy, Sell, Artifacts, and Repair                   |
| [`shop_tables.c`](shop_tables.c), `shop_stock.c`                            | Master shop stock table and Sunshine's Forge recipe/weight tables          |
| `shop_forge.c`                                                              | `mnForgeRun`: Sunshine's smithy in Yallam                                  |
| `shop_sanctum.c`, `shop_inn.c`, `shop_item_picker.c`, `stubs.s`             | Sanctum, inn, item picker, and jump-table stubs exported to scene overlays |
