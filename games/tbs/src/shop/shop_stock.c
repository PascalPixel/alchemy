// The Game Ticket counter, the gift items and every shop's stock.

#include "shop_internal.h"
#include "battle/battle.h"
#include "flags.h"
#include "game/main_routine_state.h"
#include "game/stubs.h"
#include "item_ids.h"
#include "shop/shop.h"
#include "sound/stubs.h"
#include "text/msg_ids.h"
#include "window/select.h"
#include "window/stubs.h"

// Gives a Game Ticket once the party's spending in shops reaches the next
// ticket's cost, and lets the player choose who takes it.
void mnShopGiveGameTicket(WINDOW *window, WINDOW *itemWindow)
{
    SHOP_STATE *shop = MenuState;
    Sint32      creditCost;
    Uint32      savedSelectedItem;
    Sint32      redraw;
    Sint32      unitId;
    Sint32      memberIndex;
    Sint32      msgBase;
    Sint32      slot;

    redraw            = 1;
    unitId            = 0;
    savedSelectedItem = shop->selectedItem;
    creditCost =
        ShopGameTicketCreditCosts[MainRoutineStateWork.holdings.shopGifts];
    memberIndex = 0;

    // A ticket is paid for by the coins already spent, which it uses up; the
    // party's coins are left alone.
    if (creditCost > MainRoutineStateWork.holdings.shopCredit)
        return;
    shop->selectedItem = ITEM_GAME_TICKET;
    mnMessageArgumentPushStub(ITEM_GAME_TICKET, MESSAGE_ARGUMENT_ITEM);
    msgBase = MsgTokenGift;
    // "Let me give you this Game Ticket as a token of my gratitude."
    mnShopShowKeeperMessageHidingCursor(msgBase);
    mnMessageArgumentPushStub(shop->selectedItem, MESSAGE_ARGUMENT_ITEM);
    // "So who gets this Game Ticket?"
    mnShopShowKeeperMessageHidingCursor(msgBase + 1);

    while (1)
    {
        if (redraw != 0)
        {
            redraw = 0;
            memberIndex =
                (memberIndex + shop->partyMemberCount) % shop->partyMemberCount;
            unitId = shop->partyMemberIds[memberIndex];
            mnCursorPlace(window, memberIndex * 24 - 12, 0);
            shop->cursorMoveTicks = 3;
            mnShopDrawParty(window, memberIndex, shop->selectedItem);
            mnShopDrawCarriedItem(itemWindow, unitId, shop->selectedItem);
        }
        if ((PerPush & KEY_A) != 0)
        {
            // The ticket goes into the pack to see that it fits, and comes out
            // again until the shopkeeper has handed it over.
            slot = gmInventoryAddItemStub(unitId, shop->selectedItem);
            if (slot < 0)
            {
                slSoundPlayStub(SE_MENU_CANCEL);
                mnMessageArgumentPushStub(unitId, MESSAGE_ARGUMENT_ACTOR);
                mnMessageArgumentPushStub(shop->selectedItem,
                                          MESSAGE_ARGUMENT_ITEM);
                if (gmInventoryCountStub(unitId) == INVENTORY_SLOTS)
                    // "Your pack is full, (the member). Who will you give this
                    // to?"
                    mnShopShowKeeperMessage(MsgPackFull);
                else
                    // "You can't carry any more of this item, (the member), so
                    // who gets it?"
                    mnShopShowKeeperMessage(MsgCannotCarryItem);
                continue;
            }
            gmInventoryRemoveStub(unitId, slot);
            slSoundPlayStub(SE_SHOP_PURCHASE);
            // "Then here you go!"
            mnShopShowKeeperMessageHidingCursor(MsgHereYouGo);
            gmInventoryAddItemStub(unitId, shop->selectedItem);
            gmPartyAdjustShopCreditStub(-creditCost);
            gmPartyAdjustShopGiftsStub(1);
            break;
        }
        if ((PerPush & KEY_B) != 0)
        {
            // "What! You don't want it?"
            mnShopShowKeeperMessageHidingCursor(MsgDontWantIt);
            slSoundPlayStub(SE_MENU_CANCEL);
            break;
        }
        if ((PerRepeat & KEY_LEFT) != 0)
        {
            slSoundPlayStub(SE_MENU_CURSOR_MOVE);
            memberIndex--;
            redraw = 1;
        }
        if ((PerRepeat & KEY_RIGHT) != 0)
        {
            slSoundPlayStub(SE_MENU_CURSOR_MOVE);
            memberIndex++;
            redraw = 1;
        }
        slSynch(1);
    }
    shop->selectedItem = savedSelectedItem;
}

// Returns how many stock rows there are; mnShopRun refuses a row past them.
Sint32 mnShopStockGetRowCount(void)
{
    return SHOP_STOCK_ROWS;
}

// Adds a shop's artifacts to the shared stock on its first visit, so an item
// two shops list can be bought twice.
void mnShopStockAddArtifacts(Sint32 stockRow)
{
    const Sint16 *stockEntries;
    const Sint16 *artifactCursor;
    Sint32        itemId;
    Sint32        artifactIndex;
    Sint32        initializedFlag;

    initializedFlag = stockRow + FLAG_SHOP_ARTIFACTS_STOCKED;
    if (gmFlagGetStub(initializedFlag) == 0)
    {
        gmFlagSetStub(initializedFlag);
        artifactIndex = 0;
        itemId        = ShopStockTable[stockRow][SHOP_STOCK_ARTIFACTS];
        if (itemId != 0)
        {
            stockEntries   = ShopStockTable[stockRow];
            artifactCursor = stockEntries + SHOP_STOCK_ARTIFACTS;
            do
            {
                gmItemAdjustRareItemStockStub(itemId, 1);
                artifactIndex++;
                if (artifactIndex > SHOP_STOCK_ARTIFACT_COUNT - 1)
                    break;
                artifactCursor++;
                itemId = *artifactCursor;
            } while (itemId != 0);
        }
    }
}

// Copies the shop's ordinary stock, up to 24 items, to `output` with a 0 after,
// and returns how many.
Sint32 mnShopStockCopyItems(Sint32 stockRow, Sint16 *output)
{
    const Sint16 *src;
    Sint16       *dest;
    Sint32        count;
    Uint32        item;

    count = 0;
    if (ShopStockTable[stockRow][SHOP_STOCK_ITEMS] != 0)
    {
        dest = output;
        src  = ShopStockTable[stockRow];
        do
        {
            item  = (Uint16)*src;
            *dest = item;
            count++;
            src++;
            dest++;
            if (count > SHOP_STOCK_ITEM_COUNT - 1)
                break;
        } while (*src != 0);
    }
    output[count] = 0;
    return count;
}

// Returns the shop's type from the last column of its stock row (enum
// SHOP_TYPE).
Sint32 mnShopStockGetType(Sint32 stockRow)
{
    return ShopStockTable[stockRow][SHOP_STOCK_TYPE];
}
