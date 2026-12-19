#ifndef ALCHEMY_FIELD_PSYNERGY_INTERNAL_H
#define ALCHEMY_FIELD_PSYNERGY_INTERNAL_H

#include "field/field.h"
#include "field/field_psynergy.h"

// The steps, one a tick, in which Halt's and Catch's effects fly from the
// caster to their target or back.
#define CAST_THROW_STEPS 10

// A spark that circles a centre: the centre in 16.16 fixed-point pixels, the
// angle and radius it is drawn at, and its age in ticks (-1 while unused).
typedef struct WHIRL_SPARK
{
    FIXED  x;
    FIXED  y;
    FIXED  z;
    Sint32 angle;            // 1/65536 turns
    Sint32 unusedAfterAngle; // no code names it
    FIXED  radius;           // 16.16 fixed-point pixels
    Sint32 age;
} WHIRL_SPARK;

// The cycling glow of the Parch disc and the Ring: red stays put while green
// and blue swing either side of their middles, each colour a step further along
// the swing.
#define GLOW_RED                28
#define GLOW_GREEN              23
#define GLOW_GREEN_SWING        8
#define GLOW_BLUE               12
#define GLOW_BLUE_SWING         10
// The cycling shine of Burst's and Pound's canvas: one channel or two swing
// CANVAS_SHINE_SWING levels either side of CANVAS_SHINE_MIDDLE.
#define CANVAS_SHINE_MIDDLE     16
#define CANVAS_SHINE_SWING      12

// A 256-colour picture's size in the 16-colour tiles a sprite counts.
#define OBJ_TILES_PER_8BPP_TILE (TILE_SIZE_8BPP / TILE_SIZE_4BPP)

// A sprite layer (SPR_ANIMATION) as fdPsynergyDecodePicture reads it: how its
// pictures are coded and the one shown.
typedef struct PICTURE_SOURCE
{
    Uint8        unused[5];               // no code names it
    Uint8        decodeMode;              // its colorMode
    Uint8        priority;                // no code here names it
    Uint8        format;                  // its mode
    const void **pictures;
    Uint8        unusedAfterPictures[10]; // no code names it
    Uint8        picture;
} PICTURE_SOURCE;

// A flag block: a puddle's actor and the flag that says it is frozen, in a list
// ended by ACTOR_LIST_END (fdFlagBlockPlaceAll).
typedef struct ACTOR_FLAG
{
    Uint16 actor;
    Sint16 flags;
} ACTOR_FLAG;

void   fdPictureShiftColumnsByWave(Uint8 *src, Uint8 *dest, Sint32 phase);
void   fdScoopDustUpdateGrain(EFFECT_SPR              *sprite,
                              FIELD_PSYNERGY_PARTICLE *particle,
                              Sint32                   tiles);
void   fdBgMapDrawClipped16x16(Sint32 x, Sint32 y);
void   fdCanvasPlotPolarPixel(void  *unused,
                              FIXED  radius,
                              Sint32 angle,
                              Sint32 color);
void   fdPsynergyDecodePicture(PICTURE_SOURCE *src, void *buf, Sint32 size);
void   fdMapGridMarkJumpIfOpen(FIXED x, FIXED z, Sint32 layer, FIXED base);
void   fdMapScreenInit(void);
void   fdMapScreenRelease(void);
void   fdPsynergyShrinkToCaster(ACTOR *actor, Sint32 x, Sint32 y, Sint32 z);
Sint32 fdPsynergyGetCanvasPriority(ACTOR *actor, Sint32 facing);
void   fdPsynergyStartSceneSprite(void);

#endif
