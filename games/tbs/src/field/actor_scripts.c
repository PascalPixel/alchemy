// The actor scripts the field's commands start: walking off and turning to face
// a set way, the dust puffs, the emote bubble's pop and the movement types
// fdActorSetMovementType starts by number; and, among them, the glyphs a
// message types before its speaker's first voice blip.

#include "battle/battle.h"
#include "field/actor_script.h"
#include "field/script_commands.h"
#include "field/field.h"
#include "window/message_speed.h"

// An actor sent off from where the leader stands: it walks to where it was
// sent, stands, and turns to face the way it was given.
// clang-format off
const Sint32 ActorLaunchScript[] = {
    SC_SYNC,
    SC_WAIT(1),
    SC_ANIMATION(ANIM_STAND),
    SC_CALL(fdActorStepAngle),
    SC_END,
};
// clang-format on

// A ledge jump's dust puffs (fdEffectSpawnDustPuff): one with its second
// animation lives about 40 ticks, one with its first about 20.
const Sint32 DustPuffLongScript[] = {
    SC_WAIT(1),
    SC_LOOP(38, SC_TOP),
    SC_RELEASE,
};

const Sint32 DustPuffShortScript[] = {
    SC_WAIT(1),
    SC_LOOP(18, SC_TOP),
    SC_RELEASE,
};

// Turns the actor until it faces the way it was given.
const Sint32 ActorStepAngleScript[] = {
    SC_CALL(fdActorStepAngle),
    SC_END,
};

// The glyphs a message types before its speaker's first voice blip, by message
// speed option (fdMessageSetVoiceFromActor): the same as the gaps between
// blips, MessageSpeedVoiceGaps.
const Uint8 MessageSpeedVoiceRates[] = {
    [MESSAGE_SPEED_SLOW]   = 1,
    [MESSAGE_SPEED_NORMAL] = 3,
    [MESSAGE_SPEED_FAST]   = 10,
};

// The emote bubble's pop: it appears squashed to half its width and a quarter
// taller, springs back in smaller swings every 2 ticks until it is square,
// stays 30 ticks and is released.
const Sint32 EmoteBubbleScript[] = {
    SC_ADD(SW_SCALE_X, -toFIXED(1) / 2),
    SC_ADD(SW_SCALE_Y, toFIXED(1) / 4),
    SC_WAIT(2),
    SC_ADD(SW_SCALE_X, toFIXED(1) / 4),
    SC_ADD(SW_SCALE_Y, -toFIXED(1) / 8),
    SC_WAIT(2),
    SC_ADD(SW_SCALE_X, toFIXED(1) / 8),
    SC_ADD(SW_SCALE_Y, -toFIXED(1) / 16),
    SC_WAIT(2),
    SC_ADD(SW_SCALE_X, toFIXED(1) / 8),
    SC_ADD(SW_SCALE_Y, -toFIXED(1) / 16),
    SC_WAIT(2),
    SC_ADD(SW_SCALE_X, toFIXED(1) / 16),
    SC_ADD(SW_SCALE_Y, -toFIXED(1) / 32),
    SC_WAIT(2),
    SC_ADD(SW_SCALE_X, -toFIXED(1) / 16),
    SC_ADD(SW_SCALE_Y, toFIXED(1) / 32),
    SC_WAIT(2),
    SC_ADD(SW_SCALE_X, -toFIXED(1) / 32),
    SC_ADD(SW_SCALE_Y, toFIXED(1) / 64),
    SC_WAIT(2),
    SC_ADD(SW_SCALE_X, toFIXED(1) / 32),
    SC_ADD(SW_SCALE_Y, -toFIXED(1) / 64),
    SC_WAIT(2),
    SC_WAIT(30),
    SC_RELEASE,
};

// Shows for 40 ticks, then frees the actor.
const Sint32 ActorWaitScript[] = {
    SC_WAIT(40),
    SC_RELEASE,
};

// Movement type 2, a townsperson strolling about: walks 4 to 12 pixels at a
// time within 16 of where it stands, stopping 20 ticks between walks and 60
// after every third.
const Sint32 MovementTypeWanderScript[] = {
    SC_SPEED(0.5),
    SC_ACCELERATION(0.05),
    SC_SET(SW_COLLISION, ACTOR_BLOCKED_BY_SOLID | ACTOR_PUSHABLE | ACTOR_SOLID),
    SC_LABEL(1),
    SC_ANIMATION(ANIM_WALK),
    SC_WANDER_HOME(4, 8, 16),
    SC_SYNC,
    SC_ANIMATION(ANIM_STAND),
    SC_WAIT(20),
    SC_ANIMATION(ANIM_WALK),
    SC_WANDER_HOME(4, 8, 16),
    SC_SYNC,
    SC_ANIMATION(ANIM_STAND),
    SC_WAIT(20),
    SC_ANIMATION(ANIM_WALK),
    SC_WANDER_HOME(4, 8, 16),
    SC_SYNC,
    SC_ANIMATION(ANIM_STAND),
    SC_WAIT(60),
    SC_LOOP(SC_FOREVER, SC_TO(1)),
    SC_END,
};

// Movement type 1: stands where it is.
const Sint32 MovementTypeStandScript[]       = {SC_END};

// Movement type 7: takes away the actor's shadow and collision, then stands.
const Sint32 MovementTypeResetActionScript[] = {
    SC_CALL(fdActorClearSpriteAndCollisionFlags),
    SC_END,
};

// Movement type 3: as MovementTypeWanderScript, in steps of 2 to 4 pixels
// within 8.
const Sint32 MovementTypeWanderNearScript[] = {
    SC_SPEED(0.5),
    SC_ACCELERATION(0.05),
    SC_SET(SW_COLLISION, ACTOR_BLOCKED_BY_SOLID | ACTOR_PUSHABLE | ACTOR_SOLID),
    SC_LABEL(1),
    SC_ANIMATION(ANIM_WALK),
    SC_WANDER_HOME(2, 2, 8),
    SC_SYNC,
    SC_ANIMATION(ANIM_STAND),
    SC_WAIT(20),
    SC_ANIMATION(ANIM_WALK),
    SC_WANDER_HOME(2, 2, 8),
    SC_SYNC,
    SC_ANIMATION(ANIM_STAND),
    SC_WAIT(20),
    SC_ANIMATION(ANIM_WALK),
    SC_WANDER_HOME(2, 2, 8),
    SC_SYNC,
    SC_ANIMATION(ANIM_STAND),
    SC_WAIT(60),
    SC_LOOP(SC_FOREVER, SC_TO(1)),
    SC_END,
};

// Movement type 4: paces a little slower, pausing only 4 ticks between steps of
// 2 to 4 pixels, within 6 of where it stands.
const Sint32 MovementTypeWanderCloseScript[] = {
    SC_SPEED(0.4),
    SC_ACCELERATION(0.2),
    SC_ANIMATION(ANIM_WALK),
    SC_LABEL(1),
    SC_WANDER_HOME(2, 2, 6),
    SC_SYNC,
    SC_WAIT(4),
    SC_LOOP(SC_FOREVER, SC_TO(1)),
};

// Movement type 5: follows the watched actor.
const Sint32 MovementTypeFollowWatchedScript[] = {
    SC_CALL(fdActorMoveTowardTarget),
    SC_LOOP(SC_FOREVER, SC_TOP),
};

// Movement type 6: keeps turning toward the leader, whom fdActorSetMovementType
// makes it watch.
const Sint32 MovementTypeFaceLeaderScript[] = {
    SC_CALL(fdActorTurnTowardWatchedActor),
    SC_LOOP(SC_FOREVER, SC_TOP),
};

// Keeps turning to face the watched actor, once a tick.
const Sint32 ActorFaceWatchedScript[] = {
    SC_FACE_WATCHED,
    SC_WAIT(1),
    SC_LOOP(SC_FOREVER, SC_TOP),
};
