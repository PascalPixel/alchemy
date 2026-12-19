// Where on the screen an effect draws: points and units projected through the
// battle camera, each set 16 pixels higher. Also btEffectRunByIdRange, which
// runs the casting impacts, the plain attacks and the critical hits by effect
// kind; their own files draw them.

#include "battle_effect_internal.h"
#include "effect_modes.h"
#include "effect_pictures.h"
#include "battle/battle_actor.h"
#include "battle/battle_camera.h"
#include "battle/battle_sprites.h"
#include "field/field.h"

// Unused: moves a particle one tick in three dimensions, as
// btParticleAdvanceWithGravity3D does, which the effects call; nothing calls
// this copy.
UNUSED void btEffectPosAdvanceWithGravity3D(PARTICLE *particle,
                                            Sint32    damping,
                                            Sint32    gravity)
{
    Sint32 vx    = particle->velocityX;
    Sint32 vy    = particle->velocityY;
    Sint32 vz    = particle->velocityZ;

    particle->x += vx;
    particle->y += vy;
    particle->z += vz;
    SET_VELOCITY(particle,
                 vx * damping / DAMPING_SCALE,
                 (vy + gravity) * damping / DAMPING_SCALE,
                 vz * damping / DAMPING_SCALE);
}

// Unused: moves a particle one tick on the screen, as
// btParticleAdvanceWithGravity2D does; nothing calls this copy.
UNUSED void btEffectPosAdvanceWithGravity2D(PARTICLE *particle,
                                            Sint32    damping,
                                            Sint32    gravity)
{
    Sint32 x             = particle->x;
    Sint32 vx            = particle->velocityX;
    Sint32 vy            = particle->velocityY;

    particle->x          = x + vx;
    particle->y         += vy;
    particle->velocityX  = vx * damping / DAMPING_SCALE;
    particle->velocityY  = (vy + gravity) * damping / DAMPING_SCALE;
}

// Projects a 16.16 point onto the screen through the current transform, 16
// pixels higher; returns slConvert3Dto2D's result.
Sint32 btEffectPosProjectPoint(const void *point, SCREEN_POINT *pos)
{
    Sint32 result  = slConvert3Dto2D(point, fdScreenPointCoordinates(pos));
    pos->y        -= 16;
    return result;
}

// Projects a unit's sprite onto the screen, raised by half its height, 16
// pixels higher.
void btEffectPosProjectSprite(Sint32 id, SCREEN_POINT *pos)
{
    btUnitProjectToScreen(id, fdScreenPointCoordinates(pos));
    pos->y -= 16;
}

// Projects a unit's place onto the screen at its scale, 16 pixels higher.
void btEffectPosProjectScaledBattler(Sint32 id, SCREEN_POINT *pos)
{
    btMotionProjectScaledPosStub(id, fdScreenPointCoordinates(pos));
    pos->y -= 16;
}

// Projects a unit's place onto the screen, 16 pixels higher.
void btEffectPosProjectBattler(Sint32 id, SCREEN_POINT *pos)
{
    btMotionProjectPosStub(id, fdScreenPointCoordinates(pos));
    pos->y -= 16;
}

// Midpoint between the first and last targets.
void btEffectGetTargetsMidpoint(SCREEN_POINT *pos)
{
    BATTLE_EFFECT_STATE *state;
    SCREEN_POINT         first;
    SCREEN_POINT         last;

    state = RamHeapSlots->battleEffect;
    btEffectPosProjectBattler(state->args->targets[0], &first);
    btEffectPosProjectBattler(
        state->args->targets[state->args->targetCount - 1], &last);
    pos->x     = first.x + (last.x - first.x) / 2;
    pos->y     = first.y;
    pos->depth = first.depth;
}

// Projects a unit onto the screen, raised by half its height, from the battle
// camera.
Sint32 btUnitProjectToScreen(Sint32 unit, Sint32 *screen)
{
    BATTLE_CAMERA *camera;
    MOTION_OBJECT *object;
    SPR           *sprite;
    FIXED          scale;

    camera = RamHeapSlots->cameraState;
    object = btObjectGetStub(unit)->object;
    sprite = btActorGetSpriteStub(object, 0);
    EFFECT_VIEW_FROM_CAMERA(camera);
    scale = slMulFX(slConvert3Dto2D(&object->x, screen), sprite->scale);
    screen[1] -=
        slMulFX(scale, FIXEDtoINT(btUnitGetEffectHeightStub(unit)) >> 1);
    return 0;
}

// Unused: reads the held keys when the first target is an enemy and does
// nothing with them.
UNUSED void btEffectReadKeysForEnemyTarget(void)
{
    BATTLE_EFFECT_STATE *state;
    BATTLE_EFFECT_PARM  *args;

    state = RamHeapSlots->battleEffect;
    args  = state->args;

    // DEAD: nothing uses the held keys read here; the ROM keeps the test and
    // the load.
    if (args->targets[0] >= FIRST_ENEMY_UNIT)
        (void)PerWork.data;
}

// Where the casting impacts' effect kinds start, CASTING_IMPACT_KINDS of them.
// Below them are the classes' plain attacks (ATTACK_EFFECT), and from
// EFFECT_ID_CRITICAL_OFFSET on the same attacks landing as critical hits.
#define EFFECT_RANGE_CASTING_IMPACT 100
#define CASTING_IMPACT_KINDS        101

// Runs a battle effect from the second range of kinds: the casting impacts, the
// plain attacks and their critical hits, and the ball an enemy class throws
// (ATTACK_EFFECT_BURST).
void btEffectRunByIdRange(BATTLE_EFFECT_PARM *args)
{
    BATTLE_EFFECT_STATE *state;
    Sint32               kind;
    Sint32               impact;

    slHeapSlotAllocateEWRAM(HEAP_SLOT_BATTLE_SHEET, BATTLE_SHEET_BYTES);
    slHeapSlotAllocate(HEAP_SLOT_BATTLE_EFFECT, BATTLE_EFFECT_STATE_SIZE);
    slHeapSlotAllocate(HEAP_SLOT_BATTLE_CANVAS, CANVAS_BYTES);
    state                      = RamHeapSlots->battleEffect;
    state->args                = args;
    state->framesSinceTransfer = 1;
    kind                       = args->kind;
    impact                     = kind - EFFECT_RANGE_CASTING_IMPACT;
    if ((Uint32)impact < CASTING_IMPACT_KINDS)
    {
        btEffectRunCastingImpact(args, impact);
    }
    else if (kind == EFFECT_ID_CRITICAL_OFFSET + ATTACK_EFFECT_BURST
             || kind == ATTACK_EFFECT_BURST)
    {
        btEffectRunBallAttack(args);
    }
    else if (kind >= EFFECT_ID_CRITICAL_OFFSET)
    {
        btEffectRunCriticalHit(args);
    }
    else
    {
        btEffectRunAttackSlash(args);
    }
    slHeapSlotRelease(HEAP_SLOT_BATTLE_CANVAS);
    slHeapSlotRelease(HEAP_SLOT_BATTLE_EFFECT);
    slHeapSlotRelease(HEAP_SLOT_BATTLE_SHEET);
}
