// The stat and Djinn arrows and the Psynergy icons the menus load into VRAM
// blocks.

#include "menu_internal.h"
#include "item_state.h"
#include "menu/menu.h"
#include "menu/status.h"
#include "system.h"

// Loads the Djinn menu's up and down arrows (djinn_arrow_up and
// djinn_arrow_down) into two free VRAM blocks, kept in the state's
// resourceSlots[0] and [1] for mnIconCreateDjinnArrow.
void mnLoadDjinnArrows(void)
{
    Sint32           firstSlot;
    Sint32           secondSlot;
    ITEM_MENU_STATE *activeState;

    activeState                   = MenuState;
    // slVRAMCacheFindFreeEntry returns VRAM_CACHE_ENTRY_COUNT (96), never -1,
    // when no slot is free, so these tests always pass; slVRAMCacheLoad refuses
    // slot 96 itself.
    firstSlot                     = slVRAMCacheFindFreeEntry();
    activeState->resourceSlots[0] = firstSlot;
    if (firstSlot != -1)
    {
        slVRAMCacheLoad(firstSlot, ICON_TILE_BYTES, MenuDjinnArrowUpTiles);
    }
    secondSlot                    = slVRAMCacheFindFreeEntry();
    activeState->resourceSlots[1] = secondSlot;
    if (secondSlot != -1)
    {
        slVRAMCacheLoad(secondSlot, ICON_TILE_BYTES, MenuDjinnArrowDownTiles);
    }
}

// Releases both cached icon resources used by the menu: the two arrows in the
// state's resourceSlots, which mnItemMenuRun and mnDjinnMenuRun free as they
// close.
void mnIconMenuReleaseArrows(void)
{
    ITEM_MENU_STATE *menu;

    menu = MenuState;
    slVRAMCacheFreeEntry(menu->resourceSlots[0]);
    slVRAMCacheFreeEntry(menu->resourceSlots[1]);
}

// Loads ability abilityId's Psynergy icon into VRAM block slot: its tiles are
// built (mnAbilityBuildIconTilesStub) in a scratch ICON_TRANSFER in
// HEAP_SLOT_ICON_TRANSFER, which is released again. Returns the block's first
// tile.
Sint32 mnIconLoadResourceIntoSlot(Sint32 abilityId, Sint32 slot)
{
    Sint32         decodedResource;
    Sint32         selectedSlot;
    Sint32         firstTile;
    ICON_TRANSFER *allocation;

    allocation =
        slHeapSlotAllocateEWRAM(HEAP_SLOT_ICON_TRANSFER, sizeof(ICON_TRANSFER));
    selectedSlot = slot;
    mnAbilityBuildIconTilesStub(
        abilityId, 0, &selectedSlot, &decodedResource, 1);
    firstTile = slVRAMCacheReload(slot, (Sint32)allocation->tiles);
    slHeapSlotRelease(HEAP_SLOT_ICON_TRANSFER);
    return firstTile;
}

// Shows ability abilityId's Psynergy icon at (x, y) of window, in a free VRAM
// block, for the Djinn preview's Psynergy lists; with no block free, nothing.
// Returns no value; callers ignore it.
Sint32
mnIconCreatePsynergyIcon(WINDOW *window, Sint32 x, Sint32 y, Sint32 abilityId)
{
    Sint32 slot;

    slot = slVRAMCacheFindFreeEntry();
    // VRAM_CACHE_ENTRY_COUNT means no slot was free.
    if (slot != VRAM_CACHE_ENTRY_COUNT)
    {
        mnIconLoadResourceIntoSlot(abilityId, slot);
        mnWindowSpriteCreateStub(slot, WINDOW_SPRITE_SIZE_16X16, window, x, y);
    }
#if FIX_FUNCTION_SIGNATURES
    return 0;
#endif
}

// Shows the up arrow (STAT_ARROW_UP) or down arrow (STAT_ARROW_DOWN) loaded by
// mnLoadStatArrows at (x, y) of window, beside a stat the equipment preview
// changes (mnTextDrawStatComparison). Returns 1, or -1 when the window has no
// sprite free.
Sint32
mnIconCreateStatChangeArrow(WINDOW *window, Sint32 x, Sint32 y, Sint32 variant)
{
    WINDOW_SPR      *object;
    Uint32           resource;
    ITEM_MENU_STATE *menu = MenuState;

    if (variant == STAT_ARROW_UP)
        resource = menu->resourceSlots[0];
    else
        resource = menu->resourceSlots[1];
    object = mnWindowSpriteCreateStub(
        resource, WINDOW_SPRITE_SIZE_16X16, window, x, y);
    if (object == 0)
    {
        // FAKEMATCH(dead): a test whose two arms both return -1.
        // * Without it, variant is local to BB 0 so 17.lreg assigns variant->r3
        // * and MenuState->r2, pushing y to r4 and window to r5; keeping
        // * variant live past BB 0 into 18.greg reserves r5 for it, leaves r2
        // * for y, and only collapses in 19.jump2.
        if (variant || x)
            return -1;
        else
            return -1;
    }
    // A glyph to the window, so that clearing it leaves the shared arrow block
    // loaded.
    object->kind          = WINDOW_SPRITE_PLAIN;
    object->animationStep = 0;
    object->motion        = ICON_SHOWN;
    return 1;
}

// Shows the Djinn menu's up arrow (STAT_ARROW_UP) or down arrow at (x, y) of
// window, beside a stat the Djinn preview changes, as
// mnIconCreateStatChangeArrow does: raised 3 pixels for the up arrow and 4 for
// the down one.
Sint32
mnIconCreateDjinnArrow(WINDOW *window, Sint32 x, Sint32 y, Sint32 variant)
{
    WINDOW_SPR      *object;
    Uint32           resource;
    ITEM_MENU_STATE *menu = MenuState;

    if (variant == STAT_ARROW_UP)
    {
        resource  = menu->resourceSlots[0];
        y        -= 3;
    }
    else
    {
        resource  = menu->resourceSlots[1];
        y        -= 4;
    }
    object = mnWindowSpriteCreateStub(
        resource, WINDOW_SPRITE_SIZE_16X16, window, x, y);
    if (object == 0)
    {
        // FAKEMATCH(dead): a test whose two arms both return -1.
        // * Without it, variant is local to BB 0 so 17.lreg assigns variant->r3
        // * and MenuState->r2, pushing y to r4 and window to r5; keeping
        // * variant live past BB 0 into 18.greg reserves r5 for it, leaves r2
        // * for y, and only collapses in 19.jump2.
        if (variant || x)
            return -1;
        else
            return -1;
    }
    object->kind          = WINDOW_SPRITE_PLAIN;
    object->animationStep = 0;
    object->motion        = ICON_SHOWN;
    return 1;
}
