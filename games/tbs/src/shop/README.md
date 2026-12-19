# Shops, Sanctums & Inns (`games/tbs/src/shop/`)

This page is a guide to the `games/tbs/src/shop/` folder of the Alchemy project.
Its code runs every town counter in Golden Sun: The Broken Seal, covering shops,
sanctums, inns, and the full-pack item picker.

Whenever Isaac steps up to a counter to buy gear, sell artifacts, repair a
broken weapon, revive a fallen friend, or rest for the night, a blocking loop in
this folder takes over. It also handles the item-drop picker that appears when
every character's pack is full on a treasure pickup.

The sections below explain how shop inventories, pricing, global artifact
counters, hidden Game Ticket tallies, sanctum services, and inns work, followed
by the file map. Conceptual context is given in
[Dialogue, Menus & Shops](../../../../docs/tbs/ui.md#shops-sanctums-inns-and-saving-ui).

## Pricing, services, and `shop_stock.c`

![In a Sanctum, choosing Revive quotes a price for downed allies, skips healthy ones, and plays the revival sparkle animation](https://alchemy.pascalpixel.com/guides/shop/sanctum.gif)

- **Shop stock table ([`shop_stock.c`](shop_stock.c)):** One row per shop names
  its kind, ordinary stock, and rare stock. Weapon, armour, and item shops run
  identical code, indexing parallel dialogue sets by a fixed offset.
- **Pricing, global artifacts, and Game Tickets:** Shops buy at 75% (50% if
  broken) and repair at 25%. Selling rare artifacts increments global counters
  in [`../game/`](../game/README.md). Cumulative coins spent also increment a
  hidden deterministic tally that grants Game Tickets at fixed thresholds.
- **Sanctums (`shop_sanctum.c`):** Revive, Cure Poison, Repel Evil, and Remove
  Curse share one light-show sequence differing only in status check, clear
  mask, and fee.
- **Inns (`shop_inn.c`):** Inns charge per living party member. Downed allies
  are neither billed nor healed.
- **Item picker (`shop_item_picker.c`):** Reuses the Sell UI without a
  shopkeeper when every pack is full on treasure pickup.

## File map

| File(s)                                                                     | Role                                                                       |
| --------------------------------------------------------------------------- | -------------------------------------------------------------------------- |
| `shop_internal.h`                                                           | Counter actions, stock rows and layout values used by several screens      |
| `shop/sanctum.h` in `games/common/`                                         | Services, donations and the sparkles that fly towards the party member     |
| `shop_run.c`, `shop_buy.c`, `shop_sell.c`, `shop_repair.c`, `shop_cursor.c` | Main Buy, Sell, Artifacts, and Repair loop and trade sub-screens           |
| [`shop_stock.c`](shop_stock.c)                                              | Master stock table for every town shop                                     |
| `shop_sanctum.c`, `shop_inn.c`, `shop_item_picker.c`, `stubs.s`             | Sanctum, inn, full-pack item picker, and jump-table stubs                  |
