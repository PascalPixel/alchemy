#ifndef ALCHEMY_ACTOR_VIEW_H
#define ALCHEMY_ACTOR_VIEW_H

// The sprite settings the field's code reaches through its stubs (an animation's or an actor's
// colour mode, an actor's sprite flags), and two scripts any actor can run.

#include "types.h"
#include "system.h"
#include "field/actor.h"

struct SPR;
struct SPR_ANIMATION;

struct FIELD_SPR;

void                fdSpriteSetAnimationColorModesStub(struct SPR *sprite, Uint32 colorMode);

void                fdActorSetSpriteFlagsStub(ACTOR *actor, Uint32 flags);
void                fdActorSetSpriteColorModeStub(ACTOR *actor, Uint32 colorMode);

// The camera following the leader within the map's bounds.
extern const Sint32 ActorCameraScript[];
// A script that ends at once.
extern const Sint32 ActorScriptEndScript[];

#endif
