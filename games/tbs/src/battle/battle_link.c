// Link battles: the parties and Djinn exchanged, and the turn handshake.

#include "battle_internal.h"
#include "text/msg_ids.h"
#include "window/stubs.h"

// The longest "Enemy" label the opponent's names take before them; the European
// editions also put a space after it.
#define NAME_LIMIT        WHEN(SPACED_ENEMY_NAME_PREFIX, 7, 4)
#define APPEND_NAME_SPACE WHEN(SPACED_ENEMY_NAME_PREFIX, 1, 0)

// What a link battle sends of each party member, and of the Djinn recovery
// list, in bytes.
typedef enum LINK_PARTY_PACKET_SIZE
{
    LINK_PARTY_UNIT_BYTES  = 340, // A UNIT (BATTLE_UNIT_SIZE, 332 bytes) and
                                  // the 8 after it.
    // A DJINN_RECOVERY_TABLE (268 bytes) and the 52 after it.
    LINK_PARTY_OFFER_BYTES = 320
} LINK_PARTY_PACKET_SIZE;

// Unused: receives the opponent's party into the enemy units, "Enemy" before
// each name, then its Djinn recovery list. Returns how many party members came.
Sint32 btLinkBattleReceiveParty(void)
{
    Uint16 label[24];
    void  *buf;
    UNIT  *opponent;
    Sint32 memberCount;
    Sint32 partySlot;
    Sint32 labelLength;
    Sint32 i;

    // XXX (no evidence): what the block is for; each party member is received
    // straight into its enemy unit, and the block is only freed.
    buf         = slHeapAllocateEWRAM(LINK_PARTY_UNIT_BYTES);
    memberCount = 0;
    for (partySlot = 0; partySlot < LINK_PARTY_SIZE; partySlot++)
    {
        opponent = gmUnitGetStub(partySlot + FIRST_ENEMY_UNIT);
        if (slSerialStartReceive(opponent) == -1)
        {
            break;
        }
        slSerialWaitForReceive();
        if (opponent->side != 0)
        {
            memberCount++;
        }
        slSynch(2);

        // Measure the label (at most NAME_LIMIT + 1 characters), shift the name
        // right to make room for it, then write it in; the name's end is cut.
        mnMessageDecodeRawUnboundedStub(MsgEnemyLabel, label);
        for (i = 0; i <= NAME_LIMIT; i++)
        {
            if (label[i] == 0)
                break;
        }
#if APPEND_NAME_SPACE
        label[i] = ' ';
        i++;
#endif
        labelLength = i;
        for (i = UNIT_NAME_LENGTH; i >= labelLength; i--)
        {
            opponent->name[i] = opponent->name[i - labelLength];
        }
        for (i = 0; i < labelLength; i++)
        {
            opponent->name[i] = label[i];
        }
        opponent->name[UNIT_NAME_LENGTH] = 0;
    }
    slHeapRelease(buf);

    // The recovery packet follows all three party places.
    buf = slHeapAllocateEWRAM(LINK_PARTY_OFFER_BYTES);
    if (slSerialStartReceive(
            gmDjinnGetRecoveryTableStub(DJINN_RECOVERY_OPPONENT))
        != -1)
    {
        slSerialWaitForReceive();
        slSynch(2);
    }
    slHeapRelease(buf);
    return memberCount;
}

// BATTLE_STATE.opponentSlots for a party unit the opponent was not sent.
#define OPPONENT_SLOT_NONE 255

// Unused: sends the party, then the Djinn recovery list, each unit under the id
// the opponent knows it by.
UNREAD_RESULT btLinkBattleSendParty(void)
{
    Uint8               *buf;
    BATTLE_STATE        *battle;
    Sint32               j;
    DJINN_RECOVERY_LIST *list;
    Sint32               size;
    Sint32               count;
    Sint32               i;
    Uint16               unitIds[8];

    size = LINK_PARTY_UNIT_BYTES;
    buf  = slHeapAllocateEWRAM(size);
    {
        Sint32 noSlot = OPPONENT_SLOT_NONE;

        battle        = BattleStateWork;
        for (i = 0; i < PARTY_UNIT_COUNT; i++)
            battle->opponentSlots[i] = noSlot;

        // The party members, each marked as the opponent's.
        count = btPartyPrepareMembers(unitIds);
        for (i = 0; i < count; i++)
        {
            slWordsCopy(buf, gmUnitGetStub(unitIds[i]), size);
            ((UNIT *)buf)->side               = BATTLE_SIDE_PARTY;
            // FIRST_ENEMY_UNIT + i, in a byte.
            battle->opponentSlots[unitIds[i]] = i - FIRST_ENEMY_UNIT;
            if (slSerialStartSend(buf, LINK_PARTY_UNIT_BYTES) == -1)
                break;
            slSerialWaitForSend();
            slSynch(2);
        }
        // Empty places up to three.
        for (; i < LINK_PARTY_SIZE; i++)
        {
            ((UNIT *)buf)->side = BATTLE_SIDE_NONE;
            if (slSerialStartSend(buf, LINK_PARTY_UNIT_BYTES) == -1)
                break;
            slSerialWaitForSend();
            slSynch(2);
        }

        // The Djinn recovery list, its units renumbered for the opponent.
        size = LINK_PARTY_OFFER_BYTES;
        slHeapRelease(buf);
        buf = slHeapAllocateEWRAM(size);
        IWRAM_COPY_WORDS(
            buf, gmDjinnGetRecoveryTableStub(DJINN_RECOVERY_PARTY), size);
        list = &((DJINN_RECOVERY_TABLE *)buf)->list;
        for (j = 0; j < list->count; j++)
            list->entries[j].unitId =
                battle->opponentSlots[list->entries[j].unitId];
        if (slSerialStartSend(buf, LINK_PARTY_OFFER_BYTES) != -1)
        {
            slSerialWaitForSend();
            slSynch(1);
            slSynch(2);
        }
        slHeapRelease(buf);
    }
}

// Copies a name's first four characters, an underscore for each zero, and
// returns a pointer to the end. UB: the copy is on the stack; UBFIX keeps it.
UNUSED Uint8 *
btTextCopyFourCharsUnderscored(Uint32 unusedA, Uint32 unusedB, Uint16 *src)
{
#if FIX_RETURNED_STACK_BUFFER
    static Uint8 sBuffer[5];
    Uint8       *base = sBuffer;
#else
    Uint8  buf[5];
    Uint8 *base = buf;
#endif
    Uint32 fill    = '_';
    Uint8 *current = base;
    Uint8 *dest    = current;
    Sint32 i;

    for (i = 0; i < 4; i++)
    {
        Uint32 value = *src;

        *dest        = value;
        src++;
        dest++;
        if ((Uint8)value == 0)
            *current = fill;
        current++;
    }
    base[4] = 0;
    // BUG: the original buffer is on the stack, gone once this returns. UBFIX
    // keeps the result until the next call in private scratch storage.
    return dest;
}

// In a link battle, shows the "EXEC" signature and waits up to 30 ticks for the
// other console to show it too. Returns -1 when the link fails, else 0.
Sint32 btLinkBattleWaitSync(void)
{
    BATTLE_STATE *battle = BattleStateWork;
    Uint16       *peer;
    Uint16       *signature;
    Sint32        missed = 0;
    Sint32        i;

    if (battle->isLink != 0)
    {
        Uint32 other = battle->linkSide ^ 1;

        // The signature starts a peer's payload, after its record's four bytes
        // of block state.
        peer         = (Uint16 *)SerialPeerPayloads[other].payload;
        signature    = (Uint16 *)SerialTransfer.payload;
        if (battle->linkPaused == 0)
        {
            // The other console is in step once its second pair reads "EC".
            signature[0] = 'E';
            signature[1] = 'X';
            signature[2] = 'E';
            signature[3] = 'C';

            for (i = 0; i < 30; i++)
            {
                if ((LinkStatusWork & LINK_BOTH_CONNECTED)
                    != LINK_BOTH_CONNECTED)
                {
                    missed++;
                    if (missed > LINK_MAX_MISSED_TICKS)
                        return -1;
                }
                else
                {
                    missed = 0;
                    if (signature[2] == peer[2] && signature[3] == peer[3])
                        return 0;
                }
                slSynch(1);
            }
        }
        return -1;
    }
    return 0;
}

// In a link battle, after each action and each turn, steps both consoles
// through the same handshake of signatures. Returns -1 when the link fails or
// the steps disagree, else 0.
Sint32 btLinkBattleSyncTurn(void)
{
    BATTLE_STATE *battle = BattleStateWork;
    Uint16       *peer;
    Uint16       *signature;
    Sint32        missed = 0;
    // LEFTOVER(frame): an unused local the ROM's frame reserves and never
    // touches.
    UNUSED Uint16 spare[10];

    if (battle->isLink != 0)
    {
        peer      = (Uint16 *)SerialPeerPayloads[battle->linkSide ^ 1].payload;
        signature = (Uint16 *)SerialTransfer.payload;
        if (battle->linkPaused != 0)
            return -1;

        // Publish "ex"/"TU" while both sides still agree on the earlier phase.
        signature[0] = 'e';
        signature[1] = 'x';
        signature[4] = 'T';
        signature[5] = 'U';
        slSynch(1);
        for (;;)
        {
            if ((LinkStatusWork & LINK_BOTH_CONNECTED) != LINK_BOTH_CONNECTED)
            {
                if (++missed > LINK_MAX_MISSED_TICKS)
                    return -1;
            }
            else
            {
                missed = 0;
                if (signature[2] != peer[2] || signature[3] != peer[3])
                    return -1;
                if (signature[0] == peer[0] && signature[1] == peer[1]
                    && signature[4] == peer[4] && signature[5] == peer[5])
                    break;
            }
            slSynch(1);
        }

        // Advance to "rn" only after the peer has reached "TU".
        signature[6] = 'r';
        signature[7] = 'n';
        for (;;)
        {
            if ((LinkStatusWork & LINK_BOTH_CONNECTED) != LINK_BOTH_CONNECTED)
            {
                if (++missed > LINK_MAX_MISSED_TICKS)
                    return -1;
            }
            else
            {
                missed = 0;
                if (signature[4] != peer[4] || signature[5] != peer[5])
                    return -1;
                if (signature[6] == peer[6] && signature[7] == peer[7])
                    break;
            }
            slSynch(1);
        }

        // Confirm "rn" before publishing the execution signature.
        signature[0] = 'E';
        signature[1] = 'X';
        signature[2] = 'E';
        signature[3] = 'C';
        for (;;)
        {
            if ((LinkStatusWork & LINK_BOTH_CONNECTED) != LINK_BOTH_CONNECTED)
            {
                if (++missed > LINK_MAX_MISSED_TICKS)
                    return -1;
            }
            else
            {
                missed = 0;
                if (signature[6] != peer[6] || signature[7] != peer[7])
                    return -1;
                if (signature[0] == peer[0] && signature[1] == peer[1]
                    && signature[2] == peer[2] && signature[3] == peer[3])
                    break;
            }
            slSynch(1);
        }

        // Confirm the execution signature before acknowledging with "tu".
        signature[4] = 't';
        signature[5] = 'u';
        for (;;)
        {
            if ((LinkStatusWork & LINK_BOTH_CONNECTED) != LINK_BOTH_CONNECTED)
            {
                if (++missed > LINK_MAX_MISSED_TICKS)
                    return -1;
            }
            else
            {
                missed = 0;
                if (signature[0] != peer[0] || signature[1] != peer[1]
                    || signature[2] != peer[2] || signature[3] != peer[3])
                    return -1;
                if (signature[4] == peer[4] && signature[5] == peer[5])
                    break;
            }
            slSynch(1);
        }

        // "RN": wait for the other console to move on from "rn".
        signature[6] = 'R';
        signature[7] = 'N';
        for (;;)
        {
            if ((LinkStatusWork & LINK_BOTH_CONNECTED) != LINK_BOTH_CONNECTED)
            {
                if (++missed > LINK_MAX_MISSED_TICKS)
                    return -1;
            }
            else
            {
                missed = 0;
                if (peer[6] != 'r' || peer[7] != 'n')
                    break;
            }
            slSynch(1);
        }
    }
    return 0;
}

// Records the unit id the link opponent knows each party member by.
UNREAD_RESULT btPartyAssignOpponentSlots(void)
{
    Uint16        activeMembers[8];
    BATTLE_STATE *battle    = BattleStateWork;
    Sint32        partySize = btPartyPrepareMembers(activeMembers);
    Sint32        memberSlot;
    Sint32        unitId;

    for (memberSlot = 0; memberSlot < partySize; memberSlot++)
    {
        unitId                        = activeMembers[memberSlot];
        battle->opponentSlots[unitId] = memberSlot - FIRST_ENEMY_UNIT;
    }
}

// Clears the first 16 bytes of the link transfer's payload, the eight signature
// halfwords btLinkBattleWaitSync and btLinkBattleSyncTurn write.
Sint32 btClearSerialTransferPayload(void)
{
    return slWordsClear(SerialTransfer.payload, 16);
}
