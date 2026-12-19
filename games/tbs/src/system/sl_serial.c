// The link cable: payload exchange, block transfers and the link test.

#include "sl_local.h"
#include "engine/serial_block.h"

enum
{
    SERIAL_PACKET_HALFWORDS       = 14,     // A packet: its number, missing
                                            // mask, checksum and the 24-byte
                                            // payload.
    SERIAL_PAYLOAD_BYTES          = 24,     // One console's payload each tick.
    SERIAL_BLOCK_BYTES            = 20,     // Bulk data carried in each
                                            // payload.
    SERIAL_TRANSFER_TIMEOUT_TICKS = 600000, // About 10,000 seconds, nearly
                                            // three hours.
    SERIAL_IDLE_HALFWORD          = 0xfefe, // Sent and seen between packets.
    // Timer 3's reload: it overflows 13981 cycles on, from one halfword
    // transfer to the next, about 20 a tick.
    SERIAL_TIMER_RELOAD           = 65536 - 13981
};

// Makes this console, the parent, clock the transfers: timer 3's interrupt
// starts each one from now on, and the serial interrupt is switched off in IE
// and SIOCNT.
static inline void slSerialStartClocking(volatile Uint32 *siocnt, Uint8 mode)
{
    IO_WRITE16(0, &REG_IME);
    {
        Uint32 ie = REG_IE;

        IO_WRITE16((ie & ~INTR_FLAG_SERIAL) | INTR_FLAG_TIMER3, &REG_IE);
        IO_WRITE16(1, &REG_IME);
        *((volatile Sint8 *)siocnt + 1) &= ~(SIO_INTR_ENABLE >> 8);
        REG_IF                           = INTR_FLAG_SERIAL | INTR_FLAG_TIMER3;
        REG_TM3CNT                       = SERIAL_TIMER_RELOAD;
        SerialStateWork.mode             = mode;
    }
}

// The link status (LINK_STAT) from the consoles heard and SIOCNT's `control`:
// bits 0 and 1 the consoles heard from this tick, bits 8 and 9 those heard from
// since the link began, and the clocking, error and extra console bits.
static inline Sint32 slSerialGetLinkStatus(Uint32 control)
{
    Sint32 status;
    Sint32 result;

    status = SerialStateWork.currentMask | (SerialStateWork.receivedMask << 8);
    if (SerialStateWork.mode == SERIAL_MODE_CLOCKING)
        status |= LINK_STATUS_CLOCKING;
    result = slSerialAddErrorFlag(status);
    if (SIO_ID_OF(control) > 1)
        result |= LINK_STATUS_EXTRA_CONSOLE;
    return result;
}

// Resets the serial port into multiplayer mode, installs the serial and timer 3
// interrupt handlers, clears SerialStateWork and points its packet buffers into
// its storage, clears the bulk transfer state and sets SerialExchangeActive,
// which starts the per-tick exchange.
void slSerialInit(void)
{
    Uint32        interruptEnable;
    Sint32        index;
    SERIAL_STATE *state;

    IRQ_LOCK(interruptEnable);
    // Replace both interrupt handlers before configuring multiplayer transfers.
    slIntFunction(IRQ_SERIAL, 0, slSerialHandleTransferInterrupt);
    slIntFunction(IRQ_TIMER3, 0, slSerialHandleTransferInterrupt);
    REG_IME  = 0;
    REG_IE  &= (Uint16)~(INTR_FLAG_SERIAL | INTR_FLAG_TIMER3);
    if ((REG_IF & INTR_FLAG_SERIAL) != 0)
        REG_IF = INTR_FLAG_SERIAL;
    if ((REG_IF & INTR_FLAG_TIMER3) != 0)
        REG_IF = INTR_FLAG_TIMER3;
    REG_RCNT     = RCNT_GPIO_MODE;
    REG_RCNT     = RCNT_SIO_MODE;
    REG_SIOCNT   = SIO_32BIT_MODE;
    REG_RCNT     = RCNT_SIO_MODE;
    REG_SIOCNT   = SIO_MULTI_MODE;
    REG_SIOCNT16 = REG_SIOCNT16 | SIO_INTR_ENABLE | SIO_115200_BPS;
    state        = &SerialStateWork;
    REG_IME      = 1;
    DMA_FILL32(0, state, sizeof(*state));
    state->sendIndex  = -1;
    state->sendBuf[0] = (Uint16 *)(state->storage + 0);
    state->sendBuf[1] = (Uint16 *)(state->storage + SERIAL_PACKET_BYTES);
    // Each console has separate incoming, completed and pending packet buffers.
    for (index = 0; index <= 1; index++)
    {
        state->incomingBuf[index] =
            (Uint16 *)(state->storage + SERIAL_PACKET_BYTES * 2
                       + index * SERIAL_PACKET_BYTES * 3);
        state->readyBuf[index] =
            (Uint16 *)(state->storage + SERIAL_PACKET_BYTES * 3
                       + index * SERIAL_PACKET_BYTES * 3);
        state->pendingBuf[index] =
            (Uint16 *)(state->storage + SERIAL_PACKET_BYTES * 4
                       + index * SERIAL_PACKET_BYTES * 3);
    }
    REG_IME                   = 0;
    REG_IE                   |= INTR_FLAG_SERIAL;
    REG_IME                   = 1;
    SerialExchangeActive      = 1;
    LinkExchangeState         = 0;
    SerialSendSource          = 0;
    SerialSendSize            = 0;
    SerialReceiveDestination  = 0;
    SerialReceivedSize        = 0;
    slLinkBattleResetTransferState();
    IRQ_UNLOCK(interruptEnable);
}

// Lets the timer start transfers again once a link mode is set, by setting
// SerialStateWork.transferEnabled.
void slSerialEnableTransferTimer(void)
{
    SERIAL_STATE *state = &SerialStateWork;

    if (state->mode != 0)
        state->transferEnabled = 1;
}

// Unused: disables the serial and timer 3 interrupts, stops the transfer timer
// and clears SerialStateWork.transferEnabled.
void slSerialDisableTransfer(void)
{
    SERIAL_STATE *state;

    REG_IME                 = 0;
    REG_IE                 &= (Uint16)~(INTR_FLAG_SERIAL | INTR_FLAG_TIMER3);
    REG_IME                 = 1;
    REG_SIOCNT16            = SIO_MULTI_MODE | SIO_115200_BPS;
    // Timer 3 stopped, with its reload set
    REG_TM3CNT              = SERIAL_TIMER_RELOAD;
    REG_IF                  = INTR_FLAG_SERIAL | INTR_FLAG_TIMER3;
    state                   = &SerialStateWork;
    state->transferEnabled  = 0;
}

// Looks for the link partner and, once connected, does one exchange (as
// slSerialExchangePayloads).
Sint32 slSerialPollAndTransfer(void *send, void *receive)
{
    volatile Uint32 *siocnt;
    Uint32           control;

    siocnt  = &REG_SIOCNT;
    control = *siocnt;
    switch (SerialStateWork.phase)
    {
        case SERIAL_PHASE_SEARCHING:
        {
            Uint8 multiplayerId = control & SIO_ID;
            Uint8 mode;

            // The parent waits here until SIO_MULTI_SD is set with SIO_START
            // clear; a child connects at once.
            if (multiplayerId == 0
                && (mode = control & (SIO_START | SIO_MULTI_SD))
                       == SERIAL_MODE_CLOCKING)
            {
                Uint8 siPin = control & SIO_MULTI_SI;

                // SI low: this console is the parent.
                if (siPin == 0 && SerialStateWork.sendIndex == -1)
                {
                    slSerialStartClocking(siocnt, mode);
                }
            }
            else if (multiplayerId == 0)
            {
                break;
            }
            SerialStateWork.phase = SERIAL_PHASE_CONNECTED;
        }
            // Fall through.
        case SERIAL_PHASE_CONNECTED:
            slSerialCollectReceivedPayloads(receive);
            slSerialPrepareSendPacket(send);
            break;
    }

    SerialStateWork.packetNumber++;
    return slSerialGetLinkStatus(control);
}

// As slSerialPollAndTransfer, without exchanging data: slSynch() calls it once
// a tick while SerialExchangeActive is set, and the VBlank handler does the
// exchange.
Sint32 slSerialPollStatus(void)
{
    volatile Uint32 *siocnt;
    Uint32           control;

    siocnt  = &REG_SIOCNT;
    control = *siocnt;
    if (SerialStateWork.phase == SERIAL_PHASE_SEARCHING)
    {
        Uint8 mode = control & (SIO_START | SIO_MULTI_SD);

        if (mode == SERIAL_MODE_CLOCKING)
        {
            Uint8 siPin = control & SIO_MULTI_SI;

            // SI low: this console is the parent.
            if (siPin == 0 && SerialStateWork.sendIndex == -1)
            {
                slSerialStartClocking(siocnt, mode);
            }
            SerialStateWork.phase = SERIAL_PHASE_CONNECTED;
        }
        SerialStateWork.packetNumber++;
    }

    return slSerialGetLinkStatus(control);
}

// Once connected (SERIAL_PHASE_CONNECTED), gathers the received payloads into
// `receive` and builds the next packet from `send`. Called by the VBlank
// handler while SerialExchangeActive is set, which stores the result in
// LinkStatusWork. Returns the link status:
//       bits 0 and 1 : consoles 0 and 1 heard from this tick
//       0x80         : this console clocks the transfers (LINK_STATUS_CLOCKING)
//       bits 8 and 9 : consoles 0 and 1 heard from since the link began
//       0x1000       : the last transfer interrupt found SIOCNT's error bit
//                                      set (LINK_STATUS_ERROR)
//       0x2000       : SIOCNT's multiplayer id is 2 or more
// So LINK_STATUS_HEARD_BOTH is what the block transfer and
// slSerialWaitForStatusMask(LINK_STATUS_HEARD_BOTH) wait for.
Sint32 slSerialExchangePayloads(void *send, void *receive)
{
    volatile Uint32 *siocnt;
    Uint32           control;

    siocnt  = &REG_SIOCNT;
    control = *siocnt;
    if (SerialStateWork.phase == SERIAL_PHASE_CONNECTED)
    {
        slSerialCollectReceivedPayloads(receive);
        slSerialPrepareSendPacket(send);
        SerialStateWork.packetNumber++;
    }
    return slSerialGetLinkStatus(control);
}

// Builds the packet to send in sendBuf[0]: [0] the packet number, [1] the
// consoles not yet heard from, [2] the checksum and [4] the 24-byte payload.
void slSerialPrepareSendPacket(void *payload)
{
    SERIAL_STATE *serial;
    Uint32        i;
    Uint32        sum;

    serial = &SerialStateWork;
    {
        Uint8 *packet;
        Uint8  currentMask;
        Uint8  receivedMask;

        packet                  = (Uint8 *)serial->sendBuf[0];
        packet[0]               = serial->packetNumber;
        currentMask             = serial->currentMask;
        receivedMask            = serial->receivedMask;
        sum                     = 0;
        packet[1]               = receivedMask ^ currentMask;
        *(Uint16 *)(packet + 2) = sum;
        slDMAXCopy(payload,
                   packet + 4,
                   DMA_COPY_WORDS(SERIAL_PAYLOAD_BYTES / 4),
                   REG_DMA3);
    }
    {
        Uint16 *packet;
        Uint32  halfword;

        packet = serial->sendBuf[0];
        for (i = 0; i < SERIAL_PACKET_HALFWORDS; i++)
        {
            halfword = *packet;
            packet++;
            sum += halfword;
        }
    }
    {
        Uint16 **sendBuffers                        = serial->sendBuf;

        ((SERIAL_PACKET *)sendBuffers[0])->checksum = ~sum;
    }

    // Stop timer 3, rewind the send position and start the timer again
    if (serial->mode != 0)
        REG_TM3CNT_H = 0;
    serial->sendIndex = -1;
    if (serial->mode != 0 && serial->transferEnabled != 0)
        REG_TM3CNT_H = TIMER_ENABLE | TIMER_INTR_ENABLE;
}

// Swaps in the packets the interrupt handler finished, then copies the payload
// of each one whose checksum is good to `payload` (24 bytes per console), and
// records the consoles heard from in currentMask and receivedMask.
Uint8 slSerialCollectReceivedPayloads(void *payload)
{
    Uint8   flags[8];
    Sint32  i;
    Uint32  k;
    Uint16 *packet;
    Uint16 *swap;
    Sint32  sum;

    *(Uint32 *)&flags[4] = 0;
    // Swap completed buffers with interrupts masked, then validate outside it.
    IO_WRITE16(0, &REG_IME);
    for (i = 0; i <= 3; i++)
    {
        swap                          = SerialStateWork.pendingBuf[i];
        SerialStateWork.pendingBuf[i] = SerialStateWork.readyBuf[i];
        SerialStateWork.readyBuf[i]   = swap;
    }
    *(Uint32 *)flags = *(Uint32 *)SerialStateWork.channelFlags;
    *(Uint32 *)SerialStateWork.channelFlags = 0;
    IO_WRITE16(1, &REG_IME);
    SerialStateWork.currentMask = 0;
    for (i = 0; i <= 1; i++)
    {
        packet = SerialStateWork.pendingBuf[i];
        sum    = 0;
        for (k = 0; k < SERIAL_PACKET_HALFWORDS; k++)
            sum += packet[k];
        // A good packet's halfwords, its complemented checksum included, sum to
        // 0xffff.
        if (flags[i] == SERIAL_CHANNEL_PACKET_COMPLETE && (Sint16)sum == -1)
        {
            slDMAXCopy(SerialStateWork.pendingBuf[i] + 2,
                       (Uint8 *)payload + i * SERIAL_PAYLOAD_BYTES,
                       DMA_COPY_WORDS(6),
                       REG_DMA3);
            SerialStateWork.currentMask |= 1 << i;
        }
        // Complementing a halfword spoils the sum, so a buffer that comes round
        // again unchanged is never taken twice
        if ((Sint16)sum == -1)
            SerialStateWork.pendingBuf[i][1] =
                ~SerialStateWork.pendingBuf[i][1];
    }
    SerialStateWork.receivedMask |= SerialStateWork.currentMask;
    return SerialStateWork.currentMask;
}

// The serial and timer 3 interrupt, installed by slSerialInit: each one moves a
// halfword.
void slSerialHandleTransferInterrupt(void)
{
    Uint16           received[4];
    volatile Uint32 *sioControl;
    Sint32           channel;

    // The four consoles' halfwords, SIOMULTI0 to 3. UB: the Uint16 array is
    // written through one doubleword store
#if FIX_TYPE_PUNNING
    {
        volatile Uint16 *multi = (volatile Uint16 *)REG_SIODATA32;

        received[0]            = multi[0];
        received[1]            = multi[1];
        received[2]            = multi[2];
        received[3]            = multi[3];
    }
#else
    *(Uint64 *)received = *(volatile Uint64 *)REG_SIODATA32;
#endif
    sioControl                    = &REG_SIOCNT;
    // A packet heard while SIO_ERROR is set is refused (SERIAL_CHANNEL_ERROR,
    // below).
    SerialStateWork.transferError = SIO_ERROR_OF(*sioControl);

    if (SerialStateWork.sendIndex == -1)
    {
        Uint32  idleWord = SERIAL_IDLE_HALFWORD;
        Uint16 *swap;

        ((volatile Uint16 *)sioControl)[1] = idleWord;
        swap                               = SerialStateWork.sendBuf[1];
        SerialStateWork.sendBuf[1]         = SerialStateWork.sendBuf[0];
        SerialStateWork.sendBuf[0]         = swap;
    }
    else if (SerialStateWork.sendIndex >= 0)
    {
        ((volatile Uint16 *)sioControl)[1] =
            SerialStateWork.sendBuf[1][SerialStateWork.sendIndex];
    }
    if (SerialStateWork.sendIndex <= SERIAL_PACKET_HALFWORDS)
        SerialStateWork.sendIndex++;

    // Hand complete packets to the tick code without overwriting its buffers.
    for (channel = 0; channel <= 1; channel++)
    {
        Sint32  receiveIndex;
        Uint16 *incoming;

        if (received[channel] == SERIAL_IDLE_HALFWORD
            && SerialStateWork.receiveIndex[channel] >= SERIAL_PACKET_HALFWORDS)
        {
            SerialStateWork.receiveIndex[channel] = -1;
        }
        else
        {
            receiveIndex           = SerialStateWork.receiveIndex[channel];
            incoming               = SerialStateWork.incomingBuf[channel];
            incoming[receiveIndex] = received[channel];
            if (receiveIndex == SERIAL_PACKET_HALFWORDS - 1)
            {
                Uint16 *swap = SerialStateWork.readyBuf[channel];

                SerialStateWork.readyBuf[channel]    = incoming;
                SerialStateWork.incomingBuf[channel] = swap;
                SerialStateWork.channelFlags[channel] |=
                    SERIAL_CHANNEL_PACKET_COMPLETE;
            }
        }
        if (SerialStateWork.transferError != 0)
            SerialStateWork.channelFlags[channel] |= SERIAL_CHANNEL_ERROR;
        if (SerialStateWork.receiveIndex[channel] <= SERIAL_PACKET_HALFWORDS)
            SerialStateWork.receiveIndex[channel]++;
    }

    // The console that clocks the transfers starts the next one, and restarts
    // timer 3 so its count reloads
    if (SerialStateWork.mode == SERIAL_MODE_CLOCKING)
    {
        REG_TM3CNT_H  = 0;
        REG_SIOCNT16 |= SIO_START;
        REG_TM3CNT_H  = TIMER_ENABLE | TIMER_INTR_ENABLE;
    }
}

// Clears SerialExchangeActive, which stops the per-tick exchange, and removes
// the link interrupt handlers.
void slSerialRemoveIRQHandlers(void)
{
    SerialExchangeActive = 0;
    slIntFunction(IRQ_SERIAL, 0, 0);
    slIntFunction(IRQ_TIMER3, 0, 0);
}

// Waits a tick at a time until every status bit in `mask` is set in
// LinkStatusWork, then returns this console's multiplayer id.
Uint32 slSerialWaitForStatusMask(Sint32 mask)
{
    while ((mask & LinkStatusWork) != mask)
    {
        slSynch(1);
    }
    return SIO_ID_OF(REG_SIOCNT);
}

// Starts sending `size` bytes from `src` to the partner in 20-byte blocks: sets
// the send source, size and block number that slSerialStepBlockTransfer works
// from.
Sint32 slSerialStartSend(void *src, Sint32 size)
{
    SERIAL_TRANSFER_STATE *state = &SerialTransfer;
    Uint32                 savedInterruptMaster;
    SERIAL_BLOCK_CONTROL   start;

    if (SerialSendSource != 0)
        return -1;
    IRQ_LOCK(savedInterruptMaster);
    start.bits        = SERIAL_BLOCK_BITS(1, SERIAL_STATUS_RUNNING);
    state->status     = start.bytes.status;
    SerialSendSource  = (Sint32)src;
    SerialSendSize    = size;
    SerialBlockNumber = 0;
    state->active     = start.bytes.active;
    IRQ_UNLOCK(savedInterruptMaster);
    return 0;
}

// Starts receiving the partner's blocks into `dest`: sets the receive
// destination and clears the received size.
Sint32 slSerialStartReceive(void *dest)
{
    SERIAL_TRANSFER_STATE *state = &SerialTransfer;
    Uint32                 savedInterruptMaster;
    SERIAL_BLOCK_CONTROL   start;

    if (SerialReceiveDestination != 0)
        return -1;
    IRQ_LOCK(savedInterruptMaster);
    start.bits               = SERIAL_BLOCK_BITS(1, SERIAL_STATUS_RUNNING | 1);
    state->status            = start.bytes.status;
    SerialReceiveDestination = (Sint32)dest;
    SerialReceivedSize       = 0;
    state->active            = start.bytes.active;
    SerialBlockNumber        = 0;
    IRQ_UNLOCK(savedInterruptMaster);
    return 0;
}

// Each waits a tick at a time until `pending` is 0, giving up after
// SERIAL_TRANSFER_TIMEOUT_TICKS: the send, then the receive.
#define SERIAL_DEFINE_WAIT(name, pending)                                      \
    void name(void)                                                            \
    {                                                                          \
        Uint32 count = 0;                                                      \
        if (pending != 0)                                                      \
        {                                                                      \
            do                                                                 \
            {                                                                  \
                slSynch(1);                                                    \
                count++;                                                       \
            } while (count < SERIAL_TRANSFER_TIMEOUT_TICKS && pending != 0);   \
        }                                                                      \
    }

// Waits for the send in progress to finish.
SERIAL_DEFINE_WAIT(slSerialWaitForSend, SerialSendSource)
// Waits for the receive in progress to finish.
SERIAL_DEFINE_WAIT(slSerialWaitForReceive, SerialReceiveDestination)

// Waits until both the send and the receive have finished, giving up after
// SERIAL_TRANSFER_TIMEOUT_TICKS. Reached through the stub table.
void slSerialWaitForTransfers(void)
{
    Uint32 count;

    count = 0;
    while (SerialSendSource != 0 || SerialReceiveDestination != 0)
    {
        slSynch(1);
        count++;
        if (count >= SERIAL_TRANSFER_TIMEOUT_TICKS)
            return;
    }
}

// Returns bit 0 while a send runs and bit 1 while a receive runs. The link
// battle and the Battle Arena poll it between ticks.
Sint32 slSerialGetActiveTransfers(void)
{
    Sint32 flags;

    flags = 0;
    if (SerialSendSource != 0)
    {
        flags = 1;
    }
    if (SerialReceiveDestination != 0)
    {
        flags |= 2;
    }
    return flags;
}

// slSerialResetTransferState as a function, for the link set-up and a link
// battle that fails.
void slLinkBattleResetTransferState(void)
{
    slSerialResetTransferState();
}

// Runs each VBlank after the exchange, called by slVBlankHandler: moves the
// bulk transfer on by one 20-byte block each way.
void slSerialStepBlockTransfer(void)
{
    SERIAL_TRANSFER_STATE *peer;
    Uint32                 id;
    SERIAL_TRANSFER_STATE *own;
    Uint32                 gap;
    SERIAL_BLOCK_CONTROL   ack;

    // The partner's payload: of multiplayer ids 0 and 1, the one not ours
    id       = ~(SIO_ID_OF(REG_SIOCNT)) & 1;
    ack.bits = SERIAL_BLOCK_BITS(1, 0);
    own      = &SerialTransfer;
    peer     = &SerialPeerPayloads[id];
    // Both consoles must have been heard from this tick
    if ((LinkStatusWork & LINK_STATUS_HEARD_BOTH) != LINK_STATUS_HEARD_BOTH)
        return;
    // Receiving advances only when the peer presents the expected block number.
    // peerFlags is the sender's block kind, an SERIAL_SEND_STATE.
    if (SerialReceiveDestination != 0)
    {
        if (own->flags == SERIAL_RECEIVE_ACTIVE
            && (Uint8)(peer->peerFlags - SERIAL_SEND_MORE)
                   <= SERIAL_SEND_LAST - SERIAL_SEND_MORE)
        {
            if (peer->active == (SerialBlockNumber & SERIAL_BLOCK_NUMBER_MASK))
            {
                own->active = 0;
                switch (peer->peerFlags)
                {
                    case SERIAL_SEND_MORE:
                        // A block with more to come: store it and move on
                        slDMAXCopy(peer->payload,
                                   (void *)SerialReceiveDestination,
                                   DMA_COPY_WORDS(5),
                                   REG_DMA3);
                        SerialReceiveDestination += SERIAL_BLOCK_BYTES;
                        SerialReceivedSize       += SERIAL_BLOCK_BYTES;
                        own->status = (own->status + 1) | SERIAL_STATUS_RUNNING;
                        break;
                    case SERIAL_SEND_LAST:
                        // The last block: store it and report the receive
                        // finished
                        slDMAXCopy(peer->payload,
                                   (void *)SerialReceiveDestination,
                                   DMA_COPY_WORDS(5),
                                   REG_DMA3);
                        SerialReceivedSize += SERIAL_BLOCK_BYTES;
                        own->flags          = SERIAL_RECEIVE_DONE;
                        own->status         = ack.bytes.status;
                        own->active         = ack.bytes.active;
                        break;
                }
                SerialBlockNumber =
                    (SerialBlockNumber + 1) & SERIAL_BLOCK_NUMBER_MASK;
            }
            else if (SerialBlockNumber & SERIAL_BLOCK_REWIND)
            {
                // Out of step and already asked: bit 7 of active is the request
                // to rewind to the block number in its low bits
                if (own->active & SERIAL_BLOCK_REWIND)
                {
                    own->active = ack.bytes.active;
                }
                else if (own->active == ack.bytes.active)
                {
                    own->active        = 0;
                    SerialBlockNumber &= SERIAL_BLOCK_NUMBER_MASK;
                }
            }
            else
            {
                own->active        = SerialBlockNumber | SERIAL_BLOCK_REWIND;
                SerialBlockNumber |= SERIAL_BLOCK_REWIND;
            }
        }
        else
        {
            own->active = 0;
        }
    }
    // A peer behind our block number requests a rewind before the next block.
    if (SerialSendSource != 0)
    {
        if (peer->flags == SERIAL_RECEIVE_ACTIVE)
        {
            if (peer->active & SERIAL_BLOCK_REWIND)
            {
                gap = (SerialBlockNumber - peer->active)
                    & SERIAL_BLOCK_NUMBER_MASK;
                SerialSendSource  -= gap * SERIAL_BLOCK_BYTES;
                SerialSendSize    += gap * SERIAL_BLOCK_BYTES;
                SerialBlockNumber -= gap;
                SerialBlockNumber &= SERIAL_BLOCK_NUMBER_MASK;
            }
            // Send the next block, marked as the last when it empties the size
            if (SerialSendSize != 0)
            {
                slDMAXCopy((void *)SerialSendSource,
                           own->payload,
                           DMA_COPY_WORDS(5),
                           REG_DMA3);
                SerialSendSize -= SERIAL_BLOCK_BYTES;
                if (SerialSendSize != 0)
                {
                    own->peerFlags = SERIAL_SEND_MORE;
                    own->active = SerialBlockNumber & SERIAL_BLOCK_NUMBER_MASK;
                    SerialSendSource += SERIAL_BLOCK_BYTES;
                }
                else
                {
                    own->peerFlags = SERIAL_SEND_LAST;
                    own->active = SerialBlockNumber & SERIAL_BLOCK_NUMBER_MASK;
                    SerialSendSource += SERIAL_BLOCK_BYTES;
                }
                SerialBlockNumber =
                    (SerialBlockNumber + 1) & SERIAL_BLOCK_NUMBER_MASK;
            }
        }
        // The partner has stored the last block: the send is finished
        if (own->peerFlags == SERIAL_SEND_LAST
            && peer->flags == SERIAL_RECEIVE_DONE)
        {
            SerialSendSource = 0;
            own->peerFlags   = SERIAL_SEND_IDLE;
            own->active      = 1;
        }
    }
    // flags tells the partner this side is receiving or has received the last
    // block; the receive ends once the partner has seen that
    if (own->flags == SERIAL_RECEIVE_DONE)
    {
        if (peer->peerFlags != SERIAL_SEND_LAST)
        {
            SerialReceiveDestination = 0;
            own->flags               = SERIAL_RECEIVE_IDLE;
        }
    }
    else
    {
        own->flags = SERIAL_RECEIVE_IDLE;
        if (SerialReceiveDestination != 0)
            own->flags = SERIAL_RECEIVE_ACTIVE;
    }
}

// An empty function the link test calls to waste time.
void slSerialTestDelay(void)
{
}

// The link test's block: LINK_TEST_TILES tiles' worth of bytes, shown from tile
// LINK_TEST_TILE of character block 0.
#define LINK_TEST_BYTES         640
#define LINK_TEST_TILES         (LINK_TEST_BYTES / TILE_SIZE_4BPP)
#define LINK_TEST_TILE          (2 * BG_SCREEN_SIZE / TILE_SIZE_4BPP)
// What B sends: the cartridge's bytes from 4 KB in, where A sends its first.
#define LINK_TEST_SECOND_SOURCE ((Uint32)RomStart + 4096)

// A link cable test left in the game: it shows a row of tiles, receives blocks
// into the map grid metatile buffer and shows them as tiles, and sends a part
// of the ROM when A or B is held.
void slSerialTestRun(void)
{
    Uint16 *tile;
    Sint32  value;
    Sint32  n;
    Sint32  delay;

    slSoundPlayStub(MUS_PALACE_THEME);
    slSerialInit();
    // Row 16, columns 0 to 19: the received tiles in WINDOW_PALETTE.
    n    = LINK_TEST_TILES - 1;
    tile = (Uint16 *)BG_SCREEN_BLOCK(DEBUG_TEXT_SCREEN_BLOCK)
         + 16 * BG_SCREEN_WIDTH + LINK_TEST_TILES - 1;
    value = (Sint16)(BG_TILE_PALETTE(WINDOW_PALETTE)
                     | (LINK_TEST_TILE + LINK_TEST_TILES - 1));
    do
    {
        n--;
        *tile = value;
        tile--;
        value--;
    } while (n >= 0);
    CPU_FILL32(0, MapGridMetatileBuffer, 1024);
    slSerialWaitForStatusMask(LINK_STATUS_HEARD_BOTH);
restart:
    slSerialStartReceive(MapGridMetatileBuffer);
    for (;;)
    {
        if (PerData & KEY_A)
            slSerialStartSend((void *)CartStart, LINK_TEST_BYTES);
        if (PerData & KEY_B)
            slSerialStartSend((void *)LINK_TEST_SECOND_SOURCE, LINK_TEST_BYTES);
        if (PerData & KEY_START)
        {
            for (delay = 0; delay < 10000; delay++)
            {
                slSerialTestDelay();
            }
        }
        if (SerialReceiveDestination == 0)
        {
            slDMAXCopy(MapGridMetatileBuffer,
                       BG_CHAR_BLOCK(0) + LINK_TEST_TILE * TILE_SIZE_4BPP,
                       DMA_COPY_WORDS(LINK_TEST_BYTES / 4),
                       REG_DMA3);
            goto restart;
        }
        slSynch(1);
    }
}

// Unused: a word and two strings for a link test, which nothing reads.
UNUSED const Uint32 LinkTestWord    = 0;
UNUSED const Uint8  LinkTestDataA[] = "Trans Data A: This is a pen.";
UNUSED const Uint8  LinkTestDataB[] = "Trans Data B: Hello world.";
