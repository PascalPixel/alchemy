// How an enemy, or a confused unit, picks whom to aim at: a random living target, the strongest
// ally, or one its ability would affect, the enemies with a strategy favouring those with the most
// HP. Part of battle.c.

// Picks a random living target on one side: the party (PLACE_PARTY | slot) when party is set,
// otherwise the enemies (PLACE_ENEMY | slot); 0 when none lives.
Sint32 btAIChooseRandomTarget(Sint32 party)
{
    BATTLE_STATE *battle;
    Uint16        targets[6];
    Sint32        count;
    Sint32        i;

    count  = 0;
    battle = RamHeapSlots->battleState;

    if (party != 0)
    {
        for (i = 0; battle->partyUnits[i] != BATTLE_UNIT_LIST_END; i++)
        {
            if (battle->partyUnits[i] != BATTLE_UNIT_REMOVED
                && gmUnitGet(battle->partyUnits[i])->hp != 0)
                targets[count++] = i | PLACE_PARTY;
        }
    }
    else
    {
        for (i = 0; battle->enemyIds[i] != BATTLE_UNIT_LIST_END; i++)
        {
            if (battle->enemyIds[i] != BATTLE_UNIT_REMOVED
                && gmUnitGet(battle->enemyIds[i])->hp != 0)
                targets[count++] = i | PLACE_ENEMY;
        }
    }
    if (count == 0)
        return 0;
    return targets[(Uint32)(count * gmBattleRandomStub()) >> 16];
}

// Finds the living unit with the highest Attack on unitId's side (the party for ids up to ALLY_MAX,
// else the enemies), other than unitId itself; unitId when no other lives.
Sint32 btUnitFindStrongestAlly(Uint32 unitId)
{
    BATTLE_STATE *battle     = RamHeapSlots->battleState;
    Uint32        best       = unitId;
    Sint32        bestAttack = gmUnitGet(unitId)->attack;
    Sint32        i;
    Sint32        id;

    if (unitId <= ALLY_MAX)
    {
        for (i = 0; (id = battle->partyUnits[i]) != BATTLE_UNIT_LIST_END; i++)
        {
            if (id != BATTLE_UNIT_REMOVED && gmUnitGet(id)->hp != 0)
            {
                if (best == unitId || (id != unitId && gmUnitGet(id)->attack > bestAttack))
                {
                    best       = id;
                    bestAttack = gmUnitGet(best)->attack;
                }
            }
        }
    }
    else
    {
        for (i = 0; (id = battle->enemyIds[i]) != BATTLE_UNIT_LIST_END; i++)
        {
            if (id != BATTLE_UNIT_REMOVED && gmUnitGet(id)->hp != 0)
            {
                if (best == unitId || (id != unitId && gmUnitGet(id)->attack > bestAttack))
                {
                    best       = id;
                    bestAttack = gmUnitGet(best)->attack;
                }
            }
        }
    }
    return best;
}

// Counts unit's stun among the statuses Restore cures, for COUNT_PARTIAL_CURES. BUG: Restore cures
// stun and never confusion or charm, as its description says ("Remove sleep, stun, and delusion.")
// and its cure does, but the count takes confusion and charm and not stun, so Cerberus, the Hydros
// Statue and the Refresh Ball pass over an ally who is only stunned.
#if FIX_RESTORE_COUNTS_STUN
#    define COUNT_STUN(unit, count)                                                                \
        if ((unit)->stun != 0)                                                                     \
            (count)++;
#else
#    define COUNT_STUN(unit, count)                                                                \
        if ((Uint8)(unit)->confusion != 0)                                                         \
            (count)++;                                                                             \
        if ((unit)->charm != 0)                                                                    \
            (count)++;
#endif

// Counts the statuses of unit that Restore cures: delusion, stun (COUNT_STUN), sleep, the Psynergy
// seal and the Grim Reaper.
#define COUNT_PARTIAL_CURES(unit, count)                                                           \
    {                                                                                              \
        if ((unit)->delusion != 0)                                                                 \
            (count)++;                                                                             \
        COUNT_STUN((unit), (count)) if ((unit)->sleep != 0)(count)++;                              \
        if ((unit)->psySeal != 0)                                                                  \
            (count)++;                                                                             \
        if ((unit)->grimReaper != 0)                                                               \
            (count)++;                                                                             \
    }

// Counts the statuses Tonic cures: those, the evil spirit and poison.
#define COUNT_ALL_CURES(unit, count)                                                               \
    {                                                                                              \
        COUNT_PARTIAL_CURES((unit), (count));                                                      \
        if ((unit)->haunt != 0)                                                                    \
            (count)++;                                                                             \
        if ((unit)->poison != 0)                                                                   \
            (count)++;                                                                             \
    }

// Counts what Break would undo on unit; a raised Agility is not counted.
#define COUNT_POSITIVE_MODIFIERS(unit, count)                                                      \
    {                                                                                              \
        if ((unit)->attackStage > 0)                                                               \
            (count)++;                                                                             \
        if ((unit)->defenseStage > 0)                                                              \
            (count)++;                                                                             \
        if ((unit)->resistanceStage > 0)                                                           \
            (count)++;                                                                             \
        if ((unit)->summonBoost[ELEMENT_VENUS] > 0)                                                \
            (count)++;                                                                             \
        if ((unit)->summonBoost[ELEMENT_MERCURY] > 0)                                              \
            (count)++;                                                                             \
        if ((unit)->summonBoost[ELEMENT_MARS] > 0)                                                 \
            (count)++;                                                                             \
        if ((unit)->summonBoost[ELEMENT_JUPITER] > 0)                                              \
            (count)++;                                                                             \
    }

// How worthwhile an enemy's ability is against unit, 0 for pointless: a stat change that can still
// move, a cure or heal it needs, a status it lacks, a downed unit to revive.
#define CHECK_EFFECT_TARGET(unit, action, applies, kindIndex)                                      \
    {                                                                                              \
        (applies) = 0;                                                                             \
        switch ((action)->effect)                                                                  \
        {                                                                                          \
            case ABILITY_EFFECT_ATTACK_UP_SHARPLY:                                                 \
            case ABILITY_EFFECT_ATTACK_UP:                                                         \
                if ((unit)->attackStage + 1 <= STAT_STAGE_MAX)                                     \
                    (applies) = 1;                                                                 \
                if ((unit)->attackTurns == 1)                                                      \
                    (applies)++;                                                                   \
                break;                                                                             \
            case ABILITY_EFFECT_ATTACK_DOWN_SHARPLY:                                               \
            case ABILITY_EFFECT_ATTACK_DOWN:                                                       \
                if ((unit)->attackStage - 1 >= STAT_STAGE_MIN)                                     \
                    (applies) = 1;                                                                 \
                if ((unit)->attackTurns == 1)                                                      \
                    (applies)++;                                                                   \
                break;                                                                             \
            case ABILITY_EFFECT_DEFENSE_UP_SHARPLY:                                                \
            case ABILITY_EFFECT_DEFENSE_UP:                                                        \
                if ((unit)->defenseStage + 1 <= STAT_STAGE_MAX)                                    \
                    (applies) = 1;                                                                 \
                if ((unit)->defenseTurns == 1)                                                     \
                    (applies)++;                                                                   \
                break;                                                                             \
            case ABILITY_EFFECT_DEFENSE_DOWN_SHARPLY:                                              \
            case ABILITY_EFFECT_DEFENSE_DOWN:                                                      \
                if ((unit)->defenseStage - 1 >= STAT_STAGE_MIN)                                    \
                    (applies) = 1;                                                                 \
                if ((unit)->defenseTurns == 1)                                                     \
                    (applies)++;                                                                   \
                break;                                                                             \
            case ABILITY_EFFECT_RESISTANCE_UP_SHARPLY:                                             \
            case ABILITY_EFFECT_RESISTANCE_UP:                                                     \
                if ((unit)->resistanceStage + 1 <= STAT_STAGE_MAX)                                 \
                    (applies) = 1;                                                                 \
                if ((unit)->resistanceTurns == 1)                                                  \
                    (applies)++;                                                                   \
                break;                                                                             \
            case ABILITY_EFFECT_RESISTANCE_DOWN_SHARPLY:                                           \
            case ABILITY_EFFECT_RESISTANCE_DOWN:                                                   \
                if ((unit)->resistanceStage - 1 >= STAT_STAGE_MIN)                                 \
                    (applies) = 1;                                                                 \
                if ((unit)->resistanceTurns == 1)                                                  \
                    (applies)++;                                                                   \
                break;                                                                             \
            case ABILITY_EFFECT_CURE_POISON:                                                       \
                if ((unit)->poison != 0)                                                           \
                    (applies) = 1;                                                                 \
                break;                                                                             \
            case ABILITY_EFFECT_RESTORE: COUNT_PARTIAL_CURES((unit), (applies)); break;            \
            case ABILITY_EFFECT_FIZZ:                                                              \
            case ABILITY_EFFECT_SPRITZ:                                                            \
            case ABILITY_EFFECT_CRYSTAL:                                                           \
            case ABILITY_EFFECT_SPRING:                                                            \
                if ((unit)->hp < (unit)->hpMax)                                                    \
                    (applies) = 1;                                                                 \
                break;                                                                             \
            case ABILITY_EFFECT_BREAK   : COUNT_POSITIVE_MODIFIERS((unit), (applies)); break;      \
            case ABILITY_EFFECT_CURE_ALL: COUNT_ALL_CURES((unit), (applies)); break;               \
            case ABILITY_EFFECT_CURSE:                                                             \
                if ((unit)->grimReaper == 0)                                                       \
                    (applies) = 1;                                                                 \
                break;                                                                             \
            case ABILITY_EFFECT_POISON:                                                            \
                if ((unit)->poison == 0)                                                           \
                    (applies) = 1;                                                                 \
                break;                                                                             \
            case ABILITY_EFFECT_VENOM:                                                             \
                if ((unit)->poison <= POISON_NORMAL)                                               \
                    (applies) = 1;                                                                 \
                break;                                                                             \
            case ABILITY_EFFECT_STUN:                                                              \
            case ABILITY_EFFECT_STUN_THREE_ROLLS:                                                  \
                if ((unit)->stun == 0)                                                             \
                    (applies) = 1;                                                                 \
                break;                                                                             \
            case ABILITY_EFFECT_SLEEP:                                                             \
                if ((unit)->sleep == 0)                                                            \
                    (applies) = 1;                                                                 \
                break;                                                                             \
            case ABILITY_EFFECT_HAUNT:                                                             \
                if ((unit)->haunt == 0)                                                            \
                    (applies) = 1;                                                                 \
                break;                                                                             \
            case ABILITY_EFFECT_REVIVE:                                                            \
            case ABILITY_EFFECT_REVIVE_HALF:                                                       \
            case ABILITY_EFFECT_DEW:                                                               \
            case ABILITY_EFFECT_BALM:                                                              \
                if ((unit)->hp == 0)                                                               \
                    (applies) = 100;                                                               \
                break;                                                                             \
            case ABILITY_EFFECT_TOTAL_DEFENSE:                                                     \
            case ABILITY_EFFECT_GUARD_AURA:                                                        \
                if ((unit)->defendLevel <= DEFEND_NORMAL)                                          \
                    (applies) = 1;                                                                 \
                break;                                                                             \
            case ABILITY_EFFECT_NONE:                                                              \
            case ABILITY_EFFECT_RESTORE_HP:                                                        \
            case ABILITY_EFFECT_RESTORE_PP: break;                                                 \
            default                       : (applies) = 1; break;                                                         \
        }                                                                                          \
        if ((unit)->hp == 0 && gmBattleIsReviveEffectStub((action)->effect) == 0)                  \
            (applies) = 0;                                                                         \
        if ((applies) == 0)                                                                        \
        {                                                                                          \
            (kindIndex) = ((action)->flags & ABILITY_FORMULA_MASK) - 1;                            \
            switch (kindIndex)                                                                     \
            {                                                                                      \
                case ABILITY_FORMULA_ATTACK - 1:                                                   \
                case ABILITY_FORMULA_ATTACK_MULTIPLIED - 1:                                        \
                    if ((unit)->hp != 0)                                                           \
                        (applies)++;                                                               \
                    break;                                                                         \
                case ABILITY_FORMULA_DAMAGE - 1:                                                   \
                case ABILITY_FORMULA_ENEMY_DAMAGE - 1:                                             \
                case ABILITY_FORMULA_SUMMON - 1:                                                   \
                    if ((action)->power != 0 && (unit)->hp != 0)                                   \
                        (applies)++;                                                               \
                    break;                                                                         \
                case ABILITY_FORMULA_PP_DAMAGE - 1:                                                \
                    if ((unit)->pp != 0)                                                           \
                        (applies)++;                                                               \
                    break;                                                                         \
                case ABILITY_FORMULA_HEAL_HP - 1:                                                  \
                    if ((unit)->hp != 0 && (unit)->hp < (unit)->hpMax)                             \
                        (applies)++;                                                               \
                    break;                                                                         \
                case ABILITY_FORMULA_HEAL_PP - 1:                                                  \
                    if ((unit)->pp < (unit)->ppMax)                                                \
                        (applies)++;                                                               \
                    break;                                                                         \
                case ABILITY_FORMULA_EFFECT - 1:                                                   \
                case ABILITY_FORMULA_NO_POWER - 1:                                                 \
                    if ((action)->power != 0 && (unit)->hp != 0)                                   \
                        (applies)++;                                                               \
                    break;                                                                         \
                case ABILITY_FORMULA_EFFECT_ONLY - 1: (applies)++; break;                          \
            }                                                                                      \
        }                                                                                          \
    }

// Picks the target of an enemy's ability, or a confused unit's, at random among those it would
// affect. A single-target attack by an enemy with a strategy favours the targets with the most HP
// (TARGET_STRATEGY_MOST_HP), or with the highest maximum HP.
Sint32 btAIChooseTarget(Sint32 userId, ABILITY_DEFINITION *action)
{
    Uint16        orderPositions[6];
    Sint32        unitIds[6];
    Sint32        targetPositions[6];
    BATTLE_STATE *battle;
    UNIT         *unit;
    UNIT         *nextUnit;
    UNIT         *thisUnit;
    Sint32        candidateCount;
    Sint32        targetIndex;
    Sint32        targetCount;
    Sint32        innerIndex;
    Sint32        selected;
    Sint32        unitId;
    Sint32        value;
    Sint32        nextValue;
    Sint32        swap;
    Sint32        ownSide;
    Sint32        kindIndex;
    Sint32        applies;
    Uint32        roll;
    Sint16       *slot;

    candidateCount = 0;
    battle         = RamHeapSlots->battleState;
    targetCount    = 0;

    // The candidates: every unit on the side the ability may target.
    if (action->targetMode != ABILITY_TARGET_ONE)
    {
        ownSide = 0;
        if (action->targetMode == ABILITY_TARGET_ALLIES
            || action->targetMode == ABILITY_TARGET_SELF)
            ownSide = 1;

        if (((userId < 0 || userId > ALLY_MAX) && ownSide == 0)
            || (userId >= 0 && userId <= ALLY_MAX && ownSide != 0))
        {
            for (targetIndex = 0; battle->partyUnits[targetIndex] != BATTLE_UNIT_LIST_END;
                 targetIndex++)
            {
                slot   = &battle->partyUnits[targetIndex];
                unitId = *slot;
                if (unitId != BATTLE_UNIT_REMOVED)
                {
                    if (action->targetMode != ABILITY_TARGET_SELF || unitId == userId)
                    {
                        unitIds[candidateCount]         = unitId;
                        orderPositions[candidateCount]  = PLACE_PARTY;
                        orderPositions[candidateCount] |= targetIndex;
                        candidateCount++;
                    }
                }
            }
        }
        else
        {
            for (targetIndex = 0; battle->enemyIds[targetIndex] != BATTLE_UNIT_LIST_END;
                 targetIndex++)
            {
                unitId = battle->enemyIds[targetIndex];
                if (unitId != BATTLE_UNIT_REMOVED)
                {
                    if (action->targetMode != ABILITY_TARGET_SELF || unitId == userId)
                    {
                        unitIds[candidateCount]         = unitId;
                        orderPositions[candidateCount]  = PLACE_ENEMY;
                        orderPositions[candidateCount] |= targetIndex;
                        candidateCount++;
                    }
                }
            }
        }
    }

    if (candidateCount == 0)
        return TARGET_PICK_SIDE_EMPTY;

    // Keep the candidates the ability would affect, in place.
    for (targetIndex = 0; targetIndex < candidateCount; targetIndex++)
    {
        unit = gmUnitGet(unitIds[targetIndex]);
        CHECK_EFFECT_TARGET(unit, action, applies, kindIndex);
        if (applies != 0)
        {
            unitIds[targetCount]         = unitIds[targetIndex];
            targetPositions[targetCount] = orderPositions[targetIndex];
            targetCount++;
        }
    }

    if (targetCount == 0)
        return TARGET_PICK_NONE;

    if (action->targetMode == ABILITY_TARGET_FOES && action->range == 1
        && gmEnemyGetDefinitionStub(gmUnitGet(userId)->enemyId)->targetStrategy
               != TARGET_STRATEGY_RANDOM
        && (Uint32)((action->flags & ABILITY_FORMULA_MASK) - ABILITY_FORMULA_ATTACK)
               <= ABILITY_FORMULA_DAMAGE - ABILITY_FORMULA_ATTACK)
    {
        // Sort the targets by HP, the most first. BUG: each pass starts one place later, so HP 1, 2
        // and 3 end as 2, 3 and 1.
        selected = -1;
        for (targetIndex = 0; targetIndex < targetCount; targetIndex++)
        {
            for (innerIndex = targetIndex; innerIndex < targetCount - 1; innerIndex++)
            {
                thisUnit = gmUnitGet(unitIds[innerIndex]);
                nextUnit = gmUnitGet(unitIds[innerIndex + 1]);
                if (gmEnemyGetDefinitionStub(gmUnitGet(userId)->enemyId)->targetStrategy
                    == TARGET_STRATEGY_MOST_HP)
                {
                    value     = thisUnit->hp;
                    nextValue = nextUnit->hp;
                }
                else
                {
                    value     = thisUnit->hpMax;
                    nextValue = nextUnit->hpMax;
                }
                if (value < nextValue)
                {
                    swap                            = unitIds[innerIndex];
                    unitIds[innerIndex]             = unitIds[innerIndex + 1];
                    unitIds[innerIndex + 1]         = swap;
                    swap                            = targetPositions[innerIndex];
                    targetPositions[innerIndex]     = targetPositions[innerIndex + 1];
                    targetPositions[innerIndex + 1] = swap;
                }
            }
        }

        // Weighted toward the front: of a roll's outcomes the first target takes 6, the second 5,
        // the third 4 and the fourth 3; five or more fall through to an even roll.
        switch (targetCount)
        {
            case 1: selected = 0; break;
            case 2:
                roll     = syRandomBelow(6 + 5);
                selected = 0;
                if (roll >= 6)
                    selected = 1;
                break;
            case 3:
                selected = syRandomBelow(6 + 5 + 4);
                if (selected < 6)
                    selected = 0;
                else if (selected < 6 + 5)
                    selected = 1;
                else
                    selected = 2;
                break;
            case 4:
                selected = syRandomBelow(6 + 5 + 4 + 3);
                if (selected < 6)
                    selected = 0;
                else if (selected < 6 + 5)
                    selected = 1;
                else if (selected < 6 + 5 + 4)
                    selected = 2;
                else
                    selected = 3;
                break;
        }

        if (selected >= 0)
            return targetPositions[selected];
    }
    return targetPositions[syRandomBelow(targetCount)];
}
