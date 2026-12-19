#ifndef ALCHEMY_EFFECT_SPRITES_H
#define ALCHEMY_EFFECT_SPRITES_H

// Object tiles, sprite allocation and access to OAM attributes.

#include "battle_effect_internal.h"
#include "field/sprite.h"

void *
btEffectSpriteAcquire(Sint32 width, Sint32 height, Uint32 shape, Sint32 mode);
void          *btEffectSpriteCreateWithTiles(Sint32 width,
                                             Sint32 height,
                                             Sint32 attributes,
                                             Sint32 flags);

SPR_ANIMATION *btAnimationObjectAllocateEmpty(void);

// OAM attribute 2. Charon combines a palette with each shard tile.
// Cruel Ruin also updates the priority in the high byte.
typedef union EFFECT_OBJ_ATTR2
{
    struct
    {
        Uint16 tile     : 10;
        Uint16 priority : 2;
        Uint16 palette  : 4;
    } __attribute__((packed)) bits;

    Uint16                    all;
    Uint8                     bytes[2];
} __attribute__((packed, aligned(2))) EFFECT_OBJ_ATTR2;

STATIC_ASSERT(sizeof(EFFECT_OBJ_ATTR2) == 2);

// The VRAM address of a sprite's tiles, from its VRAM cache entry.
#define OBJ_TILES(sprite)                                                      \
    (OBJ_VRAM0 + VramCacheEntries[((SPR *)(sprite))->slot].offset)

// The bytes of a 32x32 sprite's tiles in 256 colours, and in 16.
#define OBJ_32X32_8BPP_BYTES (32 * 32)
#define OBJ_32X32_4BPP_BYTES (32 * 32 / 2)
// The bytes of a 64x64 sprite's tiles in 256 colours.
#define OBJ_64X64_8BPP_BYTES (64 * 64)

// The 64x64 stamp Haures draws in 256 colours: the VRAM address of its sprite's
// tiles, two words before the state's end, past what struct BATTLE_EFFECT_STATE
// names, and the picture drawn for them, the 4 KB before transferMode.
#define STAMP_TILES(state)                                                     \
    (*(Uint32 *)((Uint8 *)(state) + BATTLE_EFFECT_STATE_SIZE                   \
                 - 2 * sizeof(Uint32)))
#define STAMP_CANVAS(state)                                                    \
    ((Uint8 *)(state) + offsetof(BATTLE_EFFECT_STATE, transferMode)            \
     - OBJ_64X64_8BPP_BYTES)
void btEffectProcessPendingStampTransfer(void);

#endif
