// A battle from its setup to its end (btRun), the party's reserves stepping in
// for the fallen, the Doom Dragon's change of form, and the lists of the units
// that fight.

#include "battle_internal.h"
#include "enemy_ids.h"
#include "macros.h"
#include "battle/battle_actor.h"
#include "battle/battle_camera.h"
#include "battle/battle_random.h"
#include "battle/first_strike.h"
#include "battle/formations.h"
#include "battle/range_falloff.h"
#include "battle/staging.h"
#include "field/engine_stubs.h"
#include "field/field.h"
#include "field/field_state.h"
#include "field/stubs.h"
#include "game/game.h"
#include "game/main_routine_state.h"
#include "game/stubs.h"
#include "menu/djinn_menu.h"
#include "sound/sound_driver_symbols.h"
#include "sound/stubs.h"
#include "text/msg_ids.h"
#include "window/battle_status.h"
#include "window/stubs.h"
#include "window/window.h"

// The six enemy units, which gmUnitGet reads for unit ids 128 to 133 while the
// battle lasts (heap slot HEAP_SLOT_ENEMY_UNITS).
#define ENEMY_UNITS_SIZE           (ENEMY_BATTLE_SIZE * BATTLE_UNIT_SIZE)

// The camera's zoom, in percent, from the battle's setup until the opening sets
// its own: the curtain's a tick later, or the Doom Dragon's shattering
// opening's, so no tick shows it.
#define BATTLE_ZOOM_BEFORE_OPENING 190

// The camera's yaw as a battle starts, and as each turn's commands are chosen:
// about 56 degrees, a little past YAW_PARTY_ACTION.
#define YAW_TURN_START             (TRIG_TURN * 5 / 32)

// With the front line down and someone living, sends the reserve members in to
// take the fallen ones' places, as many as there are of both.
void btPartySwapInReserves(void)
{
    Uint16        frontLine[6];
    Uint16        reserves[6];
    Sint32        frontLineCount;
    Sint32        reserveCount;
    Sint32        count;
    BATTLE_STATE *battle = RamHeapSlots->battleState;
    Sint32        i;

    if (btUnitListLivingWithReserve(BATTLE_SIDE_MASK_PARTY, 0) == 0)
        return;
    count = frontLineCount = btUnitListIds(BATTLE_SIDE_MASK_PARTY, frontLine);
    reserveCount           = btPartyPrepareReserveOwners(reserves);
    if (count > reserveCount)
        count = reserveCount;
    btHighlightSetModes(frontLine, HIGHLIGHT_FADE_OUT);
    slSynch(32);
    for (i = 0; i < count; i++)
    {
        Sint32         fallenId      = battle->partyUnits[i];
        Sint32         reserveId     = reserves[i];
        BATTLE_OBJECT *fallenSlot    = btObjectGet(fallenId);
        BATTLE_OBJECT *reserveSlot   = btObjectGet(reserveId);
        MOTION_OBJECT *reserveObject = reserveSlot->object;
        MOTION_OBJECT *fallenObject  = fallenSlot->object;

        reserveSlot->anchorX         = fallenSlot->anchorX;
        reserveSlot->anchorZ         = fallenSlot->anchorZ;
        fdActorSetPosAndResetMotionStub((void *)reserveObject,
                                        fallenObject->x,
                                        fallenObject->y,
                                        fallenObject->z);
        MainRoutineStateWork.party[i] = reserveId;
        battle->partyUnits[i]         = reserveId;
    }
    // The fallen go to the back of the party.
    for (i = 0; i < count; i++)
        MainRoutineStateWork.party[frontLineCount + i] = frontLine[i];
    mnPartyStatusDrawStub(RamHeapSlots->battleState->partyStatus);
    btObjectPut();
    btHighlightSetModes(reserves, HIGHLIGHT_FADE_IN);
    slSynch(32);
}

// Allocates the battle camera and sets its starting view.
void btCameraCreate(void)
{
    BATTLE_CAMERA *camera =
        slHeapSlotAllocateEWRAM(HEAP_SLOT_CAMERA, sizeof(BATTLE_CAMERA));
    Sint32 *focus = camera->focus;

    SET_VECTOR(focus, 0, toFIXED(64), 0);
    SET_VECTOR(camera->eye, 0, toFIXED(180), toFIXED(64));
    camera->yaw      = YAW_TURN_START;
    camera->pitch    = TRIG_TURN * 5 / 16;
    camera->distance = toFIXED(256);
}

// Name letters past every edition's last, which leave an enemy's name bare:
// 255, and NAME_LETTER_ALPHABET, past Z, the last letter the Japanese edition
// gives.
#define NAME_LETTER_NONE     255
#define NAME_LETTER_PAST_ALL NAME_LETTER_ALPHABET

// Replaces the first enemy with the Doom Dragon's next form:
// ENEMY_DOOM_DRAGON_E after FORMATION_DOOM_DRAGON_A, else ENEMY_DOOM_DRAGON_H.
// The form change's battle effect calls it through its stub call.
void btChangeEnemyForm(Sint32 formationId)
{
    BATTLE_STATE  *battle = RamHeapSlots->battleState;
    Sint32         enemyId;
    BATTLE_OBJECT *battleObject;

    if (formationId == FORMATION_DOOM_DRAGON_A)
        enemyId = ENEMY_DOOM_DRAGON_E;
    else
        enemyId = ENEMY_DOOM_DRAGON_H;
    btObjectMarkForRelease(FIRST_ENEMY_UNIT);
    btMotionDestroyAllSlotObjects();
    btEnemyClaimNameLetter(enemyId, 1);
    gmBattleUnitSetStub(FIRST_ENEMY_UNIT, enemyId, NAME_LETTER_NONE);
    battle->enemyIds[0] = FIRST_ENEMY_UNIT;
    battle->enemyIds[1] = BATTLE_UNIT_LIST_END;
    btPlacementRelayoutEnemies();
    battleObject = btObjectGet(FIRST_ENEMY_UNIT);
    btObjectMake(battleObject,
                 FIRST_ENEMY_UNIT,
                 battleObject->anchorX / toFIXED(1),
                 battleObject->anchorZ / toFIXED(1));
    btObjectPut();
}

// Plays the Doom Dragon's form change effect on the first enemy, after the form
// of formationId (FORMATION_DOOM_DRAGON_A to C) has fallen.
void btPlayFormChange(Sint32 formationId)
{
    BATTLE_PRESENTATION_STATE request;

    request.range       = 0;
    request.actor       = FIRST_ENEMY_UNIT;
    request.firstTarget = 0;
    request.count       = 1;
    request.actors[0]   = FIRST_ENEMY_UNIT;
    request.side        = 0;
    request.kind        = 0;
    request.variant     = 0;
    btEffectRunFormChangeStub((BATTLE_PRESENTATION_STATE *)&request,
                              formationId);
}

// Returns the first of the Djinn tutorial's messages: the second set's
// (MsgDjinnGiveTutorialB) while FLAG_ALREADY_KNOWS_DJINN is set, as Up held
// when Echo's tutorial begins sets it.
Sint32 btTutorialGetDjinnGiveMessage(void)
{
    if (slGameFlagGet(FLAG_ALREADY_KNOWS_DJINN))
        return (Sint32)MsgDjinnGiveTutorialB;
    return (Sint32)MsgDjinnGiveTutorialA;
}

// Fights the battle against the enemy formation formationId, from the opening
// to the end. Returns the number of enemies defeated when the party won or the
// link broke, BATTLE_OUTCOME_FLED or BATTLE_OUTCOME_LOST.
Sint32 btRun(Sint32 formationId)
{
    BATTLE_CAMERA           *camera;
    BATTLE_STATE            *battle;
    BATTLE_BACKGROUND_STATE *background;
    Sint32                   enemyCount;
    Uint8                   *enemyUnitDest;
    Sint32                   turn;
    Sint32                   actionCount;
    Sint32                   i;
    Sint32                   result;
    WINDOW                  *window;
    Sint32                   linkWaitTicks;
    Uint32                   copyIndex;
    Uint32                   actingUnit;
    Sint16                   sound;

    camera = slHeapSlotAllocateEWRAM(HEAP_SLOT_CAMERA, sizeof(BATTLE_CAMERA));
    battle = slHeapSlotAllocateEWRAM(HEAP_SLOT_BATTLE, sizeof(BATTLE_STATE));
    slHeapSlotAllocateEWRAM(HEAP_SLOT_ENEMY_UNITS, ENEMY_UNITS_SIZE);
    background = slHeapSlotAllocateEWRAM(HEAP_SLOT_BATTLE_BACKGROUND,
                                         sizeof(BATTLE_BACKGROUND_STATE));
    slHeapSlotAllocateEWRAM(HEAP_SLOT_BATTLE_UNUSED, 640);
    result = 0;
    slWordsClearEntry(RamHeapSlots->enemyUnits, ENEMY_UNITS_SIZE);
    slInitEvent();
    background->targetYaw               = YAW_PARTY_ACTION;
    background->ticks                   = 0;
    background->keepRange               = 1;
    background->unusedAfterKeepRange[0] = 0;
    background->unusedAfterKeepRange[1] = 0;
    REG_DISPCNT                         = DISPCNT_MODE_1;
    slGameFlagSet(FLAG_IN_BATTLE);
    // XXX (no evidence): what flag 0x169 marks; it is set as every battle
    // starts, as The Broken Seal's, and no code of either game reads it, so
    // nothing the game does shows what it means.
    slGameFlagSet(0x169);
    slInitMatrix();

    IWRAM_FILL_WORDS(camera, sizeof(BATTLE_CAMERA), 0);
    slWordsFillEntry(battle, sizeof(BATTLE_STATE), 0);
    battle->arrowTiles = -1;
    battle->formation  = formationId;
    slHeapSlotAllocateEWRAM(HEAP_SLOT_BATTLE_MESSAGE,
                            sizeof(BATTLE_MESSAGE_STATE));
    IWRAM_FILL_WORDS(RamHeapSlots->battleMsg, sizeof(BATTLE_MESSAGE_STATE), 0);
    battle->bg = fdBattleBackgroundGetSelectedStub();
    slHeapSlotAllocateEWRAM(HEAP_SLOT_SPRITES, 3584);
    slHeapSlotAllocateEWRAM(HEAP_SLOT_SPRITE_ANIMATIONS, 1536);
    fdActorSystemInitStub(ACTOR_SYSTEM_BATTLE);
    // The Djinn lesson's battle loads the glyph tiles too.
    if (slGameFlagGet(FLAG_DJINN_LESSON) != 0)
        mnWindowSystemInitBattleStub(TRUE);
    else
        mnWindowSystemInitBattleStub(FALSE);

    btCameraCreate();
    enemyCount = btFormationBuildEnemyList(battle->formation);

    if (slGameFlagGet(FLAG_LINK_BATTLE) != 0)
    {
        battle->isLink = 1;
        SET_BATTLE_TYPE(BATTLE_TYPE_LINK);
    }
    if (battle->isLink != 0)
    {
        SET_RANDOM_SEED(0);
        for (linkWaitTicks = 0;;)
        {
            if ((LinkStatusWork & LINK_BOTH_CONNECTED) == LINK_BOTH_CONNECTED)
                break;
            slSynch(1);
            linkWaitTicks++;
            if (linkWaitTicks > LINK_MAX_MISSED_TICKS)
            {
                battle->linkPaused = 1;
                break;
            }
        }
        battle->linkSide = SIO_ID_OF(REG_SIOCNT);
        enemyUnitDest    = RamHeapSlots->enemyUnits;
        for (copyIndex = 0; copyIndex < ENEMY_UNITS_SIZE; copyIndex++)
            *enemyUnitDest++ = ActorSpriteSlots[copyIndex];
        // The enemies are the opponent's party, as many as the link lobby
        // stored.
        enemyCount = slGameFlagGetByte(FLAG_LINK_PARTY_COUNT);
        btPartyAssignOpponentSlots();
        battle->layout = FORMATION_LAYOUT_SHUFFLED;
    }
    slSetEvent(btCameraUpdate, EVENT_PASS_TICK - 1);

    sound = MainRoutineStateWork.battleMusic;
    if (sound != 0)
    {
        slSoundPlayStub(sound);
        if (slGameFlagGet(FLAG_LINK_BATTLE) != 0)
        {
            slSoundPlayStub(MUS_TEST_YOUR_SKILLS);
            slSoundLoadReverbCode(SOUND_REVERB_NONE);
        }
    }
    else
    {
        slSoundPlayStub(MUS_BATTLE_THE_LOST_AGE);
    }

    btUnitCollect();
    btUnitRefreshPlacement();
    btDjinnRecoveryReconcile();
    btSummonUpdateAvailability();
    if ((Uint16)gmDjinnGetRecoveryTableStub(DJINN_RECOVERY_PARTY)->summonMask
        != 0)
        battle->partyStatus = PARTY_STATUS_SUMMONS;
    else
        battle->partyStatus = PARTY_STATUS_NO_SUMMONS;
    if (formationId == FORMATION_KARST_AND_AGATIO_B
        || formationId == FORMATION_KARST_AND_AGATIO_C)
        btScriptedBattleRestoreUnits();
    mnPartyStatusCreateWindowStub(PARTY_STATUS_CLOSED);
    btCameraSetDefaultView();
    btObjectPut();
    btBackgroundInit();
    btBackgroundLoad(BATTLE_BACKGROUND_FIXED, battle->bg, 0);
    btCameraSetRange(toFIXED(160), toFIXED(80), 0, 0, toFIXED(2));
    btCameraSetView(0, 0, 0, BATTLE_ZOOM_BEFORE_OPENING);
    btPartyBattleSetupNoOperation(1);
    REG_BLDCNT = 0;
    btSpoilsClear();
    battle->arrowTiles  = slVRAMCacheAllocateEntry(ADVANCE_ARROW_PICTURE_BYTES);

    battle->firstStrike = FIRST_STRIKE_NONE;
    if (slGameFlagGet(FLAG_DJINN_LESSON) != 0)
    {
        battle->firstStrike = FIRST_STRIKE_PARTY;
    }
    else if (MainRoutineStateWork.battleType == BATTLE_TYPE_NORMAL)
    {
        // One ordinary battle in sixteen the party strikes first; of the rest,
        // one in thirty-two the enemies do.
        if ((gmBattleRandomStub() & 15) == 0)
            battle->firstStrike = FIRST_STRIKE_PARTY;
        else if ((gmBattleRandomStub() & 31) == 0)
            battle->firstStrike = FIRST_STRIKE_ENEMIES;
    }
    else if (MainRoutineStateWork.battleType == BATTLE_TYPE_LOST)
    {
        battle->firstStrike = FIRST_STRIKE_ENEMIES;
    }
    btTransitionRun(enemyCount, formationId);
    background->keepRange = 0;
    CpuLoadDisplayEnabled = 0;
    slSetEvent(btObjectUpdateSpritePriorities, EVENT_PASS_TICK);

    for (turn = 1;; turn++)
    {
        if (btUnitListLivingIds(BATTLE_SIDE_MASK_PARTY, 0) == 0)
            btPartySwapInReserves();
        btTurnStartNoOperation();
        btSummonUpdateAvailability();
        if ((Uint16)gmDjinnGetRecoveryTableStub(DJINN_RECOVERY_PARTY)
                ->summonMask
            != 0)
            battle->partyStatus = PARTY_STATUS_SUMMONS;
        else
            battle->partyStatus = PARTY_STATUS_NO_SUMMONS;
        // The camera eases back to its starting yaw over 60 ticks, and the
        // party status window is drawn with or without its Djinn column.
        background->targetYaw = YAW_TURN_START;
        background->ticks     = 60;
        mnPartyStatusDrawStub(battle->partyStatus);

        slWordsClearEntry(battle->actions, sizeof(battle->actions));
        slVRAMCacheFreeEntry(battle->arrowTiles);
        if (slGameFlagGet(FLAG_AUTO_BATTLE) == 0)
            actionCount = btGatherActions(battle->actions);
        else
            actionCount = btAutoBattleBuildActions(battle->actions);
        battle->arrowTiles =
            slVRAMCacheAllocateEntry(ADVANCE_ARROW_PICTURE_BYTES);
        mnPartyStatusDrawStub(battle->partyStatus);
        if (actionCount < 0)
            goto aborted;

        for (i = 0; i < actionCount; i++)
        {
            actingUnit            = battle->actions[i].unitId;
            battle->counterUnitId = -1;
            battle->ceaseFire     = 0;
            if (slGameFlagGet(FLAG_AUTO_BATTLE) == 0)
            {
                if (btStagingDispatchAction(&battle->actions[i],
                                            i == 0 ? 10 : 0)
                    == 1)
                    goto fled;
            }
            else
            {
                if (btAutoBattleRunAction(&battle->actions[i]) == 1)
                    goto fled;
            }
            if (formationId == FORMATION_KARST_AND_AGATIO_VS_ISAAC)
                goto party_lost;
            if (btUnitListLivingWithReserve(BATTLE_SIDE_MASK_PARTY, 0) == 0)
                goto party_lost;
            if (btUnitListLiving(BATTLE_SIDE_MASK_PARTY, 0) == 0)
                break;
            if (btUnitListLiving(BATTLE_SIDE_MASK_ENEMIES, 0) == 0)
            {
                if (formationId == FORMATION_DOOM_DRAGON_A
                    || formationId == FORMATION_DOOM_DRAGON_B)
                {
                    btPlayFormChange(formationId++);
                    break;
                }
                if (formationId == FORMATION_DOOM_DRAGON_C)
                    btPlayFormChange(FORMATION_DOOM_DRAGON_C);
                if (actingUnit <= ALLY_MAX && battle->spoils.defeated == 1)
                {
                    battle->defeatState = DEFEAT_BY_PARTY_MEMBER;
                }
                goto won;
            }
            if (battle->counterUnitId != -1
                && btFindUnitPlace(battle->counterTargetId) != -1)
            {
                battle->actions[i].unitId  = battle->counterUnitId;
                battle->actions[i].command = COMMAND_DJINN_COUNTER;
                battle->actions[i].param   = 0;
                battle->actions[i].target =
                    btFindUnitPlace(battle->counterTargetId);
                battle->actions[i].range = 1;
                i--;
            }
            if (btLinkBattleSyncTurn() < 0)
                goto aborted;
            if (i == actionCount - 1 && battle->daedalusStrikes != 0)
            {
                Uint32 queue                 = battle->daedalusFromEnemies;

                battle->daedalusFromEnemies  = queue >> 1;
                queue                       &= 1;
                battle->daedalusStrikes--;
                // The strike is the summoner's side's: unit 0's or the first
                // enemy's.
                battle->actions[i].unitId  = queue << 7;
                battle->actions[i].command = COMMAND_DAEDALUS;
                battle->actions[i].param   = 0;
                battle->actions[i].target  = queue != 0 ? 0 : FIRST_ENEMY_UNIT;
                battle->actions[i].range   = ABILITY_RANGE_ALL;
                i--;
            }
            if (battle->ceaseFire != 0)
                break;
        }

        btPartyClearGuards();
        battle->daedalusFromEnemies = battle->nextDaedalusFromEnemies;
#if DAEDALUS_STRIKE_SIDES_RESET_EACH_TURN
        // Japanese leaves the next turn's queue in place.
        battle->nextDaedalusFromEnemies = 0;
#endif
        battle->daedalusStrikes     = battle->nextDaedalusStrikes;
        battle->nextDaedalusStrikes = 0;
        battle->firstStrike         = FIRST_STRIKE_NONE;
        btTurnEndNoOperation();
        btProcessTurnEnd();
        btMotionDestroyAllSlotObjects();
        if ((formationId == FORMATION_KARST_AND_AGATIO_A
             || formationId == FORMATION_KARST_AND_AGATIO_B)
            && turn == 2)
            goto won;
        if (battle->isLink != 0)
        {
            if (btLinkBattleSyncTurn() < 0)
                goto aborted;
        }
        else
        {
            slSynch(20);
        }
        if (slGameFlagGet(FLAG_DJINN_LESSON) == 0)
            continue;

        // "See! What did I tell you? When you unleashed me, I used my special
        // attack ability!"
        window = mnMessageOpenWindowStub(btTutorialGetDjinnGiveMessage()
                                             + DJINN_TUTORIAL_LINE_UNLEASHED,
                                         0,
                                         4,
                                         MESSAGE_WINDOW_ZOOM);
        while (mnMessageAllTypedStub() == 0)
            slSynch(1);
        mnWindowCloseStub(window, 1);
        slSynch(1);
        // "After being unleashed, we Djinn will then stand by, ready to be
        // summoned back again..."
        window = mnMessageOpenWindowStub(btTutorialGetDjinnGiveMessage()
                                             + DJINN_TUTORIAL_LINE_STANDBY,
                                         10,
                                         4,
                                         MESSAGE_WINDOW_ZOOM);
        btMessageWaitForAdvanceAt(44, 24);
        mnWindowCloseStub(window, 1);
        slSynch(1);
    }

won:
    btClearSerialTransferPayload();
    if ((formationId != FORMATION_KARST_AND_AGATIO_A
         && formationId != FORMATION_KARST_AND_AGATIO_B))
    {
        if (formationId != FORMATION_DOOM_DRAGON_C
            && slGameFlagGet(FLAG_DJINN_LESSON) == 0)
        {
            if (battle->isLink != 0)
                slSoundPlayStub(MUS_VICTORY);
            if (battle->spoils.defeated != 0)
            {
                slSoundPlayStub(MUS_VICTORY);
                if (battle->defeatState <= DEFEAT_SEVERAL)
                {
                    // The first defeated enemy's name for the message, with no
                    // letter.
                    gmBattleUnitSetStub(
                        FIRST_ENEMY_UNIT,
                        battle->enemyKinds[battle->firstDefeated],
                        NAME_LETTER_PAST_ALL);
                    mnMessageArgumentClearAllStub();
                    mnMessageArgumentPushStub(FIRST_ENEMY_UNIT,
                                              MESSAGE_ARGUMENT_ACTOR);
                    mnBattleMessageShowAndWaitStub(battle->defeatState
                                                   + (Sint32)MsgDowned);
                    btMessageWaitForAdvance();
                }
            }
            btAwardSpoils();
        }
        slSoundPlayStub(SOUND_FADE_OUT_BGM);
    }
    slScreenFadeToBlack(30);
    slScreenFadeWait();
    result = battle->spoils.defeated;
    goto finished;

aborted:
    // The link broke, or no actions could be gathered.
    btClearSerialTransferPayload();
    slSuspendEvent(0);
    REG_DISPCNT = DISPCNT_MODE_1;
    result      = battle->spoils.defeated;
    // The Battle Arena then reports the link lost.
    slGameFlagSet(FLAG_LINK_BATTLE_BROKE);
    goto finished;

party_lost:
    btClearSerialTransferPayload();
    if ((formationId != FORMATION_KARST_AND_AGATIO_A
         && formationId != FORMATION_KARST_AND_AGATIO_B)
        && formationId != FORMATION_KARST_AND_AGATIO_VS_ISAAC)
    {
        // "X goes down in defeat..." for a lone party member, else "X's party
        // has been defeated!".
        if (formationId != FORMATION_KARST_AND_AGATIO_C)
        {
            slSoundPlayStub(MUS_DEFEATED);
            mnMessageArgumentClearAllStub();
            if (btPartyPrepareMembers(0) == 1)
                mnBattleMessageShowAndWaitStub((Sint32)MsgGoesDownInDefeat);
            else
                mnBattleMessageShowAndWaitStub((Sint32)MsgPartyDefeated);
            btMessageWaitForAdvance();
        }
        slSoundPlayStub(SOUND_FADE_OUT_BGM);
    }
    slScreenFadeToBlack(30);
    result = BATTLE_OUTCOME_LOST;
    slScreenFadeWait();
    goto finished;

fled:
    slSoundPlayStub(SOUND_FADE_OUT_BGM);
    slScreenFadeToBlack(30);
    slScreenFadeWait();
    result = BATTLE_OUTCOME_FLED;

finished:
    if ((formationId == FORMATION_KARST_AND_AGATIO_A
         || formationId == FORMATION_KARST_AND_AGATIO_B))
        btScriptedBattleSaveUnits();
    btPartyClearBattleStatuses();
    btTurnEndNoOperation();
    btDjinnRecoveryCountDown();
    SET_BATTLE_TYPE(BATTLE_TYPE_NORMAL);
    slCloseEvent(btObjectUpdateSpritePriorities);
    btBackgroundFree();
    return result;
}

// Lists the party members who fight, three in a link battle, into unitIds when
// it is not null, and returns how many.
Sint32 btPartyPrepareMembers(Uint16 *unitIds)
{
    Sint32 limit;
    Sint32 count;
    Sint32 index;

    limit = PARTY_BATTLE_SIZE;
    if (RamHeapSlots->battleState->isLink != 0)
        limit = LINK_PARTY_SIZE;

    count = gmPartyCountMembersStub();
    if (count > limit)
        count = limit;

    for (index = 0; index < count; index++)
    {
        Sint32 unitId = MainRoutineStateWork.party[index];

        if (unitIds != NULL)
            *unitIds++ = unitId;
        gmUnitGet(unitId)->side = BATTLE_SIDE_PARTY;
    }

    if (unitIds != NULL)
        *unitIds = BATTLE_UNIT_LIST_END;
    return count;
}

// Lists the party's reserve members, those past the fourth (none in a link
// battle), into unitIds when it is not null, puts each on the party's side and
// returns how many there are.
Sint32 btPartyPrepareReserveOwners(Uint16 *unitIds)
{
    Sint32 count;
    Sint32 index;

    count = gmPartyCountMembersStub();
    if (count > PARTY_BATTLE_SIZE)
        count -= PARTY_BATTLE_SIZE;
    else
        count = 0;
    if (RamHeapSlots->battleState->isLink != 0)
        count = 0;

    for (index = 0; index < count; index++)
    {
        Sint32 unitId = MainRoutineStateWork.party[index + PARTY_BATTLE_SIZE];

        if (unitIds != NULL)
            *unitIds++ = unitId;
        gmUnitGet(unitId)->side = BATTLE_SIDE_PARTY;
    }

    if (unitIds != NULL)
        *unitIds = BATTLE_UNIT_LIST_END;
    return count;
}

// Lists the enemy units present and returns how many, 0 when unitIds is null.
Sint32 btEnemyList(Sint16 *unitIds)
{
    Sint16 *output;
    Sint32  count;
    Sint32  id;
    Sint32  limit;
    Sint32  listed;

    output = unitIds;
    listed = 0;
    limit  = ENEMY_BATTLE_SIZE;
    count  = 0;
    if (output != NULL)
    {
        if (slGameFlagGet(FLAG_LINK_BATTLE) != 0)
            limit = LINK_PARTY_SIZE;
        id     = FIRST_ENEMY_UNIT;
        limit += FIRST_ENEMY_UNIT;
        for (; id < limit; id++)
        {
            if (gmUnitGet(id)->side != BATTLE_SIDE_NONE)
            {
                *output = id;
                listed++;
                output++;
            }
        }
        count   = listed;
        *output = BATTLE_UNIT_LIST_END;
    }
    return count;
}

// Lists the units still standing on the sides in sideMask, party first, into
// unitIds when it is not null, and returns how many.
Sint32 btUnitListLiving(Sint32 sideMask, Uint16 *unitIds)
{
    Uint16  activeMembers[8];
    Sint32  remaining;
    Sint32  enemyLimit;
    Uint16 *output;
    Sint32  livingCount;
    Sint32  enemyCapacity;
    Uint16 *member;
    Sint32  unitId;
    Sint16  hp;
    Sint32  activeCount;
    UNIT   *unit;

    output        = unitIds;
    livingCount   = 0;
    enemyCapacity = ENEMY_BATTLE_SIZE;
    if (slGameFlagGet(FLAG_LINK_BATTLE) != 0)
    {
        enemyCapacity = LINK_PARTY_SIZE;
    }
    if (sideMask & BATTLE_SIDE_MASK_PARTY)
    {
        activeCount = btPartyPrepareMembers(activeMembers);
        if (livingCount < activeCount)
        {
            member    = activeMembers;
            remaining = activeCount;
            do
            {
                unitId  = *member;
                member += 1;
                hp      = gmUnitGet(unitId)->hp;
                if (hp > 0)
                {
                    if (output != NULL)
                    {
                        *output  = unitId;
                        output  += 1;
                    }
                    livingCount += 1;
                }
                remaining -= 1;
            } while (remaining != 0);
        }
    }
    if (sideMask & BATTLE_SIDE_MASK_ENEMIES)
    {
        // remaining, spent on the members, now walks the enemy units' ids.
        remaining  = FIRST_ENEMY_UNIT;
        enemyLimit = enemyCapacity + FIRST_ENEMY_UNIT;
        if (remaining < enemyLimit)
        {
            for (; remaining < enemyLimit; remaining += 1)
            {
                unit = gmUnitGet(remaining);
                if (unit->side != BATTLE_SIDE_NONE && unit->hp > 0)
                {
                    if (output != NULL)
                    {
                        *output  = remaining;
                        output  += 1;
                    }
                    livingCount += 1;
                }
            }
        }
    }
    if (output != NULL)
    {
        *output = BATTLE_UNIT_LIST_END;
    }
    return livingCount;
}

// As btUnitListLiving, with the reserve members listed after the front line. A
// copy rather than a flag to btUnitListLiving: its list of members has room for
// ten where that one's has eight, and one function would not keep both.
Sint32 btUnitListLivingWithReserve(Sint32 sideMask, Uint16 *unitIds)
{
    Uint16  members[10];
    Sint32  remaining;
    Sint32  enemyLimit;
    Uint16 *output;
    Sint32  livingCount;
    Sint32  enemyCapacity;
    Uint16 *member;
    Sint32  unitId;
    Sint16  hp;
    Sint32  count;
    UNIT   *unit;

    output        = unitIds;
    livingCount   = 0;
    enemyCapacity = ENEMY_BATTLE_SIZE;
    if (slGameFlagGet(FLAG_LINK_BATTLE) != 0)
    {
        enemyCapacity = LINK_PARTY_SIZE;
    }
    if (sideMask & BATTLE_SIDE_MASK_PARTY)
    {
        count  = btPartyPrepareMembers(members);
        count += btPartyPrepareReserveOwners(members + count);
        if (livingCount < count)
        {
            member    = members;
            remaining = count;
            do
            {
                unitId  = *member;
                member += 1;
                hp      = gmUnitGet(unitId)->hp;
                if (hp > 0)
                {
                    if (output != NULL)
                    {
                        *output  = unitId;
                        output  += 1;
                    }
                    livingCount += 1;
                }
                remaining -= 1;
            } while (remaining != 0);
        }
    }
    if (sideMask & BATTLE_SIDE_MASK_ENEMIES)
    {
        remaining  = FIRST_ENEMY_UNIT;
        enemyLimit = enemyCapacity + FIRST_ENEMY_UNIT;
        if (remaining < enemyLimit)
        {
            for (; remaining < enemyLimit; remaining += 1)
            {
                unit = gmUnitGet(remaining);
                if (unit->side != BATTLE_SIDE_NONE && unit->hp > 0)
                {
                    if (output != NULL)
                    {
                        *output  = remaining;
                        output  += 1;
                    }
                    livingCount += 1;
                }
            }
        }
    }
    if (output != NULL)
    {
        *output = BATTLE_UNIT_LIST_END;
    }
    return livingCount;
}

// Lists the units in the battle on the sides in sideMask, standing or not, and
// returns how many.
Sint32 btUnitListIds(Sint32 sideMask, Uint16 *unitIds)
{
    BATTLE_STATE *battle;
    Sint32        count;
    Sint32        i;

    battle = RamHeapSlots->battleState;
    count  = 0;
    if (sideMask & BATTLE_SIDE_MASK_PARTY)
    {
        for (i = 0; battle->partyUnits[i] != BATTLE_UNIT_LIST_END; i++)
        {
            if (battle->partyUnits[i] != BATTLE_UNIT_REMOVED)
            {
                if (unitIds != NULL)
                    *unitIds++ = battle->partyUnits[i];
                count++;
            }
        }
    }
    if (sideMask & BATTLE_SIDE_MASK_ENEMIES)
    {
        for (i = 0; battle->enemyIds[i] != BATTLE_UNIT_LIST_END; i++)
        {
            if (battle->enemyIds[i] != BATTLE_UNIT_REMOVED)
            {
                if (unitIds != NULL)
                    *unitIds++ = battle->enemyIds[i];
                count++;
            }
        }
    }
    if (unitIds != NULL)
        *unitIds = BATTLE_UNIT_LIST_END;
    return count;
}

// As btUnitListIds, listing only the units whose HP is not 0.
Sint32 btUnitListLivingIds(Sint32 sideMask, Uint16 *unitIds)
{
    BATTLE_STATE *battle;
    Sint32        count;
    Sint32        i;

    battle = RamHeapSlots->battleState;
    count  = 0;
    if (sideMask & BATTLE_SIDE_MASK_PARTY)
    {
        for (i = 0; battle->partyUnits[i] != BATTLE_UNIT_LIST_END; i++)
        {
            if (battle->partyUnits[i] != BATTLE_UNIT_REMOVED
                && gmUnitGet(battle->partyUnits[i])->hp != 0)
            {
                if (unitIds != NULL)
                    *unitIds++ = battle->partyUnits[i];
                count++;
            }
        }
    }
    if (sideMask & BATTLE_SIDE_MASK_ENEMIES)
    {
        for (i = 0; battle->enemyIds[i] != BATTLE_UNIT_LIST_END; i++)
        {
            if (battle->enemyIds[i] != BATTLE_UNIT_REMOVED
                && gmUnitGet(battle->enemyIds[i])->hp != 0)
            {
                if (unitIds != NULL)
                    *unitIds++ = battle->enemyIds[i];
                count++;
            }
        }
    }
    if (unitIds != NULL)
        *unitIds = BATTLE_UNIT_LIST_END;
    return count;
}
