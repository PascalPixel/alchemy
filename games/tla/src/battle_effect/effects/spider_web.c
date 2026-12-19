// Poison Beat, Spinning Beat, the swirl swipe and Spider Web.

#include "../battle_effect_internal.h"
#include "../effect_canvas.h"
#include "battle/battle_actor.h"

void btEffectRunSwirlSwipe(BATTLE_EFFECT_PARM *effect, Sint32 mode);

// The swirl swipe's six pictures: their sizes, pictures, x and rise.
extern const Uint8  SwirlSwipePictureWidths[];
extern const Uint8  SwirlSwipePictureHeights[];
extern const Uint16 SwirlSwipePictures[];
extern const Uint8  SwirlSwipePictureX[];
extern const Sint8  SwirlSwipePictureBiasY[];

// The swirl swipe's modes (btEffectRunSwirlSwipe), each named for the effect
// that plays it.
typedef enum SWIRL_SWIPE_MODE
{
    SWIRL_SWIPE_POISON_BEAT,  // lime; the target recoils at once, 48 ticks
    SWIRL_SWIPE_SPINNING_BEAT // magenta; the target is thrown up, 74 ticks
} SWIRL_SWIPE_MODE;

// A lime swirl sweeps across the first target and knocks it back.
//
// Abilities: Poison Beat.
void btEffectRunPoisonBeat(BATTLE_EFFECT_PARM *args)
{
    btEffectRunSwirlSwipe(args, SWIRL_SWIPE_POISON_BEAT);
}

// A magenta swirl sweeps across the first target and throws it into the air.
//
// Abilities: Spinning Beat.
void btEffectRunSpinningBeat(BATTLE_EFFECT_PARM *args)
{
    btEffectRunSwirlSwipe(args, SWIRL_SWIPE_SPINNING_BEAT);
}

// A swirl sweeps across the first target from the user's side.
void btEffectRunSwirlSwipe(BATTLE_EFFECT_PARM *args, Sint32 mode)
{
    HEAP_SLOTS          *heap;
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    MOTION_OBJECT       *target;
    SCREEN_POINT         pos;
    // LEFTOVER(frame): draw[1], the pair's idle second blitter, which the ROM's
    // frame reserves and never touches; as one DRAW_RECTANGLE.
    DRAW_RECTANGLE       draw[2];
    Sint32               ticks;
    Sint32               tick;
    Sint32               picture;

    // The canvas at its own width, and a transparent blitter, mirrored when the
    // targets are the party.
    canvas = btEffectGetCanvas(&heap, &state);
    EFFECT_START_NARROW_CANVAS(0);
    if (args->side == EFFECT_SIDE_PARTY)
    {
        EFFECT_LOAD_BLITTER(
            HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_TRANSPARENT);
        draw[0] = heap->ramCode;
    }
    else
    {
        EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE,
                            EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X,
                            BLITTER_TRANSPARENT);
        draw[0] = heap->ramCode;
    }
    btResourceLoadAndDecompress(
        RESOURCE_MAGENTA_SWIRL_SHEET, state->sheet, 1, 1);
    btResourceLoadAndDecompress(
        RESOURCE_MAGENTA_TAIL_SHEET, RamMapMetatileBuffer, 1, 0);
    if (mode == SWIRL_SWIPE_POISON_BEAT)
    {
        LOAD_BG_PALETTE(RESOURCE_LIME_PALETTE);
    }
    EFFECT_START_TRANSFER(
        state, CANVAS_COPY_AND_FADE, CANVAS_FADE_THREE_QUARTERS);

    // The canvas is placed on the first target.
    target = btObjectGetStub(args->targets[0])->object;
    btEffectPosProjectScaledBattler(args->targets[0], &pos);
    if (args->side == EFFECT_SIDE_ENEMIES)
        REG_BG2X = (16 - pos.x) << 8;
    else
        REG_BG2X = (112 - pos.x) << 8;
    ticks = 74;
    if (mode != SWIRL_SWIPE_SPINNING_BEAT)
        ticks = 48;

    for (tick = 0; tick != ticks; tick++)
    {
        // The swirl: six pictures, four ticks each, the last two from the tail.
        picture = tick / 4;
        if (picture <= 5)
        {
            if (picture <= 3)
                draw[0](canvas,
                        state->sheet + SwirlSwipePictures[picture],
                        SwirlSwipePictureX[picture + args->side * 6],
                        SwirlSwipePictureBiasY[picture] + 32,
                        SwirlSwipePictureWidths[picture],
                        SwirlSwipePictureHeights[picture]);
            else
                draw[0](canvas,
                        RamMapMetatileBuffer + SwirlSwipePictures[picture],
                        SwirlSwipePictureX[picture + args->side * 6],
                        SwirlSwipePictureBiasY[picture] + 32,
                        SwirlSwipePictureWidths[picture],
                        SwirlSwipePictureHeights[picture]);
        }
        if (tick == 8)
        {
            if (mode == SWIRL_SWIPE_POISON_BEAT)
            {
                EFFECT_SHOW_DAMAGE(SE_IMPACT);
                btMotionApplyKnockbackStub(args->targets[0], KNOCKBACK_HOP);
            }
            else
            {
                slSoundPlayStub(SE_HEAVY_IMPACT);
                btEffectTintBattler(
                    args->targets[0], SPRITE_COLOR_WHITE, POSE_DAMAGE, 0, 4);
            }
            state->shakeFrame = 8;
        }
        // Spinning Beat throws the target up at tick 13; it lands at tick 65.
        if (mode == SWIRL_SWIPE_SPINNING_BEAT)
        {
            if (tick == 13)
            {
                target->velocityY              = toFIXED(12);
                target->verticalMotionStrength = toFIXED(47) / 100;
                target->verticalMotionPhase    = toFIXED(1) / 4;
            }
            if (tick == 65)
            {
                state->shakeFrame = 4;
                EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);
            }
        }
        btCameraShake(8, 8);
        EFFECT_END_TICK(state);
    }

    EFFECT_FINISH_CANVAS_ONE_BLITTER();
}

#define SPIDER_WEB_TICKS        63
// SpiderWebSheet's quarter of the web, a square drawn four times mirrored.
#define SPIDER_WEB_QUARTER_SIZE 32

// Builds the transparent blitter for one quarter.
#define LOAD_QUARTER(flags)                                                    \
    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE, flags, BLITTER_TRANSPARENT)

// Draws one quarter of the web with the blitter just built.
#define DRAW_QUARTER(x, y)                                                     \
    (RamHeapSlots->ramCode)(canvas, state->sheet, x, y, size, size)

// A spider web spreads over the targets in four mirrored quarters, fades, and
// Impair's effect follows.
//
// Abilities: Spider Web.
void btEffectRunSpiderWeb(BATTLE_EFFECT_PARM *args)
{
    SCREEN_POINT         middle;
    void                *canvas;
    BATTLE_EFFECT_STATE *state;
    volatile Uint16     *blend;
    Sint32               size;
    Sint32               flags;
    Sint32               tick;
    Sint32               i;

    // The canvas, unseen at first, on the targets' middle.
    canvas = RamHeapSlots->battleCanvas;
    state  = RamHeapSlots->battleEffect;
    EFFECT_START_NARROW_CANVAS(BGCNT_PRIORITY(2));
    REG_BLDALPHA = EFFECT_BLEND_CANVAS(0);
    btEffectGetTargetsMidpoint(&middle);
    REG_BG2X = (64 - middle.x) << 8;
    btResourceLoadAndDecompress(RESOURCE_SPIDER_WEB_SHEET, state->sheet, 1, 1);
    EFFECT_START_TRANSFER(state, CANVAS_COPY_AND_CLEAR, 0);
    slSoundPlayStub(SE_CRACK);
    blend = &REG_BLDALPHA;

    tick  = 0;
    size  = SPIDER_WEB_QUARTER_SIZE;
    for (; tick != SPIDER_WEB_TICKS; tick++)
    {
        // It fades in over its first nine ticks and out over its last nine.
        if (tick <= 8)
            *blend = EFFECT_BLEND_CANVAS(tick << 1);
        if (tick > 53)
            *blend = EFFECT_BLEND_CANVAS(124 - (tick << 1));

        // The four quarters: the one picture as it is, mirrored, flipped, and
        // both. Each blitter is built, drawn with and released before the next
        // is built.
        flags = EFFECT_CLIP_BOUNDS;
        LOAD_QUARTER(flags);
        DRAW_QUARTER(33, 41);
        slHeapSlotRelease(HEAP_SLOT_RAM_CODE);
        flags = EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X;
        LOAD_QUARTER(flags);
        DRAW_QUARTER(64, 41);
        slHeapSlotRelease(HEAP_SLOT_RAM_CODE);
        flags = EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_Y;
        LOAD_QUARTER(flags);
        DRAW_QUARTER(33, 72);
        slHeapSlotRelease(HEAP_SLOT_RAM_CODE);
        flags = EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP;
        LOAD_QUARTER(flags);
        DRAW_QUARTER(64, 72);
        slHeapSlotRelease(HEAP_SLOT_RAM_CODE);

        // Every target flashes at tick 10, and the damage shows at 32 with a
        // crack.
        if (tick == 32)
            EFFECT_SHOW_DAMAGE(SE_CRACK);
        for (i = 0; i != args->targetCount; i++)
        {
            if (tick == 10)
                btEffectTintBattler(
                    args->targets[i], SPRITE_COLOR_WHITE, TINT_KEEP, i, 8);
        }
        EFFECT_END_TICK(state);
    }

    // Both canvases are cleared, and Impair's effect follows: the targets'
    // Defense drops.
    slCloseEvent(btEffectTransferCanvas);
    slWordsClear((void *)BG_CHAR_BLOCK(1), CANVAS_VIEW_BYTES);
    slWordsClear(canvas, CANVAS_VIEW_BYTES);
    args->prelude = 0;
    slCloseEvent(btEffectDarkenBackgroundStep);
    btEffectRunImpair(args);
}
