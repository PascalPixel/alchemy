# Shops

This folder implements The Broken Seal's town counters — weapon/armor/item
shops, sanctums, inns, and the full-pack item-drop picker — all invoked as
blocking C calls from NPC talk scripts when Isaac faces a keeper across the
counter (talking from the side plays gossip instead). For the high-level UI
design, see [The menu engine](../../../../docs/tbs/interface.md).

## Shops, sanctums, inns, and the item picker

![Isaac talks to Bilibin's item shopkeeper across the counter and buys an Herb](https://alchemy.pascalpixel.com/guides/shop/shop.gif)

![In a Sanctum, choosing Revive quotes a price for downed allies and plays the revival sparkle animation](https://alchemy.pascalpixel.com/guides/shop/sanctum.gif)

- **Data-driven shops (`shop_stock.c`):** Every shop is one row listing its
  kind, ordinary stock, and rare stock — open `shop_stock.c` to inspect or edit
  inventories. Weapon, armor, and item shops run identical code, each offsetting
  into its own identically ordered block of dialogue lines.
- **Global rare-item counters:** Artifacts are tracked globally
  ([The game logic](../game/README.md)) rather than per shop, so an artifact
  sold in one town appears for repurchase in any matching shop elsewhere.
- **Pricing & Game Tickets:** Shops buy at 75% (50% if broken) and repair at
  25%. Total coins spent feeds a deterministic hidden counter that awards a Game
  Ticket each time it crosses the next threshold.
- **Sanctums (`shop_sanctum.c`):** Revive, Cure Poison, Repel Evil, and Remove
  Curse share one light-show sequence and differ only in status check and cost.
- **Inns (`shop_inn.c`):** Charge per living party member; downed members are
  neither billed nor healed.
- **Item picker (`shop_item_picker.c`):** When finding treasure with full
  inventories, the drop prompt reuses the sell UI without a shopkeeper.

## File map

`shop.c` (`shop_internal.h`) includes `shop_run.c` (Buy/Sell/Artifacts/Repair
loop), `shop_buy.c`, `shop_sell.c`, `shop_repair.c`, `shop_cursor.c`,
`shop_sanctum.c`, `shop_inn.c`, and `shop_item_picker.c` into one object
alongside [`shop_stock.c`](shop_stock.c) and `stubs.s`.
