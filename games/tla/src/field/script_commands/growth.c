// Growth: growing plants, hanging vines and scattering leaves.

#include "../script_commands_internal.h"
#include "../psynergy_effects.h"
#include "field/field.h"
#include "field/field_effect_scripts.h"
#include "field/field_psynergy_state.h"
#include "field/sprite.h"

// What Growth does to its target.
typedef enum GROWTH_TARGET_KIND
{
    GROWTH_ON_PLANT,            // it grows (its animation 2)
    GROWTH_ON_SPROUTING_LEAVES, // a vine hangs from it
    GROWTH_ON_ARROW_PLANT       // the scene's script makes it point
} GROWTH_TARGET_KIND;

// Growth cast on a target: the burst of particles, then the target takes its
// grown animation and the underfoot priority, with SE_RECOVERY. Sprouting
// leaves (SPRITE_SPROUTING_LEAVES) instead drop five vines round the Psynergy's
// position and hang a vine (fdHangingVineHang). On an arrow plant Growth's own
// effect only plays SE_RECOVERY; the scene's script turns it into an arrow
// (scGaiaRockInsidePlantPointsTheWay).
void fdPsynergyGrowthOnTarget(Sint32 unused)
{
    FIELD_EFFECT_STATE *scene  = RamHeapSlots->fieldEffectState;
    ACTOR              *target = scene->target;
    Sint32              kind   = GROWTH_ON_PLANT;

    if (target == 0)
        return;

    fdEffectSpawnBurstParticleField();
    if (fdActorGetSpriteIdStub(target) == SPRITE_SPROUTING_LEAVES)
        kind = GROWTH_ON_SPROUTING_LEAVES;
    if (fdActorGetSpriteIdStub(target) == SPRITE_ARROW_PLANT)
        kind = GROWTH_ON_ARROW_PLANT;

    if (kind == GROWTH_ON_PLANT)
    {
        fdActorSelectAnimationStub(target, 2);
        fdActorSetSpriteFlagsStub(target, 0);
        target->collisionFlags  = 0;
        target->priorityFlags  |= ACTOR_PRIORITY_UNDERFOOT;
        slSynch(10);
        slSoundPlayStub(SE_RECOVERY);
        slSynch(40);
    }
    else if (kind == GROWTH_ON_SPROUTING_LEAVES)
    {
        BURST_PARTICLE_VECTOR pos;
        Sint32                n;

        for (n = 0; n < 5; n++)
        {
            ACTOR *piece;
            FIXED  distance;

            pos.values[0] = scene->x;
            pos.values[2] = scene->z;
            distance      = slRandom() * 6 + toFIXED(4);
            slVectorAddPolarOffset(distance, slRandom(), pos.values);
            pos.values[1] = scene->y;
            piece         = fdActorSpawn(
                SPRITE_VINE, pos.values[0], pos.values[1], pos.values[2]);
            if (piece != 0)
            {
                fdActorStartScriptStub(piece, GrowthLeafScript);
                piece->motionFlags = ACTOR_FALLS;
            }
            slSynch((slRandomBelow(2)) + 2);
        }
        fdHangingVineHang(scene->targetId, 1);
    }
    else
    {
        slSynch(10);
        slSoundPlayStub(SE_RECOVERY);
    }
    fdPsynergyFadeFromCastColor();
}

// When Growth is cast with no target, particles fly out from in front of the
// caster, and then five vine leaves drop 4 to 10 pixels round the Psynergy's
// position.
void fdPsynergyGrowth(void)
{
    FIELD_EFFECT_STATE   *state = RamHeapSlots->fieldEffectState;
    BURST_PARTICLE_VECTOR pos;
    Sint32                entryCount;

    fdEffectSpawnBurstParticleField();
    slSoundPlayStub(SE_HEAVY_IMPACT);
    for (entryCount = 0; entryCount < 5; entryCount++)
    {
        void  *object;
        Sint32 randomValue;

        pos.values[0] = state->x;
        pos.values[2] = state->z;
        randomValue   = (slRandom() * 6) + toFIXED(4);
        slVectorAddPolarOffset(randomValue, slRandom(), pos.values);
        pos.values[1] = state->y;
        object        = fdActorSpawn(
            SPRITE_VINE, pos.values[0], pos.values[1], pos.values[2]);
        if (object != 0)
        {
            fdActorStartScriptStub(object, GrowthLeafScript);
            ((ACTOR *)object)->motionFlags = ACTOR_FALLS;
        }
        slSynch((slRandomBelow(2)) + 2);
    }
    slSynch(30);
    fdPsynergyFadeFromCastColor();
}

#define BURST_FIELD_PARTICLES 24

// Sends BURST_FIELD_PARTICLES particles, one every 2 ticks, from in front of
// the caster to points round the Psynergy's position.
void fdEffectSpawnBurstParticleField(void)
{
    FIELD_EFFECT_STATE *state;
    ACTOR              *user;
    FIXED               pos[3];
    Sint32              n;
    Sint32             *p;

    state = RamHeapSlots->fieldEffectState;
    user  = state->caster;
    fdPsynergyFadeToCastColor();

    p = pos;
    for (n = 0; n < BURST_FIELD_PARTICLES; n++)
    {
        ACTOR                 *object;
        BURST_PARTICLE_VISUAL *visual;
        BURST_PARTICLE_VISUAL *child;
        FIXED                  distance;

        if (*(Uint16 *)&state->angle == DEGtoANG(90))
        {
            pos[0] = user->x.fixed;
            pos[1] = user->y.fixed + toFIXED(10);
            pos[2] = user->z.fixed;
        }
        else if (*(Uint16 *)&state->angle == TRIG_TURN * 3 / 4)
        {
            pos[0] = user->x.fixed;
            pos[1] = user->y.fixed + toFIXED(24);
            pos[2] = user->z.fixed;
        }
        else
        {
            pos[0] = user->x.fixed;
            pos[1] = user->y.fixed + toFIXED(10);
            pos[2] = user->z.fixed;
            slVectorAddPolarOffset(toFIXED(10), *(Uint16 *)&state->angle, pos);
        }

        object = fdActorSpawn(SPRITE_PARTICLE, pos[0], pos[1], pos[2]);
        visual = &((BURST_PARTICLE_VISUAL_GROUP *)object->sprite)->primary;
        child  = &((BURST_PARTICLE_VISUAL_GROUP *)object->sprite)->child;
        child->fullColor                = visual->fullColor;
        child->size                     = visual->size;
        child->shape                    = visual->shape;
        child->attributes.bits.tile     = visual->attributes.bits.tile;
        child->attributes.bytes.palette = visual->attributes.bytes.palette;

        if (object != 0)
        {
            object->scaleY       = toFIXED(0.7);
            object->scaleX       = toFIXED(0.7);
            object->acceleration = toFIXED(3) / 2;
            object->speedLimit   = toFIXED(3) / 2;
            object->motionFlags  = 0;
            fdActorSetSpriteColorModeStub(object, SPRITE_COLOR_GREEN_TINT);
            fdActorSelectAnimationStub(object, ANIM_PARTICLE_TWINKLE);
            fdActorStartScriptStub(object, FieldEffectReleaseScript + 1);

            fdActorSetSpriteFlagsStub(object, SPRITE_FLAG_SHADOW);

            p[0] = state->x;
            p[1] = state->y;
            p[2] = state->z;
            if (*(Uint16 *)&state->angle == TRIG_TURN * 3 / 4)
                slVectorAddPolarOffset(
                    toFIXED(14), *(Uint16 *)&state->angle, p);
            distance = slRandom() * 6 + toFIXED(4);
            slVectorAddPolarOffset(distance, slRandom(), p);
            fdActorSetMoveTargetStub(object, p[0], p[1], p[2]);
        }
        slSoundPlayStub(SE_PSYNERGY_SPARKLE);
        slSynch(2);
    }
    slSynch(8);
}
