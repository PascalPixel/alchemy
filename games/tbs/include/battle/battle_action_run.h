#ifndef ALCHEMY_BATTLE_ACTION_RUN_H
#define ALCHEMY_BATTLE_ACTION_RUN_H

// BATTLE_ACTION_RUN, an action planned for its targets: the hits, criticals and multipliers rolled.

#include "static_assert.h"
#include "battle/battle_unit.h"

enum
{
    // Targets an action can hold: as many units as BATTLE_STATE.objects holds, 8 party places and 6
    // enemies.
    BATTLE_TARGET_CAPACITY = 14,
    BATTLE_ACTION_RUN_SIZE = 100
};

// BATTLE_ACTION_RUN.targetCritical: the critical hit rolled for each target.
typedef enum BATTLE_CRITICAL
{
    CRITICAL_NONE,
    CRITICAL_HIT,   // an attack's: a quarter more damage
    CRITICAL_STRONG // an ability's (effects 36 to 40): half as much again
} BATTLE_CRITICAL;

// BATTLE_ACTION_RUN.targetHit while the hit is still to be rolled, as the ability lands;
// btActionRunBuild rolls it ahead only for Annihilation.
#define HIT_NOT_ROLLED -1

// BATTLE_ACTION_RUN.failure: why a cast plays no effect, which the staging shows.
typedef enum BATTLE_ACTION_FAILURE
{
    ACTION_FAILURE_NONE,
    ACTION_FAILURE_SEALED, // "blocked": the user's Psynergy is sealed
    ACTION_FAILURE_NO_PP   // the user has too little PP
} BATTLE_ACTION_FAILURE;

// One action, as btActionRunBuild lays it out for btAbilityApplyToTarget to apply target by target.
typedef struct BATTLE_ACTION_RUN
{
    // The acting unit.
    Uint8  unitId;
    // Targets in targetIds.
    Sint8  targetCount;
    // In battlefield order.
    Uint8  targetIds[BATTLE_TARGET_CAPACITY];
    // Each target's place relative to the aimed one: negative to one side.
    Sint8  targetOffset[BATTLE_TARGET_CAPACITY];
    // The damage multiplier: 0 a miss, 1 a blow, 2 or 3 a double or triple.
    Sint8  targetMultiplier[BATTLE_TARGET_CAPACITY];
    // BATTLE_CRITICAL.
    Sint8  targetCritical[BATTLE_TARGET_CAPACITY];
    // 1, 0 or HIT_NOT_ROLLED.
    Sint8  targetHit[BATTLE_TARGET_CAPACITY];
    // BATTLE_COMMAND.
    Sint16 command;
    // Up to the word abilityId starts on.
    Uint8  padding[2];
    Sint32 abilityId;
    // ELEMENT.
    Sint32 element;
    // BATTLE_STAGING: how the action is shown.
    Sint32 staging;
    // The effect word: how it is staged (STAGING_ in battle_internal.h). bits: 19 view reversed |
    // 18 view across | 17 other side | 16 on downed | 15 large effect | 14 by id range | 13..12
    // variant | 11..0 effect kind
    Uint32 battleEffect;
    // BATTLE_ACTION_FAILURE.
    Sint32 failure;
    // The damage the evil spirit deals a haunted unit at the end of its action.
    Uint32 hauntDamage;
} BATTLE_ACTION_RUN;

STATIC_ASSERT(sizeof(BATTLE_ACTION_RUN) == BATTLE_ACTION_RUN_SIZE);
STATIC_ASSERT(offsetof(BATTLE_ACTION_RUN, targetIds) == 2);
STATIC_ASSERT(offsetof(BATTLE_ACTION_RUN, targetMultiplier) == 30);
STATIC_ASSERT(offsetof(BATTLE_ACTION_RUN, abilityId) == 76);
STATIC_ASSERT(offsetof(BATTLE_ACTION_RUN, hauntDamage) == 96);

#endif
