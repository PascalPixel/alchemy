// The shop's quantity bar and price sprites, the field's colours tinted and
// restored (the Sanctum's healing, a Djinni joining the party), and the hand
// cursor's glides.

#include "shop_internal.h"
#include "battle/battle.h"
#include "debug/debug.h"
#include "field/engine_stubs.h"
#include "field/scene_tables.h"
#include "shop/shop.h"
#include "window/stubs.h"

// The ticks the field's colours take to fade to a shop's tint and back.
#define SHOP_TINT_TICKS 16

// Colours the first itemCount segments of the quantity bar in `color` (enum
// QUANTITY_BAR_COL).
void mnQuantityBarFill(Sint32 itemCount, Sint32 color, Uint8 *tileBuf)
{
    Sint32 segment;

    // One byte holds two 4-bit pixels, the left one in the low nibble: a black
    // pixel (colour 1), then one of the segment's colour.
    color = (color << 4) + 1;
    for (segment = 0; segment < itemCount; segment++)
    {
        // The segment's byte in rows 1 to 6.
        Uint8 *column = tileBuf + ShopQuantityBarSegmentOffsets[segment];

        column[1 * TILE_ROW_SIZE_4BPP] = color;
        column[2 * TILE_ROW_SIZE_4BPP] = color;
        column[3 * TILE_ROW_SIZE_4BPP] = color;
        column[4 * TILE_ROW_SIZE_4BPP] = color;
        column[5 * TILE_ROW_SIZE_4BPP] = color;
        column[6 * TILE_ROW_SIZE_4BPP] = color;
    }
}

// Draws one digit of a price at its place (0 for the ones) over the blank
// price's tiles. A digit is up to four rows of eight pixels, the right half of
// one tile and the left half of the next; its glyph's bytes end at the first 0.
void mnShopDrawPriceDigit(Sint32 digit, Uint8 *tileBuf, Uint32 digitPos)
{
    Uint8 *src  = ShopGlyphBytes + digit * TILE_SIZE_4BPP;
    Uint8 *dest = tileBuf + ShopPriceDigitTileOffsets[digitPos] + 2;
    Sint32 row;

    for (row = 0; row < 4; row++)
    {
        if (*src != 0)
        {
            dest[0] = *src++;
            if (*src != 0)
            {
                dest[1] = *src++;
                if (*src != 0)
                {
                    dest[TILE_SIZE_4BPP - 2] = *src++;
                    if (*src != 0)
                        dest[TILE_SIZE_4BPP - 1] = *src++;
                }
            }
        }
        dest += TILE_ROW_SIZE_4BPP;
    }
}

// Builds a price of up to five digits as a sprite on window at (x, y). Returns
// the sprite, or NULL with no free slot.
WINDOW_SPR *
mnShopCreatePriceSprite(Sint32 value, WINDOW *window, Sint32 x, Sint32 y)
{
    Uint8      *tileBuf;
    Sint32      resourceSlot;
    WINDOW_SPR *priceSprite;

    tileBuf     = slHeapSlotAllocateEWRAM(HEAP_SLOT_TILE_SCRATCH, 1024);
    priceSprite = 0;
    // the blank price's eight tiles (8 * TILE_SIZE_4BPP bytes)
    slDMAXCopy(ShopPriceTiles,
               tileBuf,
               DMA_COPY_WORDS(8 * TILE_SIZE_4BPP / 4),
               REG_DMA3);
    mnShopDrawPriceDigit(value % 10, tileBuf, 0);
    value = value / 10;
    if (value != 0)
    {
        mnShopDrawPriceDigit(value % 10, tileBuf, 1);
        value = value / 10;
        if (value != 0)
        {
            mnShopDrawPriceDigit(value % 10, tileBuf, 2);
            value = value / 10;
            if (value != 0)
            {
                Sint32 remainingDigits;

                mnShopDrawPriceDigit(value % 10, tileBuf, 3);
                remainingDigits = value / 10;
                if (remainingDigits != 0)
                    mnShopDrawPriceDigit(remainingDigits % 10, tileBuf, 4);
            }
        }
    }
    resourceSlot = slVRAMCacheFindFreeEntry();
    if (resourceSlot != VRAM_CACHE_ENTRY_COUNT)
    {
        slVRAMCacheLoad(resourceSlot, 8 * TILE_SIZE_4BPP, tileBuf);
        priceSprite = mnWindowSpriteCreateStub(
            resourceSlot, WINDOW_SPRITE_SIZE_16X32, window, x, y);
    }
    slHeapSlotRelease(HEAP_SLOT_TILE_SCRATCH);
    return priceSprite;
}

// Saves the field's background colours in the field state and fades them to
// `tint` (PALETTE_TINT_CUSTOM with a colour) over SHOP_TINT_TICKS ticks.
void mnShopSaveAndTintFieldPalette(Sint32 tint)
{
    // UB: slot 32 lies past scalar FieldStateWork.
#if FIX_POINTER_OUTSIDE_OBJECT
    PALETTE_FADE *paletteBuffers = PaletteFadeState;
    Uint8        *fieldBytes     = (Uint8 *)FieldStateWork;
#else
    Uint32       *stateCells = (Uint32 *)&FieldStateWork;
    PALETTE_FADE *paletteBuffers =
        (PALETTE_FADE *)stateCells[HEAP_SLOT_PALETTE_FADE - HEAP_SLOT_FIELD];
    Uint8 *fieldBytes = (Uint8 *)stateCells[0];
#endif
    Uint16 *savedPalette = paletteBuffers->target;

    slDMAXCopy(savedPalette,
               fieldBytes + offsetof(FIELD_STATE, savedFadeTarget),
               DMA_COPY_WORDS(PALETTE_FADE_BG_COLORS * 3 * sizeof(Uint16) / 4),
               REG_DMA3);
    slDMAXCopy(savedPalette,
               paletteBuffers->current,
               DMA_COPY_WORDS(sizeof(paletteBuffers->current) / 4),
               REG_DMA3);
    fdPaletteFadeSetTargetStub(tint, 1);
    fdPaletteFadeStartInterpolationStub(SHOP_TINT_TICKS);
}

// Fades back to the colours mnShopSaveAndTintFieldPalette saved, over
// SHOP_TINT_TICKS ticks.
void mnShopRestoreFieldPalette(void)
{
    fdPaletteFadeSetTargetStub(
        (Sint32)FieldStateWork + offsetof(FIELD_STATE, savedFadeTarget), 1);
    fdPaletteFadeStartInterpolationStub(SHOP_TINT_TICKS);
}

// Moves the cursor a tick along its straight line toward its target.
void mnCursorAdvance(MENU_CURSOR *cursor)
{
    WINDOW_SPR *sprite;
    Sint32      durationTicks;
    Sint32      ticksDone;
    Sint32      cursorX;
    Sint32      cursorY;

    if (cursor == NULL)
        return;
    durationTicks = cursor->ticks;
    if (durationTicks == 0)
        return;
    sprite    = cursor->anchor;
    ticksDone = ++cursor->elapsed;
    cursorX   = cursor->x
            + (cursor->targetX - (Sint16)cursor->x) * ticksDone / durationTicks;
    sprite->x            = cursorX;
    sprite->sprite.oam.x = cursorX;
    cursorY              = cursor->y
            + (cursor->targetY - (Sint16)cursor->y) * ticksDone / durationTicks;
    sprite->y            = cursorY;
    sprite->sprite.oam.y = cursorY;
    if (ticksDone == durationTicks)
    {
        cursor->ticks   = 0;
        cursor->elapsed = 0;
    }
}

// Eases a cursor toward its target, a quarter of the way on each axis a tick
// and at least a pixel; the settings and name-entry screens move their markers
// with it.
void mnCursorMoveTowardTarget(MENU_CURSOR *cursor)
{
    WINDOW_SPR *sprite;
    Sint32      delta;
    Sint32      step;

    sprite = cursor->anchor;
    if (sprite != NULL)
    {
        delta = sprite->x - cursor->targetX;
        step  = delta / 4;
        if (step < 0)
            step = -step;
        if (delta > 0)
        {
            if (step != 0)
                sprite->x = sprite->x - step;
            else
                sprite->x = sprite->x - 1;
            sprite->sprite.oam.x = sprite->x;
        }
        else if (delta < 0)
        {
            if (step != 0)
                sprite->x = sprite->x + step;
            else
                sprite->x = sprite->x + 1;
            sprite->sprite.oam.x = sprite->x;
        }

        delta = sprite->y - cursor->targetY;
        step  = delta / 4;
        if (step < 0)
            step = -step;
        if (delta > 0)
        {
            if (step != 0)
                sprite->y = sprite->y - step;
            else
                sprite->y = sprite->y - 1;
            sprite->sprite.oam.y = sprite->y;
        }
        else if (delta < 0)
        {
            if (step != 0)
                sprite->y = sprite->y + step;
            else
                sprite->y = sprite->y + 1;
            sprite->sprite.oam.y = sprite->y;
        }
    }
}

// Starts a glide of the cursor from where it is to (targetX, targetY) over
// `ticks` ticks, for mnCursorAdvance to run.
void mnCursorSet(MENU_CURSOR *cursor,
                 Sint32       targetX,
                 Sint32       targetY,
                 Sint32       ticks)
{
    WINDOW_SPR *anchor = cursor->anchor;

    cursor->x          = anchor->x;
    cursor->y          = anchor->y;
    cursor->targetX    = targetX;
    cursor->targetY    = targetY;
    cursor->ticks      = ticks;
    cursor->elapsed    = 0;
}

// Places the cursor and its sprite at (x, y) at once, with a one-tick glide
// that has already arrived.
void mnCursorSetPosImmediate(MENU_CURSOR *cursor, Sint32 x, Sint32 y)
{
    cursor->targetX              = x;
    cursor->ticks                = 1;
    cursor->elapsed              = 0;
    cursor->x                    = x;
    cursor->anchor->sprite.oam.x = cursor->anchor->x = x;
    cursor->targetY                                  = y;
    cursor->y                                        = y;
    cursor->anchor->sprite.oam.y = cursor->anchor->y = y;
}

// Starts the hand cursor's glide to (x, y) pixels inside `window` (the screen
// when it is NULL), over the ticks shop->cursorMoveTicks holds.
void mnCursorPlace(WINDOW *window, Sint32 x, Sint32 y)
{
    Sint32      cursorX;
    Sint32      cursorY;
    SHOP_STATE *shop;

    cursorX = x;
    cursorY = y;
    shop    = MenuState;
    // A window's position is in tiles, and its interior starts a tile in, past
    // its border.
    if (window != NULL)
    {
        cursorX = cursorX + (window->x * 8) + 8;
        cursorY = cursorY + (window->y * 8) + 8;
    }
    mnCursorSet(&shop->cursor, cursorX, cursorY, (Sint8)shop->cursorMoveTicks);
}
