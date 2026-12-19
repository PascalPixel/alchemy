// The battle playback queue: clearing statuses, waiting for the player to
// advance messages, and queuing and running playback events.

#include "battle_internal.h"
#include "sounds.h"
#include "battle/message_prompt.h"
#include "field/actor.h"
#include "sound/stubs.h"
#include "window/stubs.h"
#include "window/window.h"

// Clears every status and stat change of a unit that goes down and works out
// its stats again.
void btUnitClearStatuses(Sint32 unitId)
{
    UNIT  *unit;
    Sint32 element;

    unit = gmUnitGet(unitId);
    for (element = 0; element < ELEMENT_COUNT; element++)
        unit->summonBoost[element] = 0;

    unit->poison          = 0;
    unit->attackTurns     = 0;
    unit->attackStage     = 0;
    unit->defenseTurns    = 0;
    unit->defenseStage    = 0;
    unit->resistanceTurns = 0;
    unit->resistanceStage = 0;
    unit->delusion        = 0;
    unit->confusion       = 0;
    unit->charm           = 0;
    unit->stun            = 0;
    unit->sleep           = 0;
    unit->psySeal         = 0;
    unit->regenerate      = 0;
    unit->reflect         = 0;
    unit->haunt           = 0;
    unit->grimReaper      = 0;
    unit->equipBonus[0]   = 0;
    unit->equipBonus[1]   = 0;
    unit->ready           = 0;
    unit->immobile        = 0;
    unit->agilityTurns    = 0;
    unit->agilityStage    = 0;
    unit->challenge       = 0;

    gmUnitCalculateStub(unitId);
    btUnitBuildStatusFlags(unitId, btObjectGet(unitId));
}

// Nudge the pointing hand up and right every four ticks.
#define DRAW_BATTLE_HAND(prompt, tileSlot)                                     \
    {                                                                          \
        BATTLE_PROMPT_LAYERS();                                                \
        MENU_SPR_INIT(*(prompt), OBJ_SIZE_16X16);                              \
        (prompt)->oam.f.tile =                                                 \
            slVRAMCacheReload(tileSlot, (const void *)ptrTiles);               \
        (prompt)->oam.f.x = pos.x + ((TickCount & 4) >> 1) - 4;                \
        (prompt)->oam.f.y = pos.y - ((TickCount & 4) >> 2) - 8;                \
    }

// The arrow cycles through eight pictures, four ticks apiece, and bobs
// beside the message as the window moves.
#define DRAW_BATTLE_ARROW(prompt, tileSlot)                                    \
    {                                                                          \
        pictureTiles =                                                         \
            ((TickCount >> 2) & 7) * ADVANCE_ARROW_PICTURE_BYTES + sheet;      \
        window = RamHeapSlots->battleMsg->window;                              \
        msg    = RamHeapSlots->battleMsg->msg;                                 \
        BATTLE_PROMPT_LAYERS();                                                \
        MENU_SPR_INIT(*(prompt),                                               \
                      OBJ_SIZE_8X16 | OBJ_256_COLORS                           \
                          | OBJ_MODE(OBJ_MODE_SEMI_TRANSPARENT));              \
        (prompt)->oam.f.tile =                                                 \
            slVRAMCacheReload(tileSlot, (const void *)pictureTiles);           \
        (prompt)->oam.f.x = window->x * 8 + (msg->x >> 8) + 4;                 \
        (prompt)->oam.f.y =                                                    \
            CURSOR_BOB_Y() + window->y * 8 + (msg->y >> 8) + 6;                \
    }

// Waits for the player to advance a battle message: once the window has
// finished printing, shows the bobbing arrow at its corner until B is held, or
// A, B, L or R is pressed (or held, after 16 ticks), then plays the cursor
// sound.
void btMessageWaitForAdvance(void)
{
    MENU_SPR promptStorage;
    Sint32   pictureTiles;
    Sint32   sheet;
    WINDOW  *window;
    MESSAGE *msg;

    while (!mnMessageAllTypedStub())
        slSynch(1);
    sheet = (Sint32)BattleMessageAdvanceArrowTiles;
    BATTLE_WAIT_PROMPT(&promptStorage,
                       BATTLE_PROMPT_ARROW,
                       DRAW_BATTLE_ARROW,
                       PerWork.data,
                       PerWork.push);
}

// Shows the cursor bobbing at (x, y) and waits for the player to go on with A,
// B, L or R; returns 1.
Sint32 btMessageWaitForAdvanceAt(Sint32 x, Sint32 y)
{
    MENU_POINT pos;
    Sint32     ptrTiles;
    MENU_SPR   promptStorage;

    ptrTiles = mnWindowSpriteGetPointerTilesStub(0);
    pos.x    = x;
    pos.y    = y;
    while (!mnMessageAllTypedStub())
        slSynch(1);
    BATTLE_WAIT_PROMPT(&promptStorage,
                       BATTLE_PROMPT_HAND,
                       DRAW_BATTLE_HAND,
                       PerWork.data,
                       PerWork.push);
    return 1;
}

#undef DRAW_BATTLE_ARROW
#undef DRAW_BATTLE_HAND

// Waits until the battle message has typed out, then marks the next message
// (BATTLE_MESSAGE_STATE.marked).
void btMessageWaitForTyping(void)
{
    while (!mnMessageAllTypedStub())
        slSynch(1);
    RamHeapSlots->battleMsg->marked = 1;
}

// Takes an enemy out of the battle at once, one that leaves rather than falls.
void btUnitRemoveEnemy(Sint32 unitId)
{
    // UB: declared Sint32 but returns no value; no caller reads it.
    UNIT          *creature;
    BATTLE_OBJECT *runtime;

    creature = gmUnitGet(unitId);
    if (creature->side == BATTLE_SIDE_ENEMY)
    {
        gmUnitSetHpStub(creature, 0);
        btObjectRemoveFromLists(unitId);
        btObjectMarkForRelease(unitId);
        runtime = btObjectGet(unitId);
        fdActorReleaseStub((ACTOR *)runtime->object);
        runtime->object = 0;
        runtime->active = 0;
    }
}

// Grants the Djinn bonus for the rest of the action.
void btPlaybackGrantDjinnBonus(BATTLE_PLAYBACK_STATE *runtime, Uint32 operand)
{
    runtime->djinnBonus |= 1;
}

// Runs the queued battle events in order, then resets the queue.
void btPlaybackRunAll(void)
{
    BATTLE_STATE          *battle;
    BATTLE_PLAYBACK_STATE *runtime;
    BATTLE_PLAYBACK_QUEUE *queue;
    Sint32                 i;

    battle  = RamHeapSlots->battleState;
    runtime = &battle->events;
    queue   = &runtime->queue;

    for (i = 0; i < queue->count; i++)
    {
        Uint8 opcode = queue->opcodes[i];
        if (opcode <= PLAYBACK_BLOW_AWAY)
            switch (opcode)
            {
                case PLAYBACK_DJINN_BONUS:
                    btPlaybackGrantDjinnBonus(runtime, queue->operands[i]);
                    break;
                case PLAYBACK_REMOVE_UNIT:
                    btUnitRemoveEnemy(queue->operands[i]);
                    break;
                case PLAYBACK_UNIT_NAME:
                    mnMessageArgumentPushStub(queue->operands[i],
                                              MESSAGE_ARGUMENT_ACTOR);
                    break;
                case PLAYBACK_NUMBER:
                    mnMessageArgumentPushStub(queue->operands[i],
                                              MESSAGE_ARGUMENT_NUMBER);
                    break;
                case PLAYBACK_ITEM_NAME:
                    mnMessageArgumentPushStub(queue->operands[i]
                                                  & INVENTORY_ITEM_ID_MASK,
                                              MESSAGE_ARGUMENT_ITEM);
                    break;
                case PLAYBACK_ABILITY_NAME:
                    mnMessageArgumentPushStub(queue->operands[i]
                                                  & PSYNERGY_ABILITY_MASK,
                                              MESSAGE_ARGUMENT_ABILITY);
                    break;
                case PLAYBACK_MARK: RamHeapSlots->battleMsg->marked = 1; break;
                case PLAYBACK_CLEAR_ARGUMENTS:
                    mnMessageArgumentClearAllStub();
                    break;
                case PLAYBACK_MESSAGE:
                    if ((Sint32)queue->operands[i] >= 0)
                        mnBattleMessageShowAndWaitStub(queue->operands[i]);
                    btMessageWaitForAdvance();
                    mnMessageArgumentClearAllStub();
                    break;
                case PLAYBACK_MESSAGE_NO_WAIT:
                    if ((Sint32)queue->operands[i] >= 0)
                        mnBattleMessageShowAndWaitStub(queue->operands[i]);
                    mnMessageArgumentClearAllStub();
                    break;
                case PLAYBACK_HIT:
                    if (runtime->pendingSound > 0)
                        slSoundPlayStub(runtime->pendingSound);
                    btMotionFlashHit(queue->operands[i], 0, 0);
                    break;
                case PLAYBACK_DEFEAT:
                    btEnemyRecordDefeat(queue->operands[i],
                                        runtime->djinnBonus);
                    btUnitClearStatuses(queue->operands[i]);
                    btMotionShowDowned(queue->operands[i]);
                    break;
                case PLAYBACK_DRAW_STATUS:
                    mnPartyStatusDrawStub(
                        RamHeapSlots->battleState->partyStatus);
                    break;
                case PLAYBACK_REFRESH_UNIT:
                    btUnitBuildStatusFlags(queue->operands[i],
                                           btObjectGet(queue->operands[i]));
                    btObjectUpdatePose(queue->operands[i]);
                    break;
                case PLAYBACK_BLOW_AWAY:
                    btObjectRemoveFromLists(queue->operands[i]);
                    break;
            }
    }
    btPlaybackReset();
}

// Queues one playback command with its operand. Nothing checks the queue's
// capacity.
void btPlaybackPush(Uint32 opcode, Uint32 operand)
{
    BATTLE_PLAYBACK_QUEUE *queue = &RamHeapSlots->battleState->events.queue;
    Uint32                 index = queue->count;

    queue->opcodes[index]        = opcode;
    queue->operands[index]       = operand;
    queue->count                 = index + 1;
}
