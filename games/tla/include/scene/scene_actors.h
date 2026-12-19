#ifndef ALCHEMY_SCENE_ACTORS_H
#define ALCHEMY_SCENE_ACTORS_H

// Sprite and map views, animation helpers and distances shared by scenes.

#include "fixed_math.h"
#include "types.h"

// A field sprite's byte 9: the top of its first tile and its priority (OAM
// attribute 2), read as bit-fields.
typedef struct SPR_ATTR2_HIGH
{
    Uint8 link[4];
    Uint8 y;         // attribute 0's y
    Uint8 attr0High; // attribute 0's high byte
    Uint8 attr1[2];
    Uint8 tileLow;   // attribute 2's low byte
    Uint8 tileHigh : 2;
    Uint8 priority : 2;
} SPR_ATTR2_HIGH;

// The map state (MAP_STATE) with its ground marks as bit-fields, for rooms that
// set the kind of wading.
typedef struct MAP_BITS
{
    FIXED *origin;
    Sint32 shakeX, shakeY, shakeDecay;
    Uint8 *script;
    Uint16 dispcnt;
    Uint8  wideTiles;
    Uint8  footprints : 2;
    Uint8  wading     : 2; // the kind of wading; rooms with a second level set
                           // 1
} MAP_BITS;

// Shows or hides consecutive actors starting at first
// (shared/actors_set_hidden.c).
void scActorsSetDrawn(Sint32 show, Sint32 first, Uint32 count);

// Plays an actor's animation and lets ticks pass before the script goes on.
#define fdActorAnimateThenWait(id, animation, ticks)                           \
    do                                                                         \
    {                                                                          \
        fdActorSetAnimation(id, animation);                                    \
        scFieldScriptWait(ticks);                                              \
    } while (0)

// How near, in pixels, the two walking children of Lemuria and of Contigo heed:
// the other child they face, the leader they face, and the leader come so near
// that they walk on (scLemuriaNoticeLeader, scContigoPauseWhenFaced).
enum
{
    CHILD_SEES_CHILD_RANGE  = 18,
    CHILD_SEES_LEADER_RANGE = 26,
    CHILD_WALKS_ON_RANGE    = 11
};
#endif
