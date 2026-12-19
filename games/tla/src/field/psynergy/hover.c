// Hover: its glow, the cast and its end.

#include "../field_psynergy_internal.h"
#include "battle/battle.h"
#include "field/canvas_sprite.h"
#include "field/field_engine.h"
#include "field/field_engine_script.h"
#include "field/script.h"

// The levels in HoverGlowLevels's cycle, and the steps of the glow's colours.
#define HOVER_GLOW_WAVE_LENGTH   96
#define HOVER_GLOW_STEPS         24
// The brightness level at which fdHoverGlowGetColor leaves the wave as it is.
#define HOVER_GLOW_NEUTRAL_LEVEL 7

// A cycle of 96 colour levels (31 down to 0, 32 at 0, then 0 up to 31), read a
// third of a turn apart for red, green and blue.
extern const Uint8 HoverGlowLevels[];

// The colour of Hover's glow (fdHoverGlowUpdate) for a step of its 24-step
// cycle and a brightness level (HOVER_GLOW_NEUTRAL_LEVEL leaves it as it is):
// three channels of the wave, each raised or lowered by the level and held to
// 0..31, packed as RGB555.
Sint32             fdHoverGlowGetColor(Sint32 counter, Sint32 level)
{
    Sint16       phase;
    Sint16       bias;
    Sint16       red;
    Sint16       green;
    Sint16       blue;
    Sint16       redLevel;
    Sint32       step;
    const Uint8 *wave;

    step     = (counter + HOVER_GLOW_STEPS / 2) % HOVER_GLOW_STEPS;
    wave     = HoverGlowLevels;
    phase    = step * (HOVER_GLOW_WAVE_LENGTH / HOVER_GLOW_STEPS);
    redLevel = wave[(Sint16)(phase % HOVER_GLOW_WAVE_LENGTH)];
    bias     = level - HOVER_GLOW_NEUTRAL_LEVEL;
    red      = redLevel + bias;
    green = wave[(phase + HOVER_GLOW_WAVE_LENGTH / 3) % HOVER_GLOW_WAVE_LENGTH]
          + bias;
    blue =
        wave[(phase + HOVER_GLOW_WAVE_LENGTH * 2 / 3) % HOVER_GLOW_WAVE_LENGTH]
        + bias;
    if (red < 0)
        red = 0;
    if (red > RGB_LEVEL_MAX)
        red = RGB_LEVEL_MAX;
    if (green < 0)
        green = 0;
    if (green > RGB_LEVEL_MAX)
        green = RGB_LEVEL_MAX;
    if (blue < 0)
        blue = 0;
    if (blue > RGB_LEVEL_MAX)
        blue = RGB_LEVEL_MAX;
    return RGB(red, green, blue);
}

// The glow's colours: sprite palette CANVAS_PALETTE.
#define HOVER_GLOW_PALETTE    ((Uint16 *)&OBJ_PLTT_COLOR(CANVAS_PALETTE, 0))

// The glow's strength, in ticks: full at 112, and it fades out a tick at a time
// once the player leaves the place that feeds it.
#define GLOW_FULL             112
// The glow's strength set as the ring grows, before the glow is held.
#define GLOW_RISING           100
// The field Psynergy the glow asks for when it runs out: Hover, without paying
// PP.
#define GLOW_SPENT_SOUND      (ABILITY_HOVER | ACT_PACKED)
// The ticks the ring under the leader takes to grow, or to shrink away.
#define HOVER_RING_GROW_TICKS 32

// Hover's state (heap slot HEAP_SLOT_BATTLE_EFFECT): the glowing ring under the
// hovering leader, its scale, tile and stage.
typedef struct HOVER_STATE
{
    // The ring's picture, decoded to be loaded.
    Uint8      tiles[4096];
    EFFECT_SPR sprite;
    Sint32     scale;
    Sint16     resource;
    Uint16     tile;
    // Cleared as Hover starts; nothing reads it.
    Uint16     unused;
    Uint16     phase;
    Sint16     fading;
} HOVER_STATE;

Sint32 fdMapGridIsHoverMetatile(Sint32 x, Sint32 z, Sint32 layer);

// Hover's tick callback: keeps the glow's strength full while the player stands
// where fdMapGridIsHoverMetatile allows, and runs it down otherwise (once it is
// fading, the glow shrinks with it and the script takes its sound when it is
// spent). It cycles HOVER_GLOW_PALETTE through fdHoverGlowGetColor's colours,
// flickers between two pictures every other tick, and draws the glow under the
// player, flattened to three quarters of its height.
void   fdHoverGlowUpdate(void)
{
    HOVER_STATE *state  = RamHeapSlots->battleEffect;
    ACTOR       *player = fdActorLookup(fdPartyGetLeaderActor());
    FIELD_STATE *field  = RamHeapSlots->fieldState;
    Uint16      *palette;
    FIXED        pos[3];
    Sint32       level;
    Sint32       i;
    Sint32       scaleX;
    Sint32       scaleY;
    EFFECT_SPR  *sprite;

    // The glow's strength.
    if (fdMapGridIsHoverMetatile(
            player->x.fixed, player->z.fixed, player->layer)
        == 0)
    {
        if (field->glowHeld != 0)
            field->glow--;
    }
    else
    {
        field->glow = GLOW_FULL;
    }

    if (state->fading == 1)
    {
        level = field->glow;
        if (level > GLOW_FULL)
            level = GLOW_FULL;
        if (level < 0)
            level = 0;
        state->scale = level * (toFIXED(1) / 2) / GLOW_FULL + toFIXED(1) / 2;
        if (level == 0)
            field->psynergy = GLOW_SPENT_SOUND;
    }

    // Cycle the glow's colours; the last takes the 15th's level.
    palette = HOVER_GLOW_PALETTE;
    for (i = 0; i < PALETTE_COLORS; i++)
    {
        IO_WRITE16(fdHoverGlowGetColor(
                       (((Sint16)state->phase >> 2) + i / 2) % HOVER_GLOW_STEPS,
                       i == PALETTE_COLORS - 1 ? PALETTE_COLORS - 2 : i),
                   palette++);
    }
    state->phase++;

    // Draw it under the player.
    scaleX               = state->scale;
    scaleY               = scaleX * 6 / 8;
    sprite               = &state->sprite;
    sprite->oam.index    = state->tile + ((TickCount >> 1) & 1) * 32;
    sprite->oam.priority = fdActorGetSpritePriority(player);
    sprite->depth        = fdActorGetSpriteDepth(player) - 1;
    pos[0]               = player->x.fixed;
    pos[1]               = player->y.fixed;
    pos[2]               = player->z.fixed;
    fdCameraWorldToScreen(pos);
    sprite->x      = pos[0];
    sprite->y      = pos[2];
    sprite->scaleX = scaleX;
    sprite->scaleY = scaleY;
    fdEffectSpriteDraw(sprite);
}

// Hover cast on a target: runs fdPsynergyHover.
void fdPsynergyHoverOnTarget(void)
{
    fdPsynergyHover();
}

#undef HOVER_GLOW_PALETTE
#undef GLOW_SPENT_SOUND

// Hover: a glowing ring grows under the leader, who rises and floats
// (LEADER_MOVEMENT_HOVER) while fdHoverGlowUpdate holds the glow up. Where it
// cannot hover (off a hover metatile, or touching a solid actor) the ring
// shrinks away and the place's Hover script runs instead.
void fdPsynergyHover(void)
{
    HOVER_STATE *state =
        slHeapSlotAllocate(HEAP_SLOT_BATTLE_EFFECT, sizeof(HOVER_STATE));
    FIELD_EFFECT_STATE *scene  = RamHeapSlots->fieldEffectState;
    FIELD_STATE        *field  = RamHeapSlots->fieldState;
    ACTOR              *player = scene->caster;
    PENDING_CUE        *pending;
    EFFECT_SPR         *sprite;
    ACTOR              *other;
    UNUSED FIXED        pos[3];
    Sint32              blocked;
    Sint32              slot;
    UNUSED ACTOR      **list;
    Sint32              tile;
    Sint32              i;
    Sint32              n;

    pending = fdFindPsynergyCue(PSYNERGY_CUE(PSYNERGY_PHASE_ACTS),
                                scene->fieldPsynergy,
                                fdSelectPsynergyTarget(scene->fieldPsynergy));
    slDecompressTaggedLZ(slResourceGetTableEntry(RESOURCE_RING_ORB), state);
    slot            = slVRAMCacheFindFreeEntry();
    tile            = slVRAMCacheLoad(slot, 2048, state);
    state->resource = slot;
    state->tile     = tile;
    state->scale    = 0;
    sprite          = &state->sprite;
    fdEffectSpriteInit(sprite, 15, 15, OBJ_SIZE_32X32, (Sint16)state->tile);
    sprite->oam.fullColor = 1;
    sprite->oam.palette   = 0;
    fdActorSetPosAndResetMotionStub(
        player, player->x.fixed, player->y.fixed, player->z.fixed);
    fdBattleEffectSetObjectUpdateMode(player, CASTER_LOOK_NORMAL);
    fdActorSelectAnimationStub(player, ANIM_LEADER_RUN);
    slSoundPlayStub(SE_PSYNERGY_START);
    slSynch(1);
    // DEAD: nothing reads it; the ROM keeps the store.
    state->unused = 0;
    state->phase  = 0;
    state->fading = 0;
    slSetEvent(fdHoverGlowUpdate, EVENT_PASS_TICK);

    blocked = 0;
    if (fdMapGridIsHoverMetatile(
            player->x.fixed, player->z.fixed, player->layer)
        == 0)
    {
        blocked = 1;
    }
    else
    {
        for (n = 0; n < FIELD_ACTOR_COUNT; n++)
        {
            other = field->actors[n];
            if (other != NULL && other->script != NULL
                && (other->collisionFlags & ACTOR_SOLID)
                && other != scene->caster)
            {
                // DEAD: the overlap test reads the actors themselves; the ROM
                // keeps the stores.
                pos[0] = other->x.fixed;
                pos[1] = other->groundHeight;
                pos[2] = other->z.fixed;
                if (fdPsynergyCheckOverlap(&player->x.fixed,
                                           player->radius,
                                           &other->x.fixed,
                                           other->radius - 2)
                    >= 0)
                {
                    blocked = 1;
                    break;
                }
            }
        }
    }

    if (blocked)
    {
        slSynch(5);
        slSoundPlayStub(SE_GLITTER);
        for (i = 0; i < HOVER_RING_GROW_TICKS; i++)
        {
            state->scale = toFIXED(1) * i / HOVER_RING_GROW_TICKS;
            slSynch(1);
        }
        slSynch(10);
        if (pending != NULL)
            fdRunPsynergyScript(pending, scene->casterId, scene->targetId);
        for (i = HOVER_RING_GROW_TICKS - 1; i != 0; i--)
        {
            state->scale = toFIXED(1) * i / HOVER_RING_GROW_TICKS;
            slSynch(1);
        }
        slSynch(5);
        slCloseEvent(fdHoverGlowUpdate);
        slVRAMCacheFreeEntry(state->resource);
        slHeapSlotRelease(HEAP_SLOT_BATTLE_EFFECT);
    }
    else
    {
        player->motionFlags = 0;
        player->y.fixed     = player->groundHeight;
        state->scale        = 0;
        field->glowHeld     = 0;
        // DEAD: fdHoverGlowUpdate holds the glow at GLOW_FULL from the next
        // tick, the leader standing on a hover metatile; the ROM keeps the
        // store.
        field->glow         = GLOW_RISING;
        for (i = 0; i < HOVER_RING_GROW_TICKS; i++)
        {
            if (i == 10)
                slSoundPlayStub(SE_GLITTER);
            player->y.fixed += toFIXED(1);
            state->scale     = toFIXED(1) * i / HOVER_RING_GROW_TICKS;
            slSynch(1);
        }
        player->motionFlags = ACTOR_FLOATS;
        player->y.fixed     = player->groundHeight + toFIXED(73) / 2;
        player->gravity     = toFIXED(3);
        MainRoutineStateWork.movementMode = LEADER_MOVEMENT_HOVER;
        state->fading                     = 1;
        field->glowHeld                   = 1;
        field->glow                       = GLOW_FULL;
    }
}

#undef GLOW_FULL
#undef GLOW_RISING
#undef HOVER_RING_GROW_TICKS

// Ends Hover: the leader drops back to the ground with a splash and the ring is
// freed.
void fdPsynergyEndHover(void)
{
    HOVER_STATE *state = (HOVER_STATE *)RamHeapSlots->battleEffect;
    ACTOR       *actor = fdActorGetById(fdPartyGetLeaderActor());
    Sint32       i;

    slCloseEvent(fdHoverGlowUpdate);
    fdActorSetPosAndResetMotionStub(
        actor, actor->x.fixed, actor->y.fixed, actor->z.fixed);
    actor->motionFlags                = ACTOR_FOLLOWS_TERRAIN | ACTOR_FALLS;
    MainRoutineStateWork.movementMode = LEADER_MOVEMENT_WALK;
    for (i = 0; i < 60; i++)
    {
        if (actor->y.fixed <= actor->groundHeight)
            break;
        slSynch(1);
    }
    slSoundPlayStub(SE_WATER);
    slSynch(1);
    for (i = 0; i < 20; i++)
    {
        if (actor->y.fixed <= actor->groundHeight)
            break;
        slSynch(1);
    }
    slSynch(1);
    for (i = 0; i < 20; i++)
    {
        if (actor->y.fixed <= actor->groundHeight)
            break;
        slSynch(1);
    }
    slSynch(1);
    actor->bounce    = 0;
    actor->velocityY = 0;
    actor->y.fixed   = actor->groundHeight;
    actor->gravity   = toFIXED(1);
    slVRAMCacheFreeEntry(state->resource);
    slHeapSlotRelease(HEAP_SLOT_BATTLE_EFFECT);
}
