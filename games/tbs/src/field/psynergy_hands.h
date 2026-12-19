#ifndef ALCHEMY_PSYNERGY_HANDS_H
#define ALCHEMY_PSYNERGY_HANDS_H

// The hand effects of Move, Carry and Lift.

#include "script_commands_internal.h"
#include "field/field_effect_scripts.h"
#include "field/field_psynergy_state.h"
#include "field/scene_tables.h"
#include "sprite_ids.h"

// Move's hand and Carry shed the same short-lived falling particle: it falls
// under a gravity of 0.1 pixel a tick, each tick, and is freed after 12 ticks.
static inline void fdEffectInitFallingFragment(ACTOR *fragment)
{
    // The caller spawns the fragment and places it.
    if (fragment != NULL)
    {
        fragment->motionFlags = ACTOR_FALLS;
        fragment->gravity     = toFIXED(1) / 10;
        fdActorSelectAnimationStub(fragment, 0);
        fragment->wait = 12;
        fdActorStartScriptStub(fragment, FieldEffectSharedParticleScript);
    }
}

// The sparkles DEFINE_CLAPPING_HANDS_CAST's casts scatter.
#define CLAP_SPARKLE_COUNT 24

// Defines Lift's or Carry's cast with no target: spawn makes a hand 16 pixels
// above the cast's position and 32 pixels to either side, each facing the
// middle; the two move 24 pixels inward and clap, and 24 sparkles scatter 8 to
// 32 pixels.
#define DEFINE_CLAPPING_HANDS_CAST(name, spawn)                                \
    void name(void)                                                            \
    {                                                                          \
        FIELD_EFFECT_STATE *effectState;                                       \
        ACTOR              *object;                                            \
        ACTOR              *pair[2];                                           \
        VECTOR3             pos;                                               \
        ACTOR             **walk;                                              \
        Sint32              n;                                                 \
        Sint32              distance;                                          \
        effectState = FieldEffectStateWork;                                    \
        fdPsynergyFadeToCastColor();                                           \
        pos.x   = effectState->x;                                              \
        pos.y   = effectState->y + toFIXED(16);                                \
        pos.z   = effectState->z;                                              \
        pair[0] = spawn(pos.x + toFIXED(32), pos.y, pos.z, FACING_WEST);       \
        pair[1] = spawn(pos.x - toFIXED(32), pos.y, pos.z, FACING_EAST);       \
        slSynch(15);                                                           \
        walk = pair;                                                           \
        for (n = 0; n < 2; n++)                                                \
        {                                                                      \
            object = *walk++;                                                  \
            if (object != 0)                                                   \
                fdActorSetTargetPosFromMagnitudeAngle(                         \
                    object, toFIXED(24), object->facing);                      \
        }                                                                      \
        fdActorWaitForMoveStub(pair[0]);                                       \
        slSoundPlayStub(SE_HEAVY_IMPACT);                                      \
        for (n = 0; n < CLAP_SPARKLE_COUNT; n++)                               \
        {                                                                      \
            pos.x  = effectState->x;                                           \
            pos.y  = effectState->y + toFIXED(16);                             \
            pos.z  = effectState->z;                                           \
            object = fdActorSpawn(SPRITE_SPARKLE, pos.x, pos.y, pos.z);        \
            if (object != 0)                                                   \
            {                                                                  \
                fdActorStartScriptStub(object, FieldEffectFragmentScript);     \
                object->speedLimit   = slRandom() + toFIXED(2);                \
                object->acceleration = toFIXED(2);                             \
                object->motionFlags  = 0;                                      \
                distance             = slRandom() * 24 + toFIXED(8);           \
                fdActorSetTargetPosFromMagnitudeAngle(                         \
                    object, distance, slRandom());                             \
            }                                                                  \
        }                                                                      \
        fdActorReleaseStub(pair[0]);                                           \
        fdActorReleaseStub(pair[1]);                                           \
        fdPsynergyFadeFromCastColor();                                         \
    }

#endif
