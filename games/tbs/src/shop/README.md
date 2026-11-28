# Shops, Sanctums & Inns (`games/tbs/src/shop/`)

Code reference for The Broken Seal's town counters — weapon/armor/item shops,
sanctums, inns, and the full-pack item-drop picker — all invoked as blocking C
calls from NPC talk scripts when Isaac faces a keeper across the counter. For
conceptual context, see
[Dialogue, Menus & Shops](../../../../docs/tbs/ui.md#shops-sanctums-inns-and-saving-ui).

## Pricing, services, and tables

![In a Sanctum, choosing Revive quotes a price for downed allies and plays the revival sparkle animation](https://alchemy.pascalpixel.com/guides/shop/sanctum.gif)

- **Shop inventories ([`shop_stock.c`](shop_stock.c)):** Every shop is one row
  listing its kind, ordinary stock, and rare stock — edit `shop_stock.c` to
  change any town's inventory. Weapon, armor, and item shops run identical code
  with offset dialogue blocks.
- **Pricing & Game Tickets:** Shops buy at 75% (50% if broken) and repair at
  25%. Cumulative coins spent increments a deterministic hidden counter that
  grants a Game Ticket at each threshold. Rare artifacts use global counters in
  [`../game/`](../game/README.md).
- **Sanctums (`shop_sanctum.c`):** Revive, Cure Poison, Repel Evil, and Remove
  Curse share one light-show sequence differing only in status check and fee.
- **Inns (`shop_inn.c`):** Bill per living party member; downed members are
  neither charged nor healed.
- **Item picker (`shop_item_picker.c`):** Full-pack treasure drop prompt reusing
  the sell UI without a keeper.

## File map

`shop.c` (`shop_internal.h`) `#include`s `shop_run.c` (Buy/Sell/Artifacts/Repair
loop), `shop_buy.c`, `shop_sell.c`, `shop_repair.c`, `shop_cursor.c`,
`shop_sanctum.c`, `shop_inn.c`, and `shop_item_picker.c` into one object
alongside [`shop_stock.c`](shop_stock.c) and `stubs.s`.
