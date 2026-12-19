#ifndef ALCHEMY_SCRIPT_COMMANDS_INTERNAL_H
#define ALCHEMY_SCRIPT_COMMANDS_INTERNAL_H

// Actors, movement and command entry points shared by the field scripts.

#include "psynergy_effects.h"
#include "system.h"
#include "field/actor.h"
#include "field/field_functions.h"
#include "field/field_engine_functions.h"
#include "field/script_commands.h"
#include "field/stubs.h"
#include "sound/stubs.h"
#include "sounds.h"

struct HANGING_VINE_LINK;
struct HANGING_VINE_SLOT;
struct HANGING_VINE_WORK;
struct ORBITING_PARTICLE;
struct ROPE_NODE;
struct TIGHTROPE_NODE;

UNREAD_RESULT          fdEffectCopyWatchedActorPos(ACTOR *actor);
ACTOR                 *fdActorFindNearestFacingTarget(ACTOR *self, Sint32 id);
Bool                   fdActorIsNotAttachedEffect(ACTOR *actor);
void                   fdCameraFollow(ACTOR *target, Sint32 keepCurrentPos);
void                   fdEffectSpawnFallingParticles(void);
Bool                   fdMapGridBlocksJump(ACTOR *actor, Sint32 *pos);
struct ROPE_NODE      *fdRopeFindNodeNear(Sint32 *position);
struct TIGHTROPE_NODE *fdTightropeFindNodeNear(Sint32 *position);
void                   fdEffectAdvanceSpinAngle(ACTOR *actor);
void                   fdEffectUpdateAllSlots(void);
void                   fdEffectLandDouseDrop(ACTOR *actor);
void                   fdEffectUpdateDriftingFallActor(ACTOR *particle);
void                   fdBattleEffectUpdateAllEffectSlots(void);
UNREAD_RESULT     fdEffectUpdateFrostGlint(struct ORBITING_PARTICLE *particle);
void              fdEffectUpdateOrbitingParticleFade(ACTOR *particle);
void              fdEffectUpdateOrbitingParticleLeft(ACTOR *particle);
void              fdEffectUpdateOrbitingParticleRight(ACTOR *particle);
void              fdRisingParticlesUpdate(void);
void              fdLineScrollArmDMA(void);
void              fdLineScrollBuildPage(void);
Sint32            fdEffectHueChannelRamp(Sint16 hue);
void              fdEffectUpdateSparkles(void);
Uint16            fdInputGetDpadAngleEightWay(void);
void              fdEffectUpdateMoveHand(ACTOR *src);
void              fdEffectUpdateOutAndBack(FIELD_PARTICLE *effect);
void              fdEffectSwayParticle(ACTOR *actor);
void              fdEffectUpdateShrinkingOrbitActor(ACTOR *particle);
void              fdEffectRunSparkEmitter(ACTOR *emitter);
void              fdActorSetRevealSpriteColor(Sint32 value);
struct ROPE_NODE *fdRopeAllocateNode(void);
void              fdRopeReservedNoOperation(void);
void              fdRopeDebugSwing(ACTOR *actor);
struct TIGHTROPE_NODE *fdTightropeAllocateNode(void);
void                   fdTightropeCoil(Sint32 index, Sint32 from, Sint32 to);
void fdTightropeLash(Sint32 index, Sint32 firstId, Sint32 secondId);
void fdTightropeUntie(Sint32 index, Sint32 firstId, Sint32 secondId);
void fdTightropeDebugSwing(ACTOR *actor);
struct HANGING_VINE_WORK *fdHangingVineInit(Sint32 spriteId);
struct HANGING_VINE_SLOT *fdHangingVineFindFreeSlot(void);
struct HANGING_VINE_LINK *fdHangingVineAllocateLink(void);
void                      fdWorldMapStepZoom(void);

#endif
