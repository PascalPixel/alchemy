#ifndef ALCHEMY_BATTLE_ACTION_RUN_H
#define ALCHEMY_BATTLE_ACTION_RUN_H

// BATTLE_PLAN: one action of a turn laid out target by target, from the moment it is chosen to the
// damage it deals, and the effect that stages it.

#include "static_assert.h"
#include "battle/battle_unit.h"

// The most targets one action has (BATTLE_PLAN), and a plan's size in bytes.
enum
{
    BATTLE_TARGET_CAPACITY = 14,
    BATTLE_PLAN_SIZE       = 100
};

// BATTLE_PLAN.targetCritical: the critical hit rolled for each target.
typedef enum BATTLE_CRITICAL
{
    CRITICAL_NONE,
    CRITICAL_HIT,   // an attack's: a quarter more damage
    CRITICAL_STRONG // an ability's (effects 36 to 40): half as much again
} BATTLE_CRITICAL;

// BATTLE_PLAN.targetHit while the hit is still to be rolled, as the ability lands; btActionRunBuild
// rolls it ahead only for Annihilation and Whorl.
#define HIT_NOT_ROLLED -1

// BATTLE_PLAN.failure: why a cast plays no effect, which the staging shows.
typedef enum BATTLE_ACTION_FAILURE
{
    ACTION_FAILURE_NONE,
    ACTION_FAILURE_SEALED, // "blocked": the user's Psynergy is sealed
    ACTION_FAILURE_NO_PP   // the user has too little PP
} BATTLE_ACTION_FAILURE;

// One action, laid out for btAbilityApplyToTarget to apply target by target.
typedef struct BATTLE_PLAN
{
    // The acting unit.
    Uint8  unitId;
    // Targets in targetIds.
    Sint8  targetCount;
    // The other unit of Meld and Mold: the strongest ally Meld joins, whose Attack adds a quarter,
    // or the unit Mold takes the place of.
    Uint8  partnerId;
    Uint8  targetIds[BATTLE_TARGET_CAPACITY];
    // Each target's place from the aimed unit's, which sets the range falloff.
    Sint8  targetOffset[BATTLE_TARGET_CAPACITY];
    // The blows that land on each target: 0 a miss, 2 or 3 a double or triple.
    Sint8  targetMultiplier[BATTLE_TARGET_CAPACITY];
    // BATTLE_CRITICAL.
    Sint8  targetCritical[BATTLE_TARGET_CAPACITY];
    // Whether the ability's effect takes on each target, or HIT_NOT_ROLLED.
    Sint8  targetHit[BATTLE_TARGET_CAPACITY];
    Uint8  paddingBeforeCommand;

    // BATTLE_COMMAND.
    Sint16 command;
    Sint32 abilityId;
    // ELEMENT.
    Sint32 element;
    // BATTLE_STAGING.
    Sint32 staging;
    // The battle effect that shows the action, and how it is staged (EFFECT_ID_MASK and the
    // EFFECT_* bits).
    Uint32 battleEffect;

    // BATTLE_ACTION_FAILURE.
    Sint32 failure;
    Uint32 hauntDamage;
} BATTLE_PLAN;

STATIC_ASSERT(sizeof(BATTLE_PLAN) == BATTLE_PLAN_SIZE);
STATIC_ASSERT(offsetof(BATTLE_PLAN, partnerId) == 2);
STATIC_ASSERT(offsetof(BATTLE_PLAN, targetIds) == 3);
STATIC_ASSERT(offsetof(BATTLE_PLAN, targetMultiplier) == 31);
STATIC_ASSERT(offsetof(BATTLE_PLAN, command) == 74);
STATIC_ASSERT(offsetof(BATTLE_PLAN, abilityId) == 76);
STATIC_ASSERT(offsetof(BATTLE_PLAN, hauntDamage) == 96);

#endif
