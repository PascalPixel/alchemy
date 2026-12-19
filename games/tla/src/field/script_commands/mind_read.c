// Mind Read: its wave, ripple, tint, crescents and caster colour cycle.

#include "../script_commands_internal.h"
#include "battle/battle.h"
#include "field/scene_tables.h"
#include "field/sprite.h"
#include "graphics/palette_buffers.h"

// A line's offset in Mind Read's wave at a phase: a sine 4 pixels either way, a
// turn every 160 phase steps.
#define MIND_READ_WAVE_OFFSET(phase) (slSin(((phase) << 16) / 160) >> 14)
// The wave's cycle runs to this count and starts again, 61 ticks; at counts 0,
// 8 and 16 a particle flies from the target to the caster.
#define MIND_READ_CYCLE_LAST         60
#define MIND_READ_PARTICLE_GAP       8

// Mind Read's wave each tick: once its delay has run out, writes the next page
// of line offsets, steps the colour fade and the hue every other tick, keeps
// the caster's colours lit, and three times a cycle sends a particle
// (SPRITE_CRESCENT) from the target to the caster, with SE_PSYNERGY_START.
void fdPsynergyUpdateMindReadWave(void)
{
    MIND_READ_STATE    *state = RamHeapSlots->mindRead;
    VECTOR3             from;
    VECTOR3             to;
    ACTOR_PLACE        *descriptor;
    Sint32              spriteId;
    ANIMATION_METADATA *metadata;
    SPR                *sprite;
    ACTOR              *src;
    ACTOR              *target;
    ACTOR              *actor;
    Uint16             *line;
    Sint32              i;

    if (state->delay != 0)
    {
        state->delay--;
        return;
    }

    line = state->lines[state->page ^ 1];
    for (i = 0; i < DISPLAY_HEIGHT; i++)
        *line++ = MIND_READ_WAVE_OFFSET(state->phase + i * 8);
    state->phase += 4;
    state->page  ^= 1;
    if (state->page != 0)
    {
        fdMindReadAdvanceTint();
        fdPaletteFadeSetTarget(RGB(state->red, state->green, state->blue)
                                   | PALETTE_TINT_CUSTOM,
                               1);
        fdPaletteFadeStartInterpolation(1);
    }
    fdActorSetLayersColorMode(fdActorGetById(state->srcId),
                              LAYER_COLOR_CYCLING);

    if (state->count == 0 || state->count == MIND_READ_PARTICLE_GAP
        || state->count == 2 * MIND_READ_PARTICLE_GAP)
    {
        src    = fdActorGetById(state->srcId);
        target = fdActorGetById(state->targetId);
        if (src != NULL && target != NULL)
        {
            descriptor = (ACTOR_PLACE *)fdFindActorPlacement(state->srcId);
            spriteId   = descriptor->sprite;
            from.x     = src->x.fixed;
            metadata   = fdResourceGetMetadataRecordStubStub(spriteId);
            from.y =
                src->y.fixed + toFIXED((Sint8)metadata->spriteTop) - toFIXED(2);
            from.z     = src->z.fixed;
            sprite     = target->sprite;
            descriptor = (ACTOR_PLACE *)fdFindActorPlacement(state->targetId);
            spriteId   = descriptor->sprite;
            to.x       = target->x.fixed;
            metadata   = fdResourceGetMetadataRecordStubStub(spriteId);
            {
                Sint32 box  = (Sint8)metadata->spriteTop;
                FIXED  y    = target->y.fixed;

                y          += toFIXED(box);
                to.y        = y - toFIXED(2);
            }
            to.z = target->z.fixed;
            if (sprite->rotation == DEGtoANG(180))
            {
                to.y -= toFIXED(24);
            }
            else if (sprite->rotation == DEGtoANG(90))
            {
                to.x += toFIXED(6);
                to.y -= toFIXED(12);
            }
            else if (sprite->rotation == TRIG_TURN * 3 / 4)
            {
                to.x -= toFIXED(6);
                to.y -= toFIXED(12);
            }
            actor = fdActorCreateStub(SPRITE_CRESCENT, to.x, to.y, to.z);
            if (actor != NULL)
            {
                sprite              = actor->sprite;
                actor->motionFlags  = 0;
                actor->speedLimit   = toFIXED(16) / 25; // 0.64 pixels a tick
                actor->acceleration = toFIXED(16) / 25;
                actor->facing       = slAtan(from.z - to.z, from.x - to.x);
                actor->update       = (OBJECT_UPDATE)fdMindReadUpdateCrescent;
                sprite->flags       = 0;
                sprite->image.priority = 1;
                fdActorSetMoveTargetStub(actor, from.x, from.y, from.z);
            }
        }
    }

    if (state->count != MIND_READ_QUIET)
    {
        if (state->count == 0)
            slSoundPlayStub(SE_PSYNERGY_START);
        if (++state->count > MIND_READ_CYCLE_LAST)
            state->count = 0;
    }
}

// Sets Mind Read's ripple going at each VBlank: HBlank DMA 0 gives BG0 the page
// of line offsets last written, a line at a time.
void fdMindReadStartRipple(void)
{
    MIND_READ_STATE *state = RamHeapSlots->mindRead;
    if (!state->delay)
    {
        Uint16          *line  = state->lines[state->page];
        volatile Uint16 *dma   = REG_DMA0;
        dma[DMA0_CONTROL]     &= ~DMA_START_TIMING_DRQ_REPEAT;
        dma[DMA0_CONTROL]     &= ~DMA_ENABLE;
        (void)dma[DMA0_CONTROL];
        slDMAXCopy(line,
                   REG_BG0HOFS,
                   DMA_HBLANK_HALFWORD_PER_LINE,
                   (volatile Uint32 *)dma);
    }
}

// One colour channel's level (0 to 31) at a hue in degrees: rising from 0 to
// 60, full from 60 to 180, falling from 180 to 240, else 0.
Sint32 fdEffectHueChannelRamp(Sint16 hue)
{
    Sint32 level = 0;
    Sint16 angle = hue;

    angle        = (angle + HUE_DEGREES) % HUE_DEGREES;
    if (angle < HUE_DEGREES / 6)
    {
        level = angle * RGB_LEVEL_MAX / (HUE_DEGREES / 6);
    }
    else if (angle < HUE_DEGREES / 2)
    {
        level = RGB_LEVEL_MAX;
    }
    else if (angle < HUE_DEGREES * 2 / 3)
    {
        level =
            (HUE_DEGREES * 2 / 3 - angle) * RGB_LEVEL_MAX / (HUE_DEGREES / 6);
    }
    return level;
}

// Turns Mind Read's tint four degrees round the colour wheel, and takes the
// tint's colour, each channel dimmed to 4 to 11, from the hue before.
void fdMindReadAdvanceTint(void)
{
    MIND_READ_STATE *state = RamHeapSlots->mindRead;
    Sint16           r;
    Sint16           g;
    Sint16           b;
    Uint32           limit;

    r            = fdEffectHueChannelRamp(state->hue);
    g            = fdEffectHueChannelRamp(state->hue + HUE_DEGREES / 3);
    b            = fdEffectHueChannelRamp(state->hue + HUE_DEGREES * 2 / 3);

    state->red   = (r / 4 + 4) & RGB_LEVEL_MAX;
    state->green = (g / 4 + 4) & RGB_LEVEL_MAX;
    state->blue  = (b / 4 + 4) & RGB_LEVEL_MAX;
    limit        = toFIXED(HUE_DEGREES - 1);
    if ((Uint32)toFIXED(state->hue += 4) > limit)
        state->hue = 0;
}

// A Mind Read crescent's update: once it has reached the caster, it goes.
void fdMindReadUpdateCrescent(ACTOR *target)
{
    Sint32 tx;
    Sint32 ty;

    tx = target->targetX;
    if (tx == ACTOR_NO_TARGET)
    {
        ty = target->targetY;
        if ((ty == tx) && (target->targetZ == ty))
        {
            fdActorStartScriptStub((ACTOR *)target, MindReadCrescentEndScript);
        }
    }
}

// Gives an actor's sprite colour mode value - 1 (SPR_COL_MODE), or for
// LAYER_COLOR_CYCLING the next of MindReadCasterColorCycle's swapped colours, a
// step every 2 ticks, as Mind Read's wave does to its caster.
void fdActorSetLayersColorMode(void *object, Sint32 value)
{
    Sint32 child = value - 1;

    if (value == LAYER_COLOR_CYCLING)
        child = MindReadCasterColorCycle[(TickCount >> 1) & 7];
    fdActorSetSpriteColorModeStub(object, child);
}
