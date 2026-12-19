#ifndef ALCHEMY_SHOP_INTERNAL_H
#define ALCHEMY_SHOP_INTERNAL_H

// Shop actions, stock rows and layout values used by several counters.

#include "types.h"
#include "edition.h"
#include "game/item.h"

// What the player chose at a shop's counter, in the order of its menu's

// Buy, Sell, Artifacts and Repair, held in shop->action while it runs.
typedef enum SHOP_ACTION
{
    SHOP_ACTION_BUY,
    SHOP_ACTION_SELL,
    SHOP_ACTION_ARTIFACTS,
    SHOP_ACTION_REPAIR
} SHOP_ACTION;

// A shop's type, the last column of its stock row: the equipment group it
// sells, as gmItemGetEquipmentGroup sorts items. It picks the artifacts the
// shop lists and which of the keepers' lines it says.
typedef enum SHOP_TYPE
{
    SHOP_TYPE_ITEMS   = EQUIPMENT_GROUP_NONE,
    SHOP_TYPE_WEAPONS = EQUIPMENT_GROUP_WEAPON,
    SHOP_TYPE_ARMOR   = EQUIPMENT_GROUP_ARMOR
} SHOP_TYPE;

// Shop stock table layout (mnShopRun; SHOP_STOCK_ROW_EMPTY stands in for a row
// out of range).
enum
{
    SHOP_STOCK_ITEMS          = 0,  // the first ordinary item's column
    SHOP_STOCK_ITEM_COUNT     = 24, // ordinary items a row holds
    SHOP_STOCK_ARTIFACTS      = 24, // the first artifact's column
    SHOP_STOCK_ARTIFACT_COUNT = 8,  // artifacts a row holds
    SHOP_STOCK_TYPE           = 32, // the shop's type (SHOP_TYPE)
    SHOP_STOCK_COLUMNS        = 33,
    SHOP_STOCK_ROWS           = 35, // rows, indexed by the stock row a script
                                    // passes
    SHOP_INVENTORY_COLUMNS    = 5,
    SHOP_STOCK_PAGE_ITEMS     = 7   // stock items a page of the buy screen, 32
                                    // pixels apart
};

// The shop's tables (shop_tables.c).
extern const Uint16 ShopQuantityBarSegmentOffsets[30];
extern const Uint16 ShopPriceDigitTileOffsets[5];
extern const Sint16 ShopGameTicketCreditCosts[30];
extern const Sint16 ShopUnusedItemIds[21];
extern const Sint16 ShopStockTable[SHOP_STOCK_ROWS][SHOP_STOCK_COLUMNS];
extern const Sint8  SanctumServiceTunes[4];
extern const Sint8  InnPricesPerGuest[12];

// The coins window is a tile wider outside Japan.
#define SHOP_MONEY_WINDOW_WIDTH JAPANESE_OR(11, 12)

// The x of the note below an item's name, in pixels: shop_buy.c and
// shop_item_picker.c both draw it.
#define SHOP_ITEM_NOTE_X        JAPANESE_OR(8, 0)

// The quantity cursor's x, in pixels: shop_buy.c and shop_sell.c both place it.
#define SHOP_QUANTITY_CURSOR_X  BY_LANGUAGE(128, 128, 120, 128, 120, 128)

#endif
