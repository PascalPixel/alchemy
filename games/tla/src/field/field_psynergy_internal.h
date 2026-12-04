#ifndef ALCHEMY_FIELD_PSYNERGY_INTERNAL_H
#define ALCHEMY_FIELD_PSYNERGY_INTERNAL_H

// The psynergy units declare their own forms of fdMapGridGetMetatileBehavior
// and fdMapGridIsClimbableMetatile.
#define OWN_fdMapGridGetMetatileBehavior
#define OWN_fdMapGridIsClimbableMetatile

// What the field_psynergy translation units share: their includes and local
// declarations.

// world_map.h first: battle.h names WORLD_MAP_STATE, and a struct declared
// before its definition keeps a smaller alignment, which
// field_psynergy_map_screen.c's copies of it show.
#include "field/world_map.h"
#include "window/window.h"
#include "window/stubs.h"
#include "field/perspective.h"
#include "system.h"
#include "game/main_routine_state.h"
#include "field/field_effect.h"
#include "field/field_effect_scripts.h"
#include "field/stubs.h"
#include "field/facing.h"
#include "fixed_math.h"
#include "types.h"
#include "macros.h"
#include "battle/battle_actor.h"
#include "field/scene_tables.h"
#include "battle/battle.h"
#include "debug/debug.h"
#include "field/field.h"
#include "game/game.h"
#include "menu/menu.h"
#include "sound/sound.h"
#include "field/actor.h"
#include "field/field_psynergy.h"
#include "field/field_psynergy_state.h"
#include "field/sprite.h"
#include "field/field_script.h"
#include "field/field_particle.h"
#include "field/effect_sprite.h"
#include "field/script.h"
#include "graphics/graphics.h"
#include "scene_ids.h"
#include "item_ids.h"
#include "text/msg_ids.h"
#include "field/arc_effect.h"
#include "field/canvas_sprite.h"
#include "field/map_grid.h"
#include "field/field_engine.h"
#include "field/view_move.h"
#include "field/actor_script.h"
#include "edition.h"

// The steps, one a tick, in which Halt's and Catch's effects fly from the
// caster to their target or back.
#define CAST_THROW_STEPS 10

// The shape of a free entry among the map's shape entries
// (fdMapShapeFindOrAdd).
#define MAP_SHAPE_FREE   255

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

// The states of a Retreat particle (fdRetreatUpdateSpark).
typedef enum RETREAT_PARTICLE_STATE
{
    RETREAT_PARTICLE_AIM         = 0, // placed on the main actor and aimed
    RETREAT_PARTICLE_FLYING      = 1, // back to RETREAT_PARTICLE_AIM on arrival
    RETREAT_PARTICLE_LAST_FLIGHT = 2  // Set by fdPsynergyRetreat: freed on
                                      // arrival
} RETREAT_PARTICLE_STATE;

// The view's sway (fdViewMoveSwing) as fdPsynergyRun casts Tremor and Grind at
// no object, in 16.16 pixels: it grows from SWAY_START to SWAY_PEAK by
// SWAY_RAMP a tick, holds for SWAY_HOLD_TICKS, and shrinks back to SWAY_START.
// Tremor's stronger sway at an object starts and ends there too.
#define SWAY_START      toFIXED(2)
#define SWAY_PEAK       toFIXED(6)
#define SWAY_RAMP       (toFIXED(3) / 20) // 0.15 pixels a tick
#define SWAY_HOLD_TICKS 10

// Cyclone's state (heap slot HEAP_SLOT_BATTLE_EFFECT): the particle burst
// (PARTICLE_BURST_STATE) at its start (run when kind is nonzero for a nearby
// kind-1 metatile from fdPsynergyGatherNearbyMetatiles), then the leader's ride
// on the whirlwind.
typedef struct CYCLONE_STATE
{
    Uint8  particleBurst[6920];
    Sint16 count;
    Uint8  unusedAfterCount[2]; // no code names it
    ACTOR *follower;            // the actor carried with the leader
    Sint16 state;               // the stage of the ride; 999 once it ends
    Sint16 timer;               // ticks into the ride
    Sint32 angle;               // the whirlwind's turn, 1/65536 turns
    Sint32 radius;
    FIXED  from[3];             // where the ride starts, 16.16 pixels
    FIXED  to[3];               // where it ends, 16.16 pixels
    Sint8  kind;                // nonzero runs the particle burst (nearby
                                // kind-1 metatile)
} CYCLONE_STATE;

// The cycling glow of the Parch disc and the Ring: red stays put while green
// and blue swing either side of their middles, each colour a step further along
// the swing.
#define GLOW_RED            28
#define GLOW_GREEN          23
#define GLOW_GREEN_SWING    8
#define GLOW_BLUE           12
#define GLOW_BLUE_SWING     10
// The cycling shine of Burst's and Pound's canvas: one channel or two swing
// CANVAS_SHINE_SWING levels either side of CANVAS_SHINE_MIDDLE.
#define CANVAS_SHINE_MIDDLE 16
#define CANVAS_SHINE_SWING  12

// The map screen's marker tiles (fdMapScreenInit draws them).
typedef enum WORLD_MARKER_TILE
{
    WORLD_MARKER_TILE_PARTY   = 0, // where the party is
    WORLD_MARKER_TILE_SHIP    = 2,
    WORLD_MARKER_TILE_NEAREST = 3  // the larger dot on the place nearest the
                                   // cursor
} WORLD_MARKER_TILE;

// A 256-colour picture's size in the 16-colour tiles a sprite counts.
#define OBJ_TILES_PER_8BPP_TILE (TILE_SIZE_8BPP / TILE_SIZE_4BPP)

// What Blaze does (BLAZE_STATE.mode).
typedef enum BLAZE_MODE
{
    BLAZE_FLICKER     = 0, // cast at nothing with no torch in reach: a flicker
    BLAZE_LIGHT_TORCH = 1, // cast at nothing: lights the nearest torch in reach
    BLAZE_SPRAY       = 2, // cast at a target: the jet of flame
    BLAZE_LONG_SPRAY  = 3  // the jet, faster and longer
                           // (FIELD_STATE.blazeLongSpray)
} BLAZE_MODE;

// The flames of Blaze's jet, and the smoke puffs they leave.
#define BLAZE_FLAMES           16
// The ticks a flame of the jet lives, in BLAZE_LONG_SPRAY and otherwise.
#define BLAZE_LONG_FLAME_TICKS 33
#define BLAZE_FLAME_TICKS      25

// Blaze's state (heap slot HEAP_SLOT_BATTLE_EFFECT): the flame tiles, 16 flames
// and 16 smoke puffs with their motion, where the jet starts and where it
// points, and the actor it has reached.
typedef struct BLAZE_STATE
{
    // No code names it.
    Uint8                   unused[4096];
    EFFECT_SPR              flames[BLAZE_FLAMES];
    FIELD_PSYNERGY_PARTICLE flameMotion[BLAZE_FLAMES];
    EFFECT_SPR              puffs[BLAZE_FLAMES];
    FIELD_PSYNERGY_PARTICLE puffMotion[BLAZE_FLAMES];
    Sint32                  origin[3];
    Uint16                  flameTile;
    Uint16                  puffTile;
    Uint16                  angle;
    Uint16                  targetAngle;
    Sint16                  hitObject;
    Sint8                   hit;
    Sint8                   emitting;
    Sint32                  speed;
    Sint32                  lifetime;
    Sint32                  gravity;
    Sint8                   mode; // BLAZE_MODE.
} BLAZE_STATE;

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

// The stages of a sway of the view (Tremor's and Grind's): it grows, holds,
// shrinks and settles, and SWAY_DONE ends it.
enum
{
    SWAY_GROW,
    SWAY_HOLD,
    SWAY_SHRINK,
    SWAY_SETTLE,
    SWAY_DONE = 999,
};

// A flag block: a puddle's actor and the flag that says it is frozen, in a list
// ended by ACTOR_LIST_END (fdFlagBlockPlaceAll).
typedef struct ACTOR_FLAG
{
    Uint16 actor;
    Sint16 flags;
} ACTOR_FLAG;

// Blaze tick callback defined in psynergy/cyclone.c and used by
// psynergy/blaze.c.
void   fdBlazeUpdateSpray(void);

// Cross-unit internal prototypes shared by the psynergy translation units.
Sint32 fdMapGridGetMetatileBehavior(Sint32 x, Sint32 z, Sint32 layer);
Sint32 fdMapGridIsClimbableMetatile(Sint32 x, Sint32 z, Sint32 layer);
void   fdPsynergyGatherNearbyMetatiles(void);
void   fdCyclonePlotArc(Sint32  radius,
                        Sint32  angle,
                        Uint16 *offsets,
                        Uint8  *pixels);
void   fdParticleBurstStart(void);
void   fdPsynergyRunTouchedScripts(void);
void   fdPictureShiftColumnsByWave(Uint8 *src, Uint8 *dest, Sint32 phase);
void   fdScoopDustUpdateGrain(EFFECT_SPR              *sprite,
                              FIELD_PSYNERGY_PARTICLE *particle,
                              Sint32                   tiles);
void   fdBgMapDrawClipped16x16(Sint32 x, Sint32 y);
void   fdCanvasPlotPolarPixel(Sint32 unused,
                              FIXED  radius,
                              Sint32 angle,
                              Sint32 color);
void   fdPsynergyDecodePicture(PICTURE_SOURCE *src, void *buf, Sint32 size);
void   fdBattleEffectShiftRowsDown(Uint8 *base, Sint32 stride, Sint32 rows);
void   fdMapGridMarkJumpIfOpen(FIXED x, FIXED z, Sint32 layer, FIXED base);
void   fdMapScreenInit(void);
void   fdMapScreenRelease(void);
void   fdPsynergyShrinkToCaster(ACTOR *actor, Sint32 x, Sint32 y, Sint32 z);
void   fdSpriteSetAnimationSpeedStub(void *sprite, Sint32 value);
Sint32 fdPsynergyGetCanvasPriority(ACTOR *actor, Sint32 facing);
void   fdPsynergyStartSceneSprite(void);

#endif
