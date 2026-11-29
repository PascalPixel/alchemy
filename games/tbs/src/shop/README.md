# Shops, Sanctums & Inns (`games/tbs/src/shop/`)

This folder implements The Broken Seal's blocking town counters — weapon, armor,
and item shops, sanctums, inns, and the full-pack item-drop picker. For
conceptual context, see
[Dialogue, Menus & Shops](../../../../docs/tbs/ui.md#shops-sanctums-inns-and-saving-ui).

## Pricing, services, and `shop_stock.c`

![In a Sanctum, choosing Revive quotes a price for downed allies, skips healthy ones, and plays the revival sparkle animation](https://alchemy.pascalpixel.com/guides/shop/sanctum.gif)

- **Shop stock table ([`shop_stock.c`](shop_stock.c)):** One row per shop naming
  its kind, ordinary stock, and rare stock; weapon, armor, and item shops run
  identical code indexing parallel dialogue sets by fixed offset.
- **Pricing, global artifacts, and Game Tickets:** Shops buy at 75% (50% if
  broken) and repair at 25%. Rare artifacts increment global counters in
  [`../game/`](../game/README.md); cumulative coins spent increment a hidden
  deterministic tally granting Game Tickets at fixed thresholds.
- **Sanctums (`shop_sanctum.c`):** Revive, Cure Poison, Repel Evil, and Remove
  Curse share one light-show sequence differing only in status check, clear
  mask, and fee.
- **Inns (`shop_inn.c`):** Charge per living party member; downed allies are
  neither billed nor healed.
- **Item picker (`shop_item_picker.c`):** Reuses the Sell UI without a
  shopkeeper when every pack is full on treasure pickup.

## File map

| File(s)                                                                     | Role                                                                       |
| --------------------------------------------------------------------------- | -------------------------------------------------------------------------- |
| [`shop.c`](shop.c), `shop_internal.h`                                       | Parent translation unit `#include`ing all `shop_*.c` parts into one object |
| `shop_run.c`, `shop_buy.c`, `shop_sell.c`, `shop_repair.c`, `shop_cursor.c` | Main Buy/Sell/Artifacts/Repair loop and trade sub-screens                  |
| [`shop_stock.c`](shop_stock.c)                                              | Master stock table for every town shop                                     |
| `shop_sanctum.c`, `shop_inn.c`, `shop_item_picker.c`, `stubs.s`             | Sanctum, inn, full-pack item picker, and jump-table stubs                  |
