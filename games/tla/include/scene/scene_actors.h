#ifndef ALCHEMY_SCENE_ACTORS_H
#define ALCHEMY_SCENE_ACTORS_H

// The views of actors, sprites, maps and script state that scenes read in their own way, and actor
// script helpers shared across towns.

#include "fixed_math.h"
#include "types.h"

// A field sprite's byte 9: the top of its first tile and its priority (OAM attribute 2), read as
// bit-fields.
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

// The map state (MAP_STATE) with its ground marks as bit-fields, for rooms that set the kind of
// wading.
typedef struct MAP_BITS
{
    FIXED *origin;
    Sint32 shakeX, shakeY, shakeDecay;
    Uint8 *script;
    Uint16 dispcnt;
    Uint8  wideTiles;
    Uint8  footprints : 2;
    Uint8  wading     : 2; // the kind of wading; rooms with a second level set 1
} MAP_BITS;

// A script's message counter, read as a word or as its halfword (Gabomba Catacombs' centred lines).
typedef union SCRIPT_LINE
{
    Sint32 word;
    Uint16 line;
} SCRIPT_LINE;

// The palette fade's state (heap slot paletteFade) as 256 colours.
typedef struct FADE_PALETTE
{
    Uint16 colors[256];
} FADE_PALETTE;

// An actor's coordinate read as its word or its low halfword, through a union so that a store to it
// may alias a read after it.
typedef union ACTOR_COORDINATE
{
    Sint32 value;
    Uint16 half;
} ACTOR_COORDINATE;

// A coordinate as the scenes' actor views read it: FIELD_COORDINATE's layout as a union, whose
// members may alias anything.
typedef union VIEW_COORDINATE
{
    FIXED fixed;

    struct
    {
        Uint16 decimal;
        Sint16 integer;
    } part[1];
} VIEW_COORDINATE;

// The World Map's Echo (scWorldMapCircleEcho), which circles and bobs where it waits: ACTOR with
// its timer and userValue words named.
typedef struct BOBBING_MARKER
{
    const Sint32   *script;
    Sint16          scriptCursor;
    Uint16          facing;
    VIEW_COORDINATE x;
    VIEW_COORDINATE y;
    VIEW_COORDINATE z;
    FIXED           groundHeight;
    FIXED           scaleX;
    FIXED           scaleY;
    Uint16          radius;
    Uint8           layer;
    Uint8           priorityFlags;
    FIXED           velocityX;
    FIXED           velocityY;
    FIXED           velocityZ;
    FIXED           speedLimit;
    FIXED           acceleration;
    FIXED           targetX;
    FIXED           targetY;
    FIXED           targetZ;
    FIXED           bounce;
    FIXED           gravity;
    Sint32          sceneWord;
    void           *sprite;
    Uint8           spriteStorageKind;
    Uint8           motionFlags;
    Uint8           arrivalAxis;
    Uint8           conditionResult;
    Uint8           snapToTarget;
    Uint8           collisionFlags;
    Uint8           steeringFlags;
    Uint8           paused;
    Uint8           retainSpriteCache;
    Uint8           repeatCount;
    Sint16          wait;
    Uint8           refused;
    Uint8           frozen;
    Uint8           sceneCount;
    Uint8           sceneByte;
    Sint16          angle;   // its place on the circle, 1/65536 turns, in timer
    Sint16          stopped; // nonzero holds it still, in userValue
} BOBBING_MARKER;

// A field sprite (FIELD_SPR) read a byte at a time, as Yampi Desert's scorpion sets its colour mode
// and priority and loads its tiles.
typedef struct YAMPI_DESERT_VISUAL
{
    Uint8 link[4];
    // Attribute 0's y.
    Uint8 y;
    // Attribute 0's high byte: bit 5 is full colour.
    Uint8 attr0High;
    Uint8 attr1[2];
    // Attribute 2's low byte.
    Uint8 tileLow;
    // Attribute 2's high byte. bits: 7..4 palette | 3..2 priority | 1..0 tile bits 9..8
    Uint8 attr2High;
    Uint8 attr3[2];
    Uint8 scale[4];
    // VRAM cache entry holding its tiles.
    Uint8 vramBlock;
    Uint8 cacheFlags;
    Uint8 rotation[2];
    // Width, height and the x and y offsets.
    Uint8 size[4];
    // The animation number last selected.
    Uint8 lastAnimation;
    // Nonzero redraws its pixels.
    Uint8 dirty;
    // The sprite flags (SPR_FLAG).
    Uint8 flags;
    Uint8 layerCount;
} YAMPI_DESERT_VISUAL;

// Plays an actor's animation and lets ticks pass before the script goes on.
#define fdActorAnimateThenWait(id, animation, ticks)                                               \
    do                                                                                             \
    {                                                                                              \
        fdActorSetAnimation(id, animation);                                                        \
        scFieldScriptWait(ticks);                                                                  \
    } while (0)

// How near, in pixels, the two walking children of Lemuria and of Contigo heed: the other child
// they face, the leader they face, and the leader come so near that they walk on
// (scLemuriaNoticeLeader, scContigoPauseWhenFaced).
enum
{
    CHILD_SEES_CHILD_RANGE  = 18,
    CHILD_SEES_LEADER_RANGE = 26,
    CHILD_WALKS_ON_RANGE    = 11
};
#endif
