#ifndef ALCHEMY_ORBIT_H
#define ALCHEMY_ORBIT_H

// A floating Nut's actor and sprite as scFloatNut (shared/floating_nut.c) sees
// them: ACTOR and SPR with the actor's fields it borrows to keep the spot the
// Nut sways round and how far through the sway it is, and the sprite's
// attribute bits it sets one by one.

#include "fixed_math.h"
#include "types.h"

// A floating Nut's sprite: SPR a byte at a time, with the attribute bits
// scFloatNut sets.
typedef struct ORBITING_MAP_ACTOR_SPR
{
    Uint8 link[4];              // The image part's depth-slot link.
    Uint8 y;                    // The low byte of OAM attribute 0: the screen
                                // y.
    Uint8 affineModeMosaic : 5; // The rest of attribute 0: affine mode, sprite
                                // mode and mosaic, left as they are.
    Uint8 fullColor        : 1; // 256 colours; cleared, so the Nut's icon draws
                                // in 16.
    Uint8 shape            : 2;
    Uint8 attr1[2];             // OAM attribute 1.
    // OAM attribute 2: the first tile, its priority (set to 1) and its palette
    // (set to 0).
    Uint8 tileLow;
    Uint8 tileHigh      : 2;
    Uint8 priority      : 2;
    Uint8 paletteNumber : 4;
    Uint8 attr3[2];
    Uint8 shadow[12]; // The shadow part, the scale and the rest as SPR has
                      // them.
    Uint8 scale[4];
    // The VRAM cache entry the Nut's icon is loaded into.
    Uint8 slot;
    Uint8 cacheFlags;
    Uint8 rotation[2];
    Uint8 width;
    Uint8 height;
    Uint8 offsetX;
    Uint8 offsetY;
    Uint8 lastNo;
    Uint8 dirty;
    Uint8 flags;
    Uint8 count; // Animation layers in use; zeroed, so nothing is drawn over
                 // the icon loaded into slot.
} ORBITING_MAP_ACTOR_SPR;

// A floating Nut's actor: its position, the spot it sways around and how far
// through the sway it is, its sprite and its update function.
typedef struct ORBITING_MAP_ACTOR
{
    const Sint32           *script;
    Sint16                  scriptCursor;
    Uint16                  facing;
    // Its position, in 16.16 fixed-point pixels.
    FIXED                   x;
    FIXED                   y;
    FIXED                   z;
    Sint32                  groundHeight;
    Sint32                  scaleX;
    Sint32                  scaleY;
    Uint16                  radius;
    Uint8                   layer;
    // scFloatNut clears ACTOR_PRIORITY_AUTOMATIC.
    Uint8                   priorityFlags;
    Sint32                  velocityX;
    Sint32                  velocityY;
    Sint32                  velocityZ;
    Sint32                  orbitAngle; // How far through the sway, in 1/65536
                                        // turns (ACTOR's speedLimit);
                                        // scUpdateFloatingNut moves it on by
                                        // TRIG_TURN / 64 and two random steps
                                        // each tick.
    Sint32                  acceleration;
    // The spot the Nut sways round, in 16.16 fixed-point pixels (ACTOR's
    // targetX to targetZ).
    FIXED                   orbitCenterX;
    FIXED                   orbitCenterY;
    FIXED                   orbitCenterZ;
    Sint32                  bounce;
    Sint32                  gravity;
    Sint32                  sceneWord;
    ORBITING_MAP_ACTOR_SPR *sprite;
    Uint8                   spriteStorageKind;
    Uint8                   motionFlags;
    // The axis watched for arrival; scFloatNut zeroes it.
    Uint8                   arrivalAxis;
    Uint8                   conditionResult;
    Uint8                   snapToTarget;
    Uint8                   collisionFlags;
    Uint8                   steeringFlags;
    Uint8                   paused;
    // Set, so the icon's VRAM cache entry is kept while sprites are suspended
    // or the Nut is off screen.
    Uint8                   retainSpriteCache;
    Uint8                   repeatCount;
    Sint16                  wait;
    Uint8                   refused;
    // Set, so steering, terrain, gravity and floating leave the Nut to its
    // callback.
    Uint8                   frozen;
    Uint8                   sceneCount;
    Uint8                   sceneByte;
    Sint16                  timer;
    Sint16                  userValue;
    struct ACTOR           *watchedActor;
    Uint32                  callback; // scUpdateFloatingNut, run each tick.
} ORBITING_MAP_ACTOR;

#endif
