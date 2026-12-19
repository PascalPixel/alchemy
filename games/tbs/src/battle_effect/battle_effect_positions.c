// Where an effect's pieces are: particles moved a tick at a time, and the
// screen points of units, which effects anchor on; and the runner for a casting
// impact, a plain attack or a critical hit.
// A particle moves a tick by its velocity, gravity added to its vertical speed,
// then slows by a damping out of DAMPING_SCALE. The projections return a point
// 16 pixels above where a unit stands.

#include "battle_effect_internal.h"
#include "effect_modes.h"
#include "effect_projection.h"

// Moves a particle one tick in three dimensions.
void btParticleAdvanceWithGravity3D(PARTICLE *particle,
                                    Sint32    damping,
                                    Sint32    gravity)
{
    particle->x         += particle->velocityX;
    particle->y         += particle->velocityY;
    particle->z         += particle->velocityZ;
    particle->velocityY += gravity;
    SET_VELOCITY(particle,
                 particle->velocityX * damping / DAMPING_SCALE,
                 particle->velocityY * damping / DAMPING_SCALE,
                 particle->velocityZ * damping / DAMPING_SCALE);
}

// Moves a particle one tick on the screen.
void btParticleAdvanceWithGravity2D(PARTICLE *particle,
                                    Sint32    damping,
                                    Sint32    gravity)
{
    particle->x         += particle->velocityX;
    particle->y         += particle->velocityY;
    particle->velocityY += gravity;
    particle->velocityX  = particle->velocityX * damping / DAMPING_SCALE;
    particle->velocityY  = particle->velocityY * damping / DAMPING_SCALE;
}

// Projects a point in the current transform onto the screen, 16 pixels higher,
// and returns the projection's scale.
Sint32 btProjectionPoint(const void *point, SCREEN_POINT *pos)
{
    Sint32 result  = slConvert3Dto2D(point, fdScreenPointCoordinates(pos));
    pos->y        -= 16;
    return result;
}

// The screen position of a unit's sprite, at its scaled height, 16 pixels
// higher.
void btProjectionSprite(Sint32 id, SCREEN_POINT *pos)
{
    btUnitProjectToScreen(id, fdScreenPointCoordinates(pos));
    pos->y -= 16;
}

// The screen position of a unit, scaled for the battle view, 16 pixels higher.
void btProjectionScaledUnit(Sint32 id, SCREEN_POINT *pos)
{
    btMotionProjectScaledPosStub(id, fdScreenPointCoordinates(pos));
    pos->y -= 16;
}

// The screen position of a unit, 16 pixels higher.
void btProjectionUnit(Sint32 id, SCREEN_POINT *pos)
{
    btMotionProjectPosStub(id, fdScreenPointCoordinates(pos));
    pos->y -= 16;
}

// Projects a unit onto the screen, raised by half its height, from the battle
// camera.
Sint32 btUnitProjectToScreen(Sint32 unit, Sint32 *screen)
{
    BATTLE_CAMERA *camera = BattleCameraWork;
    ACTOR         *actor;
    SPR           *sprite;
    FIXED          scale;
    // LEFTOVER(frame): an unused local the ROM's frame reserves and never
    // touches.
    UNUSED Sint32  unused[3];

    actor  = btObjectGetStub(unit)->actor;
    sprite = btActorGetSpriteStub(actor, 0);
    EFFECT_VIEW_FROM_CAMERA(camera);
    scale = slMulFX(slConvert3Dto2D(&actor->x.fixed, screen), sprite->scale);
    screen[1] -=
        slMulFX(scale, FIXEDtoINT(btUnitGetEffectHeightStub(unit)) >> 1);
    return 0;
}

// Unused: reads the held keys when the first target is an enemy and does
// nothing with them.
UNUSED void btEffectReadKeysForEnemyTarget(void)
{
    // XXX (no evidence): what the keys were for, perhaps choosing an effect for
    // enemy targets; nothing calls this in either game.
    BATTLE_EFFECT_STATE *state = HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_EFFECT);
    BATTLE_EFFECT_PARM  *args  = state->args;

    if (args->targets[0] >= FIRST_ENEMY_UNIT)
        (void)PerData;
}

// Runs an effect the battle names by kind rather than from the handler table:
// from EFFECT_RANGE_CASTING_IMPACT a casting impact, from EFFECT_RANGE_BEAM a
// plain attack's slash, and from EFFECT_RANGE_RING_AND_SPARK a critical hit.
void btEffectRunByIdRange(BATTLE_EFFECT_PARM *args)
{
    Sint32 kind;

    slHeapSlotAllocateEWRAM(HEAP_SLOT_BATTLE_SHEET, GLOW_SHEET_ROOM);
    EFFECT_ALLOCATE_WORK(slHeapSlotAllocate(HEAP_SLOT_BATTLE_EFFECT,
                                            sizeof(BATTLE_EFFECT_STATE)));
    kind = args->kind;
    if (kind >= EFFECT_RANGE_CASTING_IMPACT && kind < EFFECT_RANGE_BEAM)
    {
        btEffectRunCastingImpact(args, kind - EFFECT_RANGE_CASTING_IMPACT);
    }
    else if (kind >= EFFECT_RANGE_RING_AND_SPARK)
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
