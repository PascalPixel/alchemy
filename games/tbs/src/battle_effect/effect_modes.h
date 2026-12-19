#ifndef ALCHEMY_EFFECT_MODES_H
#define ALCHEMY_EFFECT_MODES_H

// Modes shared by battle effect handlers and their callers.

#include "battle/battle_effect_params.h"
#include "battle/battle_unit.h"

// What btEffectRunDjinniEntrance takes added to its element; the element alone
// plays the 64-tick entrance.
typedef enum DJINNI_ENTRANCE_LENGTH
{
    // The long entrance: 84 ticks instead of 64, ending in a burst of motes.
    DJINNI_ENTRANCE_LONG = ELEMENT_COUNT
} DJINNI_ENTRANCE_LENGTH;

// Where btEffectRunDjinniEntrance's Djinni appears.
typedef enum DJINNI_ENTRANCE_ANCHOR
{
    DJINNI_ANCHOR_OVER_TARGET, // over the first target
    DJINNI_ANCHOR_TARGET_X,    // at the first target's x, at depth 0
    DJINNI_ANCHOR_OVER_USER,
    DJINNI_ANCHOR_USER_X,      // at the user's x, at depth 0; no caller
    DJINNI_ANCHOR_CENTRE       // in the centre of the field
} DJINNI_ENTRANCE_ANCHOR;

// Where btEffectRunSparkGroups' bursts go off.
typedef enum SPARK_GROUPS_MODE
{
    SPARK_GROUPS_NOVA,     // at (60, 48); the damage shows on tick 24
    SPARK_GROUPS_DYNAMITE, // at (60, 64), orange; the damage shows on tick 2
    SPARK_GROUPS_RISING    // below the user, in the LightningBolt colours, the
                           // sparks rising; the damage shows on tick 2
} SPARK_GROUPS_MODE;

// The summons' sprite formations (btEffectPlaceFormationSprites and
// btEffectRunImpactBurst), each named for the summon that keeps it.
typedef enum SUMMON_FORMATION
{
    SUMMON_FORMATION_THOR,   // nine in a 3x3 grid at 32-pixel spacing
    SUMMON_FORMATION_NEREID, // twelve in rows of 1, 3, 4 and 4, from 16 left
                             // and 32 up
    SUMMON_FORMATION_CYBELE, // eight in rows of 3, 2 and 3, from 16 right
    SUMMON_FORMATION_TIAMAT  // eight drawn at 1.25 times their size
} SUMMON_FORMATION;

// The axis a swirling spark, mote or star turns about, which its index & 3
// picks.
typedef enum SPIN_AXIS
{
    SPIN_YAW,
    SPIN_PITCH,
    SPIN_ROLL,
    SPIN_PITCH_AND_ROLL
} SPIN_AXIS;

// state->cameraPhase, which btCameraApplyPhasedDelta and the effects that turn
// the camera through it (Fire, Froth) pass between them.
typedef enum CAMERA_PHASE
{
    CAMERA_PHASE_IDLE,       // nothing marked since the last turn
    CAMERA_PHASE_TICK_DONE,  // the effect has finished a tick: turn the whole
                             // delta
    CAMERA_PHASE_HALF_TURNED // half a delta turned on an unmarked tick
} CAMERA_PHASE;

// Where each range of btEffectRunByIdRange's effect kinds starts: the casting
// impacts, the beams, and the ring and spark effect of critical hits.
typedef enum BATTLE_EFFECT_ID_RANGE
{
    EFFECT_RANGE_CASTING_IMPACT = 100,
    EFFECT_RANGE_BEAM           = 136,
    EFFECT_RANGE_RING_AND_SPARK = EFFECT_ID_CRITICAL_OFFSET
} BATTLE_EFFECT_ID_RANGE;

#endif
