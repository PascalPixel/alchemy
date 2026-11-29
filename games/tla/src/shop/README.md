# Shops, Sanctums, Inns & Forge (`games/tla/src/shop/`)

Every town counter in The Lost Age — weapon, armor, and item shops, General
Stores, sanctums, inns, Sunshine's Forge in Yallam, and the item picker — runs
as a blocking C call invoked from an NPC's talk script when Felix faces the
keeper across the counter (talk to Daila's weapon seller from the side and you
get gossip instead). For conceptual context, see
[Dialogue, Menus & Shops](../../../../docs/tla/ui.md#shops-general-stores-sunshines-forge-and-saving-ui).

## Shops: one table, four voices

![Felix buys an Herb for 10 coins at Daila's stall and Your Coins drops from 500 to 490](https://alchemy.pascalpixel.com/tla/guides/shop/shop.gif)

A visit loops over Buy, Sell, Artifacts, and Repair (`mnShopRun`) until `B`
returns to the scene script:

- **One shop per row ([`shop_tables.c`](shop_tables.c)):** Every shop is a row
  naming its kind, ordinary stock, and rare stock.
- **One shop, four voices:** Weapon shops, armor shops, item shops, and General
  Stores share one codebase and pull parallel dialogue lines by fixed offset.
- **World-owned rare items & Game Tickets:** Rare artifacts use global counters
  in [`../game/`](../game/README.md); General Stores resell rare artifacts of
  every equipment category. Shops buy at 75% (50% if broken) and repair at 25%.
  Cumulative coins spent advance a deterministic hidden tally that awards a Game
  Ticket at each threshold — it looks like luck and is not.

## Sunshine's Forge (`shop_forge.c`)

![Felix hands a Tear Stone to Sunshine at his anvil in Yallam so he can begin forging it](https://alchemy.pascalpixel.com/tla/guides/shop/forge.gif)

`mnForgeRun` reuses the Sell screen filtered to forgeable items, backed by
weighted recipe tables in [`shop_tables.c`](shop_tables.c). The 9 forgeable
materials each roll among 4–7 weighted outcomes (a **Tear Stone** can become a
Cloud Wand or a Spirit Ring), while the 11 rusty weapons each map to one fixed
weapon. The output rolls at drop-off, saves in `MainRoutineStateWork`, and
finishes as soon as you talk to Yallam's innkeeper across the counter — staying
the night is not required — after which Sunshine's wife sells you the finished
item.

## Sanctums, inns, and the item picker

![At Daila's sanctum, choosing Revive highlights downed Jenna, skips healthy allies, and revives Jenna with sparkles](https://alchemy.pascalpixel.com/tla/guides/shop/sanctum.gif)

- **Sanctums (`shop_sanctum.c`, `mnSanctumRun`):** Revive, Cure Poison, Repel
  Evil, and Remove Curse share one light show, differing only in what status
  they check, what they clear, and the fee.
- **Inns (`shop_inn.c`, `mnInnCheckIn`):** Charge per living party member;
  downed allies are neither charged nor healed.
- **Item picker (`shop_item_picker.c`, `mnItemPickerRun`):** Reuses the Sell UI
  without a shopkeeper for full-pack drops, and is also reused by Naribwe's
  fortune teller to pick any unequipped or removable item.

## File map

| File(s)                                                                     | Role                                                                       |
| --------------------------------------------------------------------------- | -------------------------------------------------------------------------- |
| `shop.c`, `shop_internal.h`                                                 | Parent translation unit `#include`ing all `shop_*.c` parts into one object |
| `shop_run.c`, `shop_buy.c`, `shop_sell.c`, `shop_repair.c`, `shop_cursor.c` | `mnShopRun` loop across Buy, Sell, Artifacts, and Repair                   |
| [`shop_tables.c`](shop_tables.c), `shop_stock.c`                            | Master shop stock table and Sunshine's Forge recipe/weight tables          |
| `shop_forge.c`                                                              | `mnForgeRun`: Sunshine's smithy in Yallam                                  |
| `shop_sanctum.c`, `shop_inn.c`, `shop_item_picker.c`, `stubs.s`             | Sanctum, inn, item picker, and jump-table stubs exported to scene overlays |
