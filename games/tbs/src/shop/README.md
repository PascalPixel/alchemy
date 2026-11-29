# Shops, Sanctums & Inns (`games/tbs/src/shop/`)

Town counters in The Broken Seal — weapon, armor, and item shops, sanctums,
inns, and the full-pack item-drop picker — are blocking C calls invoked by an
NPC's talk script when Isaac faces the keeper across the counter (talk from the
side and you get ordinary gossip instead). For conceptual context, see
[Dialogue, Menus & Shops](../../../../docs/tbs/ui.md#shops-sanctums-inns-and-saving-ui).

## Shops: one table, three voices

![Isaac buys an Herb for 10 coins at Bilibin's item shop and Your Coins drops from 500 to 490](https://alchemy.pascalpixel.com/guides/shop/shop.gif)

A visit loops over four icons — Buy, Sell, Artifacts, and Repair — until `B`
exits back to the scene script. Three design choices carry the whole shop
system:

- **One shop per row ([`shop_stock.c`](shop_stock.c)):** Every shop in the game
  is a single row naming its kind, ordinary stock, and rare stock — edit
  `shop_stock.c` to change any town's inventory.
- **One shop, three voices:** Weapon, armor, and item shops run identical code
  with parallel message blocks; the code asks for "line N of this shop's set" so
  each merchant speaks in character without branching logic.
- **World-owned rare items & Game Tickets:** Rare artifacts track global
  counters in [`../game/`](../game/README.md), so an artifact sold in one town
  appears in the Artifacts menu of any matching shop worldwide. Shops buy at 75%
  (50% if broken) and repair at 25%. Cumulative coins spent increment a
  deterministic hidden tally that awards a Game Ticket at each threshold — it
  looks like luck and is not.

## Sanctums, inns, and the item picker

![In a Sanctum, choosing Revive quotes a price for downed allies and plays the revival sparkle animation](https://alchemy.pascalpixel.com/guides/shop/sanctum.gif)

- **Sanctums (`shop_sanctum.c`):** Revive, Cure Poison, Repel Evil, and Remove
  Curse share one grey-out and sparkle light-show sequence, differing only in
  what status they check, what they clear, and the fee.
- **Inns (`shop_inn.c`):** Charge per living party member; downed members are
  neither billed nor healed.
- **Item picker (`shop_item_picker.c`):** When every pack is full and the party
  finds an item, this screen reuses the Sell UI with the shopkeeper removed.

## File map

`shop.c` (`shop_internal.h`) `#include`s `shop_run.c` (Buy/Sell/Artifacts/Repair
loop), `shop_buy.c`, `shop_sell.c`, `shop_repair.c`, `shop_cursor.c`,
`shop_sanctum.c`, `shop_inn.c`, and `shop_item_picker.c` into one object
alongside [`shop_stock.c`](shop_stock.c) and `stubs.s`.
