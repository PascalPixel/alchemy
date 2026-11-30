#ifndef ALCHEMY_ORBIT_H
#define ALCHEMY_ORBIT_H

// A floating Nut's actor and sprite (shared/floating_nut.c and kalay.c): ACTOR and SPR as the Nut
// sees them, with the actor's fields it borrows to keep the spot it sways round and how far through
// the sway it is, and the sprite's attribute bits it sets one by one.

#include "fixed_math.h"
#include "types.h"

// A floating Nut's sprite: SPR a byte at a time, with the attribute bits scFloatNut sets.
typedef struct ORBITING_MAP_ACTOR_SPR
{
    // Sprite's queue link.
    Uint8 link[4];
    // Attribute 0's y.
    Uint8 y;
    // Sprite's attribute 0 high byte. bits: 7..6 shape | 5 full colour | 4 mosaic | 3..2 sprite
    // mode | 1..0 affine
    // affineModeMosaic: the scenes leave these.
    Uint8 affineModeMosaic : 5;
    // The Nut's scenes clear it.
    Uint8 fullColor        : 1;
    // The scenes leave it.
    Uint8 shape            : 2;
    Uint8 attr1[2];
    // Attribute 2's low byte.
    Uint8 tileLow;
    // Sprite's attribute 2 high byte. bits: 7..4 palette | 3..2 priority | 1..0 tile bits 9..8
    // tileHigh: tile number bits 9..8; the scenes leave them.
    Uint8 tileHigh      : 2;
    // The Nut's scenes set 1.
    Uint8 priority      : 2;
    // The Nut's scenes set 0.
    Uint8 paletteNumber : 4;
    Uint8 attr3[2];
    // Sprite's shadow part.
    Uint8 shadow[12];
    Uint8 scale[4];
    // Sprite's slot: the VRAM cache entry the Nut's icon is loaded into.
    Uint8 slot;
    // retainCacheEntry and useOwnScale.
    Uint8 cacheFlags;
    Uint8 rotation[2];
    Uint8 width;
    Uint8 height;
    Uint8 offsetX;
    Uint8 offsetY;
    Uint8 lastNo;
    Uint8 dirty;
    Uint8 flags;
    // Sprite's count of layers; the Nut's scenes zero it.
    Uint8 count;
} ORBITING_MAP_ACTOR_SPR;

// A floating Nut's actor: its position, the spot it sways around and how far through the sway it
// is, its sprite and its update function.
typedef struct ORBITING_MAP_ACTOR
{
    const Sint32           *script;
    Sint16                  scriptCursor;
    Uint16                  facing;
    // 16.16 fixed-point pixels.
    FIXED                   x;
    // 16.16 fixed-point pixels.
    FIXED                   y;
    // 16.16 fixed-point pixels.
    FIXED                   z;
    Sint32                  groundHeight;
    Sint32                  scaleX;
    Sint32                  scaleY;
    Uint16                  radius;
    Uint8                   layer;
    // Actor's priorityFlags; the Nut's scenes clear bit 0, ACTOR_PRIORITY_AUTOMATIC.
    Uint8                   priorityFlags;
    Sint32                  velocityX;
    Sint32                  velocityY;
    Sint32                  velocityZ;
    // ACTOR.speedLimit: 1/65536 turns; advanced by TRIG_TURN / 64 plus two random steps each tick.
    Sint32                  orbitAngle;
    Sint32                  acceleration;
    // ACTOR.targetX: 16.16 fixed-point pixels.
    FIXED                   orbitCenterX;
    // ACTOR.targetY: 16.16 fixed-point pixels.
    FIXED                   orbitCenterY;
    // ACTOR.targetZ: 16.16 fixed-point pixels.
    FIXED                   orbitCenterZ;
    Sint32                  bounce;
    Sint32                  gravity;
    Sint32                  sceneWord;
    ORBITING_MAP_ACTOR_SPR *sprite;
    Uint8                   spriteStorageKind;
    // The Nut's scenes zero it.
    Uint8                   motionFlags;
    // ACTOR.arrivalAxis, the axis watched for arrival; scFloatNut zeroes it.
    Uint8                   arrivalAxis;
    Uint8                   conditionResult;
    Uint8                   snapToTarget;
    Uint8                   collisionFlags;
    Uint8                   steeringFlags;
    Uint8                   paused;
    // ACTOR.retainSpriteCache: the Nut's scenes keep its sprite's VRAM cache entry.
    Uint8                   retainSpriteCache;
    Uint8                   repeatCount;
    Sint16                  wait;
    Uint8                   refused;
    // Actor's frozen, which skips steering, terrain, gravity and floating; the Nut's scenes set it.
    Uint8                   frozen;
    Uint8                   sceneCount;
    Uint8                   sceneByte;
    Sint16                  timer;
    Sint16                  userValue;
    struct ACTOR           *watchedActor;
    // Actor's update function; scFloatNut sets scUpdateFloatingNut.
    Uint32                  callback;
} ORBITING_MAP_ACTOR;

#endif
