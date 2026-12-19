# Shops, Sanctums, Inns & Forge (`games/tla/src/shop/`)

This page is a guide to the `games/tla/src/shop/` folder of the Alchemy project.
Every town counter in Golden Sun: The Lost Age runs from its code, from weapon
shops and inns to sanctums and Sunshine's Forge.

These blocking UI routines take over whenever Felix buys gear, rests at an inn,
or revives a fallen ally at a Sanctum. Beyond The Broken Seal's counters, The
Lost Age adds General Stores, Sunshine's Forge in Yallam, and an item picker
reused by Naribwe's fortune teller.

The sections below cover Sunshine's Forge and how it rolls and delivers forged
equipment, followed by notes on shops, sanctums, inns, the item picker, and a
file map. Conceptual context is given in
[Dialogue, Menus & Shops](../../../../docs/tla/ui.md#shops-general-stores-sunshines-forge-and-saving-ui).

## Sunshine's Forge (`shop_forge.c`)

![Felix hands a Tear Stone to Sunshine at his anvil in Yallam so he can begin forging it](https://alchemy.pascalpixel.com/tla/guides/shop/forge.gif)

`mnForgeRun` reuses the Sell UI filtered to forgeable items, backed by weighted
recipe tables in [`shop_tables.c`](shop_tables.c). The 9 forgeable materials
each roll among 4–7 weighted outcomes (a **Tear Stone** can become a Cloud Wand
or a Spirit Ring), while the 11 rusty weapons each map to one fixed weapon.

The output is rolled at drop-off and saved in `MainRoutineStateWork`. It is
finished as soon as Felix talks to Yallam's innkeeper across the counter
(staying the night is not required), after which Sunshine's wife sells him the
finished item.

## Shops, sanctums, inns, and the item picker

![At Daila's sanctum, choosing Revive highlights downed Jenna, skips healthy allies, and revives Jenna with sparkles](https://alchemy.pascalpixel.com/tla/guides/shop/sanctum.gif)

- **Shops and General Stores (`mnShopRun`, [`shop_tables.c`](shop_tables.c)):**
  Each shop gets one table row across 4 dialogue voices (Weapon, Armor, Item,
  and General Store). General Stores resell global rare artifacts of every
  equipment category tracked in [`../game/`](../game/README.md). Shops buy at
  75% (50% if broken), repair at 25%, and track a deterministic hidden
  coin-spent tally for Game Tickets.
- **Sanctums (`shop_sanctum.c`, `mnSanctumRun`):** Revive, Cure Poison, Repel
  Evil, and Remove Curse share one light-show sequence, differing only in their
  status check, clear mask, and fee.
- **Inns (`shop_inn.c`, `mnInnCheckIn`):** Inns charge per living party member;
  downed allies are neither billed nor healed.
- **Item picker (`shop_item_picker.c`, `mnItemPickerRun`):** Reuses the Sell UI
  without a shopkeeper for full-pack drops. Naribwe's fortune teller also reuses
  it for the choice of any unequipped or removable item.

## File map

| File(s)                                                                     | Role                                                                       |
| --------------------------------------------------------------------------- | -------------------------------------------------------------------------- |
| `shop_internal.h`                                                           | Counter actions, stock rows and layout values used by several screens      |
| `shop/sanctum.h` in `games/common/`                                         | Services, donations and the sparkles that fly towards the party member     |
| `shop_state.h`, `forge.h`                                                   | Shop heap layout and the smith’s recipes and material conditions           |
| `shop_run.c`, `shop_buy.c`, `shop_sell.c`, `shop_repair.c`, `shop_cursor.c` | `mnShopRun` loop across Buy, Sell, Artifacts, and Repair                   |
| [`shop_tables.c`](shop_tables.c), `shop_stock.c`                            | Master shop stock table and Sunshine's Forge recipe and weight tables      |
| `shop_forge.c`                                                              | `mnForgeRun`: Sunshine's smithy in Yallam                                  |
| `shop_sanctum.c`, `shop_inn.c`, `shop_item_picker.c`, `stubs.s`             | Sanctum, inn, item picker, and jump-table stubs exported to scene overlays |
