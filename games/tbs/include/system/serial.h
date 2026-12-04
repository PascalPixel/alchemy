#ifndef ALCHEMY_SYSTEM_SERIAL_H
#define ALCHEMY_SYSTEM_SERIAL_H

// Serial I/O registers and the link cable runtime state.

#include "types.h"
#include "static_assert.h"

// The serial data: the 32-bit mode's word, or multiplayer's four received
// halfwords.
#define REG_SIODATA32         ((volatile Uint32 *)0x04000120)
// Serial control read as a word, with SIODATA8 above it.
#define REG_SIOCNT            (*(volatile Uint32 *)0x04000128)
// Serial control alone.
#define REG_SIOCNT16          (*(volatile Uint16 *)0x04000128)
// The 8-bit mode's data, which multiplayer mode sends from.
#define REG_SIODATA8          (*(volatile Uint16 *)0x0400012a)

// The serial port's mode.
#define REG_RCNT              (*(volatile Uint16 *)0x04000134)

// SIOCNT flags.

// Multiplayer's fastest baud rate.
#define SIO_115200_BPS        0x0003
// Multiplayer: this console's SI pin, clear on the parent.
#define SIO_MULTI_SI          0x0004
// Multiplayer: every console is ready.
#define SIO_MULTI_SD          0x0008
// Multiplayer: this console's id, 0 the parent.
#define SIO_ID                0x0030
// SIO_ID's lowest bit.
#define SIO_ID_SHIFT          4
// The multiplayer id (SIO_ID) in a SIOCNT value, taken out by shifts.
#define SIO_ID_OF(control)    (((control) << 26) >> 30)
// Multiplayer: the last transfer failed.
#define SIO_ERROR             0x0040
// The SIO_ERROR bit of a SIOCNT value, taken out by shifts as SIO_ID_OF takes
// the id.
#define SIO_ERROR_OF(control) (((control) << 25) >> 31)
// Starts a transfer; set while one runs.
#define SIO_START             0x0080
// Normal mode, 32 bits a transfer.
#define SIO_32BIT_MODE        0x1000
// Multiplayer mode.
#define SIO_MULTI_MODE        0x2000
// An interrupt when a transfer ends.
#define SIO_INTR_ENABLE       0x4000

// RCNT's mode: 0 leaves the port to SIOCNT's serial modes; bit 15 alone makes
// it general-purpose pins.
#define RCNT_SIO_MODE         0x0000
// The port as general-purpose pins.
#define RCNT_GPIO_MODE        0x8000

// The serial group. The link cable's runtime: serial packets, registers and
// transfer state. A link cable packet: its packet number, the consoles not yet
// heard from, its checksum and a 24-byte payload.
typedef struct SERIAL_PACKET
{
    Uint8  packetNumber;    // SERIAL_STATE's packet number when the packet was
                            // built
    Uint8  missingMask;     // The consoles heard from before but not this tick
                            // (receivedMask ^ currentMask); a receiver
                            // complements it once the checksum is good.
    Uint16 checksum;        // The complement of the sum of the packet's first
                            // 14 halfwords, taken with this field 0.
    Uint8  payload[24];
    Uint8  reservedTail[4]; // Past the 14 halfwords sent; never written.
} SERIAL_PACKET;

STATIC_ASSERT(sizeof(SERIAL_PACKET) == 32);
STATIC_ASSERT(offsetof(SERIAL_PACKET, packetNumber) == 0);
STATIC_ASSERT(offsetof(SERIAL_PACKET, missingMask) == 1);
STATIC_ASSERT(offsetof(SERIAL_PACKET, checksum) == 2);
STATIC_ASSERT(offsetof(SERIAL_PACKET, payload) == 4);
STATIC_ASSERT(offsetof(SERIAL_PACKET, reservedTail) == 28);

// SERIAL_STATE.phase.
typedef enum SERIAL_PHASE
{
    SERIAL_PHASE_SEARCHING = 0, // looking for the partner
    SERIAL_PHASE_CONNECTED = 1
} SERIAL_PHASE;

// SERIAL_STATE.mode: how this console takes part in the link.
typedef enum SERIAL_MODE
{
    SERIAL_MODE_CHILD    = 0,
    // SIO_MULTI_SD alone of SIOCNT's SIO_START and SIO_MULTI_SD: this console
    // armed timer 3 and clocks the transfers.
    SERIAL_MODE_CLOCKING = SIO_MULTI_SD
} SERIAL_MODE;

// The link status bits slSerialExchangePayloads returns.
typedef enum LINK_STAT
{
    LINK_STATUS_HEARD_BOTH    = 3,      // both consoles heard from this tick
    LINK_STATUS_CLOCKING      = 0x80,   // this console clocks the transfers
    LINK_STATUS_ERROR         = 0x1000, // last transfer IRQ found SIOCNT's
                                        // SIO_ERROR bit set
    LINK_STATUS_EXTRA_CONSOLE = 0x2000  // SIOCNT's multiplayer id is 2 or more
} LINK_STAT;

// The bytes of one packet buffer in SERIAL_STATE.storage.
#define SERIAL_PACKET_BYTES 32

// The link cable's runtime: its mode and phase, the consoles heard from, the
// send position and the packet buffers the interrupt handler fills.
typedef struct SERIAL_STATE
{
    Uint8   mode;                             // An SERIAL_MODE;
                                              // SERIAL_MODE_CLOCKING adds
                                              // LINK_STATUS_CLOCKING to the
                                              // link status.
    Uint8   phase;                            // An SERIAL_PHASE.
    Uint8   receivedMask;                     // The consoles heard from since
                                              // the link began.
    Uint8   currentMask;                      // The consoles heard from this
                                              // tick.
    Uint8   channelFlags[4];                  // Each console's
                                              // SERIAL_CHANNEL_FLAG bits, set
                                              // by the transfer interrupt and
                                              // cleared each tick.
    Uint8   transferEnabled;                  // Nonzero lets a new packet
                                              // restart timer 3.
    Uint8   transferError;                    // SIOCNT's error bit (SIO_ERROR),
                                              // which multiplayer mode sets
                                              // when a transfer fails, copied
                                              // by each transfer interrupt;
                                              // nonzero adds LINK_STATUS_ERROR
                                              // to the link status and refuses
                                              // the packets heard meanwhile.
    Uint8   reservedAfterError;
    Uint8   packetNumber;                     // The packet number, counted up
                                              // each tick once connected.
    Uint8   reservedAfterPacketNumber[8];
    Sint32  sendIndex;                        // The halfword of sendBuf[1] sent
                                              // next; -1 between packets, when
                                              // sl_serial.c's
                                              // SERIAL_IDLE_HALFWORD is sent
                                              // and the two send buffers swap.
    Sint32  receiveIndex[2];                  // Each console's next halfword in
                                              // its incomingBuf; -1 after an
                                              // idle sl_serial.c's
                                              // SERIAL_IDLE_HALFWORD.
    Uint8   reservedAfterReceiveIndex[8];
    Uint16 *sendBuf[2];                       // The packet being built ([0])
                                              // and the packet being sent
                                              // ([1]).
    Uint16 *incomingBuf[4];                   // Each console's packet being
                                              // received; two are used.
    Uint16 *readyBuf[4];                      // Each console's last complete
                                              // packet, swapped in by the
                                              // interrupt.
    Uint16 *pendingBuf[4];                    // The packets the tick code
                                              // checks and copies, swapped with
                                              // readyBuf each tick.
    Uint8   storage[SERIAL_PACKET_BYTES * 8]; // The buffers' memory: two
                                              // 32-byte send buffers, then 96
                                              // bytes a console for its
                                              // incoming, ready and pending
                                              // packets.
} SERIAL_STATE;

STATIC_ASSERT(sizeof(SERIAL_STATE) == 352);
STATIC_ASSERT(offsetof(SERIAL_STATE, mode) == 0);
STATIC_ASSERT(offsetof(SERIAL_STATE, transferEnabled) == 8);
STATIC_ASSERT(offsetof(SERIAL_STATE, sendIndex) == 20);
STATIC_ASSERT(offsetof(SERIAL_STATE, storage) == 96);

// SERIAL_STATE.channelFlags: what the transfer interrupts saw of a console's
// packets since the last tick.
typedef enum SERIAL_CHANNEL_FLAG
{
    SERIAL_CHANNEL_PACKET_COMPLETE = 1, // Its fourteenth halfword arrived.
    // A transfer interrupt found SIOCNT's error bit (SIO_ERROR) set.
    SERIAL_CHANNEL_ERROR           = 2
} SERIAL_CHANNEL_FLAG;

// SERIAL_TRANSFER_STATE.flags: how far this console's receive has got.
typedef enum SERIAL_RECEIVE_STATE
{
    SERIAL_RECEIVE_IDLE   = 0,
    SERIAL_RECEIVE_ACTIVE = 1,
    SERIAL_RECEIVE_DONE   = 2 // the last block taken
} SERIAL_RECEIVE_STATE;

// SERIAL_TRANSFER_STATE.peerFlags: the kind of block this console sends.
typedef enum SERIAL_SEND_STATE
{
    SERIAL_SEND_IDLE = 0,
    SERIAL_SEND_MORE = 1, // a block with more to follow
    SERIAL_SEND_LAST = 2
} SERIAL_SEND_STATE;

// SERIAL_TRANSFER_STATE.active and SerialBlockNumber hold a block number in
// their low seven bits, counting up and wrapping; the receiver's, with bit 7
// set, asks the sender to rewind to that block (slSerialStepBlockTransfer).
#define SERIAL_BLOCK_NUMBER_MASK 0x7f
// Bit 7: rewind to the block number.
#define SERIAL_BLOCK_REWIND      0x80
// SERIAL_TRANSFER_STATE.status's bit 7, set when a send or receive starts; the
// receiver counts its blocks in the low bits (slSerialStepBlockTransfer).
#define SERIAL_STATUS_RUNNING    0x80

// A console's block transfer state, exchanged with the partner each VBlank: its
// block number, its status and flags, and a 20-byte block.
typedef struct SERIAL_TRANSFER_STATE
{
    Uint8 active;      // The number of the block in payload; as receiver, the
                       // one it expects with bit 7 set to ask for a resend; 1
                       // when a transfer starts.
    Uint8 status;      // SERIAL_STATUS_RUNNING when started, plus 1 for a
                       // receive; the receiver counts blocks (status + 1, with
                       // bit 7) and sets 0 after the last.
    Uint8 flags;       // The receive state, an SERIAL_RECEIVE_STATE.
    Uint8 peerFlags;   // The send state, an SERIAL_SEND_STATE.
    Uint8 payload[20]; // One block of the data sent.
} SERIAL_TRANSFER_STATE;

STATIC_ASSERT(sizeof(SERIAL_TRANSFER_STATE) == 24);
STATIC_ASSERT(offsetof(SERIAL_TRANSFER_STATE, active) == 0);
STATIC_ASSERT(offsetof(SERIAL_TRANSFER_STATE, status) == 1);
STATIC_ASSERT(offsetof(SERIAL_TRANSFER_STATE, flags) == 2);
STATIC_ASSERT(offsetof(SERIAL_TRANSFER_STATE, peerFlags) == 3);
STATIC_ASSERT(offsetof(SERIAL_TRANSFER_STATE, payload) == 4);

#endif
