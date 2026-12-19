// Selling: choosing a party member, the item grid and the sale.

#include "shop_internal.h"
#include "battle/battle.h"
#include "game/main_routine_state.h"
#include "game/stubs.h"
#include "menu/stubs.h"
#include "shop/shop.h"
#include "sound/stubs.h"
#include "text/msg_ids.h"
#include "window/select.h"
#include "window/stubs.h"

// Where the item grid (mnShopDrawMemberItems, shop_sell.c), shared by the sell,
// repair and drop screens and the equip prompt, writes MsgNoItems for a party
// member with no items, in pixels.
#define SHOP_EMPTY_GRID_X ITALIAN_OR(20, 8)
#define SHOP_EMPTY_GRID_Y ITALIAN_OR(12, 20)

// Lets the player choose whose items to sell or repair, until B.
Sint32 mnShopChooseMember(void)
{
    SHOP_STATE *shop = MenuState;
    WINDOW     *listWindow;
    Sint32      memberIndex = 0;
    Bool        redraw      = TRUE;
    Sint32      unitId      = 0;

    shop->moneyWindow       = mnWindowCreateStub(
        0, 9, SHOP_MONEY_WINDOW_WIDTH, 4, WINDOW_FLAG_INSTANT);
    mnShopDrawMoney();
    shop->itemWindow = mnWindowCreateStub(16, 12, 14, 8, WINDOW_FLAG_INSTANT);
    listWindow       = mnWindowCreateStub(0, 14, 13, 3, WINDOW_FLAG_INSTANT);
    shop->cursor.anchor->motion = WINDOW_SPRITE_MOTION_WOBBLE;
    shop->cursorMoveTicks       = SHOP_CURSOR_ENTER_TICKS;
    mnCreatePartyFiguresStub(listWindow, 2, 0, 8, 0);

    for (;;)
    {
        if (redraw != 0)
        {
            redraw = FALSE;
            memberIndex =
                (memberIndex + shop->partyMemberCount) % shop->partyMemberCount;
            unitId = shop->partyMemberIds[memberIndex];
            mnCursorPlace(listWindow, memberIndex * 24 - 12, 0);
            shop->cursorMoveTicks = 3;
            mnShopDrawParty(listWindow, memberIndex, 0);
            mnShopDrawMemberItems(shop->itemWindow, unitId);
        }

        if ((PerPush & KEY_A) != 0)
        {
            slSynch(1);
            if (gmInventoryCountStub(unitId) == 0)
            {
                slSoundPlayStub(SE_MENU_CANCEL);
            }
            else
            {
                slSoundPlayStub(SE_MENU_CONFIRM);
                if (shop->action == SHOP_ACTION_SELL)
                    mnShopSelectSell(unitId);
                else
                    mnShopSelectRepair(unitId);
                shop->cursor.anchor->motion = WINDOW_SPRITE_MOTION_WOBBLE;
                shop->cursorMoveTicks       = SHOP_CURSOR_ENTER_TICKS;
                redraw                      = TRUE;
            }
            continue;
        }

        if ((PerPush & KEY_B) != 0)
        {
            slSoundPlayStub(SE_MENU_CANCEL);
            mnReleasePartyFiguresStub();
            mnWindowCloseStub(listWindow, 2);
            mnWindowCloseStub(shop->itemWindow, 2);
            mnWindowCloseStub(shop->moneyWindow, 2);
            slSynch(1);
            return 0;
        }

        if ((PerRepeat & KEY_LEFT) != 0)
        {
            slSoundPlayStub(SE_MENU_CURSOR_MOVE);
            memberIndex--;
            redraw = TRUE;
        }
        if ((PerRepeat & KEY_RIGHT) != 0)
        {
            slSoundPlayStub(SE_MENU_CURSOR_MOVE);
            memberIndex++;
            redraw = TRUE;
        }
        slSynch(1);
    }
}

// Lets the player choose items to sell from the party member's grid, one at a
// time, with each one's price and description, until B or the inventory is
// empty. Returns -1 when cancelled, 0 when the inventory ran out.
Sint32 mnShopSelectSell(Sint32 unitId)
{
    WINDOW     *descriptionWindow;
    SHOP_STATE *shop;
    WINDOW     *priceWindow;
    UNIT       *unit;
    Sint32      slot;
    Sint32      inventoryCount;
    Bool        redraw;
    Sint32      result;
    Sint32      itemId;
    Sint32      quantity;
    WINDOW     *window;
    Sint32      x;

    shop           = MenuState;
    unit           = gmUnitGetStub(unitId);
    inventoryCount = 1;
    priceWindow    = mnWindowCreateStub(
        SHOP_SELL_PRICE_X, 8, SHOP_SELL_PRICE_WIDTH, 4, WINDOW_FLAG_INSTANT);
    slot = 0;

    for (;;)
    {
        descriptionWindow =
            mnWindowCreateStub(0, 5, 30, 3, WINDOW_FLAG_INSTANT);
        shop->cursor.anchor->motion = WINDOW_SPRITE_MOTION_HOP_DOWN_LEFT;
        shop->cursorMoveTicks       = SHOP_CURSOR_ENTER_TICKS;
        redraw                      = TRUE;

        while (1)
        {
            if (redraw != 0)
            {
                redraw         = FALSE;
                inventoryCount = gmInventoryCountStub(unitId);
                if (slot > inventoryCount - 1)
                    slot = inventoryCount - 1;
                itemId = INVENTORY_ITEM_ID_MASK & unit->inventory[slot];
                window = shop->itemWindow;
                x      = slot % SHOP_INVENTORY_COLUMNS * 16;
                mnCursorPlace(
                    window, x, slot / SHOP_INVENTORY_COLUMNS * 16 + 8);
                shop->cursorMoveTicks = 3;
                mnShopDrawItemPrice(priceWindow,
                                    itemId,
                                    mnShopSalePrice(unit->inventory[slot]),
                                    SHOP_PRICE_KIND_SELL);
                mnShopDrawMessage(descriptionWindow, itemId + MsgItemPlainName);
            }

            if ((PerPush & KEY_A) != 0)
            {
                slSoundPlayStub(SE_MENU_CONFIRM);
                result = 0;
                break;
            }
            if ((PerPush & KEY_B) != 0)
            {
                slSoundPlayStub(SE_MENU_CANCEL);
                result = -1;
                break;
            }
            if ((PerRepeat & KEY_LEFT) != 0)
            {
                slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                slot--;
                slot   = (slot + inventoryCount) % inventoryCount;
                redraw = TRUE;
            }
            if ((PerRepeat & KEY_RIGHT) != 0)
            {
                slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                slot++;
                slot   = (slot + inventoryCount) % inventoryCount;
                redraw = TRUE;
            }
            // Up and down wrap round the 15-slot grid onto filled slots.
            if ((PerRepeat & KEY_UP) != 0)
            {
                slot -= SHOP_INVENTORY_COLUMNS;
                if (slot < 0)
                    slot += INVENTORY_SLOTS;
                while (slot >= inventoryCount)
                    slot -= SHOP_INVENTORY_COLUMNS;
                slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                redraw = TRUE;
            }
            if ((PerRepeat & KEY_DOWN) != 0)
            {
                slot += SHOP_INVENTORY_COLUMNS;
                if (slot >= inventoryCount)
                    slot -= INVENTORY_SLOTS;
                while (slot < 0)
                    slot += SHOP_INVENTORY_COLUMNS;
                slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                redraw = TRUE;
            }
            slSynch(1);
        }

        mnWindowCloseStub(descriptionWindow, 2);
        slSynch(1);
        if (result != 0)
            break;

        quantity = mnShopSelectSellCount(unitId, slot);
        if (quantity != -1)
            mnShopSellItem(unitId, slot, quantity);
        // "Want to sell anything else?"
        mnShopShowKeeperMessage(MsgSellAnythingElse);
        if (gmInventoryCountStub(unitId) == 0)
            break;
    }

    mnWindowCloseStub(priceWindow, 2);
    return result;
}

// Draws the party member's items as icons in rows of five, or a line saying it
// has none.
void mnShopDrawMemberItems(WINDOW *window, Sint32 unitId)
{
    UNIT       *unit;
    Sint32      x;
    Sint32      y;
    Sint32      slot;
    WINDOW_SPR *icon;

    unit = gmUnitGetStub(unitId);
    x    = 8;
    y    = 0;
    if (window != 0)
    {
        mnWindowSpritePrepareForRedrawStub(window);
        if (gmInventoryCountStub(unitId) == 0)
        {
            mnTextDrawMessageStub(
                MsgNoItems, window, SHOP_EMPTY_GRID_X, SHOP_EMPTY_GRID_Y);
        }
        else
        {
            for (slot = 0; slot < INVENTORY_SLOTS; slot++)
            {
                if (unit->inventory[slot] != 0)
                {
                    icon = mnWindowSpriteCreateLoadedStub(
                        unit->inventory[slot],
                        ICON_BASE | ICON_COUNT_ABOVE_ONE | ICON_BROKEN
                            | ICON_EQUIPPED,
                        window,
                        x,
                        y);
                    icon->depth = OAM_DEPTH_FRONT - 3;
                }
                x += 16;
                if (slot == SHOP_INVENTORY_COLUMNS - 1)
                {
                    x  = 8;
                    y += 16;
                }
                if (slot == SHOP_INVENTORY_COLUMNS * 2 - 1)
                {
                    x  = 8;
                    y += 16;
                }
            }
        }
    }
}

// Asks how many to sell of a stack, and returns the count, -1 when cancelled.
Sint32 mnShopSelectSellCount(Sint32 unitId, Sint32 slot)
{
    Sint32           result;
    Sint16           savedX;
    Sint16           savedY;
    Sint32           unitSalePrice;
    Sint32           stackQuantity;
    ITEM_DEFINITION *item;
    SHOP_STATE      *shop;
    UNIT            *unit;

    shop          = MenuState;
    unit          = gmUnitGetStub(unitId);
    item          = gmItemGetDefinitionStub(unit->inventory[slot]);
    result        = 1;
    unitSalePrice = mnShopSalePrice(unit->inventory[slot]);
    // gmInventoryGetQuantityStub is game/stubs.s's name for
    // gmInventoryGetQuantity
    stackQuantity = gmInventoryGetQuantityStub(unitId, slot);
    if ((item->flags & ITEM_STACKABLE) && stackQuantity > 1)
    {
        // "How many will you sell?"
        mnShopShowKeeperMessage(MsgHowManyToSell);
        savedX                      = shop->cursor.targetX;
        savedY                      = shop->cursor.targetY;
        shop->cursor.anchor->motion = WINDOW_SPRITE_MOTION_WOBBLE;
        shop->cursorMoveTicks       = SHOP_CURSOR_ENTER_TICKS;
        mnCursorPlace(NULL, SHOP_QUANTITY_CURSOR_X, 48);
        result = mnShopSelectQuantity(0, stackQuantity, unitSalePrice);
        slSynch(1);
        mnIconShowStub(shop->cursor.anchor);
        mnCursorPlace(NULL, savedX, savedY);
    }
    return result;
}

// Sells `count` of the item in `slot`, after the shopkeeper's offer that fits
// it and a Yes; whatever the shops keep a stock of goes back on sale. A count
// of -1 sells the one old piece of equipment a purchase replaced.
void mnShopSellItem(Sint32 unitId, Sint32 slot, Sint32 count)
{
    SHOP_STATE      *shop   = MenuState;
    UNIT            *unit   = gmUnitGetStub(unitId);
    Sint32           itemId = unit->inventory[slot] & INVENTORY_ITEM_ID_MASK;
    ITEM_DEFINITION *item   = gmItemGetDefinitionStub(itemId);
    Uint8            rare   = item->flags & ITEM_RARE;
    Sint32           sellingReplacedItem = 0;
    Sint32           total;
    Sint32           msg;
    Sint32           soldCount;

    if (count == -1)
    {
        sellingReplacedItem = 1;
        count               = 1;
    }
    total = mnShopSalePrice(unit->inventory[slot]) * count;
    if (total == 0)
    {
        mnMessageArgumentPushStub(itemId, MESSAGE_ARGUMENT_ITEM);
        // "Sorry, but we don't buy those."
        mnShopShowKeeperMessageHidingCursor(MsgWeDoNotBuy);
        return;
    }
    if ((unit->inventory[slot] & INVENTORY_EQUIPPED)
        && (item->flags & ITEM_CANNOT_UNEQUIP))
    {
        mnMessageArgumentPushStub(itemId, MESSAGE_ARGUMENT_ITEM);
        // "You can't remove your (item). Come back once it's off."
        mnShopShowKeeperMessageHidingCursor(MsgCannotSellEquipped);
        return;
    }
    // "How about (total) coins for your old (item)?", "Your (item) is damaged,
    // so...maybe (total) coins?", "That comes to (total) coins! Sound good?",
    // "What rare stuff! How about (total) coins?" or "How about (total) coins
    // for your (item)?"
    if (sellingReplacedItem)
        msg = MsgOldItemSellOffer;
    else if (unit->inventory[slot] & INVENTORY_BROKEN)
        msg = MsgDamagedSellOffer;
    else if (count > 1)
        msg = MsgSellTotal;
    else if (rare)
        msg = MsgRareSellOffer;
    else
        msg = MsgSellOffer;
    mnMessageArgumentPushStub(itemId, MESSAGE_ARGUMENT_ITEM);
    mnMessageArgumentPushStub(total, MESSAGE_ARGUMENT_NUMBER);
    mnShopShowKeeperMessageHidingCursor(msg);
    if (mnShopAskYesNo(0) != 0)
    {
        // "You don't want to let go of it, do you?", or "What? Changed your
        // mind? Well, too bad for you."
        if (rare || sellingReplacedItem)
            msg = MsgKeepIt;
        else
            msg = MsgChangedMind;
        mnShopShowKeeperMessageHidingCursor(msg);
        return;
    }
    slSoundPlayStub(SE_SHOP_SELL);
    for (soldCount = 0; soldCount < count; soldCount++)
        gmInventoryDiscardStub(unitId, slot);
    gmPartyAdjustCoinsStub(total);
    mnShopDrawMoney();
    mnShopDrawMemberItems(shop->itemWindow, unitId);
    // "All right, I'll buy it! Here are your coins.", or "OK! It's a deal!"
    if (rare || sellingReplacedItem)
        msg = MsgSold;
    else
        msg = MsgDeal;
    mnShopShowKeeperMessageHidingCursor(msg);
}
