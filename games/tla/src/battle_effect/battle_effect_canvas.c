// The canvas layer: its transfers, opening and closing it, its maps, the battle
// background's darkening behind it, the targets' flash timers, and lines.

#include "battle_effect_internal.h"

// Copies the canvas to VRAM once the effect has finished a tick, then clears,
// fades, darkens or brightens it as transferMode says.
void btEffectTransferCanvas(void)
{
    BATTLE_EFFECT_STATE *state = RamHeapSlots->battleEffect;
    void                *src   = RamHeapSlots->battleCanvas;
    Uint32               ime;

    IRQ_LOCK(ime);
    if (state->transferPending == 1)
    {
        state->transferPending = 0;
        IRQ_UNLOCK(ime);
        switch (state->transferMode)
        {
            case CANVAS_COPY:
                slWordsCopy((void *)BG_CHAR_BLOCK(1), src, CANVAS_BYTES);
                break;
            case CANVAS_COPY_AND_CLEAR:
                slWordsCopy((void *)BG_CHAR_BLOCK(1), src, CANVAS_BYTES);
                slWordsFill(src, CANVAS_BYTES, state->transferValue);
                break;
            case CANVAS_COPY_AND_FADE:
                if (state->transferValue == CANVAS_FADE_HALF)
                    slColorBufferHalve(
                        src, (void *)BG_CHAR_BLOCK(1), CANVAS_BYTES);
                else
                    slColorBufferScaleThreeQuarters(
                        src, (void *)BG_CHAR_BLOCK(1), CANVAS_BYTES);
                break;
            case CANVAS_COPY_AND_DARKEN:
                slColorBufferDarken(src,
                                    state->transferValue,
                                    (void *)BG_CHAR_BLOCK(1),
                                    CANVAS_BYTES);
                break;
            case CANVAS_COPY_AND_BRIGHTEN:
                slColorBufferBrighten(src,
                                      state->transferValue,
                                      (void *)BG_CHAR_BLOCK(1),
                                      CANVAS_BYTES);
                break;
        }
        // DEAD: nothing uses the counter read here; the ROM keeps its load.
        (void)state->framesSinceTransfer;
        state->framesSinceTransfer = 1;
    }
    else
    {
        IRQ_UNLOCK(ime);
        state->framesSinceTransfer++;
    }
}

// Copies the stamp's picture to its sprite's tiles once the effect has drawn
// it, then clears the picture.
void btEffectProcessPendingStampTransfer(void)
{
    Uint8  *state = RamHeapSlots->battleEffect;
    Uint32  ime;
    Sint32 *pending;

    IRQ_LOCK(ime);
    pending = &((BATTLE_EFFECT_STATE *)state)->stampPending;
    if (*pending == 1)
    {
        *pending = 0;
        IRQ_UNLOCK(ime);
        slWordsCopy((void *)STAMP_TILES(state),
                    STAMP_CANVAS(state),
                    OBJ_64X64_8BPP_BYTES);
        slWordsFill(STAMP_CANVAS(state), OBJ_64X64_8BPP_BYTES, 0);
    }
    else
    {
        IRQ_UNLOCK(ime);
    }
}

// Copies a picture the size of the battle background from the map cell buffer
// to BG character block 2 once the effect has finished a tick, as transferMode
// says.
void btEffectTransferFullScreenImage(void)
{
    BATTLE_EFFECT_STATE *state  = RamHeapSlots->battleEffect;
    void                *source = RamMapMetatileBuffer;
    Uint32               ime;

    IRQ_LOCK(ime);
    if (state->transferPending == 1)
    {
        state->transferPending = 0;
        IRQ_UNLOCK(ime);
        switch (state->transferMode)
        {
            case CANVAS_COPY:
                slWordsCopy(
                    (void *)BG_CHAR_BLOCK(2), source, BATTLE_BACKGROUND_BYTES);
                break;
            case CANVAS_COPY_AND_CLEAR:
                slWordsCopy(
                    (void *)BG_CHAR_BLOCK(2), source, BATTLE_BACKGROUND_BYTES);
                slWordsFill(
                    source, BATTLE_BACKGROUND_BYTES, state->transferValue);
                break;
            case CANVAS_COPY_AND_FADE:
                if (state->transferValue == CANVAS_FADE_HALF)
                    slColorBufferHalve(source,
                                       (void *)BG_CHAR_BLOCK(2),
                                       BATTLE_BACKGROUND_BYTES);
                else
                    slColorBufferScaleThreeQuarters(source,
                                                    (void *)BG_CHAR_BLOCK(2),
                                                    BATTLE_BACKGROUND_BYTES);
                break;
            case CANVAS_COPY_AND_DARKEN:
                slColorBufferDarken(source,
                                    state->transferValue,
                                    (void *)BG_CHAR_BLOCK(2),
                                    BATTLE_BACKGROUND_BYTES);
                break;
        }
        // DEAD: nothing uses the counter read here; the ROM keeps its load.
        (void)state->framesSinceTransfer;
        state->framesSinceTransfer = 1;
    }
    else
    {
        IRQ_UNLOCK(ime);
        state->framesSinceTransfer++;
    }
}

// The same for a picture drawn in the canvas's heap slot: a plain copy takes
// all of BATTLE_BACKGROUND_BYTES, while the clear, the fade and the darkening
// take only its first CANVAS_VIEW_BYTES.
void btEffectProcessPendingBlock2Transfer(void)
{
    BATTLE_EFFECT_STATE *state = RamHeapSlots->battleEffect;
    void                *src;
    Uint32               ime;

    IRQ_LOCK(ime);
    if (state->transferPending == 1)
    {
        src                    = RamHeapSlots->battleCanvas;
        state->transferPending = 0;
        IRQ_UNLOCK(ime);
        switch (state->transferMode)
        {
            case CANVAS_COPY:
                slWordsCopy(
                    (void *)BG_CHAR_BLOCK(2), src, BATTLE_BACKGROUND_BYTES);
                break;
            case CANVAS_COPY_AND_CLEAR:
                slWordsCopy(
                    (void *)BG_CHAR_BLOCK(2), src, BATTLE_BACKGROUND_BYTES);
                slWordsFill(src, CANVAS_VIEW_BYTES, state->transferValue);
                break;
            case CANVAS_COPY_AND_FADE:
                if (state->transferValue == CANVAS_FADE_HALF)
                    slColorBufferHalve(
                        src, (void *)BG_CHAR_BLOCK(2), CANVAS_VIEW_BYTES);
                else
                    slColorBufferScaleThreeQuarters(
                        src, (void *)BG_CHAR_BLOCK(2), CANVAS_VIEW_BYTES);
                break;
            case CANVAS_COPY_AND_DARKEN:
                slColorBufferDarken(src,
                                    state->transferValue,
                                    (void *)BG_CHAR_BLOCK(2),
                                    CANVAS_VIEW_BYTES);
                break;
        }
        // DEAD: nothing uses the counter read here; the ROM keeps its load.
        (void)state->framesSinceTransfer;
        state->framesSinceTransfer = 1;
    }
    else
    {
        IRQ_UNLOCK(ime);
        state->framesSinceTransfer++;
    }
}

// Row `row` of BG1's map.
#define BG1_MAP_ROW(row)                                                       \
    (BG_SCREEN_BLOCK(BATTLE_BG1_SCREEN_BLOCK) + (row) * MAP_ROW_BYTES)

// Writes BG1's map to show a picture CANVAS_SIZE wide from BG character block
// 2, as btTransitionBuildFlatTilemap does for the battle background: four rows
// of blank entries, two of BG1_CLEAR_TILE, then the picture's tiles in order,
// CANVAS_TILES rows of them, each row closed with BG1_CLEAR_TILE.
void btEffectBuildCanvasTilemap(void)
{
    Uint32 *map = (Uint32 *)BG_SCREEN_BLOCK(BATTLE_BG1_SCREEN_BLOCK);
    Uint32  tiles;
    Sint32  row;
    Sint32  column;

    slWordsFill((void *)map, 4 * MAP_ROW_BYTES, -1);
    map += 4 * MAP_ROW_WORDS;
    slWordsFill((void *)map,
                2 * MAP_ROW_BYTES,
                MAP_ENTRY_PAIR(BG1_CLEAR_TILE, BG1_CLEAR_TILE));
    map   += 2 * MAP_ROW_WORDS;
    tiles  = MAP_ENTRY_PAIR(BG1_BLOCK2_FIRST_TILE, BG1_BLOCK2_FIRST_TILE + 1);
    for (row = 0; row != CANVAS_TILES; row++)
    {
        for (column = 0; column != 8; column++)
        {
            *map++  = tiles;
            tiles  += MAP_ENTRY_PAIR(2, 2);
        }
        for (column = 0; column != 8; column++)
            *map++ = MAP_ENTRY_PAIR(BG1_CLEAR_TILE, BG1_CLEAR_TILE);
    }
}

// Writes the window, display and blend registers the effect keeps in its state,
// all at once.
void btEffectApplyWindowBlendRegisters(void)
{
    BATTLE_EFFECT_STATE *state = RamHeapSlots->battleEffect;

    REG_WIN0H                  = state->win0h;
    REG_WIN0V                  = state->win0v;
    REG_WIN1H                  = state->win1h;
    REG_WIN1V                  = state->win1v;
    REG_WININ                  = state->winin;
    REG_WINOUT                 = state->winout;
    REG_DISPCNT                = state->dispcnt;
    REG_BLDCNT                 = state->bldcnt;
    REG_BLDALPHA               = state->bldalpha;
}

// Writes the effect's BG2 scale to BG2PA and BG2PD and its reference point to
// BG2X and BG2Y.
void btDisplayApplyBg2Affine(void)
{
    BATTLE_EFFECT_STATE *state = RamHeapSlots->battleEffect;

    REG_BG2PA                  = state->bg2pa;
    REG_BG2PD                  = state->bg2pd;
    REG_BG2X                   = state->bg2x;
    REG_BG2Y                   = state->bg2y;
}

// Writes the effect's BG2 reference point to BG2X and BG2Y.
void btEffectApplyBg2Reference(void)
{
    BATTLE_EFFECT_STATE *state = RamHeapSlots->battleEffect;

    REG_BG2X                   = state->bg2x;
    REG_BG2Y                   = state->bg2y;
}

// Darkens the battle background a step each tick while the canvas is open, so
// the effect stands out, for as many ticks as fadeFrame says.
void btEffectDarkenBackgroundStep(void)
{
    BATTLE_EFFECT_STATE *state = RamHeapSlots->battleEffect;
    Sint32              *ticksLeft;
    BATTLE_STATE        *battle;

    ticksLeft = &state->fadeFrame;
    battle    = RamHeapSlots->battleState;

    if (*ticksLeft > 0)
    {
        Sint32 *step = &state->fadeStep;

        (*step)++;
        btColorBufferScaleStub(battle->palette,
                               (void *)&BG_PLTT_COLOR(6, 0),
                               toFIXED(1) - *step * BACKGROUND_LEVEL_STEP,
                               BATTLE_BACKGROUND_COLORS);
        (*ticksLeft)--;
    }
}

// Clears every target's flash timer.
void btEffectClearTintTimers(void)
{
    BATTLE_EFFECT_STATE *state = RamHeapSlots->battleEffect;

    slWordsClear(state->actorTimers, sizeof state->actorTimers);
}

// Counts down each target's flash timer and gives it its own palette back when
// one runs out.
void btEffectCountDownBattlerTints(void)
{
    BATTLE_EFFECT_STATE *state;
    Sint32               actorIndex;

    state = RamHeapSlots->battleEffect;
    for (actorIndex  = 0; actorIndex != ARRAY_COUNT(state->actorTimers);
         actorIndex += 1)
    {
        if (state->actorTimers[actorIndex] != 0)
        {
            if ((state->actorTimers[actorIndex] =
                     state->actorTimers[actorIndex] - 1)
                == 0)
            {
                btEffectTintBattler(state->args->targets[actorIndex],
                                    SPRITE_COLOR_NORMAL,
                                    TINT_KEEP,
                                    TINT_KEEP,
                                    0);
            }
        }
    }
}

// Shows the canvas on BG2 stretched to twice its width across the battle view,
// blended over the battle, with windows 0 and 1 over the battle view.
void btEffectSetupCanvasWindows(void)
{
    REG_BLDCNT   = BLDCNT_TGT1_BG2 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL;
    REG_BLDALPHA = EFFECT_BLEND_CANVAS(CANVAS_BLEND_LEVEL);
    REG_BG2X     = 0;
    REG_BG2Y     = -(BATTLE_VIEW_TOP << 8);
    REG_BG2PA    = Q_8_8(0.5);
    REG_BG2PB    = 0;
    REG_BG2PC    = 0;
    REG_BG2PD    = Q_8_8(1);
    EFFECT_SET_BATTLE_WINDOWS();
    REG_WINOUT = WINOUT_WIN01_BG0 | WINOUT_WIN01_CLR | WINOUT_WINOBJ_ALL;
}

// Opens the canvas layer over the battle, darkening the battle background
// behind it.
void btEffectStartCanvasLayer(Sint32 bgControl)
{
    BATTLE_EFFECT_STATE     *state      = RamHeapSlots->battleEffect;
    BATTLE_STATE            *battle     = RamHeapSlots->battleState;
    void                    *canvas     = RamHeapSlots->battleCanvas;
    BATTLE_BACKGROUND_STATE *background = RamHeapSlots->battleBg;
    Sint32                   row;
    Sint32                   column;
    Sint32                   offset;

    btEffectConfigureEffectDisplay();
    btEffectClearTintTimers();
    background->bg1ScrollMode = BATTLE_BACKGROUND_FIXED;
    slSynch(1);
    REG_BLDCNT = 0;
    IO_WRITE_QUEUE_PUSH((Uint32)&REG_DISPCNT,
                        DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON
                            | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON,
                        IO_WRITE_HALFWORD);
    BgScrollWork[1].y = BATTLE_BACKGROUND_SCROLL_Y;
    slSynch(1);

    btBackgroundSetModeStub(BATTLE_BACKGROUND_FIXED, battle->bg, 0);
    state->fadeFrame = 0;
    state->fadeStep  = 0;
    slSetEvent(btEffectDarkenBackgroundStep, EVENT_PASS_TICK);

    // Change BG2's settings while it is hidden.
    IO_WRITE_QUEUE_PUSH((Uint32)&REG_DISPCNT,
                        DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON
                            | DISPCNT_BG1_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON
                            | DISPCNT_WIN1_ON,
                        IO_WRITE_HALFWORD);
    slSynch(1);
    REG_BG2CNT = bgControl | BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS
               | BGCNT_SCREEN_BASE(7);
    IO_WRITE_QUEUE_PUSH((Uint32)&REG_DISPCNT,
                        DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON
                            | DISPCNT_BG1_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON
                            | DISPCNT_WIN1_ON,
                        IO_WRITE_HALFWORD);
    btCameraSetViewStub(0, 0, 0, BATTLE_ZOOM_NORMAL);
    background->bg1ScrollMode = BATTLE_BACKGROUND_NONE;
    slSynch(1);

    btEffectSetupCanvasWindows();
    REG_WININ = EFFECT_WIN0_LAYERS | WININ_WIN1_BG0 | WININ_WIN1_BG2
              | WININ_WIN1_OBJ | WININ_WIN1_CLR;
    IO_WRITE_QUEUE_PUSH(
        (Uint32)&REG_DISPCNT, EFFECT_DISPCNT, IO_WRITE_HALFWORD);

    offset = 0;
    for (row = 0; row != CANVAS_TILES; row++)
    {
        EFFECT_WRITE_CANVAS_MAP_ROW(row, column, offset);
    }

    slWordsClear(canvas, CANVAS_BYTES);
    slWordsClear(BG_CHAR_BLOCK(1), CANVAS_BYTES);
    state->shakeFrame      = 0;
    state->transferPending = 0;
    state->savedBg1X       = BgScrollWork[1].x;
    state->savedBg1Y       = BgScrollWork[1].y;
    slSynch(1);
}

// Unused: opens the canvas layer as btEffectStartCanvasLayer does, with the
// windows off and the battle background's saved colours put back before it
// darkens; nothing calls it.
UNUSED void btEffectOpenCanvasLayer(Sint32 bgControl)
{
    BATTLE_EFFECT_STATE     *state      = RamHeapSlots->battleEffect;
    BATTLE_STATE            *battle     = RamHeapSlots->battleState;
    void                    *canvas     = RamHeapSlots->battleCanvas;
    BATTLE_BACKGROUND_STATE *background = RamHeapSlots->battleBg;
    Sint32                   row;
    Sint32                   column;
    Sint32                   offset;

    btEffectClearTintTimers();
    background->bg1ScrollMode = BATTLE_BACKGROUND_FIXED;
    slSynch(1);
    REG_BLDCNT = 0;
    IO_WRITE_QUEUE_PUSH((Uint32)&REG_DISPCNT,
                        DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON
                            | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON,
                        IO_WRITE_HALFWORD);
    BgScrollWork[1].y = BATTLE_BACKGROUND_SCROLL_Y;
    slSynch(1);
    btBackgroundSetModeStub(
        BATTLE_BACKGROUND_FIXED, battle->bg, BATTLE_BACKGROUND_FADE_RESTORE);
    state->fadeFrame = BACKGROUND_DARKEN_TICKS;
    state->fadeStep  = 0;
    slSetEvent(btEffectDarkenBackgroundStep, EVENT_PASS_TICK);
    IO_WRITE_QUEUE_PUSH((Uint32)&REG_DISPCNT,
                        DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON
                            | DISPCNT_BG1_ON | DISPCNT_OBJ_ON,
                        IO_WRITE_HALFWORD);
    slSynch(1);
    REG_BG2CNT = bgControl | BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS
               | BGCNT_SCREEN_BASE(7);
    IO_WRITE_QUEUE_PUSH((Uint32)&REG_DISPCNT,
                        DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON
                            | DISPCNT_BG1_ON | DISPCNT_OBJ_ON,
                        IO_WRITE_HALFWORD);
    btCameraSetViewStub(0, 0, 0, BATTLE_ZOOM_NORMAL);
    background->bg1ScrollMode = BATTLE_BACKGROUND_NONE;
    slSynch(1);

    btEffectSetupCanvasWindows();
    REG_WININ = EFFECT_WIN0_LAYERS | WININ_WIN1_BG0 | WININ_WIN1_BG2
              | WININ_WIN1_OBJ | WININ_WIN1_CLR;
    IO_WRITE_QUEUE_PUSH(
        (Uint32)&REG_DISPCNT, EFFECT_DISPCNT, IO_WRITE_HALFWORD);
    slSynch(1);

    offset = 0;
    for (row = 0; row != CANVAS_TILES; row++)
    {
        EFFECT_WRITE_CANVAS_MAP_ROW(row, column, offset);
    }

    slWordsClear(canvas, CANVAS_BYTES);
    slWordsClear(BG_CHAR_BLOCK(1), CANVAS_BYTES);
    state->shakeFrame      = 0;
    state->transferPending = 0;
    slSynch(1);
}

// Opens the canvas layer with the canvas repeated across a wrapping map.
void btEffectStartTiledCanvas(Sint32 bgControl)
{
    Sint32 row;
    Sint32 column;
    Sint32 offset;

    btEffectStartCanvasLayer(bgControl);
    REG_BG2CNT = bgControl | BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS
               | BGCNT_SCREEN_BASE(7) | BGCNT_SIZE(1);
    offset     = 0;
    for (row = 0; row != CANVAS_TILES; row++)
    {
        EFFECT_WRITE_CANVAS_MAP_ROW(row, column, offset);
        for (column = 0; column != 8; column++, offset += 2)
        {
            *(volatile Uint16 *)((Uint8 *)BG_CANVAS_MAP + offset) = 0;
        }
    }
}

// Two entries of BG2's affine map, a byte each, both showing canvas tile
// `tile`.
#define AFFINE_TILE_PAIR(tile) ((tile) << 8 | (tile))

// Opens the canvas layer as btEffectStartTiledCanvas does, with the canvas's
// top right tile in the rest of each row in place of its top left.
void btEffectStartTiledCanvasFilled(Sint32 bgControl)
{
    Sint32 row;
    Sint32 column;
    Sint32 offset;

    btEffectStartCanvasLayer(bgControl);
    REG_BG2CNT = bgControl | BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS
               | BGCNT_SCREEN_BASE(7) | BGCNT_SIZE(1);
    offset     = 0;
    for (row = 0; row != CANVAS_TILES; row++)
    {
        EFFECT_WRITE_CANVAS_MAP_ROW(row, column, offset);
        for (column = 0; column != 8; column++, offset += 2)
        {
            *(volatile Uint16 *)((Uint8 *)BG_CANVAS_MAP + offset) =
                AFFINE_TILE_PAIR(CANVAS_TILES - 1);
        }
    }
}

// The levels the battle background brightens by each tick as the canvas closes,
// back to its own colours.
#define BACKGROUND_RESTORE_STEP 3

// Closes the canvas layer and brings the battle background's colours back.
void btEffectEndCanvasLayer(void)
{
    BATTLE_EFFECT_STATE *state  = RamHeapSlots->battleEffect;
    BATTLE_STATE        *battle = RamHeapSlots->battleState;
    Sint32               i;

    slSoundPlayStub(SOUND_FADE_OUT_ACTION_SE);
    BgScrollWork[1].x      = state->savedBg1X;
    BgScrollWork[1].y      = state->savedBg1Y;
    ProjectionWork.centerX = BATTLE_PROJECTION_CENTER_X;
    ProjectionWork.centerY = BATTLE_PROJECTION_CENTER_Y;
    REG_BG2CNT = BGCNT_PRIORITY(3) | BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS
               | BGCNT_SCREEN_BASE(7);
    slWordsClear(BG_CHAR_BLOCK(1), CANVAS_BYTES);
    slCloseEvent(btEffectDarkenBackgroundStep);
    // This overwrites the saved y restored above, so BG1 is always left at
    // BATTLE_BACKGROUND_SCROLL_Y.
    BgScrollWork[1].y = BATTLE_BACKGROUND_SCROLL_Y;
    IO_WRITE_QUEUE_PUSH((Uint32)&REG_DISPCNT,
                        DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON
                            | DISPCNT_BG1_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON
                            | DISPCNT_WIN1_ON,
                        IO_WRITE_HALFWORD);
    REG_BLDCNT = 0;
    slSynch(1);

    btBackgroundSetModeStub(BATTLE_BACKGROUND_ZOOMED, battle->bg, 7);
    slSynch(1);
    // The background brightens from the darkened level back to its own colours
    // over eight ticks.
    for (i = 0; i != BACKGROUND_DARKENED_LEVEL / BACKGROUND_RESTORE_STEP; i++)
    {
        btBackgroundSetPaletteLevelStub(battle->bg,
                                        BACKGROUND_DARKENED_LEVEL
                                            - BACKGROUND_RESTORE_STEP
                                            - i * BACKGROUND_RESTORE_STEP);
        slSynch(1);
    }

    IO_WRITE_QUEUE_PUSH((Uint32)&REG_DISPCNT,
                        DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON
                            | DISPCNT_BG2_ON | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON
                            | DISPCNT_WIN1_ON,
                        IO_WRITE_HALFWORD);
    slSynch(1);
}

// Hides BG1 and the windows, starts bringing the battle background's colours
// back, and gives BG1 back its own map.
void btEffectHideBg1AndRestoreBackdrop(void)
{
    BATTLE_STATE *battle;
    Sint32       *scrollMode;

    scrollMode  = &(RamHeapSlots->battleBg)->bg1ScrollMode;
    battle      = RamHeapSlots->battleState;
    *scrollMode = BATTLE_BACKGROUND_FIXED;
    slIOWriteQueueStore16((Uint32)&REG_DISPCNT,
                          DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON
                              | DISPCNT_BG2_ON | DISPCNT_OBJ_ON);
    slSynch(1);
    btBackgroundSetModeStub(BATTLE_BACKGROUND_ZOOMED, battle->bg, 0);
    IO_WRITE_QUEUE_PUSH((Uint32)&REG_BG1CNT,
                        BGCNT_PRIORITY(3) | BGCNT_256_COLORS
                            | BGCNT_SCREEN_BASE(BATTLE_BG1_SCREEN_BLOCK),
                        IO_WRITE_HALFWORD);
    slSynch(1);
}

// The tile, cleared, that BG1 shows around the canvas.
#define CANVAS_BG1_BLANK_TILE 255
// The canvas's first tile counted from BG1's character base: the canvas is
// character block 1.
#define CANVAS_BG1_FIRST_TILE (BG_CHAR_SIZE / TILE_SIZE_8BPP)
// The map row where the canvas starts on BG1, 96 pixels down: the effects that
// show it there scroll BG1 to y 80 to show it from the battle view's top line.
#define CANVAS_BG1_TOP_ROW    12

// Shows the canvas on BG1 instead of BG2, at its own size.
void btEffectSetupCanvasTileMap(void)
{
    void                    *canvas     = RamHeapSlots->battleCanvas;
    BATTLE_STATE            *battle     = RamHeapSlots->battleState;
    BATTLE_BACKGROUND_STATE *background = RamHeapSlots->battleBg;
    Sint32                   row;
    Sint32                   column;
    Sint32                   byteOffset;

    btEffectClearTintTimers();
    btBackgroundSetModeStub(BATTLE_BACKGROUND_ZOOMED, battle->bg, 0);
    BgScrollWork[1].y         = BATTLE_BACKGROUND_SCROLL_Y;
    background->bg1ScrollMode = BATTLE_BACKGROUND_NONE;
    // A blank tile, then the rows above the canvas, from the first one BG1
    // shows, which show nothing.
    slWordsClear(BG_CHAR_BLOCK(0) + CANVAS_BG1_BLANK_TILE * TILE_SIZE_8BPP,
                 TILE_SIZE_8BPP);
    slWordsFill(BG1_MAP_ROW(BATTLE_BACKGROUND_SCROLL_Y / 8),
                (CANVAS_BG1_TOP_ROW - BATTLE_BACKGROUND_SCROLL_Y / 8)
                    * MAP_ROW_BYTES,
                -1);
    // The canvas's tiles, then the blank tile across the rest of each row.
    byteOffset = 0;
    for (row = 0; row != CANVAS_TILES; row++)
    {
        for (column = 0; column != BG_SCREEN_WIDTH; column++, byteOffset += 2)
        {
            if (column >= CANVAS_TILES)
                *(volatile Uint16 *)(BG1_MAP_ROW(CANVAS_BG1_TOP_ROW)
                                     + byteOffset) = CANVAS_BG1_BLANK_TILE;
            else
                *(volatile Uint16 *)(BG1_MAP_ROW(CANVAS_BG1_TOP_ROW)
                                     + byteOffset) =
                    row * CANVAS_TILES + CANVAS_BG1_FIRST_TILE + column;
        }
    }
    REG_DISPCNT = EFFECT_DISPCNT;
    REG_BG1CNT  = BGCNT_PRIORITY(1) | BGCNT_256_COLORS
                | BGCNT_SCREEN_BASE(BATTLE_BG1_SCREEN_BLOCK);
    REG_BLDCNT  = BLDCNT_TGT1_BG1 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL;
    EFFECT_SET_BATTLE_WINDOWS();
    REG_WININ    = EFFECT_WIN0_LAYERS | WININ_WIN1_BG0 | WININ_WIN1_BG2
                 | WININ_WIN1_OBJ | WININ_WIN1_CLR;
    REG_WINOUT   = WINOUT_WIN01_BG0 | WINOUT_WIN01_CLR | WINOUT_WINOBJ_ALL;
    REG_BLDALPHA = EFFECT_BLEND_CANVAS(CANVAS_BLEND_LEVEL);
    slWordsClear(canvas, CANVAS_BYTES);
    slWordsClear(BG_CHAR_BLOCK(1), CANVAS_BYTES);
    slSynch(1);
}

// A line follows its slower axis in fixed point with LINE_FRACTION_BITS of
// fraction, kept at the top of a word: a pixel's worth carries into the sign
// bit, LINE_FRACTION_SHIFT up.
#define LINE_FRACTION_BITS  8
#define LINE_PIXEL          (1 << LINE_FRACTION_BITS)
#define LINE_FRACTION_SHIFT (31 - LINE_FRACTION_BITS)

// Draws a line on the canvas, keeping the brighter colour where it crosses what
// is drawn.
void btEffectDrawClippedCanvasLine(
    Sint32 x0, Sint32 y0, Sint32 x1, Sint32 y1, Sint32 color)
{
    Sint32 dx     = x1 - x0;
    Sint32 dy     = y1 - y0;
    Sint32 frac   = LINE_PIXEL / 2 << LINE_FRACTION_SHIFT;
    Uint8 *canvas = RamHeapSlots->battleCanvas;
    Sint32 step;
    Sint32 i;
    Sint32 x;
    Sint32 y;
    Sint32 tmp;
    Uint32 offset;

    CLAMP(y0, 0, CANVAS_SIZE - 1);
    CLAMP(y1, 0, CANVAS_SIZE - 1);

    if (ABS(dx) < ABS(dy))
    {
        if (dy < 0)
        {
            tmp = x0;
            x0  = x1;
            x1  = tmp;
            tmp = y0;
            y0  = y1;
            y1  = tmp;
            dx  = x1 - x0;
            // LEFTOVER(template): dy recomputed after the swap and never read
            // * again, as the shallow arm's swap below recomputes both deltas
            //   and
            // * reads dy for its y step; as the line removed.
            dy  = y1 - y0;
        }
        step   = (ABS(x1 - x0) << LINE_FRACTION_BITS) / ABS(y1 - y0);
        step <<= LINE_FRACTION_SHIFT;
        x      = x0;
        // dx now steps x a pixel toward the line's end.
        if (dx < 0)
            dx = -1;
        else
            dx = 1;
        for (i = y0; i != y1; i++)
        {
            offset = CANVAS_PIXEL_OFFSET((Uint32)x, (Uint32)i);
            if (canvas[offset] < color)
                canvas[offset] = color;
            frac += step;
            if (frac < 0)
            {
                x    += dx;
                frac  = (Uint32)(frac << 1) >> 1;
            }
        }
    }
    else
    {
        if (dx < 0)
        {
            tmp = x0;
            x0  = x1;
            x1  = tmp;
            tmp = y0;
            y0  = y1;
            y1  = tmp;
            // LEFTOVER(template): dx recomputed after the swap and never read
            // * again, as the steep arm's swap above recomputes both deltas and
            // * reads dx for its x step; as the line removed.
            dx  = x1 - x0;
            dy  = y1 - y0;
        }
        step   = (ABS(y1 - y0) << LINE_FRACTION_BITS) / ABS(x1 - x0);
        step <<= LINE_FRACTION_SHIFT;
        y      = y0;
        if (dy < 0)
            dy = -1;
        else
            dy = 1;
        for (i = x0; i != x1; i++)
        {
            offset = CANVAS_PIXEL_OFFSET((Uint32)i, (Uint32)y);
            if (canvas[offset] < color)
                canvas[offset] = color;
            frac += step;
            if (frac < 0)
            {
                y    += dy;
                frac  = (Uint32)(frac << 1) >> 1;
            }
        }
    }
}

#undef BG1_MAP_ROW
#undef AFFINE_TILE_PAIR
#undef BACKGROUND_RESTORE_STEP
#undef CANVAS_BG1_BLANK_TILE
#undef CANVAS_BG1_FIRST_TILE
#undef CANVAS_BG1_TOP_ROW
#undef LINE_FRACTION_BITS
#undef LINE_PIXEL
#undef LINE_FRACTION_SHIFT
