// Arrow: the unused "A??" field Psynergy's bow and flaming arrow.

#include "../field_psynergy_internal.h"
#include "macros.h"
#include "battle/battle.h"
#include "field/canvas_sprite.h"
#include "field/field_state.h"
#include "field/script.h"

// Moves the state on to its next phase, its timer restarted.
#define BOW_NEXT_PHASE(state) ((state)->phase++, (state)->timer = -1)
// Of the BOW_SPARK_COUNT sparks, those the bow throws off.
#define BOW_SPARKS_THROWN     10
// While the thrown sparks repeat, each starts again after this many ticks.
#define BOW_SPARK_TICKS       10

// The stages of the Arrow (BOW_STATE.phase).
typedef enum ARROW_PHASE
{
    ARROW_BOW_GROWS   = 0, // the bow grows and turns to face ahead
    ARROW_BOW_DRAWN   = 1, // the arrow is drawn back and loosed
    ARROW_FLIES       = 2, // until it strikes or has flown 80 pixels
    ARROW_STOPS       = 3,
    ARROW_FALLS       = 4, // a struck arrow quivers; a spent one shrinks away
    ARROW_BOW_SHRINKS = 5  // ends once the bow is gone
} ARROW_PHASE;

// Each tick of the Arrow, the field Psynergy of the unused ability "A??" (named
// here for the bow it draws and the arrow it looses): the bow and the flaming
// arrow.
void fdPsynergyUpdateArrow(void)
{
    FIELD_EFFECT_STATE *scene  = RamHeapSlots->fieldEffectState;
    BOW_STATE          *state  = (BOW_STATE *)RamHeapSlots->battleEffect;
    CANVAS_SPR_STATE   *canvas = RamHeapSlots->canvasSprite;
    FIELD_STATE        *field  = RamHeapSlots->fieldState;
    ACTOR              *actor;
    BOW_MOTION         *motion;
    EFFECT_SPR         *sprite;
    Sint32              pos[3];
    Sint32              actorIndex;
    Sint32              i;
    Sint32              dx;
    Sint32              dz;

again:
    switch (state->phase)
    {
        case ARROW_BOW_GROWS:
            if (state->timer == 0)
            {
                state->sparking     = 0;
                state->sparksRepeat = 1;
                state->arrowMoving  = 0;
                state->bowGrowing   = 1;
                state->frame        = BOW_TICK_IDLE;
            }
            else if (state->bowGrowing == 0)
            {
                state->frame = 0;
                BOW_NEXT_PHASE(state);
            }
            break;
        case ARROW_BOW_DRAWN:
            if (state->timer == 0)
            {
                sprite         = &state->arrow;
                sprite->scaleX = sprite->scaleY = toFIXED(1);
                motion                          = &state->arrowMotion;
                pos[0] = pos[1] = pos[2] = 0;
                slVectorAddPolarOffset(
                    toFIXED(3) / 20, scene->angle8 + DEGtoANG(180), pos);
                motion->velocityX  = pos[0];
                motion->velocityY  = pos[1];
                motion->velocityZ  = pos[2];
                state->arrowMoving = 1;
            }
            if (state->timer == 20)
                state->sparking = 1;
            if (state->timer == 56)
            {
                motion = &state->arrowMotion;
                pos[0] = pos[1] = pos[2] = 0;
                slVectorAddPolarOffset(toFIXED(5), scene->angle8, pos);
                motion->velocityX = pos[0];
                motion->velocityY = pos[1];
                motion->velocityZ = pos[2];
                BOW_NEXT_PHASE(state);
            }
            break;
        case ARROW_FLIES:
            motion = &state->arrowMotion;
            if (state->timer == 90)
            {
                BOW_NEXT_PHASE(state);
                break;
            }
            dx = state->target[0] - state->start[0];
            if (dx < 0)
                dx = state->start[0] - state->target[0];
            dz = motion->x - state->start[0];
            if (dz < 0)
                dz = state->start[0] - motion->x;
            if (dx < dz)
            {
                BOW_NEXT_PHASE(state);
                goto again;
            }
            dx = state->target[2] - state->start[2];
            if (dx < 0)
                dx = state->start[2] - state->target[2];
            dz = motion->z - state->start[2];
            if (dz < 0)
                dz = state->start[2] - motion->z;
            if (dx < dz)
            {
                BOW_NEXT_PHASE(state);
                goto again;
            }
            pos[0] = motion->x;
            pos[1] = motion->y;
            pos[2] = motion->z;
            if (fdMapGridCheckCollisionStub(scene->caster, pos) > 0)
            {
                state->done   = 1;
                state->result = -1;
                state->phase++;
                state->timer = -1;
                goto again;
            }
            for (actorIndex = 0; actorIndex < FIELD_ACTOR_COUNT; actorIndex++)
            {
                actor = field->actors[actorIndex];
                if (actor != NULL && actor->script != NULL
                    && (actor->collisionFlags & ACTOR_SOLID)
                    && actor != scene->caster
                    && fdPsynergyCheckOverlap(
                           &motion->x, 2, &actor->x.fixed, actor->radius - 2)
                           >= 0)
                {
                    state->done   = 1;
                    state->result = actorIndex;
                    BOW_NEXT_PHASE(state);
                    goto again;
                }
            }
            break;
        case ARROW_STOPS:
            if (state->done != 0)
            {
                state->arrowMoving = 0;
            }
            else
            {
                state->sparksRepeat = 0;
                state->bowShrinking = 1;
            }
            motion = &state->arrowMotion;
            pos[0] = pos[1] = pos[2] = 0;
            slVectorAddPolarOffset(toFIXED(2), scene->angle8, pos);
            motion->velocityX = pos[0];
            motion->velocityY = pos[1];
            motion->velocityZ = pos[2];
            BOW_NEXT_PHASE(state);
            break;
        case ARROW_FALLS:
            sprite = &state->arrow;
            if (state->done != 0)
            {
                if (state->timer < 32)
                {
                    Sint32 wobble[8];
                    Sint32 fade[4];
                    Sint32 w;

                    memcpy(wobble, ArrowWobbleAngles, sizeof(wobble));
                    memcpy(fade, ArrowWobbleFades, sizeof(fade));
                    w             = wobble[state->timer & 7];
                    sprite->angle = scene->angle8
                                  + w * fade[state->timer / 8] / (TRIG_TURN);
                }
                if (state->timer == 32)
                    state->bowShrinking = 1;
                if (state->timer == 50)
                {
                    sprite->scaleX = sprite->scaleY = 0;
                    state->arrowMoving              = 1;
                    state->sparksRepeat             = 0;
                    BOW_NEXT_PHASE(state);
                }
            }
            else
            {
                sprite->scaleX += -(toFIXED(3) / 16);
                sprite->scaleY  = sprite->scaleX;
                if (sprite->scaleX < 0)
                {
                    sprite->scaleX = sprite->scaleY = 0;
                    BOW_NEXT_PHASE(state);
                }
            }
            break;
        case ARROW_BOW_SHRINKS:
            if (state->bowShrinking == 0)
                state->phase = FIELD_PSYNERGY_FINISHED;
            break;
    }

    if (state->bowGrowing != 0)
    {
        sprite          = &state->bow;
        sprite->scaleX += toFIXED(1) / 64;
        sprite->scaleY  = sprite->scaleX;
        sprite->angle  += DEGtoANG(45);
        if (sprite->scaleX >= toFIXED(1))
        {
            sprite->scaleX = sprite->scaleY = toFIXED(1);
            sprite->angle                   = scene->angle8;
            state->bowGrowing               = 0;
        }
    }
    if (state->bowShrinking != 0)
    {
        sprite          = &state->bow;
        sprite->scaleX += -(toFIXED(1) / 64);
        sprite->scaleY  = sprite->scaleX;
        sprite->angle  += DEGtoANG(45);
        if (sprite->scaleX <= toFIXED(0.4) - 1)
        {
            sprite->scaleX = sprite->scaleY = 0;
            state->bowShrinking             = 0;
        }
    }

    // The bow's drawing pose, by tick: drawn back, then loosed and recovered.
    if (state->frame != BOW_TICK_IDLE)
    {
        state->frame++;
        sprite = &state->bow;
        switch (state->frame)
        {
            case 10: sprite->oam.index = state->bowTile + BOW_POSE_TILES; break;
            case 20:
                sprite->oam.index = state->bowTile + BOW_POSE_TILES * 2;
                break;
            case 54: sprite->oam.index = state->bowTile + BOW_POSE_TILES; break;
            case 62:
                sprite->oam.index = state->bowTile + BOW_POSE_TILES * 3;
                break;
            case 65:
                sprite->oam.index = state->bowTile + BOW_POSE_TILES * 4;
                break;
            case 68:
                sprite->oam.index = state->bowTile + BOW_POSE_TILES * 5;
                break;
            case 58:
            case 71: sprite->oam.index = state->bowTile; break;
            case 72: state->frame = BOW_TICK_IDLE; break;
        }
    }

    motion = &state->bowMotion;
    pos[0] = motion->x;
    pos[1] = motion->y;
    pos[2] = motion->z;
    sprite = &state->bow;
    fdCameraWorldToScreen(pos);
    sprite->x = pos[0];
    sprite->y = pos[2];
    fdEffectSpriteDraw(sprite);
    motion = &state->arrowMotion;
    pos[0] = motion->x;
    pos[1] = motion->y;
    pos[2] = motion->z;
    fdCameraWorldToScreen(pos);
    sprite    = &state->arrow;
    sprite->x = pos[0];
    sprite->y = pos[2];
    fdEffectSpriteDraw(sprite);
    if (state->arrowMoving != 0)
        fdAdvanceWithGravity3D(&motion->x, 64, 0);

    if (state->sparking != 0)
    {
        motion = state->sparks;
        for (i = 0; i < BOW_SPARKS_THROWN; i++)
        {
            if (motion->delay == 0)
            {
                Sint32 speed;
                Sint32 angle;

                speed             = (slRandom() & 255) + 256;
                angle             = (slRandom() & 0x1fff) + TRIG_TURN * 7 / 16;
                motion->x         = toFIXED(60);
                motion->y         = toFIXED(28);
                motion->velocityX = slCos(angle) * speed >> 6;
                motion->velocityY = slSin(angle) * speed >> 6;
            }
            if (motion->delay > 0)
            {
                Sint32 x = (Sint16)FIXEDtoINT(motion->x);
                Sint32 y = (Sint16)FIXEDtoINT(motion->y);

                fdBattleEffectDrawCanvasBlock(
                    ArrowGlintPixels + (motion->delay & 1) * 64, x, y, 8, 8);
                fdAdvanceWithGravity2D(&motion->x, 60, 0);
            }
            motion->delay++;
            if (state->sparksRepeat == 1 && motion->delay == BOW_SPARK_TICKS)
                motion->delay = 0;
            motion++;
        }
    }

    motion = &state->arrowMotion;
    pos[0] = motion->x;
    pos[1] = motion->y;
    pos[2] = motion->z;
    slVectorAddPolarOffset(-toFIXED(36), scene->angle8, pos);
    fdCameraWorldToScreen(pos);
    canvas->x       = (Sint16)FIXEDtoINT(pos[0]);
    canvas->y       = (Sint16)FIXEDtoINT(pos[2]);
    canvas->command = CANVAS_UPLOAD_AND_DARKEN_FOUR_LEVELS;
    state->timer++;
}

// The Arrow cast on a target: runs fdPsynergyArrow. Nothing calls it, as the
// dispatch of Psynergy cast on a target has no case for the Arrow.
void fdPsynergyArrowOnTarget(void)
{
    fdPsynergyArrow();
}

// The Arrow: a bow grows in front of the caster and draws, throwing off glints,
// and looses a flaming arrow that flies up to 80 pixels; an actor it strikes
// becomes the field state's psynergyHitObject.
void fdPsynergyArrow(void)
{
    BOW_STATE *state =
        slHeapSlotAllocate(HEAP_SLOT_BATTLE_EFFECT, sizeof(BOW_STATE));
    FIELD_EFFECT_STATE *scene = RamHeapSlots->fieldEffectState;
    FIELD_STATE        *field = RamHeapSlots->fieldState;
    CANVAS_SPR_STATE   *canvas;
    EFFECT_SPR         *sprite;
    BOW_MOTION         *motion;
    FIXED               pos[3];
    Sint32              arrowSlot;
    Sint32              bowSlot;
    Sint32              tile;
    Uint16             *palette;
    Sint32              blue;
    Sint32              shade;
    Sint32              i;

    fdPsynergyFadeToCastColor();
    // The spark pointer and the sprite pointer are one variable.
    sprite = (EFFECT_SPR *)state->sparks;
    for (i = 0; i < BOW_SPARK_COUNT; i++)
    {
        ((BOW_MOTION *)sprite)->delay = -i;
        sprite = (EFFECT_SPR *)((BOW_MOTION *)sprite + 1);
    }

    state->tiles = slHeapSlotAllocate(HEAP_SLOT_BATTLE_CANVAS, BOW_TILE_BYTES);
    slDecompressTaggedLZ(slResourceGetTableEntry(RESOURCE_BOW_DRAW),
                         state->tiles);
    bowSlot        = slVRAMCacheFindFreeEntry();
    tile           = slVRAMCacheLoad(bowSlot, BOW_TILE_BYTES, state->tiles);
    state->bowTile = tile;
    sprite         = &state->bow;
    fdEffectSpriteInit(sprite, 16, 16, OBJ_SIZE_32X32, tile);
    sprite->oam.fullColor = 1;
    sprite->oam.palette   = 0;
    sprite->oam.priority  = fdActorGetSpritePriority(scene->caster);
    sprite->depth         = fdActorGetSpriteDepth(scene->caster) + 1;
    sprite->scaleX        = toFIXED(2) / 5;
    sprite->scaleY        = toFIXED(2) / 5;
    sprite->angle         = scene->angle8;
    pos[0]                = scene->caster->x.fixed;
    pos[2]                = scene->caster->z.fixed;
    motion                = &state->bowMotion;
    slVectorAddPolarOffset(toFIXED(8), scene->angle8, pos);
    SET_POSITION(motion, pos[0], toFIXED(16), pos[2]);

    slDecompressTaggedLZ(slResourceGetTableEntry(RESOURCE_FLAMING_ARROW),
                         state->tiles);
    arrowSlot = slVRAMCacheFindFreeEntry();
    tile      = slVRAMCacheLoad(arrowSlot, 256, state->tiles);
    sprite    = &state->arrow;
    fdEffectSpriteInit(sprite, 12, 8, OBJ_SIZE_16X16, tile);
    sprite->oam.fullColor = 1;
    sprite->oam.palette   = 0;
    sprite->oam.priority  = fdActorGetSpritePriority(scene->caster);
    sprite->depth         = fdActorGetSpriteDepth(scene->caster) + 2;
    sprite->scaleX        = 0;
    sprite->scaleY        = 0;
    sprite->angle         = scene->angle8;
    pos[0]                = scene->caster->x.fixed;
    pos[2]                = scene->caster->z.fixed;
    motion                = &state->arrowMotion;
    slVectorAddPolarOffset(toFIXED(18), scene->angle8, pos);
    SET_POSITION(motion, pos[0], toFIXED(16), pos[2]);
    slHeapSlotRelease(HEAP_SLOT_BATTLE_CANVAS);

    fdBattleEffectStartCanvasSprite();
    canvas           = RamHeapSlots->canvasSprite;
    canvas->priority = fdActorGetSpritePriority(scene->caster);
    canvas->depth    = fdActorGetSpriteDepth(scene->caster) + 3;
    canvas->mode     = CANVAS_SPRITE_256_COLORS;
    canvas->command  = 0;
    canvas->angle    = scene->angle8;
    state->start[0]  = scene->caster->x.fixed;
    state->start[1]  = scene->caster->y.fixed;
    state->start[2]  = scene->caster->z.fixed;
    blue             = RGB(0, 0, RGB_LEVEL_MAX);
    state->target[0] = scene->caster->x.fixed;
    state->target[1] = scene->caster->y.fixed;
    state->target[2] = scene->caster->z.fixed;
    slVectorAddPolarOffset(toFIXED(80), scene->angle8, state->target);

    // The canvas palette: blue full, red and green rising from half to full.
    palette = (Uint16 *)&OBJ_PLTT_COLOR(CANVAS_PALETTE, 0);
    for (i = 0; i < PALETTE_COLORS; i++)
    {
        shade = i + (RGB_LEVEL_MAX + 1) / 2;
        IO_WRITE16(RGB(0, shade, 0) | blue | shade, palette);
        palette++;
    }

    slSoundPlayStub(SE_PSYNERGY_START);
    slSynch(1);
    state->bowGrowing   = 0;
    state->bowShrinking = 0;
    state->done         = 0;
    state->result       = -1;
    state->phase        = ARROW_BOW_GROWS;
    state->timer        = 0;
    slSetEvent(fdPsynergyUpdateArrow, EVENT_PASS_TICK);
    while (state->phase != FIELD_PSYNERGY_FINISHED)
        slSynch(1);
    slCloseEvent(fdPsynergyUpdateArrow);
    if (state->done != 0 && state->result != -1)
        field->psynergyHitObject = state->result;
    slVRAMCacheFreeEntry(arrowSlot);
    slVRAMCacheFreeEntry(bowSlot);
    fdPsynergyFadeFromCastColor();
    fdBattleEffectEndCanvasSprite();
    slHeapSlotRelease(HEAP_SLOT_BATTLE_EFFECT);
}
