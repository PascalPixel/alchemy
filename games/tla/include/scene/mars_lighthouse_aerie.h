#ifndef ALCHEMY_SCENE_MARS_LIGHTHOUSE_AERIE_H
#define ALCHEMY_SCENE_MARS_LIGHTHOUSE_AERIE_H

// Mars Lighthouse's aerie, where the Doom Dragon is fought and the beacon lit:
// its event functions, its actor scripts, and a byte view of a field sprite
// that the beacon's lighting reads.

#include "fixed_math.h"
#include "types.h"

struct ACTOR;

// A field sprite (FIELD_SPR) read a byte at a time, as the aerie's flames take
// the beacon fire's priority and the Mars Star's sprite its colours and the
// star's icon.
typedef struct MARS_LIGHTHOUSE_AERIE_SPR
{
    Uint8 link[4];
    Uint8 y; // Attribute 0's y.
    // Attribute 0's high byte.
    Uint8 affineModeMosaic : 5;
    Uint8 fullColor        : 1;
    Uint8 shape            : 2;
    Uint8 attr1[2];
    Uint8 tileLow; // Attribute 2's low byte.
    // Attribute 2's high byte: tileHigh holds tile number bits 9..8.
    Uint8 tileHigh : 2;
    Uint8 priority : 2;
    Uint8 palette  : 4;
    Uint8 attr3[2];
    Uint8 scale[4];
    // VRAM cache entry holding its tiles.
    Uint8 vramBlock;
    Uint8 cacheFlags;
    Uint8 rotation[2];
    Uint8 size[4];       // Width, height and the x and y offsets.
    Uint8 lastAnimation; // The animation number last selected.
    Uint8 dirty;         // Nonzero redraws its pixels.
    Uint8 flags;         // The sprite flags (SPR_FLAG).
    Uint8 layerCount;
} MARS_LIGHTHOUSE_AERIE_SPR;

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
