// Selling: choosing a party member, the item grid and the sale.

#include "shop_internal.h"
#include "shop_state.h"
#include "battle/battle.h"
#include "game/stubs.h"
#include "menu/menu.h"
#include "menu/stubs.h"
#include "shop/shop.h"
#include "sound/sound.h"
#include "sounds.h"
#include "text/msg_ids.h"
#include "window/stubs.h"

// Lets the player choose whose items to sell, repair or forge, by shop->action,
// until B or, at the forge, an item is taken.
Sint32 mnShopChooseMember(void)
{
    SHOP_STATE *shop        = RamHeapSlots->menuState;
    Sint32      unitId      = 0;
    Sint32      memberIndex = 0;
    WINDOW     *window;
    Sint32      redraw = 1;
    Sint32      result;

    shop->moneyWindow = mnWindowCreateStub(
        0, 9, SHOP_COIN_WINDOW_WIDTH, 4, WINDOW_FLAG_INSTANT);
    mnShopDrawMoney();
    shop->itemWindow = mnWindowCreateStub(16, 12, 14, 8, WINDOW_FLAG_INSTANT);
    shop->listWindow = window =
        mnWindowCreateStub(0, 14, 13, 3, WINDOW_FLAG_INSTANT);

    shop->cursor.anchor->motion = WINDOW_SPRITE_MOTION_WOBBLE;
    shop->cursorFrame           = SHOP_CURSOR_ENTER_TICKS;
    mnShowPartyFiguresStub(window, 2, 0);
    while (1)
    {
    chooseMember:
        while (1)
        {
            if (redraw != 0)
            {
                unitId = shop->partyMemberIds[memberIndex];
                mnCursorPlace(window,
                              (memberIndex % SHOP_PARTY_PAGE_MEMBERS) * 24 - 12,
                              0);
                shop->cursorFrame = 3;
                if (redraw == MENU_GRID_CHANGED_PAGE)
                {
                    mnCreatePartyFiguresStub(memberIndex
                                             / SHOP_PARTY_PAGE_MEMBERS
                                             * SHOP_PARTY_PAGE_MEMBERS);
                    slSynch(1);
                }
                mnShopDrawParty(window, memberIndex, 0);
                mnShopDrawMemberItems(shop->itemWindow, unitId);
                redraw = 0;
            }
            if (PerWork.push & KEY_A)
            {
                slSynch(1);
                if (gmInventoryCountStub(unitId) == 0)
                    break;
                mnWindowSpritePrepareForRedrawStub(window);
                slSoundPlayStub(SE_MENU_CONFIRM);
                if (shop->action == SHOP_ACTION_SELL)
                {
                    mnShopSelectSell(unitId);
                }
                else if (shop->action == SHOP_ACTION_REPAIR)
                {
                    mnShopSelectRepair(unitId);
                }
                else
                {
                    result = mnForgeSelectItem(unitId);
                    if (result == 0)
                        goto done;
                }
                shop->cursor.anchor->motion = WINDOW_SPRITE_MOTION_WOBBLE;
                shop->cursorFrame           = SHOP_CURSOR_ENTER_TICKS;
                redraw                      = MENU_GRID_CHANGED_PAGE;
                continue;
            }
            if (PerWork.push & KEY_B)
            {
                slSoundPlayStub(SE_MENU_CANCEL);
            }
            else
            {
                redraw = mnGridMoveCursor(&memberIndex,
                                          shop->partyMemberCount,
                                          SHOP_PARTY_PAGE_MEMBERS);
                slSynch(1);
                goto chooseMember;
            }
            result = -1;
            goto done;
        }
        // The selected member has nothing to sell, repair or forge.
        slSoundPlayStub(SE_MENU_CANCEL);
    }
done:
    mnItemIconGridSetVisible(0);
    mnReleasePartyFiguresStub();
    mnWindowCloseStub(window, 2);
    window = shop->itemWindow;
    mnWindowCloseStub(window, 2);
    window = shop->moneyWindow;
    mnWindowCloseStub(window, 2);
    slSynch(1);
    return result;
}

// The price window and the item details window are sized to their text.
#define PRICE_WINDOW_X       BY_LANGUAGE(16, 15, 14, 15, 14, 15)
#define PRICE_WINDOW_WIDTH   BY_LANGUAGE(14, 15, 16, 15, 16, 15)
#define DETAILS_WINDOW_WIDTH BY_LANGUAGE(13, 16, 18, 18, 18, 18)

// Lets the player choose items to sell, repair or forge from the party member's
// grid, one at a time, with each one's price and description, until B or the
// inventory is empty. Returns -1 when cancelled, 0 when the inventory ran out
// or, at the forge, an item was taken.
Sint32 mnShopSelectSell(Sint32 unitId)
{
    SHOP_STATE *shop;
    WINDOW     *descriptionWindow;
    WINDOW     *priceWindow;
    UNIT       *unit;
    Sint32      inventoryCount;
    Sint32      slot;
    WINDOW     *window;
    Bool        redraw;
    Sint32      itemId;
    Sint32      result;
    Sint32      count;

    shop           = RamHeapSlots->menuState;
    unit           = gmUnitGet(unitId);
    slot           = 0;
    inventoryCount = 1;
    priceWindow    = mnWindowCreateStub(
        PRICE_WINDOW_X, 8, PRICE_WINDOW_WIDTH, 4, WINDOW_FLAG_INSTANT);
    do
    {
        descriptionWindow =
            mnWindowCreateStub(0, 5, 30, 3, WINDOW_FLAG_INSTANT);
        shop->cursor.anchor->motion = WINDOW_SPRITE_MOTION_HOP_DOWN_LEFT;
        shop->cursorFrame           = SHOP_CURSOR_ENTER_TICKS;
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
                mnCursorPlace(shop->itemWindow,
                              slot % SHOP_INVENTORY_COLUMNS * 16,
                              slot / SHOP_INVENTORY_COLUMNS * 16 + 8);
                shop->cursorFrame = 3;
                if (shop->action == SHOP_ACTION_SELL)
                    mnShopDrawItemPrice(priceWindow,
                                        itemId,
                                        mnShopSalePrice(unit->inventory[slot]),
                                        SHOP_PRICE_KIND_SELL);
                else if (shop->action == SHOP_ACTION_REPAIR)
                    mnShopDrawItemPrice(
                        priceWindow,
                        itemId,
                        mnShopRepairPrice(unit->inventory[slot]),
                        SHOP_PRICE_KIND_REPAIR);
                else
                    mnShopDrawItemPrice(priceWindow,
                                        itemId,
                                        mnForgeGetItemCondition(itemId),
                                        SHOP_PRICE_KIND_FORGE);
                mnShopDrawMessage(descriptionWindow,
                                  itemId + (Sint32)MsgItemDescription);
            }
            if (PerWork.push & KEY_A)
            {
                slSoundPlayStub(SE_MENU_CONFIRM);
                result = 0;
                break;
            }
            if (PerWork.push & KEY_B)
            {
                slSoundPlayStub(SE_MENU_CANCEL);
                result = -1;
                break;
            }
            if (PerWork.data & KEY_SELECT)
            {
                Uint32 inventoryEntry = unit->inventory[slot];

                slSoundPlayStub(SE_RECOVERY);
                window = mnWindowCreateStub(
                    0, 9, DETAILS_WINDOW_WIDTH, 10, WINDOW_FLAG_INSTANT);
                mnItemMenuDrawItemDetailsStub(window, inventoryEntry);
                *(Uint8 *)&shop->memberSpritesShown = 0;
                while (PerWork.data & KEY_SELECT)
                    slSynch(1);
                shop->memberSpritesShown = 1;
                mnWindowCloseStub(window, 2);
                mnShopDrawMoney();
                mnWindowSpritePrepareForRedrawStub(shop->listWindow);
#if LANGUAGE != LANGUAGE_JAPANESE && LANGUAGE != LANGUAGE_ENGLISH
                mnShopDrawMemberItems(shop->itemWindow, unitId);
#endif
                slSynch(1);
                // The Japanese release goes on to the next tick without
                // redrawing the cursor, price and name.
#if LANGUAGE != LANGUAGE_JAPANESE
                redraw = TRUE;
                continue;
#endif
            }
            else
            {
                if (PerWork.repeat & KEY_LEFT)
                {
                    slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                    slot--;
                    slot   = (inventoryCount + slot) % inventoryCount;
                    redraw = TRUE;
                }
                if (PerWork.repeat & KEY_RIGHT)
                {
                    slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                    slot++;
                    slot   = (inventoryCount + slot) % inventoryCount;
                    redraw = TRUE;
                }
                if (PerWork.repeat & KEY_UP)
                {
                    slot -= SHOP_INVENTORY_COLUMNS;
                    if (slot < 0)
                        slot += INVENTORY_SLOTS;
                    while (slot >= inventoryCount)
                        slot -= SHOP_INVENTORY_COLUMNS;
                    slSoundPlayStub(SE_MENU_CURSOR_MOVE);
                    redraw = TRUE;
                }
                if (PerWork.repeat & KEY_DOWN)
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
        }
        mnWindowCloseStub(descriptionWindow, 2);
        slSynch(1);
        if (result != 0)
            break;
        if (shop->action == SHOP_ACTION_SELL)
        {
            count = mnShopSelectSellCount(unitId, slot);
            if (count != -1)
                mnShopSellItem(unitId, slot, count);
            mnShopShowKeeperMessage((Sint32)MsgSellAnythingElse);
        }
        else if (shop->action == SHOP_ACTION_REPAIR)
        {
            mnShopRepairItem(unitId, slot);
            mnShopShowKeeperMessage((Sint32)MsgRepairAnythingElse);
        }
        else
        {
            result = mnForgeOfferItem(unitId, slot);
            if (result == 0)
                break;
            mnShopShowKeeperMessage((Sint32)MsgWhichItemNeedsAttention);
        }
    } while (gmInventoryCountStub(unitId) != 0);
    mnWindowCloseStub(priceWindow, 2);
    return result;
}

#undef PRICE_WINDOW_X
#undef PRICE_WINDOW_WIDTH
#undef DETAILS_WINDOW_WIDTH

// Where the item grid writes MsgNoItems for a party member with no items, in
// pixels.
#define SHOP_EMPTY_GRID_X ITALIAN_OR(20, 8)
#define SHOP_EMPTY_GRID_Y ITALIAN_OR(12, 20)

// Draws the party member's items as icons in rows of five, or a line saying it
// has none.
void mnShopDrawMemberItems(WINDOW *window, Sint32 unitId)
{
    if (window != NULL)
    {
        mnWindowSpritePrepareForRedrawStub(window);
        mnItemIconGridShowInventory(window, 8, 0, unitId);
        if (gmInventoryCountStub(unitId) == 0)
            mnTextDrawMessageStub((Sint32)MsgNoItems,
                                  window,
                                  SHOP_EMPTY_GRID_X,
                                  SHOP_EMPTY_GRID_Y);
    }
}

#undef SHOP_EMPTY_GRID_X
#undef SHOP_EMPTY_GRID_Y

// Asks how many of a stack to sell, when the party member holds more than one,
// and returns the count, -1 when cancelled; 1 otherwise.
Sint32 mnShopSelectSellCount(Sint32 unitId, Sint32 slot)
{
    Sint32           result;
    Sint16           savedX;
    Sint16           savedY;
    Sint32           price;
    Sint32           count;
    Sint32           selection;
    ITEM_DEFINITION *item;
    SHOP_STATE      *shop;
    UNIT            *unit;

    shop      = RamHeapSlots->menuState;
    unit      = gmUnitGet(unitId);
    item      = gmItemGetDefinitionStub(unit->inventory[slot]);
    result    = 1;
    price     = mnShopSalePrice(unit->inventory[slot]);
    count     = gmInventoryGetQuantityStub(unitId, slot);
    selection = count;
    if ((item->flags & ITEM_STACKABLE) && count > 1)
    {
        mnShopShowKeeperMessage((Sint32)MsgHowManyToSell);
        savedX                      = shop->cursor.targetX;
        savedY                      = shop->cursor.targetY;
        shop->cursor.anchor->motion = WINDOW_SPRITE_MOTION_WOBBLE;
        shop->cursorFrame           = SHOP_CURSOR_ENTER_TICKS;
        mnCursorPlace(NULL, SHOP_QUANTITY_CURSOR_X, 48);
        result = mnShopSelectQuantity(0, selection, price);
        slSynch(1);
        mnIconShowStub(shop->cursor.anchor);
        mnCursorPlace(NULL, savedX, savedY);
    }
    return result;
}

// Sells `count` of the item in `slot` once the player accepts the shopkeeper's
// offer, worded for a broken item, for several or for a rare one. A `count` of
// -1 is the offer for the equipment a purchase replaced, and sells one. The
// shop refuses an item it pays nothing for and one its wearer cannot take off.
void mnShopSellItem(Sint32 unitId, Sint32 slot, Sint32 count)
{
    SHOP_STATE *shop;

    shop = RamHeapSlots->menuState;
    {
        UNIT  *unit           = gmUnitGet(unitId);
        Sint32 itemId         = unit->inventory[slot] & INVENTORY_ITEM_ID_MASK;
        ITEM_DEFINITION *item = gmItemGetDefinitionStub(itemId);
        Uint8            rare = item->flags & ITEM_RARE;
        Sint32           all  = 0;
        Sint32           total;
        Sint32           msg;
        Sint32           i;

        if (count == -1)
        {
            all   = 1;
            count = 1;
        }
        total = mnShopSalePrice(unit->inventory[slot]) * count;
        if (total == 0)
        {
            mnMessageArgumentPushStub(itemId, MESSAGE_ARGUMENT_ITEM);
            mnShopShowKeeperMessageHidingCursor((Sint32)MsgWeDoNotBuy);
            return;
        }
        if ((unit->inventory[slot] & INVENTORY_EQUIPPED)
            && (item->flags & ITEM_CANNOT_UNEQUIP))
        {
            mnMessageArgumentPushStub(itemId, MESSAGE_ARGUMENT_ITEM);
            mnShopShowKeeperMessageHidingCursor((Sint32)MsgCannotSellEquipped);
            return;
        }
        if (all)
            msg = (Sint32)MsgOldItemSellOffer;
        else if (unit->inventory[slot] & INVENTORY_BROKEN)
            msg = (Sint32)MsgDamagedSellOffer;
        else if (count > 1)
            msg = (Sint32)MsgSellTotal;
        else if (rare)
            msg = (Sint32)MsgRareSellOffer;
        else
            msg = (Sint32)MsgSellOffer;
        mnMessageArgumentPushStub(itemId, MESSAGE_ARGUMENT_ITEM);
        mnMessageArgumentPushStub(total, MESSAGE_ARGUMENT_NUMBER);
        mnShopShowKeeperMessageHidingCursor(msg);
        if (mnShopAskYesNo(0) != 0)
        {
            if (rare || all)
                msg = (Sint32)MsgKeepIt;
            else
                msg = (Sint32)MsgChangedMind;
            mnShopShowKeeperMessageHidingCursor(msg);
            return;
        }
        slSoundPlayStub(SE_SHOP_SELL);
        for (i = 0; i < count; i++)
            gmInventoryDiscardStub(unitId, slot);
        gmUnitRefreshPsynergyStub(unitId);
        gmUnitCalculateStub(unitId);
        gmPartyAdjustCoinsStub(total);
        mnShopDrawMoney();
        mnShopDrawMemberItems(shop->itemWindow, unitId);
        if (rare || all)
            msg = (Sint32)MsgSold;
        else
            msg = (Sint32)MsgDeal;
        mnShopShowKeeperMessageHidingCursor(msg);
    }
}
