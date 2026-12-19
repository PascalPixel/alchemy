#ifndef ALCHEMY_SCENE_MARS_LIGHTHOUSE_AERIE_H
#define ALCHEMY_SCENE_MARS_LIGHTHOUSE_AERIE_H

// Mars Lighthouse's aerie, where the Doom Dragon is fought and the beacon lit:
// its event functions and its actor scripts.

#include "fixed_math.h"
#include "types.h"

struct ACTOR;

void          scMarsLighthouseAerieTalkToKyle(void);

void          scMarsLighthouseAerieFindWhoTheDragonWas(void);

void          scMarsLighthouseAerieUrgeOnToBeacon(void);

void          scMarsLighthouseAerieLightBeacon(void);
void          scMarsLighthouseAerieWatchGoldenSunRise(void);
void          scMarsLighthouseAerieEndRisingRings(struct ACTOR *actor);

void          scOrbUpdateRising(struct ACTOR *self);

extern Uint32 OrbRisingScript[];

extern Sint32 MarsLighthouseAerieBeaconSparkScript[];

void          scOrbSpawnRising(void);

extern Sint32 MarsLighthouseAerieBeamWidenScript[];
extern Uint32 MarsLighthouseAerieBeamShootUpScript[];
extern Uint32 MarsLighthouseAerieBeamRiseScript[];
extern Sint32 MarsLighthouseAerieWatchGoldenSunRiseScript[];

void          scTeleportArriveWhirling(void);

extern Sint32 MarsLighthouseAerieRisingRingTiles[];

void          scMarsLighthouseAerieUpdateRisingRings(struct ACTOR *actor);
void          scMarsLighthouseAerieHoldBackFromParents(void);
void          scMarsLighthouseAerieHoldBackFromParentsAgain(void);
void          scMarsLighthouseAerieOfferToCastMarsStar(void);
void          scMarsLighthouseAerieClearCastOffer(void);
void          scMarsLighthouseAerieTalkToIvan(void);
void          scMarsLighthouseAerieTalkToJennasMother(void);
void          scMarsLighthouseAerieTalkToJennasFather(void);
void          scMarsLighthouseAerieHaltJennasMother(void);
void          scMarsLighthouseAerieHaltJennasFather(void);

#endif
