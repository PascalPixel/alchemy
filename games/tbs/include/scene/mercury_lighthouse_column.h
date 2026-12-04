#ifndef ALCHEMY_MERCURY_LIGHTHOUSE_COLUMN_H
#define ALCHEMY_MERCURY_LIGHTHOUSE_COLUMN_H

// The scripts of the pool's metatiles in Mercury Lighthouse and its entrance
// (shared/mercury_lighthouse_column.c).

#include "types.h"

struct ACTOR;

void          scMercuryLighthouseSpawnRipple(struct ACTOR *src);
Bool          scMercuryLighthouseRiseSpark(struct ACTOR *effect);
Bool          scMercuryLighthouseGrowLight(struct ACTOR *actor);
Bool          scMercuryLighthouseSwellLightOut(struct ACTOR *actor);
Sint32        scMercuryLighthouseFollowLeader(struct ACTOR *actor);

// The pool's heart gives the leader lights, a column of light over him.
void          scMercuryLighthouseChargeLights(void);

// A plain stepping square takes the leader's lights away.
void          scMercuryLighthouseLoseLights(void);
// Pushing against the pool's edge hops the leader two metatiles.
void          scMercuryLighthouseHopAcrossPool(void);
// Out in the water, ripples spread from the leader.
void          scMercuryLighthouseRippleAroundLeader(void);
// Retreat: remove the column of light.
void          scMercuryLighthouseRemoveColumnOnRetreat(void);

// The scripts the pool's lights and sparks run, which each scene defines or
// includes (shared/mercury_lighthouse_column_tables.c), and the d-pad's
// headings.
extern Sint32 MercuryLighthouseSparkScript[];
extern Sint32 MercuryLighthouseGrowLightScript[];
extern Sint32 MercuryLighthouseLightOutScript[];
extern Sint32 MercuryLighthouseColumnScript[];
extern Uint16 MercuryLighthouseMoveAngles[];

#endif
