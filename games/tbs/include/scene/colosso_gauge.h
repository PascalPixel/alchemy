#ifndef ALCHEMY_COLOSSO_GAUGE_H
#define ALCHEMY_COLOSSO_GAUGE_H

// The Colosso race gauge's sprites and state.

#include "fixed_math.h"
#include "static_assert.h"
#include "types.h"

// One sprite of the race gauge's list: a link word, its position and shape
// attributes, and its tile.
typedef struct COLOSSO_GAUGE_SPR
{
    Sint32 link;      // written 0; slOAMAddSpriteAtDepth links the queue
                      // through it
    Sint32 attribute; // OAM attributes 0 and 1: y | x << 16 | shape and size
                      // bits
    Sint32 tile;      // OAM attribute 2: the tile, with palette 14 and priority
                      // 1
} COLOSSO_GAUGE_SPR;

// The Colosso race gauge's state at the start of the race's heap slot
// (HEAP_SLOT_COLOSSO_RACE): its sprites, how far it has slid down, the racers
// and the finish.
typedef struct COLOSSO_GAUGE_STATE
{
    COLOSSO_GAUGE_SPR sprites[18];        // The bar, its ends and the racers'
                                          // marks: 2 * segments + 6 sprites,
                                          // all 18 for Colosseum Final 3's six
                                          // segments.
    Sint16            vramBlock;          // The VRAM cache entry holding the
                                          // gauge's tiles: released while the
                                          // gauge is hidden, and loaded again
                                          // when it slides back down.
    Sint16            level;              // 0 hidden to 2 fully down, stepping
                                          // up while FLAG_MENU_OPEN is clear
                                          // and down while it is set; the bar's
                                          // y is level * 6 - 8.
    Sint16            hold;               // Nonzero keeps the gauge down (level
                                          // 2); only the unused
                                          // scColossoSetGaugeHold sets it.
    Sint16            playerActorId;      // The actor id drawn as the player's
                                          // marker.
    Sint16            opponentActorId;    // The actor id drawn as the
                                          // opponent's marker, and the actor
                                          // that runs the recorded path.
    Uint16            finishItemActorIdA; // The first finisher's prize: the
                                          // actor raised over that finisher,
                                          // who stops at finishZ minus 16
                                          // pixels.
    Uint16            finishItemActorIdB; // The second finisher's prize; that
                                          // finisher stops at finishZ plus 16
                                          // pixels.
    Sint16            segments;           // 16-pixel bar pieces either side of
                                          // the centre: 6 in Colosseum Final 3,
                                          // 4 in Final 1 and 5 in Final 2.
    FIXED             finishX;            // 16.16 fixed-point pixels: the
                                          // opponent starts opposite Isaac
                                          // across it and runs its path
                                          // mirrored across it.
    FIXED             finishZ;            // 16.16 fixed-point pixels.
} COLOSSO_GAUGE_STATE;

STATIC_ASSERT(sizeof(COLOSSO_GAUGE_SPR) == 12);
STATIC_ASSERT(sizeof(COLOSSO_GAUGE_STATE) == 240);
STATIC_ASSERT(offsetof(COLOSSO_GAUGE_STATE, vramBlock) == 216);
STATIC_ASSERT(offsetof(COLOSSO_GAUGE_STATE, level) == 218);
STATIC_ASSERT(offsetof(COLOSSO_GAUGE_STATE, hold) == 220);
STATIC_ASSERT(offsetof(COLOSSO_GAUGE_STATE, playerActorId) == 222);
STATIC_ASSERT(offsetof(COLOSSO_GAUGE_STATE, opponentActorId) == 224);
STATIC_ASSERT(offsetof(COLOSSO_GAUGE_STATE, finishItemActorIdA) == 226);
STATIC_ASSERT(offsetof(COLOSSO_GAUGE_STATE, finishItemActorIdB) == 228);
STATIC_ASSERT(offsetof(COLOSSO_GAUGE_STATE, segments) == 230);
STATIC_ASSERT(offsetof(COLOSSO_GAUGE_STATE, finishX) == 232);
STATIC_ASSERT(offsetof(COLOSSO_GAUGE_STATE, finishZ) == 236);

#endif
