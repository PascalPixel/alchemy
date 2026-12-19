#ifndef ALCHEMY_SCENE_MAGMA_ROCK_H
#define ALCHEMY_SCENE_MAGMA_ROCK_H

// What Magma Rock's outside (magma_rock.c) and inside (magma_rock_inside.c)
// share: where a statue's fire stops, the flag set while its Burst plays,
// crumbling pillars and the ember actor scripts.

#include "types.h"

// The collision codes a statue's fire stops at as it flies
// (scMagmaRockFireFromStatue, scMagmaRockInsideFireFromStatue): the edge of its
// way, and a lava fall, which it floods the room from
// (scMagmaRockInsideRaiseLava).
typedef enum MAGMA_ROCK_FIRE_STOP_METATILE
{
    METATILE_BEHAVIOR_MAGMA_ROCK_FIRE_EDGE = 212,
    METATILE_BEHAVIOR_MAGMA_ROCK_LAVA_FALL = 222
} MAGMA_ROCK_FIRE_STOP_METATILE;

// Set while a statue's fire bursts where it lands, so that Burst there does not
// target the statue again (scMagmaRockFireFromStatue,
// scMagmaRockInsideFireFromStatue).
#define FLAG_FIRE_BURST_PLAYING FLAG_SCENE_TEMP(0xf0)

// A crumbling pillar of Magma Rock (scMagmaRockCrumblePillar): its actor and
// its flag.
typedef struct MAGMA_ROCK_CRUMBLING_PILLAR
{
    Uint16 id;
    Uint16 flags;
} MAGMA_ROCK_CRUMBLING_PILLAR;

extern Uint32 MagmaRockEmberScript[];
extern Sint32 MagmaRockFlameEmberScript[];

#endif
