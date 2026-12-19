// A turn's actions: the party's commands, the enemies' or the link opponent's,
// and their action order.

#include "battle_internal.h"
#include "macros.h"
#include "battle/battle_camera.h"
#include "battle/battle_random.h"
#include "battle/first_strike.h"
#include "battle/staging.h"
#include "game/game.h"
#include "game/main_routine_state.h"
#include "game/stubs.h"
#include "window/stubs.h"
#include "window/window.h"

// The packet the two consoles exchange each turn of a link battle: how many
// actions follow, a random check, and the random seed both sides then use.
typedef struct BATTLE_LINK_HEADER
{
    Sint32 count;
    Sint32 check;
    Sint32 seed;
    Uint8  unused[28]; // no code names it
} BATTLE_LINK_HEADER;

// BATTLE_ACTION_RECORD.target of a held unit's lost action (COMMAND_NONE, from
// btBuildEnemyActions): as a place code, place 0 of the other side, the party's
// for an enemy and the enemies' for a party member.
#define TARGET_NONE_ENEMY PLACE_PARTY

// The odds of fleeing in hundredths of a percent, against a roll below
// FLEE_ROLL_RANGE: FLEE_BASE_CHANCE, FLEE_CHANCE_PER_FAILURE more for each
// failed attempt, and FLEE_CHANCE_PER_LEVEL for each level of the party's
// average above the enemies'.
typedef enum FLEE_CHANCE
{
    FLEE_ROLL_RANGE         = 10000,
    FLEE_BASE_CHANCE        = 5000,
    FLEE_CHANCE_PER_FAILURE = 2000,
    FLEE_CHANCE_PER_LEVEL   = 500
} FLEE_CHANCE;

// The random swaps that shuffle the enemies' order each turn.
#define TURN_ORDER_SWAPS 32

// An empty action's priority, below every other as the sort reads it (Sint16).
#define PRIORITY_LOWEST  32768

// Sets the camera up for the fixed view the battle shows while commands are
// chosen, raised by verticalOffset pixels.
void btCameraSetCommandView(Sint32 verticalOffset)
{
    BATTLE_CAMERA           *camera = RamHeapSlots->cameraState;
    BATTLE_BACKGROUND_STATE *view   = RamHeapSlots->battleBg;
    POINT                    eyeOffset;
    Uint32                   result;

    // The focus 5 pixels up, a quarter turn of yaw, a slight downward pitch,
    // 750 pixels away.
    camera->focus[1]  = toFIXED(5);
    camera->focus[0]  = 0;
    camera->focus[2]  = 0;
    view->targetYaw   = DEGtoANG(90);
    camera->yaw       = DEGtoANG(90);
    camera->pitch     = TRIG_TURN - TRIG_TURN * 3 / 64;
    camera->followPos = 0;
    camera->distance  = toFIXED(750);
    camera->followEye = 0;

    slInitMatrix();
    slMatrixTranslateVector(&camera->focus[0]);
    slRotY(camera->yaw);
    slRotX(camera->pitch);

    SET_VECTOR(eyeOffset, 0, 0, camera->distance);
    slCalcPoint(eyeOffset, (Sint32 *)camera);

    // The near plane at four thirds of 969 pixels, the far plane at twice that.
    result = slDivFX(toFIXED(969), toFIXED(3) / 4);
    slSetScreenDist(0, result, toFIXED(1938));

    // The background at twice its size about the screen's middle, 8 pixels
    // down. While the view is busy, btCameraSetRange leaves BG1's scroll alone.
    ProjectionWork.centerY = verticalOffset + BATTLE_PROJECTION_CENTER_Y;
    view->busy             = 1;
    btCameraSetRange(
        toFIXED(120), toFIXED(118 - verticalOffset), 0, 8 << 8, toFIXED(2));
    view->keepRange = 1;
    view->busy      = 0;
}

// Ends every unit's guard (Defend and the like) and recalculates its stats.
void btUnitResetGuardLevels(void)
{
    Uint16 unitIds[UNIT_MAX];
    Sint32 count;
    Sint32 unitIndex;

    count = btUnitListIds(BATTLE_SIDE_MASK_BOTH, unitIds);
    for (unitIndex = 0; unitIndex < count; unitIndex++)
    {
        UNIT *unit;

        unit              = gmUnitGet(unitIds[unitIndex]);
        unit->defendLevel = 0;
        gmUnitCalculateStub(unitIds[unitIndex]);
    }
}

// Rolls whether the party gets away: 50 percent, 20 more for each failed
// attempt, and 5 for each level the party's average is above the enemies'. A
// party that struck first always gets away, and none ever leaves a battle that
// cannot be fled. Returns 1 when the party gets away.
Sint32 btFleeCheckSuccess(void)
{
    Bool          escaped;
    Sint16        livingUnits[UNIT_MAX];
    Sint32        livingCount;
    Sint32        levelTotal;
    Sint32        unitIndex;
    Sint32        chance;
    BATTLE_STATE *battle;

    escaped = FALSE;
    battle  = RamHeapSlots->battleState;
    if (battle->firstStrike == FIRST_STRIKE_PARTY)
    {
        escaped = TRUE;
    }
    else
    {
        levelTotal = 0;
        chance =
            FLEE_BASE_CHANCE + (battle->fleeFailures * FLEE_CHANCE_PER_FAILURE);
        livingCount = btUnitListLiving(BATTLE_SIDE_MASK_PARTY, livingUnits);
        for (unitIndex = 0; unitIndex < livingCount; unitIndex++)
        {
            levelTotal += gmUnitGet((Sint32)livingUnits[unitIndex])->level;
        }
        chance      += levelTotal * FLEE_CHANCE_PER_LEVEL / livingCount;
        livingCount  = btUnitListLiving(BATTLE_SIDE_MASK_ENEMIES, livingUnits);
        levelTotal   = 0;
        for (unitIndex = 0; unitIndex < livingCount; unitIndex++)
        {
            levelTotal += gmUnitGet((Sint32)livingUnits[unitIndex])->level;
        }
        chance -= levelTotal * FLEE_CHANCE_PER_LEVEL / livingCount;
        if ((chance > 0)
            && ((Uint32)((Uint32)(FLEE_ROLL_RANGE * slRandom()) >> 16)
                < (Uint32)chance))
        {
            escaped = TRUE;
        }
        battle->fleeFailures++;
    }
    if (MainRoutineStateWork.battleType == BATTLE_TYPE_NO_ESCAPE)
    {
        escaped = FALSE;
    }
    return escaped;
}

// The list mnBattleCollectPartyCommands fills with the unit id of each action
// the party is still to choose (mnBattlePartySplitChoosers): eight halfwords,
// and a byte over.
#define CHOOSER_LIST_BYTES (8 * sizeof(Uint16) + 1)

// Builds the party's commands for the turn into entries and returns how many
// there are, or -1 when none could be chosen.
Sint32 btBuildUnitActions(BATTLE_ACTION_RECORD *entries)
{
    void  *buf    = slHeapAllocateEWRAM(CHOOSER_LIST_BYTES);
    Sint32 count  = mnBattleCollectPartyCommandsStub(entries, buf, 0);
    Sint32 result = -1;

    if (count >= 0)
        result = count;
    slHeapRelease(buf);
    return result;
}

// The enemies' actions for the turn, in a shuffled order; none act when the
// party struck first. Returns how many there are.
Sint32 btBuildEnemyActions(BATTLE_ACTION_RECORD *entries)
{
    Uint16        unitIds[UNIT_MAX];
    Sint32        entryCount = 0;
    BATTLE_STATE *battle     = RamHeapSlots->battleState;
    Sint32        unitCount;
    Sint32        i;

    if (battle->firstStrike == FIRST_STRIKE_PARTY)
        return 0;

    unitCount = btUnitListLiving(BATTLE_SIDE_MASK_ENEMIES, unitIds);
    if (unitCount == 0)
        return 0;

    for (i = 0; i < TURN_ORDER_SWAPS; i++)
    {
        Uint32 first    = (unitCount * slRandom()) >> 16;
        Uint32 second   = (unitCount * slRandom()) >> 16;
        Sint32 swap     = unitIds[first];
        unitIds[first]  = unitIds[second];
        unitIds[second] = swap;
    }

    // Striking first, only two to five of the enemies act, each once.
    if (battle->firstStrike == FIRST_STRIKE_ENEMIES)
    {
        Sint32 limit = (slRandomBelow(5)) + 1;

        if (limit <= 1)
            limit = 2;
        if (limit < unitCount)
            unitCount = limit;
    }

    for (i = 0; i < unitCount; i++)
    {
        Sint32 unitId = unitIds[i];
        UNIT  *unit   = gmUnitGet(unitId);
        Sint32 copyIndex;

        // A unit that acts more than once a turn takes its later actions at a
        // share of its Agility.
        for (copyIndex = 0; copyIndex < unit->actionsPerTurn; copyIndex++)
        {
            BATTLE_ACTION_RECORD *entry = &entries[entryCount];
            Sint32                agility;

            entry->unitId     = unitId;
            agility           = unit->agility;
            entry->priority   = agility;
            entry->turnAction = copyIndex;
            if (unit->actionsPerTurn == 4)
            {
                if (copyIndex == 0)
                    ;
                else if (copyIndex == 1)
                    entry->priority = (Sint16)agility * 5 / 6;
                else if (copyIndex == 2)
                    entry->priority = (Sint16)agility * 4 / 6;
                else
                    entry->priority = (Sint16)agility / 2;
            }
            else if (unit->actionsPerTurn == 3)
            {
                if (copyIndex == 0)
                    ;
                else if (copyIndex == 1)
                    entry->priority = (Sint16)agility * 3 / 4;
                else
                    entry->priority = (Sint16)agility / 2;
            }
            else if (copyIndex != 0)
            {
                entry->priority = (Sint16)agility / 2;
            }

            if (unit->sleep != 0 || unit->stun != 0)
            {
                entry->command = COMMAND_NONE;
                entry->param   = 0;
                entry->target  = TARGET_NONE_ENEMY;
            }
            else
            {
                btAIChooseAction(entry, 0);
            }

            entryCount++;

            if (battle->firstStrike == FIRST_STRIKE_ENEMIES)
                break;
        }
    }

    return entryCount;
}

// Swaps two actions of the turn's order.
static inline void btActionSwap(BATTLE_ACTION_RECORD *a,
                                BATTLE_ACTION_RECORD *b)
{
    BATTLE_ACTION_RECORD temporary;

    slWordsCopyEntry(&temporary, a, sizeof(BATTLE_ACTION_RECORD));
    slWordsCopyEntry(a, b, sizeof(BATTLE_ACTION_RECORD));
    slWordsCopyEntry(b, &temporary, sizeof(BATTLE_ACTION_RECORD));
}

// Sorts the actions by descending priority, after putting the Djinn that
// shield, guard or defend ahead of the rest.
void btActionOrderSort(BATTLE_ACTION_RECORD *entries, Sint32 count)
{
    Sint32 i;
    Sint32 j;
    Sint32 swapped;

    for (i = 0; i < count; i++)
    {
        BATTLE_ACTION_RECORD *entry = &entries[i];

        if (entry->command == COMMAND_DJINN)
        {
            ABILITY_DEFINITION *action;

            // DEAD: gmUnitGet's result is not used; the ROM keeps the call.
            gmUnitGet(entry->unitId);
            action = gmAbilityGetDefinitionStub(
                gmDjinnGetAbilityIdStub(DJINN_COMMAND_ELEMENT(entry->param),
                                        DJINN_COMMAND_INDEX(entry->param)));
            // These Djinn act ahead of the turn order.
            if (action->effect == ABILITY_EFFECT_SHIELD
                || action->effect == ABILITY_EFFECT_BREATH
                || action->effect == ABILITY_EFFECT_VANISH
                || action->effect == ABILITY_EFFECT_COUNTER
                || action->effect == ABILITY_EFFECT_DEFEND
                || action->effect == ABILITY_EFFECT_TOTAL_DEFENSE
                || action->effect == ABILITY_EFFECT_GUARD_AURA
                || action->effect == ABILITY_EFFECT_GROUND)
            {
                Uint32 priority = entry->priority;

                entry->priority = priority + PRIORITY_FIRST_IN_TURN;
            }
        }
    }

    do
    {
        swapped = 0;
        for (j = count - 1; j > 0; j--)
        {
            if ((Sint16)entries[j].priority > (Sint16)entries[j - 1].priority)
            {
                btActionSwap(&entries[j], &entries[j - 1]);
                swapped++;
            }
        }
    } while (swapped != 0);
}

// The link sends in packets of 20 bytes (the header is one), and a transfer may
// take 300 ticks.
#define LINK_PACKET_BYTES     20
#define LINK_TRANSFER_TIMEOUT 300
// The bytes of count actions (16 each, a BATTLE_ACTION_RECORD), in whole
// packets.
#define LINK_ACTIONS_BYTES(count)                                              \
    ((Uint32)((count) * 16 + LINK_PACKET_BYTES - 1) / LINK_PACKET_BYTES        \
     * LINK_PACKET_BYTES)

// Link battle: exchanges the turn's actions with the other console and appends
// the opponent's, their units and targets seen from this side. Returns how many
// were received, or -1 when the exchange fails.
Sint32 btAppendLinkedActions(BATTLE_ACTION_RECORD *actions, Sint32 count)
{
    BATTLE_STATE       *battle         = RamHeapSlots->battleState;
    Sint32              result         = 0;
    Sint32              allocationSize = LINK_ACTIONS_BYTES(count);
    BATTLE_LINK_HEADER *state = slHeapAllocateEWRAM(sizeof(BATTLE_LINK_HEADER));
    Sint32              index;

    Sint32              btLinkBattleSendActions(void)
    {
        Sint32 timeout;
        Sint32 disconnected;
        Sint32 status = slSerialStartSend(state, LINK_PACKET_BYTES);

        disconnected  = 0;
        timeout       = LINK_TRANSFER_TIMEOUT;
        if (status == -1)
            return status;
        while (slSerialGetActiveTransfers())
        {
            slSynch(1);
            if (--timeout < 0)
                return -1;
            if ((LinkStatusWork & LINK_BOTH_CONNECTED) != LINK_BOTH_CONNECTED)
            {
                if (++disconnected > LINK_MAX_MISSED_TICKS)
                    return -1;
            }
            else
            {
                disconnected = 0;
            }
        }
        if (allocationSize)
        {
            status = slSerialStartSend(actions, allocationSize);
            if (status == -1)
                return status;
            while (slSerialGetActiveTransfers())
            {
                slSynch(1);
                if (--timeout < 0)
                    return -1;
                if ((LinkStatusWork & LINK_BOTH_CONNECTED)
                    != LINK_BOTH_CONNECTED)
                {
                    if (++disconnected > LINK_MAX_MISSED_TICKS)
                        return -1;
                }
                else
                {
                    disconnected = 0;
                }
            }
        }
        return 0;
    }

    Sint32 btLinkBattleReceiveActions(void)
    {
        Sint32 timeout;
        Sint32 disconnected;
        Sint32 status = slSerialStartReceive(state);

        disconnected  = 0;
        timeout       = LINK_TRANSFER_TIMEOUT;
        if (status == -1)
            return status;
        while (slSerialGetActiveTransfers())
        {
            if (SerialReceivedSize > LINK_PACKET_BYTES)
                return -1;
            slSynch(1);
            if (--timeout < 0)
                return -1;
            if ((LinkStatusWork & LINK_BOTH_CONNECTED) != LINK_BOTH_CONNECTED)
            {
                if (++disconnected > LINK_MAX_MISSED_TICKS)
                    return -1;
            }
            else
            {
                disconnected = 0;
            }
        }
        if (SerialReceivedSize != LINK_PACKET_BYTES)
            return -1;
        result = state->count;
        if (state->count)
        {
            status = slSerialStartReceive(actions + count);
            if (status == -1)
                return status;
            while (slSerialGetActiveTransfers())
            {
                if (SerialReceivedSize > LINK_ACTIONS_BYTES(result))
                    return -1;
                slSynch(1);
                if (--timeout < 0)
                    return -1;
                if ((LinkStatusWork & LINK_BOTH_CONNECTED)
                    != LINK_BOTH_CONNECTED)
                {
                    if (++disconnected > LINK_MAX_MISSED_TICKS)
                        return -1;
                }
                else
                {
                    disconnected = 0;
                }
            }
            if (SerialReceivedSize != LINK_ACTIONS_BYTES(result))
                return -1;
        }
        return 0;
    }

    // Both consoles must sort the two sides' actions alike: priorities are made
    // even on the first console and odd on the second, so that no action of one
    // ties an action of the other.
    for (index = 0; index < count; index++)
    {
        BATTLE_ACTION_RECORD *action = &actions[index];

        action->slot                 = battle->opponentSlots[action->unitId];

        if (battle->linkSide == 0)
        {
            if (action->priority & 1)
                action->priority++;
        }
        else
        {
            action->priority |= 1;
        }
    }

    if (battle->linkPaused == 0)
    {
        if (battle->linkSide == 0)
        {
            Uint32 saved;

            state->count = count;
            state->check = gmBattleRandomStub();
            IRQ_LOCK(saved);
            SET_RANDOM_SEED(state->seed = RandWork);
            IRQ_UNLOCK(saved);
            if (btLinkBattleSendActions() < 0
                || btLinkBattleReceiveActions() < 0)
                goto fail;
            result = state->count;
        }
        else
        {
            if (btLinkBattleReceiveActions() < 0)
                goto fail;
            result       = state->count;
            state->count = count;
            if (btLinkBattleSendActions() < 0)
                goto fail;
            if (gmBattleRandomStub() != state->check)
                goto fail;
            SET_RANDOM_SEED(state->seed);
        }

        for (index = 0; index < result; index++)
        {
            BATTLE_ACTION_RECORD *action = &actions[count + index];

            action->unitId               = action->slot;
            action->target               = action->target ^ PLACE_ENEMY_SIDE;
        }

        slHeapRelease(state);
        return result;
    }

fail:
    slLinkBattleResetTransferState();
    slSerialRemoveIRQHandlers();
    slHeapRelease(state);
    return -1;
}

// Fills BG palettes 14 and 4 with palettes 15 and 5 (the windows' and the basic
// colours) with offset added to each colour channel, held within 0 to
// RGB_LEVEL_MAX.
void btPaletteCopyWithBrightnessOffset(Sint32 offset)
{
    Sint32 bank;
    Sint32 source = WINDOW_PALETTE;
    Sint32 i;

    // Palettes 15 and 5, each into the palette before it, 14 and 4.
    for (bank = 0; bank < 2; bank++)
    {
        for (i = 0; i < PALETTE_COLORS; i++)
        {
            Sint32 index = source * PALETTE_COLORS + i;
            Uint32 color = ((Uint16 *)BG_PLTT)[index];
            Sint32 blue  = RGB_BLUE(color);
            Sint32 green = RGB_GREEN(color);
            Sint32 red   = RGB_RED(color);
            Sint32 adjusted;

            blue  += offset;
            green += offset;
            red   += offset;
            if (blue > RGB_LEVEL_MAX)
                blue = RGB_LEVEL_MAX;
            if (green > RGB_LEVEL_MAX)
                green = RGB_LEVEL_MAX;
            if (red > RGB_LEVEL_MAX)
                red = RGB_LEVEL_MAX;
            if (blue < 0)
                blue = 0;
            if (green < 0)
                green = 0;
            if (red < 0)
                red = 0;
            adjusted                                    = RGB(red, green, blue);
            ((Uint16 *)BG_PLTT)[index - PALETTE_COLORS] = adjusted;
        }
        source = BASIC_COLORS_PALETTE;
    }
}

// Builds this turn's actions and sorts them by descending priority: the allies'
// commands and either the link opponent's or the enemies' actions. Returns the
// action count, or a negative value on cancellation or link failure.
Sint32 btGatherActions(BATTLE_ACTION_RECORD *actions)
{
    UNIT         *unit;
    BATTLE_STATE *battle;
    Uint8        *firstStrike;
    Sint32        count;
    Sint32        received;
    Sint32        i;

    battle = RamHeapSlots->battleState;
    {
        BATTLE_ACTION_RECORD *records = battle->actions;
        Uint32                n;

        for (n = 0; n < BATTLE_ACTION_CAPACITY; n++)
        {
            records[n].unitId   = BATTLE_UNIT_LIST_END;
            records[n].priority = PRIORITY_LOWEST;
        }
    }

    btUnitResetGuardLevels();
    btPaletteCopyWithBrightnessOffset(8);
    slGameFlagSet(FLAG_CHOOSING_COMMANDS);
    firstStrike = &battle->firstStrike;
    btCameraSetCommandView(0);
    mnBattleMessageCloseStub();

    // The party's commands, none when the enemies strike first.
    if (*firstStrike != FIRST_STRIKE_ENEMIES)
    {
        count = btBuildUnitActions(actions);
        if (count < 0)
            goto finish;
        // A failed escape gives enemies the same advantage as striking first.
        if (count != 0 && actions[0].command == COMMAND_FLEE
            && btFleeCheckSuccess() == 0)
            *firstStrike = FIRST_STRIKE_ENEMIES;
    }
    else
    {
        count = 0;
    }

    // The link opponent's actions, or the enemies'.
    if (RamHeapSlots->battleState->isLink != 0)
    {
        received = btAppendLinkedActions(actions, count);
        if (btLinkBattleWaitSync() < 0)
        {
            count = -1;
            goto finish;
        }
        count += received;
        if (received < 0)
        {
            count = -1;
            goto finish;
        }
    }
    else
    {
        count += btBuildEnemyActions(actions + count);
    }

    // Sorted, and every unit that defends this turn guards from its start.
    btActionOrderSort(actions, count);
    if (count > 0)
    {
        BATTLE_ACTION_RECORD *action = actions;

        i                            = count;
        do
        {
            if (action->command == COMMAND_DEFEND
                || action->command == COMMAND_TOTAL_DEFENSE)
            {
                unit              = gmUnitGet(action->unitId);
                unit->defendLevel = action->command == COMMAND_DEFEND
                                      ? DEFEND_NORMAL
                                      : DEFEND_TOTAL;
            }
            action++;
            i--;
        } while (i != 0);
    }

finish:
    slGameFlagClear(FLAG_CHOOSING_COMMANDS);
    btCameraSetDefaultView();
    RamHeapSlots->battleBg->targetYaw = YAW_PARTY_ACTION;
    return count;
}

// Returns the unit id at a list place, PLACE_ENEMY_SIDE set for the enemies'
// list.
Sint32 btGetUnitAtPlace(Sint32 taggedPlace)
{
    BATTLE_STATE *battle = RamHeapSlots->battleState;

    if ((taggedPlace & PLACE_ENEMY_SIDE) != 0)
        return battle->enemyIds[taggedPlace & PLACE_INDEX_MASK];
    return battle->partyUnits[taggedPlace & PLACE_INDEX_MASK];
}

// Returns the list place of a unit, PLACE_PARTY or PLACE_ENEMY with its place,
// or -1 when it is in neither list.
Sint32 btFindUnitPlace(Uint32 unitId)
{
    BATTLE_STATE *battle = RamHeapSlots->battleState;
    Sint32        placeIndex;
    Sint16        listedUnit;

    if (unitId <= ALLY_MAX)
    {
        for (placeIndex = 0;; placeIndex++)
        {
            listedUnit = battle->partyUnits[placeIndex];
            if (listedUnit == BATTLE_UNIT_LIST_END)
                return -1;
            if (listedUnit != BATTLE_UNIT_REMOVED && listedUnit == unitId)
                return placeIndex | PLACE_PARTY;
        }
    }
    for (placeIndex = 0;; placeIndex++)
    {
        listedUnit = battle->enemyIds[placeIndex];
        if (listedUnit == BATTLE_UNIT_LIST_END)
            return -1;
        if (listedUnit != BATTLE_UNIT_REMOVED && listedUnit == unitId)
            return placeIndex | PLACE_ENEMY;
    }
}

// A party member's attack effect, staged by id range (EFFECT_BY_ID_RANGE):
// ATTACK_EFFECT_SLASH for Isaac, Garet, Felix, Jenna and Piers,
// ATTACK_EFFECT_WAVE for Ivan, Mia and Sheba, as their BattleSprites rows give,
// any other none.
Sint32 btUnitGetPartyAttackEffect(Sint32 characterId)
{
    Sint32 effect = 0;

    switch (characterId)
    {
        case ISAAC: effect = EFFECT_BY_ID_RANGE | ATTACK_EFFECT_SLASH; break;
        case GARET: effect = EFFECT_BY_ID_RANGE | ATTACK_EFFECT_SLASH; break;
        case IVAN : effect = EFFECT_BY_ID_RANGE | ATTACK_EFFECT_WAVE; break;
        case MIA  : effect = EFFECT_BY_ID_RANGE | ATTACK_EFFECT_WAVE; break;
        case FELIX:
        case JENNA:
        case PIERS: effect = EFFECT_BY_ID_RANGE | ATTACK_EFFECT_SLASH; break;
        case SHEBA: effect = EFFECT_BY_ID_RANGE | ATTACK_EFFECT_WAVE; break;
    }
    return effect;
}

// Called by btRun at the start of every turn; does nothing.
void btTurnStartNoOperation(void)
{
}
