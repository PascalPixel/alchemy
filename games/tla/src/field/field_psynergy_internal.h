#ifndef ALCHEMY_FIELD_PSYNERGY_INTERNAL_H
#define ALCHEMY_FIELD_PSYNERGY_INTERNAL_H

#include "psynergy_effects.h"
#include "field/field.h"
#include "field/field_psynergy.h"
#include "field/world_map.h"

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

struct CHASE;
struct MOTION_OBJECT;
struct WINDOW;

// Field Psynergy lookup tables, graphics and RAM-copied decoder symbols
// (field_psynergy_lookups.c, field_effect_tables.c, field_psynergy_tables.c,
// burst_spark_palette.list.tsv, burst_glow.list.tsv, world_map_places.s,
// picture_decode.s, ld_script.ld).
extern const Uint8           OamShapeSizes[12][2];
extern const Sint32          BlazeTintColors[4];
extern const Uint16          BurstExplosionPalette[];
extern const Uint8           BurstGlowTiles[];
extern const Uint8           HoverGlowLevels[96];
extern const WORLD_MAP_PLACE WorldMapPlaces[];
extern const Uint16          RingPictureTiles[256];
extern const Uint8           BattleEffectDecodePictureCode[];
extern const Uint8           BattleEffectDecodePictureCopyEnd[];
extern Uint8                 BattleEffectDecodePictureBlockSize[];
extern const Uint16          ScoopDugItems[16];
extern const Sint32          SummonTabletSquashScript[];

void fdPictureShiftColumnsByWave(Uint8 *src, Uint8 *dest, Sint32 phase);
void fdScoopDustUpdateGrain(EFFECT_SPR              *sprite,
                            FIELD_PSYNERGY_PARTICLE *particle,
                            Sint32                   tiles);
void fdBgMapDrawClipped16x16(Sint32 x, Sint32 y);
void fdCanvasPlotPolarPixel(void  *unused,
                            FIXED  radius,
                            Sint32 angle,
                            Sint32 color);
void fdPsynergyDecodePicture(PICTURE_SOURCE *src, void *buf, Sint32 size);
void fdMapGridMarkJumpIfOpen(FIXED x, FIXED z, Sint32 layer, FIXED base);
void fdMapScreenInit(void);
void fdMapScreenRelease(void);
void fdEffectFlickerActorAndSpawnArcs(ACTOR *actor);
void fdEffectCycleActorAndSpawnArcs(ACTOR *actor);
void fdPsynergyUpdateArrow(void);
void fdAvoidUpdateRingBackHalf(ACTOR *particle);
void fdAvoidUpdateRingFrontHalf(ACTOR *particle);
void fdAvoidDropRing(ACTOR *src);
void fdEffectUpdateAvoidCaster(ACTOR *caster);
void fdPsynergyUpdateBurst(void);
void fdBattleEffectPlotHalfCanvasPixel(Sint32 x, Sint32 y, Sint32 color);
void fdBattleEffectPlotCanvasPixel(Sint32 x, Sint32 y, Sint32 color);
void fdBattleEffectDrawHalfCanvasLine(
    Sint32 x0, Sint32 y0, Sint32 x1, Sint32 y1, Sint32 color);
void   fdBattleEffectDrawHalfCanvasCircle(Sint32 cx,
                                          Sint32 cy,
                                          Sint32 radius,
                                          Sint32 color);
void   fdColorBufferDarkenOneLevel(Uint8 *buf, Sint32 count);
void   fdColorBufferDarkenTwoLevels(Uint8 *buf, Sint32 count);
void   fdColorBufferDarkenFourLevels(Uint8 *buf, Sint32 count);
void   fdParticleBurstEnd(void);
void   fdCycloneCarryLeader(void);
void   fdCycloneLiftLeader(void);
void   fdActorUpdateSpin(struct MOTION_OBJECT *actor);
void   fdEffectUpdateHaltParticle(FIELD_PARTICLE *effect);
void   fdPsynergyUpdateHaltedActor(ACTOR *actor);
Sint32 fdHoverGlowGetColor(Sint32 counter, Sint32 level);
void   fdHoverGlowUpdate(void);
void   fdPsynergyUpdateLash(void);
void   fdMapScreenPlaceLeaderAt(Sint32 x, Sint32 z);
void   fdMapScreenStepToPlace(Sint32 *screenX, Sint32 *screenY, Sint32 step);
void   fdWindowSpriteListMove(struct WINDOW *window, Sint32 dx, Sint32 dy);
void   fdMapScreenUpdateMarkers(void);
void   fdMapScreenDraw(void);
void   fdMapScreenDrawRow(Uint32 column, Sint32 row);
void   fdMapScreenDrawColumn(Sint32 column, Sint32 row);
void   fdMapScreenUpdateScroll(void);
void   fdPsynergyUpdatePound(void);
void   fdPoundSinkFist(void);
void   fdEffectUpdateSpinAngle(ACTOR *actor);
void   fdEffectUpdateRetreatCaster(ACTOR *actor);
void   fdPsynergyUpdateRing(void);
void   fdPsynergyWatchSandGround(void);
void   fdPictureSinkColumnsByWave(Uint8 *src, Uint8 *dest, Sint32 phase);
void   fdSandInitLeaderSprite(EFFECT_SPR *sprite, Sint32 tiles);
void   fdSandDrawLeaderSprite(void *sprite);
void   fdSandSpawnGrain(EFFECT_SPR              *sprite,
                        FIELD_PSYNERGY_PARTICLE *particle,
                        Sint32                   unused,
                        Sint32                   tiles,
                        Sint32                   high);
void   fdGrowingParticleUpdate(EFFECT_SPR              *sprite,
                               FIELD_PSYNERGY_PARTICLE *particle,
                               Sint32                   unused,
                               Sint32                   tiles);
void   fdScoopUpdate(void);
void   fdSummonTabletCyclePictures(ACTOR *actor);
void   fdMotionStepTowardTarget(struct CHASE *chase, FIXED speed);
void   fdSummonTabletUpdateRunes(void);
void   fdEffectWanderAroundAnchor(ACTOR *effect);
void   fdEffectCircleAnchor(ACTOR *effect);

#endif
