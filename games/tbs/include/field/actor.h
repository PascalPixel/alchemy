#ifndef ALCHEMY_ACTOR_H
#define ALCHEMY_ACTOR_H

// Actors, the actor snapshot, and the screen transition styles.

#include "fixed_math.h"
#include "static_assert.h"
#include "types.h"

struct ACTOR;

// How a scene fades in and out: SCENE_TRANSITION's high byte, which
// fdScreenTransitionStart and fdScreenTransitionFinish read.
typedef enum SCREEN_TRANSITION_STYLE
{
    TRANSITION_FADE          = 0, // From or to black.
    TRANSITION_BACKDROP_FADE = 1, // From or to the backdrop colour.
    TRANSITION_WINDOW        = 2, // A window shape the variant chooses.
    TRANSITION_DISSOLVE      = 3,
    // Opening from, or closing to, the centre line; the variant picks how.
    TRANSITION_CENTER_LINE   = 4
} SCREEN_TRANSITION_STYLE;

// TRANSITION_CENTER_LINE's variants.
typedef enum CENTER_LINE_TRANSITION
{
    CENTER_LINE_STEADY  = 0, // the lines open or close steadily
    // The lines show only every other tick, as the World Map closes into a
    // battle.
    CENTER_LINE_FLICKER = 1
} CENTER_LINE_TRANSITION;

// A scene transition as FIELD_STATE.transition holds it.
#define SCENE_TRANSITION(style, variant)     ((style) << 8 | (variant))
// The two bytes of a SCENE_TRANSITION: its SCREEN_TRANSITION_STYLE, and the
// variant that style reads.
#define SCENE_TRANSITION_STYLE(transition)   (((transition) >> 8) & 0xff)
#define SCENE_TRANSITION_VARIANT(transition) ((transition) & 0xff)

// The values of ACTOR.targetX, targetY and targetZ (and ACTOR_ARM_VIEW's) that
// are not coordinates.
typedef enum ACTOR_TARGET
{
    // A target coordinate that is not set: the actor has no target.
    ACTOR_NO_TARGET = (Sint32)0x80000000
} ACTOR_TARGET;

// ACTOR.motionFlags bits.
typedef enum ACTOR_MOTION_FLAG
{
    ACTOR_FOLLOWS_TERRAIN       = 0x01, // Moves with the ground height under
                                        // it.
    ACTOR_FALLS                 = 0x02, // Falls by its gravity and bounces.
    ACTOR_FLOATS                = 0x04, // Bobs up and down by its gravity.
    ACTOR_FLOATS_HIGH           = 0x08, // With ACTOR_FLOATS, four times as far.
    ACTOR_KEEPS_SPEED_ON_SLOPES = 0x10, // Keeps its speed on slopes, which slow
                                        // others down.
    ACTOR_MOTION_SPARE          = 0x80, // Unused: nothing sets or reads it; a
                                        // jump clears it with
                                        // ACTOR_FOLLOWS_TERRAIN.
    // The motion flags a jump keeps as the actor leaves the ground: all but
    // ACTOR_FOLLOWS_TERRAIN and the spare bit.
    ACTOR_JUMP_KEEPS_MOTION =
        (Uint8)~(ACTOR_FOLLOWS_TERRAIN | ACTOR_MOTION_SPARE)
} ACTOR_MOTION_FLAG;

// ACTOR.steeringFlags bits.
typedef enum ACTOR_STEERING_FLAG
{
    ACTOR_FACES_MOTION = 0x01 // turns toward its velocity, 1/16 turn a tick
} ACTOR_STEERING_FLAG;

// The axis a moving actor watches to know it has arrived at its target: the one
// along which it has the furthest to go.
typedef enum ARRIVAL_AXIS
{
    ARRIVAL_AXIS_NONE = 0, // no arrival test; set again once it arrives
    ARRIVAL_AXIS_X    = 16,
    ARRIVAL_AXIS_Y    = 17,
    ARRIVAL_AXIS_Z    = 18
} ARRIVAL_AXIS;

// GCC 2.95.2 (used only for the ARM actor update in actor_update_arm.c) cannot
// parse ACTOR's anonymous unions, so it uses ACTOR_ARM_VIEW instead.
#if !(defined(__arm__) && !defined(__thumb__) && !defined(MODERN))
#    include "field/field_state.h"
#    include "field/field_coordinate.h"

#    include "field/sprite.h"

// The actors of ActorsWork (HEAP_SLOT_ACTORS).
#    define ACTOR_COUNT 64
union ACTOR_OR_EFFECT;

// An actor: one of the ACTOR_COUNT people and things on the field (ActorsWork,
// HEAP_SLOT_ACTORS), with its actor script, position, motion toward a target,
// sprites and update function.
typedef struct ACTOR
{
    const Sint32    *script;            // The actor script it runs; null when
                                        // its slot is free.
    Sint16           scriptCursor;      // The script cursor, in words.
    Uint16           facing;            // 1/65536 turns.
    FIELD_COORDINATE x;                 // 16.16 fixed-point pixels.
    FIELD_COORDINATE y;                 // 16.16 fixed-point pixels.
    FIELD_COORDINATE z;                 // 16.16 fixed-point pixels.
    FIXED            groundHeight;      // 16.16 fixed-point pixels.
    FIXED            scaleX;            // 16.16 fixed point, toFIXED(1) full
                                        // size.
    FIXED            scaleY;            // 16.16 fixed point, toFIXED(1) full
                                        // size.
    Uint16           radius;            // Collision radius in pixels: 16, or
                                        // half the sprite metadata's footprint,
                                        // when created; the overlap checks use
                                        // it less 2.
    Uint8            layer;             // The map layer (0 to 3) its ground
                                        // height is read from, which the
                                        // scrolling camera updates from the
                                        // metatile under it; the fixed camera
                                        // passes it as the sprite's draw slot.
    Uint8            priorityFlags;     // ACTOR_PRIORITY_FLAG bits, read by the
                                        // scrolling camera:
                                        // ACTOR_PRIORITY_AUTOMATIC for placed
                                        // actors, ACTOR_PRIORITY_UNDERFOOT for
                                        // footprints.
    FIXED            velocityX;         // 16.16 fixed-point pixels per tick.
    FIXED            velocityY;         // 16.16 fixed-point pixels per tick.
    FIXED            velocityZ;         // 16.16 fixed-point pixels per tick.
    FIXED            speedLimit;        // 16.16 fixed-point pixels per tick.
    FIXED            acceleration;      // Added toward the target each tick, or
                                        // taken off the speed when there is
                                        // none, in 16.16 fixed-point pixels per
                                        // tick; toFIXED(1) when created.
    FIXED            targetX;           // 16.16 fixed-point pixels;
                                        // ACTOR_NO_TARGET when unset.
    FIXED            targetY;           // 16.16 fixed-point pixels;
                                        // ACTOR_NO_TARGET when unset.
    FIXED            targetZ;           // 16.16 fixed-point pixels;
                                        // ACTOR_NO_TARGET when unset.
    FIXED            bounce;            // The share of its falling speed kept
                                        // as it bounces on landing, 16.16 fixed
                                        // point (a quarter when created); a
                                        // floating actor's phase instead.
    FIXED            gravity;           // Taken off velocityY each tick while
                                        // it is above the ground, in 16.16
                                        // fixed-point pixels per tick
                                        // (toFIXED(1) when created); also
                                        // scales a floating actor's bob.
    Sint32           sceneWord;         // Zeroed by scFieldActorCreate and not
                                        // read by the field engine; scene code
                                        // keeps a resting height, a sway or a
                                        // countdown here.
    SPR             *sprite;            // Its sprite, by spriteStorageKind: one
                                        // sprite for ACTOR_SPRITE_ONE; for
                                        // ACTOR_SPRITE_GROUP four, empty ones
                                        // null, read as void **.
    Uint8            spriteStorageKind; // An ACTOR_SPR_KIND in its low four
                                        // bits (ACTOR_SPRITE_KIND_MASK): what
                                        // sprite holds.
    Uint8            motionFlags;       // ACTOR_MOTION_FLAG bits; none is free
                                        // flight in 3D, and
                                        // ACTOR_FOLLOWS_TERRAIN and ACTOR_FALLS
                                        // are set on creation.
    Uint8            arrivalAxis;       // The ARRIVAL_AXIS_* watched for
                                        // arrival.
    Uint8            conditionResult;   // The actor script's last flag test.
    Uint8            snapToTarget;      // Nonzero lands it exactly on its
                                        // target on arrival.
    Uint8            collisionFlags;    // ACTOR_COLLISION_FLAG bits; placed
                                        // actors take ACTOR_SOLID.
    Uint8            steeringFlags;     // ACTOR_STEERING_FLAG bits.
    Uint8            paused;            // Nonzero skips its script and motion,
                                        // not its update.
    Uint8            retainSpriteCache; // Nonzero keeps its sprite's VRAM cache
                                        // entry while sprites are suspended or
                                        // it is off screen
                                        // (fdActorSystemPlaceSprites).
    Uint8            repeatCount;       // The actor script's SC_LOOP count.
    Sint16           wait;              // The actor script's wait, in ticks.
    Uint8            refused;           // Ticks in a row a solid actor has
                                        // refused its move; SC_SYNC stops
                                        // waiting after 60.
    Uint8            frozen;            // Nonzero skips steering, terrain,
                                        // gravity and floating; its velocity
                                        // still moves it.
    Uint8            sceneCount;        // Not read by the field engine; scene
                                        // code's own counter.
    Uint8            sceneByte;         // Not read by the field engine; scene
                                        // code's own state.

    union                               // Two halfwords whose meaning depends
                                        // on what runs the actor.
    {
        struct
        {
            Sint16 timer;     // A tick count its update or script keeps
                              // (SW_TIMER).
            Sint16 userValue; // A value a script or scene keeps for itself
                              // (SW_USER_VALUE).
        };

        struct // What an actor script steers by: the angle fdActorStepAngle
               // turns it to, in 1/65536 turns, or the distance in pixels it
               // keeps behind the actor it follows.
        {
            Sint16 faceAngle;
        };

        struct
        {
            Sint16 followDistance;
        };

        struct // An emote bubble or attached effect riding an actor
               // (fdEffectCopyWatchedActorPos): the id of the actor it rides.
        {
            Sint16 unusedBeforeHostActorId;
            Sint16 hostActorId;
        };

        struct // The player's footprints, and the splashes that take their
               // place in shallow water.
        {
            Sint16 footprintTicks; // ticks until the next footprint or splash
                                   // may be left
            Sint16 footprintSide;  // the foot that leaves the next one,
                                   // FOOTPRINT_BOTH_FEET after a stop
        };

        struct // A child running after another (Tolbi's children:
               // KID_CHASES_YOUNGER, KID_TALKING).
        {
            Sint16 runningChildFlags;
        };

        struct // Something circling a centre (a spark round an Adept, an orb, a
               // flame round a beacon): its angle round it and, where it turns
               // by its own speed, its turn each tick, in 1/65536 turns.
        {
            Sint16 circleAngle;
            Sint16 circleTurn;
        };

        struct // A child round Vault's well: VILLAGER_IS_BOY,
               // VILLAGER_TALKED_TO.
        {
            Sint16 villagerFlags;
        };

        struct // A suspect in the inn's rooms (Log Rooms A): the spot he stands
               // at, by the party's or his own numbering (LEADER_SPOT_,
               // THIEF_SPOT_, LEADER_ROUTE_, THIEF_ROUTE_).
        {
            Sint16 routeSpot;
        };

        struct // A balance platform: its weight, which sets its height
               // (BalancePlatformHeights).
        {
            Sint16 balanceWeight;
        };

        struct // A stone or pillar set on a balance: the platform or stone it
               // rests on, which it rides.
        {
            Sint16 restsOnActorId;
        };

        struct // An actor that keeps turned toward another
               // (scSanctumKeepFacingActor).
        {
            Sint16 faceActorId;
        };

        struct // A Colosso warrior at his finish: the prize he raises.
        {
            Sint16 prizeActorId;
        };

        struct // An actor Venus Lighthouse draws in a colour again after a
               // battle: VENUS_COLOR_MARK.
        {
            Sint16 colorMark;
        };

        struct // Where SC_WANDER_HOME wanders around, in pixels: where it was
               // created or placed.
        {
            Sint16 homeX;
            Sint16 homeZ;
        };

        struct               // Avoid's caster (fdEffectUpdateAvoidCaster).
        {
            Sint16 arcPhase; // 1 spins the caster 3/64 turn a tick
            Sint16 arcTicks; // ticks since the arcs started
        };

        struct // A particle on a spiral that shrinks as its ticks run out: a
               // Venus Djinni's falling motes
               // (fdEffectUpdateDescendingOrbitActor), Frost's and Ply's
               // particles.
        {
            Uint16 orbitTicks; // ticks left of the spiral
            Sint16 orbitAngle; // its start on the circle, 1/65536 turns
        };

        struct                 // A Whirlwind particle (fdEffectCircleAnchor,
                               // fdEffectWanderAroundAnchor).
        {
            Uint16 swirlTicks; // ticks it has circled or wandered so far
            Sint16 turnTicks;  // ticks left of a sharp turn
        };

        struct // A spin that speeds up (fdEffectAdvanceAngleWithRamp).
        {
            Sint16 spinRampTicks; // ticks the spin has been speeding up for
        };
    };
    union ACTOR_OR_EFFECT *watchedActor; // The object (an actor or a field
                                         // effect) its actor script follows or
                                         // faces; field code also keeps an
                                         // actor handle here.
    void (*update)(struct ACTOR *actor); // Called each tick before its script,
                                         // while the actor is live.
} ACTOR;

// Sets an actor's position in one statement, as SET_POSITION does for a
// particle.
#    define SET_ACTOR_POSITION(p, fixedX, fixedY, fixedZ)                      \
        ((p)->x.fixed = (fixedX),                                              \
         (p)->y.fixed = (fixedY),                                              \
         (p)->z.fixed = (fixedZ))

STATIC_ASSERT(sizeof(ACTOR) == 112);
STATIC_ASSERT(offsetof(ACTOR, arrivalAxis) == 86);
STATIC_ASSERT(offsetof(ACTOR, conditionResult) == 87);
STATIC_ASSERT(offsetof(ACTOR, snapToTarget) == 88);
STATIC_ASSERT(offsetof(ACTOR, userValue) == 102);
STATIC_ASSERT(offsetof(ACTOR, facing) == 6);
STATIC_ASSERT(offsetof(ACTOR, x) == 8);
STATIC_ASSERT(offsetof(ACTOR, z) == 16);
STATIC_ASSERT(offsetof(ACTOR, groundHeight) == 20);
STATIC_ASSERT(offsetof(ACTOR, scaleY) == 28);
STATIC_ASSERT(offsetof(ACTOR, priorityFlags) == 35);
STATIC_ASSERT(offsetof(ACTOR, motionFlags) == 85);
STATIC_ASSERT(offsetof(ACTOR, collisionFlags) == 89);
STATIC_ASSERT(offsetof(ACTOR, steeringFlags) == 90);
STATIC_ASSERT(offsetof(ACTOR, paused) == 91);
STATIC_ASSERT(offsetof(ACTOR, retainSpriteCache) == 92);
STATIC_ASSERT(offsetof(ACTOR, repeatCount) == 93);
STATIC_ASSERT(offsetof(ACTOR, wait) == 94);
STATIC_ASSERT(offsetof(ACTOR, refused) == 96);
STATIC_ASSERT(offsetof(ACTOR, frozen) == 97);
STATIC_ASSERT(offsetof(ACTOR, sceneByte) == 99);
STATIC_ASSERT(offsetof(ACTOR, bounce) == 68);
STATIC_ASSERT(offsetof(ACTOR, gravity) == 72);
STATIC_ASSERT(offsetof(ACTOR, sceneWord) == 76);
STATIC_ASSERT(offsetof(ACTOR, velocityY) == 40);
STATIC_ASSERT(offsetof(ACTOR, speedLimit) == 48);
STATIC_ASSERT(offsetof(ACTOR, targetX) == 56);
STATIC_ASSERT(offsetof(ACTOR, sprite) == 80);
STATIC_ASSERT(offsetof(ACTOR, update) == 108);

// Preserves the current action and motion when assigning a watched actor.
typedef enum ACTOR_WATCH_FLAG
{
    ACTOR_WATCH_KEEP_MOTION = 0x10000
} ACTOR_WATCH_FLAG;

// ACTOR.priorityFlags bits.
typedef enum ACTOR_PRIORITY_FLAG
{
    ACTOR_PRIORITY_AUTOMATIC = 0x01, // The sprite takes its priority from the
                                     // map metatile under it.
    ACTOR_PRIORITY_UNDERFOOT = 0x02, // The depth sort treats it as 320 pixels
                                     // higher on the screen.
    // The depth sort treats it as 320 pixels lower on the screen.
    ACTOR_PRIORITY_OVERHEAD  = 0x04
} ACTOR_PRIORITY_FLAG;

// ACTOR.collisionFlags bits.
typedef enum ACTOR_COLLISION_FLAG
{
    ACTOR_SOLID            = 0x01, // blocks other actors and the player
    ACTOR_PUSHABLE         = 0x02, // the player pushes it
    ACTOR_NEAR_TALK        = 0x04, // counts as nearer when picking whom to talk
                                   // to
    ACTOR_NOT_TARGETED     = 0x08, // never a talk or Psynergy target
    ACTOR_NEAR_PSYNERGY    = 0x10, // counts as nearer when picking a Psynergy
                                   // target
    ACTOR_BLOCKED_BY_SOLID = 0x80  // refuses to move into a solid actor
                                   // (ACTOR.refused)
} ACTOR_COLLISION_FLAG;

enum
{
    ACTOR_SNAPSHOT_CAPACITY = 32, // actors a snapshot keeps
    ACTOR_SNAPSHOT_EMPTY    = 255 // an empty slot, and the end of the list
};

// Actors kept across a battle or a saved scene, with parallel sprite state. The
// slot list ends in ACTOR_SNAPSHOT_EMPTY unless every entry is filled.
typedef struct ACTOR_SNAPSHOT
{
    Uint8 slots[ACTOR_SNAPSHOT_CAPACITY];       // actor ids, or
                                                // ACTOR_SNAPSHOT_EMPTY
    ACTOR actors[ACTOR_SNAPSHOT_CAPACITY];      // copied by DMA
    Uint8 animations[ACTOR_SNAPSHOT_CAPACITY];  // each sprite's lastNo
    Uint8 spriteFlags[ACTOR_SNAPSHOT_CAPACITY]; // each sprite's SPR.flags
    Uint8 priorities[ACTOR_SNAPSHOT_CAPACITY];  // each sprite's priority, for
                                                // image and shadow
} ACTOR_SNAPSHOT;

STATIC_ASSERT(offsetof(ACTOR_SNAPSHOT, actors) == 32);
STATIC_ASSERT(offsetof(ACTOR_SNAPSHOT, animations) == 3616);
STATIC_ASSERT(offsetof(ACTOR_SNAPSHOT, spriteFlags) == 3648);
STATIC_ASSERT(offsetof(ACTOR_SNAPSHOT, priorities) == 3680);
STATIC_ASSERT(sizeof(ACTOR_SNAPSHOT) == 3712);

// The one snapshot, in EWRAM outside the heap so that it outlives the scene
// change into and out of a battle.
extern ACTOR_SNAPSHOT ActorSnapshotWork;

// Sets bits in one of an actor's flag bytes.
static inline void    fdActorFlagsSet(Uint8 *flags, Uint8 bits)
{
    *flags |= bits;
}

#endif
#endif
