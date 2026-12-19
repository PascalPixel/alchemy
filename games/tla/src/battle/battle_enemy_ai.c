#include "battle_internal.h"
#include "ability_ids.h"
#include "enemy_ids.h"
#include "battle/battle_sprites.h"
#include "game/character.h"
#include "game/stubs.h"

// An ENEMY_DEFINITION as btAIChooseAction reads its abilities: through a
// pointer two bytes past its start.
typedef struct AI_ENEMY_REST
{
    Uint8  unused[44];   // the rest of the definition before its abilities
    Uint16 abilities[8]; // ENEMY_DEFINITION.abilities
} AI_ENEMY_REST;

// The battle's state, as the forms of Poseidon and the Doom Dragon read it
// before btAIChooseAction sets its own battle further on.
#define AI_BATTLE             ((BATTLE_STATE *)RamHeapSlots->battleState)

// The Doom Dragon's poses for its later actions in a turn, beside POSE_CAST, a
// head thrust forward: one head lunging low, and one reared high
// (battle_doom_dragon_a.png's pictures 6 and 8, and 14 and 16).
#define DOOM_DRAGON_POSE_LOW  6
#define DOOM_DRAGON_POSE_HIGH 7

// The choices an enemy may fail to carry out before it defends instead.
#define AI_MAX_FAILED_CHOICES 16

// Chooses an enemy's action: one of the eight in its definition, picked by its
// action strategy, with an item instead where its item mask says so, and a
// target worth the ability. Called with retry 0 for each enemy as the turn is
// built and with retry 1 when it acts (btStagingDispatchAction).
Sint32 btAIChooseAction(BATTLE_ACTION_RECORD *request, Sint32 retry)
{
    UNIT                    *unit;
    Uint32                   selection;
    BATTLE_AI_STATE         *selectionMemory;
    const ENEMY_DEFINITION  *enemy;
    Bool                     itemsAllowed;
    Sint32                   failedChoices;
    Bool                     needsChoice;
    const AI_ENEMY_REST     *halfwords;
    const Sint8             *actionStrategy;
    const Uint8             *itemActionMask;
    Sint16                   command;
    Sint32                   allyTarget;
    Sint32                   opponentTarget;
    Bool                     allyIsParty;
    Bool                     opponentIsParty;
    BATTLE_STATE            *battle;
    ITEM_DEFINITION         *item;
    Sint32                   useItem;
    Sint8                    strategyKind;
    ABILITY_DEFINITION      *ability;
    Sint32                   abilityId;
    Uint8                    counts[4];
    Uint8                    summons[36];
    Sint32                   summonIndex;
    Sint32                   element;
    const SUMMON_DEFINITION *summon;

    // Picks a place in the action list from a 0-255 roll and eight weights: the
    // first place whose running total passes the roll, else place 0.
    Sint32                   btEnemySelectWeightedAction(Uint8 *weights)
    {
        Sint32 roll;
        Sint32 total;
        Sint32 selectedAction;
        Sint32 actionIndex;

        roll           = gmBattleRandomStub() & 0xff;
        total          = weights[0];
        selectedAction = 0;
        actionIndex    = 0;
        if (roll >= total)
        {
            while (++actionIndex <= 7)
            {
                total += weights[actionIndex];
                if (roll < total)
                {
                    selectedAction = actionIndex;
                    break;
                }
            }
        }
        return selectedAction;
    }

    unit          = gmUnitGet(request->unitId);
    itemsAllowed  = TRUE;
    failedChoices = 0;
    needsChoice   = TRUE;
    selection     = -1U;
    if (unit->classId != CLASS_NONE)
        return -1;

    selectionMemory = &unit->aiState;
    enemy           = gmEnemyGetDefinitionStub(unit->enemyId);
    if (unit->enemyId == ENEMY_POSEIDON)
    {
        selectionMemory = &AI_BATTLE->aiStates[request->turnAction];
        if (request->turnAction == 1)
            enemy = gmEnemyGetDefinitionStub(ENEMY_POSEIDON_SECOND_ACTION);
    }
    else if (unit->enemyId == ENEMY_DOOM_DRAGON_A)
    {
        // Each later action of the turn strikes with another pose of its heads.
        selectionMemory = &AI_BATTLE->aiStates[request->turnAction];
        switch (request->turnAction)
        {
            case 1:
                AI_BATTLE->actingAnimation = DOOM_DRAGON_POSE_LOW;
                enemy = gmEnemyGetDefinitionStub(ENEMY_DOOM_DRAGON_C);
                break;
            case 2:
                AI_BATTLE->actingAnimation = POSE_CAST;
                enemy = gmEnemyGetDefinitionStub(ENEMY_DOOM_DRAGON_B);
                break;
            case 3:
                AI_BATTLE->actingAnimation = DOOM_DRAGON_POSE_HIGH;
                enemy = gmEnemyGetDefinitionStub(ENEMY_DOOM_DRAGON_D);
                break;
        }
    }
    else if (unit->enemyId == ENEMY_DOOM_DRAGON_E)
    {
        selectionMemory = &AI_BATTLE->aiStates[request->turnAction];
        switch (request->turnAction)
        {
            case 1:
                AI_BATTLE->actingAnimation = DOOM_DRAGON_POSE_LOW;
                enemy = gmEnemyGetDefinitionStub(ENEMY_DOOM_DRAGON_G);
                break;
            case 2:
                AI_BATTLE->actingAnimation = POSE_CAST;
                enemy = gmEnemyGetDefinitionStub(ENEMY_DOOM_DRAGON_F);
                break;
        }
    }
    else if (unit->enemyId == ENEMY_DOOM_DRAGON_H)
    {
        selectionMemory = &AI_BATTLE->aiStates[request->turnAction];
        if (request->turnAction == 1)
        {
            AI_BATTLE->actingAnimation = POSE_CAST;
            enemy = gmEnemyGetDefinitionStub(ENEMY_DOOM_DRAGON_I);
        }
    }
    else if (unit->enemyId == ENEMY_DULLAHAN)
    {
        if (selectionMemory->initialized == 0)
            selectionMemory->form = slRandomBelow(3);
        enemy = gmEnemyGetDefinitionStub(
            BattleAIDullahanForms[selectionMemory->form]);
    }

    if (retry != 0 && request->command != COMMAND_ABILITY)
    {
        switch (enemy->actionStrategy)
        {
            case ACTION_STRATEGY_RANDOM_START:
            case ACTION_STRATEGY_IN_ORDER:
                selectionMemory->selection = selectionMemory->selection + 1;
                break;
        }
        goto done;
    }

    actionStrategy = &enemy->actionStrategy;
    itemActionMask = &enemy->itemActions;
    halfwords      = (const AI_ENEMY_REST *)((const Uint8 *)enemy + 2);

select_again:
    strategyKind = *actionStrategy;
    switch (strategyKind)
    {
        case ACTION_STRATEGY_EVEN:
            selection = btEnemySelectWeightedAction(
                BattleAIActionWeights[ACTION_STRATEGY_EVEN]);
            break;
        case ACTION_STRATEGY_FALLING:
            selection = btEnemySelectWeightedAction(
                BattleAIActionWeights[ACTION_STRATEGY_FALLING]);
            break;
        case ACTION_STRATEGY_FIRST_FAVOURED:
            selection = btEnemySelectWeightedAction(
                BattleAIActionWeights[ACTION_STRATEGY_FIRST_FAVOURED]);
            break;
        case ACTION_STRATEGY_RANDOM_START:
            if (selectionMemory->initialized == 0)
            {
                selectionMemory->selection   = gmBattleRandomStub();
                selectionMemory->initialized = 1;
            }
            // fall through
        case ACTION_STRATEGY_IN_ORDER:
            selection = selectionMemory->selection;
            if (retry != 0)
                selectionMemory->selection = selection + 1;
            break;
        case ACTION_STRATEGY_NEXT_PICK: selection++; break;
        case ACTION_STRATEGY_SAME     : break;
    }

    useItem           = (*itemActionMask >> selection) & 1;
    useItem          &= itemsAllowed;
    abilityId         = halfwords->abilities[selection];
    request->command  = COMMAND_ABILITY;
    if (useItem != 0 && retry != 0)
    {
        if (!(INVENTORY_ITEM_ID_MASK & unit->inventory[0]))
        {
            useItem = 0;
            if (enemy->targetStrategy == TARGET_STRATEGY_MOST_HP)
            {
                request->command = COMMAND_ITEM;
                {
                    Sint32 cantUse = ABILITY_CANT_USE;

                    request->param = cantUse;
                }
                goto done;
            }
        }
        if (useItem != 0)
        {
            item = gmItemGetDefinitionStub(unit->inventory[0]);
            if (item->useType != ITEM_USE_CONSUMED)
            {
                useItem = 0;
            }
            else
            {
                gmAbilityGetDefinitionStub(item->abilityId);
                abilityId        = item->abilityId;
                request->command = COMMAND_ITEM;
                request->param   = 0;
            }
        }
        if (useItem == 0)
            itemsAllowed = FALSE;
    }

    if (needsChoice != 0)
    {
        ability = gmAbilityGetDefinitionStub(abilityId);
        switch (ability->effect)
        {
            case ABILITY_EFFECT_DEFEND:
                request->command = COMMAND_DEFEND;
                request->target  = btFindUnitPlace(request->unitId);
                break;
            case ABILITY_EFFECT_TOTAL_DEFENSE:
                request->command = COMMAND_TOTAL_DEFENSE;
                request->target  = btFindUnitPlace(request->unitId);
                break;
            case ABILITY_EFFECT_FLEE:
                request->command = COMMAND_FLEE;
                request->target  = btFindUnitPlace(request->unitId);
                break;
            case ABILITY_EFFECT_COUNTER:
            case ABILITY_EFFECT_GUARD_AURA:
                if (retry == 0)
                    request->priority += PRIORITY_FIRST_IN_TURN;
                break;
        }

        if (retry == 0)
        {
            switch (request->command)
            {
                case COMMAND_DEFEND:
                case COMMAND_TOTAL_DEFENSE: break;
                default                   : goto done;
            }
        }

        if (request->command != COMMAND_ITEM
            && btAbilityIsPsynergy(abilityId) != 0)
        {
            request->command = COMMAND_PSYNERGY;
            request->param   = abilityId;
            if (ability->ppCost > unit->pp
                && enemy->targetStrategy != TARGET_STRATEGY_MOST_HP)
                goto next_candidate;
            if (unit->psySeal != 0
                && enemy->targetStrategy == TARGET_STRATEGY_RANDOM)
                goto next_candidate;
        }
        command = request->command;
        if (command == COMMAND_FLEE && (Uint8)unit->challenge != 0)
            goto next_candidate;
        if (retry != 0
            && (command == COMMAND_DEFEND || command == COMMAND_TOTAL_DEFENSE))
            goto next_candidate;

        if (command == COMMAND_ABILITY)
        {
            request->param = abilityId;
            if (abilityId == ABILITY_ATTACK)
                request->command = COMMAND_ATTACK;
            if (abilityId == ABILITY_CRUCIBLE)
            {
                request->command = COMMAND_SUMMON;
                btDjinnCountStandby(0, counts);
                summonIndex = gmSummonListLearnedStub(summons);
                for (summonIndex--; summonIndex >= 0; summonIndex--)
                {
                    summon =
                        gmSummonDefinitionGetNearStub(summons[summonIndex]);
                    for (element = 0;
                         element <= ELEMENT_JUPITER
                         && summon->djinnRequired[element] <= counts[element];
                         element++)
                        ;
                    if (element == ELEMENT_COUNT)
                        break;
                }
                if (summonIndex < 0)
                    goto next_candidate;
                request->param = summons[summonIndex];
                abilityId = gmSummonDefinitionGetNearStub(summons[summonIndex])
                                ->abilityId;
                ability = gmAbilityGetDefinitionStub(abilityId);
            }
        }

        request->range = ability->range;
        switch (ability->targetMode)
        {
            case ABILITY_TARGET_ALLIES:
            case ABILITY_TARGET_SELF:
                if (abilityId == ABILITY_GUARD_AURA
                    || abilityId == ABILITY_EARNEST_PLY)
                    allyTarget = btAIChooseTarget(FIRST_ENEMY_UNIT, ability);
                else
                    allyTarget = btAIChooseTarget(request->unitId, ability);
                if (allyTarget == TARGET_PICK_SIDE_EMPTY)
                {
                    allyIsParty = FALSE;
                    if ((Uint16)request->unitId <= ALLY_MAX)
                        allyIsParty = TRUE;
                    allyTarget = btAIChooseRandomTarget(allyIsParty);
                }
                if (allyTarget != TARGET_PICK_NONE)
                {
                    request->target = allyTarget;
                    needsChoice     = FALSE;
                }
                break;
            case ABILITY_TARGET_FOES:
                opponentTarget = btAIChooseTarget(request->unitId, ability);
                if (opponentTarget == TARGET_PICK_SIDE_EMPTY)
                {
                    opponentIsParty = FALSE;
                    if ((Uint16)request->unitId <= ALLY_MAX)
                        opponentIsParty = TRUE;
                    opponentTarget = btAIChooseRandomTarget(opponentIsParty);
                }
                if (opponentTarget != TARGET_PICK_NONE)
                {
                    request->target = opponentTarget;
                    needsChoice     = FALSE;
                }
                break;
            case ABILITY_TARGET_UNUSED:
                request->target = btFindUnitPlace(request->unitId);
                break;
            default:
                if (ability->effect == ABILITY_EFFECT_CALL_REINFORCEMENT
                    && !btEnemyHasSpriteRoom(unit->enemyId
                                                     == ENEMY_STAR_MAGICIAN
                                                 ? ENEMY_REFRESH_BALL
                                                 : ENEMY_SEA_FIGHTER))
                    break;
                battle = (BATTLE_STATE *)RamHeapSlots->battleState;
                if (ability->effect == ABILITY_EFFECT_CALL_QUEUED)
                {
                    if (battle->spoils.queueCount == 0)
                        break;
                    if (!btEnemyHasSpriteRoom(
                            battle->spoils
                                .queuedSummons[battle->spoils.queueHead]))
                        break;
                }
                request->target = btFindUnitPlace(request->unitId);
                needsChoice     = FALSE;
                break;
        }
    }
    if (retry == 0)
        needsChoice = FALSE;
next_candidate:
    if (needsChoice != 0 && failedChoices > AI_MAX_FAILED_CHOICES)
    {
        request->command = COMMAND_DEFEND;
        needsChoice      = FALSE;
    }
    failedChoices++;
    if (needsChoice != 0)
        goto select_again;
done:
    if (unit->enemyId == ENEMY_DULLAHAN && retry == 1
        && selectionMemory->selection == 0)
        selectionMemory->form = (selectionMemory->form + 1) % 3;
    return 0;
}
