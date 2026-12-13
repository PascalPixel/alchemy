#ifndef ALCHEMY_ENGINE_SERIAL_BLOCK_H
#define ALCHEMY_ENGINE_SERIAL_BLOCK_H

#include "system/serial.h"

// The first halfword of a block transfer payload on the link cable.
// The two bytes in SERIAL_TRANSFER_STATE are updated separately, since a
// rewind changes active without clearing the receive count in status.
typedef union SERIAL_BLOCK_CONTROL
{
    Uint16 bits;

    struct
    {
        Uint8 active;
        Uint8 status;
    } __attribute__((packed)) bytes;
} __attribute__((packed, aligned(2))) SERIAL_BLOCK_CONTROL;

STATIC_ASSERT(sizeof(SERIAL_BLOCK_CONTROL)
              == offsetof(SERIAL_TRANSFER_STATE, flags));
STATIC_ASSERT(offsetof(SERIAL_BLOCK_CONTROL, bytes.active)
              == offsetof(SERIAL_TRANSFER_STATE, active));
STATIC_ASSERT(offsetof(SERIAL_BLOCK_CONTROL, bytes.status)
              == offsetof(SERIAL_TRANSFER_STATE, status));

#define SERIAL_BLOCK_BITS(active, status) ((active) | ((status) << 8))

#endif
