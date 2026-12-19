#ifndef ALCHEMY_SHOP_INTERNAL_H
#define ALCHEMY_SHOP_INTERNAL_H

// Shop actions, stock rows and functions used by several counters.

#include "types.h"
#include "edition.h"
#include "game/item.h"
#include "window/window.h"

// What the player chose at a shop's counter, in the order of its menu's
// Buy, Sell, Artifacts and Repair, held in shop->action while it runs. The
// forge, which The Lost Age adds, runs the sell counter's screens as a counter
// of its own.
typedef enum SHOP_ACTION
{
    SHOP_ACTION_BUY,
    SHOP_ACTION_SELL,
    SHOP_ACTION_ARTIFACTS,
    SHOP_ACTION_REPAIR,
    SHOP_ACTION_FORGE
} SHOP_ACTION;

// A shop's type, the last column of its stock row: the equipment group it
// sells, as gmItemGetEquipmentGroup sorts items, or a general store, which The
// Lost Age adds and which lists artifacts of every group. It picks the
// artifacts the shop lists and which of the keepers' lines it says: the inn and
// the forge take the weapon shop's type, whose lines are the messages as given.
typedef enum SHOP_TYPE
{
    SHOP_TYPE_ITEMS         = EQUIPMENT_GROUP_NONE,
    SHOP_TYPE_WEAPONS       = EQUIPMENT_GROUP_WEAPON,
    SHOP_TYPE_ARMOR         = EQUIPMENT_GROUP_ARMOR,
    SHOP_TYPE_GENERAL_STORE = 3,
    // Unused: lists every group's artifacts, as a general store does, but no
    // stock row has it and nothing else sets it.
    SHOP_TYPE_EVERY_GROUP   = 4
} SHOP_TYPE;

// The shops' stock, one row per shop (by the stock row a script passes to
// mnShopRun; row 0 sells nothing and stands in for a row out of range): up to
// 24 items, then up to 8 artifacts (each list ending with 0 when shorter), then
// the shop's type.
enum
{
    SHOP_STOCK_ITEMS          = 0,  // the first ordinary item's column
    SHOP_STOCK_ITEM_COUNT     = 24, // ordinary items a row holds
    SHOP_STOCK_ARTIFACTS      = 24, // the first artifact's column
    SHOP_STOCK_ARTIFACT_COUNT = 8,  // artifacts a row holds
    SHOP_STOCK_TYPE           = 32, // the shop's type (SHOP_TYPE)
    SHOP_STOCK_COLUMNS        = 33,
    SHOP_STOCK_ROWS           = 32  // stock rows (row 0 sells nothing /
                                    // out-of-range fallback)
};

// The stock row the shop code itself names: it sells nothing and stands in for
// a bad row.
#define SHOP_STOCK_ROW_EMPTY 0

enum
{
    SHOP_INVENTORY_COLUMNS  = 5, // Icons a row in a party member's 15-slot
                                 // inventory grid, 16 pixels apart.
    SHOP_STOCK_PAGE_ITEMS   = 7, // Stock items a page of the buy screen, 32
                                 // pixels apart.
    SHOP_PARTY_PAGE_MEMBERS = 4, // Party members a page of the party row, 24
                                 // pixels apart.
    // The most of one item a party member can carry, and so buy at once.
    SHOP_STACK_LIMIT        = 30
};

// What mnGridMoveCursor reports, and so what a list redraws.
typedef enum MENU_GRID_MOVE
{
    MENU_GRID_STAYED       = 0,
    MENU_GRID_MOVED        = 1, // within its page: the cursor and the entry
    MENU_GRID_CHANGED_PAGE = 2  // To another page: the page's party figures are
                                // made again too
} MENU_GRID_MOVE;

// What mnShopDrawItemPrice says below an item: its price, or when the price is
// 0 that the shop does not buy it or that it is not broken; at the forge, the
// item's condition (mnForgeGetItemCondition) in place of a price.
typedef enum SHOP_PRICE_KIND
{
    SHOP_PRICE_KIND_BUY    = 0, // buying: the price, even when it is 0
    SHOP_PRICE_KIND_SELL   = 1, // selling: the shop does not buy it
    SHOP_PRICE_KIND_REPAIR = 2, // repairing: it is not broken
    SHOP_PRICE_KIND_FORGE  = 3  // forging: "Processed" or "Rusted"
} SHOP_PRICE_KIND;

// The quantity cursor's x, in pixels: shop_buy.c and shop_sell.c both place it,
// further left in the longer languages.
#if LANGUAGE == LANGUAGE_GERMAN
#    define SHOP_QUANTITY_CURSOR_X 120
#elif LANGUAGE == LANGUAGE_SPANISH || LANGUAGE == LANGUAGE_FRENCH              \
    || LANGUAGE == LANGUAGE_ITALIAN
#    define SHOP_QUANTITY_CURSOR_X 104
#else
#    define SHOP_QUANTITY_CURSOR_X 128
#endif

// The shop's price label, sprite tiles beside an item's price (price.4bpp).
extern const Uint8  ShopPriceTiles[];
// The shop's quantity label, beside the count of an item bought
// (quantity.4bpp).
extern const Uint8  ShopQuantityTiles[];

extern const Uint16 ShopQuantityBarSegmentOffsets[30];
extern const Uint16 ShopPriceDigitTileOffsets[5];
extern const Sint16 ShopGameTicketCreditCosts[30];
extern const Sint16 ShopStockTable[SHOP_STOCK_ROWS][SHOP_STOCK_COLUMNS];
extern const Sint8  SanctumServiceTunes[4];
extern const Sint8  InnPricesPerGuest[16];

// Cursor, pricing and prompt helpers shared by the counters.
void                mnCursorPlace(WINDOW *window, Sint32 x, Sint32 y);
Sint32              mnForgeRollResult(Sint32 itemId);
Sint32 mnGridMoveCursor(Sint32 *cursor, Sint32 count, Sint32 columns);
Sint32 mnSanctumAskYesNo(Sint32 choice);
Sint32 mnShopAskYesNo(Sint32 choice);
Sint32 mnShopListAvailableArtifacts(void);
Sint32 mnShopSalePrice(Sint32 inventoryEntry);
void   mnShopShowKeeperMessageHidingCursor(Sint32 msgId);

struct FIELD_PARTICLE;

void   mnShopDrawPriceDigit(Sint32 digit, Uint8 *tileBuf, Uint32 digitPos);
void   mnCursorStep(void);
Sint32 mnSanctumServicePrice(Sint32 unitId, Sint32 serviceKind);
Sint32 mnSanctumCountMembersInNeed(void);
Sint32 mnSanctumGetServiceMessage(Sint32 msgId);
void   mnSanctumShowKeeperMessage(Sint32 msgId);
void   mnSanctumShowKeeperMessageHidingCursor(Sint32 msgId);
void   mnSanctumUpdateBurstSparkle(struct FIELD_PARTICLE *sparkle);
void   mnSanctumUpdateBurst(void);

#endif
