#ifndef ALCHEMY_ACTOR_H
#define ALCHEMY_ACTOR_H

// Actors, their flags and the screen transition styles.

#include "field/field_coordinate.h"
#include "fixed_math.h"
#include "types.h"
#include "static_assert.h"

// How a scene fades in and out: SCENE_TRANSITION's high byte, which
// fdScreenTransitionStart and fdScreenTransitionFinish read.
typedef enum SCREEN_TRANSITION_STYLE
{
    TRANSITION_FADE          = 0, // from or to black
    TRANSITION_BACKDROP_FADE = 1, // from or to the backdrop colour
    TRANSITION_WINDOW        = 2, // a window shape the variant chooses
    TRANSITION_DISSOLVE      = 3,
    TRANSITION_CENTRE_LINE   = 4  // opens from or closes to centre line;
                                  // variant picks how
} SCREEN_TRANSITION_STYLE;

// TRANSITION_CENTRE_LINE's variants: the lines open or close steadily, or
// flicker every other tick as they close (fdScreenTransitionUpdateFromCenter).
typedef enum CENTRE_LINE_VARIANT
{
    CENTRE_LINE_STEADY     = 0,
    CENTRE_LINE_FLICKERING = 1
} CENTRE_LINE_VARIANT;

// A scene transition as FIELD_STATE.transition holds it.
#define SCENE_TRANSITION(style, variant)     ((style) << 8 | (variant))
// The two bytes of a SCENE_TRANSITION: its SCREEN_TRANSITION_STYLE, and the
// variant that style reads.
#define SCENE_TRANSITION_STYLE(transition)   (((transition) >> 8) & 0xff)
#define SCENE_TRANSITION_VARIANT(transition) ((transition) & 0xff)

// ACTOR.targetX, targetY and targetZ when it has no movement target.
#define ACTOR_NO_TARGET                      ((Sint32)0x80000000)

// The actor id that ends a list of actors, or of rows that start with one.
#define ACTOR_LIST_END                       65535

// The actors of RamHeapSlots->actors.
#define ACTOR_COUNT                          64

// Sets an actor's position in one statement, as SET_POSITION does for a
// particle.
#define SET_ACTOR_POSITION(p, fixedX, fixedY, fixedZ)                          \
    ((p)->x.fixed = (fixedX), (p)->y.fixed = (fixedY), (p)->z.fixed = (fixedZ))

// ACTOR.priorityFlags bits.
typedef enum ACTOR_PRIORITY_FLAG
{
    ACTOR_PRIORITY_AUTOMATIC = 0x01, // The sprite takes its priority from the
                                     // map metatile under it.
    ACTOR_PRIORITY_UNDERFOOT = 0x02, // The depth sort treats it as 320 pixels
                                     // higher on the screen.
    ACTOR_PRIORITY_OVERHEAD  = 0x04, // The depth sort treats it as 320 pixels
                                     // lower on the screen.
    ACTOR_PRIORITY_OWN_DEPTH = 0x08, // Drawn at the depth its sceneByte holds,
                                     // not its own place
    // (fdRenderApplyProjectedPlacementAtDepth).
    ACTOR_PRIORITY_NOT_DRAWN = 0x10,          // Placed nowhere, as if off
                                              // screen.
    ACTOR_PRIORITY_IGNORES_RISES      = 0x20, // With ACTOR_PRIORITY_AUTOMATIC,
                                              // takes the priority of the
                                              // metatiles under it even where
                                              // the ground in front rises,
                                              // which would put it behind.
    ACTOR_PRIORITY_WALKS_ON_PLATFORMS = 0x40, // The actor steps up onto
                                              // platform actors a metatile
                                              // below it, as the leader does
                                              // onto pushed blocks and statues.
    // Others with ACTOR_PRIORITY_WALKS_ON_PLATFORMS may stand on it.
    ACTOR_PRIORITY_PLATFORM           = 0x80
} ACTOR_PRIORITY_FLAG;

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

// ACTOR.collisionFlags bits.
typedef enum ACTOR_COLLISION_FLAG
{
    ACTOR_SOLID            = 0x01, // blocks other actors and the player
    ACTOR_PUSHABLE         = 0x02, // the player pushes it
    ACTOR_NEAR_TALK        = 0x04, // nearer to talk to
    ACTOR_NOT_TARGETED     = 0x08, // never a talk or Psynergy target
    ACTOR_NEAR_PSYNERGY    = 0x10, // nearer for Psynergy targets
    ACTOR_BLOCKED_BY_SOLID = 0x80  // Refuses to move into a solid actor
                                   // (ACTOR.refused)
} ACTOR_COLLISION_FLAG;

// ACTOR.steeringFlags bits.
typedef enum ACTOR_STEERING_FLAG
{
    ACTOR_FACES_MOTION = 0x01 // turns toward its velocity, 1/16 turn a tick
} ACTOR_STEERING_FLAG;

// The actor snapshot (SnapshotObjects), as The Broken Seal's ActorSnapshot: how
// many actors it keeps, and the slot id that marks an empty place and ends its
// list.
enum
{
    ACTOR_SNAPSHOT_CAPACITY = 32, // actors a snapshot keeps
    ACTOR_SNAPSHOT_EMPTY    = 255 // an empty slot, and the end of the list
};

// The axis a moving actor watches to know it has arrived at its target: the one
// along which it has the furthest to go.
typedef enum ARRIVAL_AXIS
{
    ARRIVAL_AXIS_NONE = 0, // no arrival test; set again once it arrives
    ARRIVAL_AXIS_X    = 16,
    ARRIVAL_AXIS_Y    = 17,
    ARRIVAL_AXIS_Z    = 18
} ARRIVAL_AXIS;

union FIELD_OBJECT;
struct SPR;

// An actor's per-tick hook, called with the actor (fdActorUpdateAllOnField).
typedef void (*OBJECT_UPDATE)(union FIELD_OBJECT *object);

// ACTOR.retainSpriteCache's bits, read by fdActorSystemPlaceSprites.
typedef enum ACTOR_SPR_CACHE_FLAG
{
    ACTOR_KEEP_SPRITE_VRAM   = 0x1, // Keeps the sprite's VRAM cache entry while
                                    // the field is suspended or the actor is
                                    // off screen (fdActorSetItemIcon sets it).
    // Keeps composing its picture while it is off screen.
    ACTOR_COMPOSE_OFF_SCREEN = 0x2
} ACTOR_SPR_CACHE_FLAG;

// An actor on the field: its script, position, motion toward a target, sprites
// and update hook.
typedef struct ACTOR
{
    const Sint32    *script;            // The actor script it runs; null when
                                        // it is free.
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
    Uint16           radius;            // Collision radius in pixels.
    Uint8            layer;             // The map layer its ground height is
                                        // read from.
    Uint8            priorityFlags;     // ACTOR_PRIORITY_FLAG bits;
                                        // fdActorSetSpritePriorityDirect clears
                                        // ACTOR_PRIORITY_AUTOMATIC as it fixes
                                        // its sprite's priority.
    FIXED            velocityX;         // 16.16 fixed-point pixels per tick.
    FIXED            velocityY;         // 16.16 fixed-point pixels per tick.
    FIXED            velocityZ;         // 16.16 fixed-point pixels per tick.
    FIXED            speedLimit;        // 16.16 fixed-point pixels per tick.
    FIXED            acceleration;      // Added toward the target each tick, or
                                        // taken off the speed when there is
                                        // none, in 16.16 fixed-point pixels per
                                        // tick.
    FIXED            targetX;           // 16.16 fixed-point pixels;
                                        // ACTOR_NO_TARGET when unset.
    FIXED            targetY;           // 16.16 fixed-point pixels;
                                        // ACTOR_NO_TARGET when unset.
    FIXED            targetZ;           // 16.16 fixed-point pixels;
                                        // ACTOR_NO_TARGET when unset.
    FIXED            bounce;            // The share of its falling speed kept
                                        // as it bounces on landing, 16.16 fixed
                                        // point.
    FIXED            gravity;           // Taken off the vertical velocity each
                                        // tick while it is above the ground, in
                                        // 16.16 fixed-point pixels per tick.
    Sint32           sceneWord;         // Not read by the motion update; field
                                        // code keeps its own values here (a
                                        // drifting speed, or the mark of a
                                        // treasure spot that stands for a map
                                        // metatile), and scene code a resting
                                        // height.
#ifdef MODERN
    void *sprite;                       // Its sprite for ACTOR_SPRITE_ONE (read
#else
    struct SPR *sprite; // Its sprite for ACTOR_SPRITE_ONE (read
#endif
                  // as a FIELD_SPR or a struct Sprite),
                  // or its list of sprites for
                  // ACTOR_SPRITE_GROUP, which code that
                  // reads it converts.
    Uint8            spriteStorageKind; // ACTOR_SPRITE_ONE or
                                        // ACTOR_SPRITE_GROUP in the low four
                                        // bits, which is all the field and the
                                        // scenes test.
    Uint8            motionFlags;       // ACTOR_MOTION_FLAG bits.
    Uint8            arrivalAxis;       // The ARRIVAL_AXIS_* watched for
                                        // arrival at the target;
                                        // ARRIVAL_AXIS_NONE once it arrives,
                                        // and cleared with the target.
    Uint8            conditionResult;   // The actor script's last flag test.
    Uint8            snapToTarget;      // Nonzero lands it exactly on its
                                        // target.
    Uint8            collisionFlags;    // ACTOR_COLLISION_FLAG bits.
    Uint8            steeringFlags;     // ACTOR_STEERING_FLAG bits.
    Uint8            paused;
    Uint8            retainSpriteCache; // ACTOR_SPR_CACHE_FLAG bits: what its
                                        // sprite keeps while the field is
                                        // suspended or the actor is off screen
                                        // (fdActorSystemPlaceSprites).
    Uint8            repeatCount;       // The actor script's loop count.
    Sint16           wait;              // The actor script's wait, in ticks.

    union                               // The field's effects keep a hook here;
                                        // a scene whose actor bobs keeps its
                                        // own tick count in the third byte
                                        // instead.
    {
        void *callback;

        struct
        {
            Uint8 refused;    // Ticks in a row a solid actor has refused its
                              // move.
            Uint8 frozen;
            Uint8 sceneCount; // Ticks into the bob, its low six bits a cycle.
            Uint8 sceneByte;  // A block's: nonzero while it blocks the
                              // metatiles ahead of and behind it.
        };

        struct                // The leader moving as Sand (fdActorMoveAsSand,
               // fdActorMoveAsSandOnWorldMap) and the puffs of sand he leaves
               // behind (ActorSandPuffScript).
        {
            Uint8 unusedBeforeSandPuff[2]; // refused and frozen
            // The leader's ticks to his next puff, 5 after each.
            Uint8 sandPuffTimer;
            // A puff's draw depth (its sceneByte, read through
            // ACTOR_PRIORITY_OWN_DEPTH): 100 as it is made, then 15 counting
            // down as ActorSandPuffScript runs.
            Uint8 puffDepth;
        };

        struct // An actor showing an item (fdActorSetItemIcon).
        {
            Uint8 unusedBeforeIconItem[2]; // refused and frozen
            Uint8 iconItem;                // the item whose icon its sprite
                                           // shows
        };

        struct // The leader while it crosses a rope or tightrope.
        {
            Uint8 unusedBeforeSavedPriority[2]; // refused and frozen
            Uint8 savedSpritePriority;          // its sprite's priority, given
                                                // back after
        };

        struct // A member of the party looking about in the Gabomba Statue
               // (scGabombaStatueLookAround).
        {
            Uint8 unusedBeforeLookTimer[2]; // refused and frozen
            Uint8 lookTimer;                // ticks to its next turn
            Uint8 lookTurned;               // nonzero while it faces
                                            // lookOtherFacing
        };

        struct // A magical charge running along the Gabomba Statue's channel
               // (scGabombaStatueMoveCharge).
        {
            // Refused and frozen.
            Uint8 unusedBeforeChargeHeading[2];
            // The quarter turn it runs toward.
            Uint8 chargeHeading;
            // 1 while it runs, 2 as it sinks or rises off the channel (its
            // script then sets 0), 7 once it reaches the metatile (24, 14).
            Uint8 chargeState;
        };

        struct // A magical charge circling its orb statue in the Gabomba Statue
               // (scGabombaStatueSendCharge): its place on the circle, in
               // 256ths of a turn, and its own actor id.
        {
            Uint8 unusedBeforeCirclePhase[2]; // refused and frozen
            Uint8 circlePhase;
            Uint8 circleActorId;
        };

        struct // A tooth of a cog in the Gabomba Statue
               // (scGabombaStatueTurnTooth): its place in its turn.
        {
            Uint8 unusedBeforeToothPhase[2]; // refused and frozen
            Uint8 toothPhase;
        };

        struct // A fireball flying between a pair of statues at Magma Rock
               // (scMagmaRockMoveFireball).
        {
            Uint8 unusedBeforeRollSide[2]; // refused and frozen
            Uint8 rollSide;                // 0 or 1: which statue of its pair
                                           // it flies toward
        };

        struct // A part of a statue's rising flame at Magma Rock
               // (scMagmaRockRaiseFlamePart).
        {
            Uint8 unusedBeforeFlameLevel[2]; // refused and frozen
            Uint8 flameLevel;                // its height in the column, 16
                                             // pixels a level
        };

        struct // A spark circling in to its centre, at Magma Rock's Blaze
               // tablet (scMagmaRockInsideOrbitParent).
        {
            Uint8 unusedBeforeStepsLeft[2]; // refused and frozen
            Uint8 stepsLeft;                // its steps left before it is
                                            // released
        };

        struct // An actor that blinks, as Magma Rock's statues and blasted wall
               // do (scStatueFlashUnderBurst).
        {
            Uint8 unusedBeforeFlashMask[3]; // refused, frozen and sceneCount
            Uint8 flashMask;                // its sprite flashes while
                                            // TickCount & this is set
        };

        struct // A statue that launches a fireball (fdActorLaunchAhead), or the
               // fireball an attached actor sends rolling (scActorAttach).
        {
            Uint8 unusedBeforeLaunchedActor[2]; // refused and frozen
            Uint8 launchedActorId;              // the actor sent rolling ahead
        };

        struct // An actor whose update flickers its colour
               // (scShamanVillageFlickerRock).
        {
            Uint8 unusedBeforeFlicker[2]; // refused and frozen
            Uint8 flickerColor;           // the colour attribute shown on its
                                          // lit ticks
            Uint8 flickerShift;           // lit every other tick at 0, every
                                          // other two * at 1
        };
    };

    union // Two halfwords whose meaning depends on what runs the actor.
    {
        struct
        {
            Sint16 timer;     // A tick count its update or script keeps
                              // (SW_TIMER).
            Sint16 userValue; // A value a script or scene keeps for itself
                              // (SW_USER_VALUE).
        };

        struct // A runner of Yallam's song game (scYallamRunSongPath): how far
               // along its path it is, and the song leader's command to every
               // runner, SONG_GAME_GO to SONG_GAME_HALT_AND_STAND.
        {
            Sint16 songStep;
            Sint16 songCommand;
        };

        struct                        // A child running round Yallam's big tree
                                      // (scYallamUpdateRunningChild).
        {
            Sint16 runningChildFlags; // CHILD_CHASES_GAME_CHILD, CHILD_TALKING
        };

        struct // A mote of light drifting up through a room
               // (scAirsRockInsideDriftMote): its lifetime,
               // PARTICLE_SLOW_LIFETIME or PARTICLE_QUICK_LIFETIME ticks, and
               // the ticks left of this drift.
        {
            Sint16 moteLifetime;
            Sint16 moteTicksLeft;
        };

        struct // The game flag it stands for: a stake Pound drives in, a switch
               // or a cone that sets or reads it.
        {
            Sint16 flag;
        };

        struct // An actor on the glow list (scLightSpritesAdd): the picture its
               // glow shows.
        {
            Sint16 lightFrame;
        };

        struct // Something circling a centre (a spark round an Adept, an orb, a
               // flame round a beacon): its angle round it and, where it turns
               // by its own speed, its turn each tick, in 1/65536 turns.
        {
            Sint16 circleAngle;
            Sint16 circleTurn;
        };

        struct // A fireball flying between a pair of Magma Rock's statues
               // (scMagmaRockMoveFireball): the first statue's actor of its
               // pair, rollSide picking the one it flies toward.
        {
            Sint16 unusedBeforeFireballPair;
            Sint16 fireballPairFirst;
        };

        struct // A field effect's spin, added to its sprite's rotation each
               // tick in 1/65536 turns, as FIELD_EFFECT.spin is.
        {
            Sint16 spin;
        };

        struct // A puff of smoke (scSmokeDrift): how fast it drifts sideways,
               // in 1/256 pixels a tick.
        {
            Sint16 smokeDrift;
        };

        struct // A Moai shaking or rocking (scAquaRockShakeMoai): where it is
               // in the shake, in 1/65536 turns, and how far the shake tips it.
        {
            Sint16 shakeAngle;
            Sint16 shakeAmount;
        };

        struct // A flame that turns about now and then (scKibomboFlickerFlame):
               // ticks until it next turns, and 1 while it faces west.
        {
            Sint16 flickerTicks;
            Sint16 flickerFlipped;
        };

        struct // A figure that shows an emote now and then
               // (scKandoreanTempleMeditate): ticks until the next, and the
               // actor it shows over.
        {
            Sint16 emoteTicks;
            Sint16 emoteActorId;
        };

        struct // A light circling up a beam of Jupiter Lighthouse
               // (scJupiterLighthouseCircleTheBeam): its angle round the beam,
               // in 1/65536 turns, and the steps it has climbed, three pixels
               // each.
        {
            Sint16 beamAngle;
            Sint16 beamClimb;
        };

        struct                   // The player as sand (fdActorMoveAsSand).
        {
            Sint16 sandMoving;   // 1 while it moves to the target set onto a
                                 // ledge or down a face
            Sint16 sandClimbing; // 1 while it clings to a climbable face
        };

        struct // The leader's motion and sprite flags, kept while it crosses a
               // rope or tightrope.
        {
            Sint16 ropeSavedMotionFlags;
            Sint16 ropeSavedSpriteFlags;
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

        struct // The caster's facing, kept while Cyclone spins it
               // (fdActorUpdateSpin).
        {
            Sint16 savedFacing;
        };

        struct // An emote bubble or attached effect riding an actor
               // (fdEffectCopyWatchedActorPos): the id of the actor it rides.
        {
            Sint16 unusedBeforeHostActorId;
            Sint16 hostActorId;
        };

        struct // An actor carrying another to launch (scActorAttach): the way
               // it launches it, in 1/65536 turns.
        {
            Sint16 unusedBeforeLaunchFacing;
            Sint16 launchFacing;
        };

        struct // A pillar sliding across Tundaria Tower's floor: the metatile
               // it started from, its column over its row's byte
               // (START_METATILE_ROW_MASK).
        {
            Sint16 startMetatile;
        };

        struct // A child at chase in Prox (CHASE_QUARRY): the child it runs
               // after.
        {
            Sint16 chaseQuarry;
        };

        struct // The player's footprints, and the splashes that take their
               // place in shallow water.
        {
            Sint16 footprintTicks; // ticks until the next footprint or splash
                                   // may be left
            Sint16 footprintSide;  // the foot that leaves the next one,
                                   // FOOTPRINT_BOTH_FEET after a stop
        };

        struct // Where it was created or placed, in pixels: what SC_WANDER_HOME
               // wanders around, and the spot a scene measures from or puts it
               // back on.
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

        struct // The two headings a member of the party looking about turns
               // between (scGabombaStatueLookAround), 1/65536 turns.
        {
            Uint16 lookFacing;
            Uint16 lookOtherFacing;
        };

        struct // A charge's metatile of the channel
               // (scGabombaStatueMoveCharge).
        {
            Sint16 chargeColumn;
            Sint16 chargeRow;
        };
    };
#if FIX_TYPE_PUNNING
    union
    {
        union FIELD_OBJECT *watchedActor; // The field object (an actor or a
                                          // field effect) its actor script
                                          // follows or faces. Scenes also hang
                                          // other things on it: a rope or
                                          // tightrope node, a hook to call, a
                                          // sparkle state or a VRAM address.
        Sint32              watchedTicks; // Smoke or rising spark tick count.
    };
#else
    union FIELD_OBJECT *watchedActor; // The field object (an actor or a field
                                      // effect) its actor script follows or
                                      // faces. Scenes also hang other things on
                                      // it: a rope or tightrope node, a hook to
                                      // call, a sparkle state, a VRAM address
                                      // or a tick count.
#endif
    void               *update;       // The actor's per-tick hook (an
                                      // OBJECT_UPDATE), kept as a plain pointer
                                      // as the effect options' hook is.
    // What a carrier moved this tick, which fdActorMoveWithCarriers adds to an
    // actor riding it, and that actor's carrier: the platform actor it stands
    // on, held as a field object.
    Sint32              stepX;
    Sint32              stepY;
    Sint32              stepZ;
    union FIELD_OBJECT *carrier;
} ACTOR;

STATIC_ASSERT(sizeof(ACTOR) == 128);
STATIC_ASSERT(offsetof(ACTOR, collisionFlags) == 89);

#if FIX_TYPE_PUNNING
#    define ACTOR_WATCHED_TICKS(actor) ((actor)->watchedTicks)
#else
#    define ACTOR_WATCHED_TICKS(actor) (*(Sint32 *)&(actor)->watchedActor)
#endif

void fdActorMoveHalfwayTowardTarget(ACTOR *actor);
void fdActorMoveHalfwayTowardTargetCopy(ACTOR *actor);

void fdActorStartIdleStub(void *);
void fdActorSetMoveTargetStub(ACTOR *, Sint32, Sint32, Sint32);
// Waits up to 600 ticks for an actor to reach its movement target.
void fdActorWaitForMoveStub(ACTOR *);
// Switches every sprite of an actor, one or a group of four, to an animation.
void fdActorSelectAnimationStub(void *, Sint32);
void fdActorWaitForScriptEndStub(ACTOR *);
void scActorWaitUntilLanded(ACTOR *actor);
void fdActorSetTargetPosFromMagnitudeAngle(ACTOR *actor,
                                           Sint32 magnitude,
                                           Sint32 angle);
ACTOR *
scPlaceTranslucentBlackActorFX(Sint32 x, Sint32 y, Sint32 z, Sint32 type);
extern const Sint32 ActorLaunchScript[];

extern const Sint32 ActorFaceWatchedScript[];
extern const Sint32 ActorOffsetScript[];
extern const Uint8  RepeatedSquashScript[];

// Sets bits in one of an actor's flag bytes.
static inline void  fdActorFlagsSet(Uint8 *flags, Uint8 bits)
{
    *flags |= bits;
}

#endif
