#ifndef ALCHEMY_SCENE_EFFECTS_H
#define ALCHEMY_SCENE_EFFECTS_H

// Shared scene visual effects, particles, geysers, vents, smoke, lightning,
// whirlwinds, sparks and cached tile tables.

#include "fixed_math.h"
#include "types.h"
#include "window/window_sprite.h"

struct ACTOR;
struct GEYSER_WORK;

// How long such a particle lives before it starts again: a slow swell and the
// 12 ticks it stays gone after, or a quick one.
enum
{
    PARTICLE_SLOW_LIFETIME  = 212,
    PARTICLE_QUICK_LIFETIME = 116
};

// A glow sprite queued for the OAM: the link at its depth, attributes 0 and 1
// as one word, and attribute 2's fields.
typedef struct LIGHT_OAM
{
    Uint32 link;
    Uint32 attr01;
    Uint16 tile     : 10;
    Uint16 priority : 2;
    Uint16 palette  : 4;
    Uint16 attr3; // no code names it
} LIGHT_OAM;

// A spark of the aerie's beam: where it is, how fast it drifts up and its age
// in ticks.
typedef struct BEAM_SPARK
{
    Sint32 pos[3];
    Sint32 unusedBeforeDrift; // no code names it
    Sint32 drift;             // taken off its height each tick
    Sint32 unusedAfterDrift;  // no code names it
    Uint32 age;
} BEAM_SPARK;

// The sprite words as one stored pair, or the attributes field by field.
typedef union SPARK_OAM
{
    struct
    {
        Uint32 first;
        Uint32 second;
    } words;

    OAM_DATA oam;
} SPARK_OAM;

// The field effect state as the Golden Rings read it: the VRAM cache entry
// their sprites share, in bytes FIELD_EFFECT_STATE leaves unnamed.
typedef struct LINKED_EFFECT_STATE
{
    Uint8  beforeVramBlock[1984];
    Uint16 vramBlock;
} LINKED_EFFECT_STATE;

// A spark of Venus Lighthouse's entrance: its position and velocity in 16.16
// pixels, and its tick.
typedef struct SPARK_STATE
{
    Sint32 x;
    Sint32 y;
    Sint32 z;
    Sint32 velocityX;
    Sint32 velocityY;
    Sint32 velocityZ;
    Sint32 frame;
} SPARK_STATE;

// The pictures of Gabomba Statue's channel pieces, 16 pixels square in 256
// colours, one for each piece in the order of the statue's CHANNEL_PIECE
// (graphics/field/cached_a.png). The statue unpacks them into the VRAM cache
// for its raised blocks.
extern Uint8        FieldChannelPieceTiles[];

// The glows of Jupiter Lighthouse's path pieces, 16 pixels square in 256
// colours: the lit channel of each piece a path block carries
// (graphics/field/cached_b.png).
extern Uint8        FieldPathGlowTiles[];

// The energy block's glow, 32 by 64 pixels in 256 colours
// (graphics/field/cached_c.png).
extern Uint8        FieldEnergyBlockGlowTiles[];

// Compressed tiles the Dullahan's room unpacks into the VRAM cache for its glow
// sprites (graphics/field/cached_d.png).
extern Uint8        FieldCachedTilesD[];

// Compressed ground tiles (graphics/field/ground_tiles.png).
extern const Uint8  FieldGroundTiles[];

// An explosion's 16 sprite colours (graphics/field/explosion_palette.pal).
extern const Uint16 FieldExplosionPalette[];

// The sparks of the explosion that Loho's cannon blast and the Northern
// Reaches' shattered ice wall throw over the screen: how many, a spark's life
// in ticks (the explosion sprite sheet's eight pictures, four ticks each), the
// sprite palette their colours are loaded into (FieldExplosionPalette), and
// their depth slot among the field engine's sprites.
#define EXPLOSION_SPARK_COUNT   96
#define EXPLOSION_SPARK_TICKS   32
#define EXPLOSION_SPARK_PALETTE 15
#define EXPLOSION_SPARK_DEPTH   100

// A geyser's compressed tiles (graphics/field/geyser.png).
extern const Uint8 FieldGeyserTiles[];

// The geysers Scoop digs up in Gondowan Cliffs and in Yampi Desert's scorpion
// pit (each scene's GEYSER_WORK): the most sprites btGeyserDraw queues in a
// tick, and the geysers a room can have.
#define GEYSER_SPRITES       80
#define GEYSER_ENTRIES       16

// A geyser's six-second round, and the ticks of it at which it starts to rise
// and to fall.
#define GEYSER_PERIOD_TICKS  360
#define GEYSER_RISE_TICK     60
#define GEYSER_FALL_TICK     240

// The pixels a geyser rises to.
#define GEYSER_MAX_HEIGHT    64

// The terrain id and collision slot of the first geyser: the geysers take the
// last GEYSER_ENTRIES of the 256 terrain ids.
#define GEYSER_FIRST_TERRAIN (256 - GEYSER_ENTRIES)

// The geysers' state (each scene's GEYSER_WORK), kept in the inventory
// snapshot's spare space.
#define GEYSER_STATE                                                           \
    ((struct GEYSER_WORK *)(InventorySnapshot + INVENTORY_SNAPSHOT_SPARE))

// The lightning bolt's picture (RESOURCE_LIGHTNING_TILES and
// RESOURCE_LIGHTNING_MAP), shown on BG0 for the strike: its tiles at the start
// of character block 0, and its map, LIGHTNING_MAP_ROWS rows of
// LIGHTNING_MAP_COLUMNS numbered from tile 512, on screen block
// LIGHTNING_SCREEN_BLOCK.
#define LIGHTNING_TILES        64
#define LIGHTNING_MAP_ROWS     16
#define LIGHTNING_MAP_COLUMNS  4
#define LIGHTNING_SCREEN_BLOCK 4

// The Lemurian Ship's background palette, the blues of the band along its hull
// and the surf, in the scenes that show the ship: Atteka Inlet, Lemuria's dock
// and the ship's deck.
#define LEMURIAN_SHIP_PALETTE  11

// The runs of a background palette's colours the shore scenes turn a step at a
// time: 12 to 15, the surf, and on LEMURIAN_SHIP_PALETTE also 4 to 9, the blues
// of the band along its hull.
#define HULL_BAND_FIRST_COLOR  4
#define HULL_BAND_LAST_COLOR   9
#define SURF_FIRST_COLOR       12
#define SURF_LAST_COLOR        15

// The same run of four as Gondowan Cliffs (background palette 0) and SW Atteka
// Islet (palette 3) turn their water's colours in place
// (scGondowanCliffsCycleWaterColors, scSettlementsCycleWaterColors): its first
// colour and how many.
#define FIRST_WATER_COLOR      12
#define WATER_COLORS           4

// The ticks a puff of smoke from a chimney or a cooking fire rises and swells
// before it is released: Prox's, Kalt Island's (the Settlements), Shaman
// Village's and Kibombo's, each scene's own copy of the same drift.
#define SMOKE_TICKS            60

// The raised cue a whirlwind raises as it catches the leader, which each scene
// with whirlwinds answers by carrying him off on it: the Jupiter Lighthouse
// rooms with fdWhirlwindCarryLeader (shared/whirlwind_update.c raises it),
// Air's Rock with scAirsRockRideWhirlwind and its inside with
// scAirsRockInsideRideWhirlwind.
#define RAISED_RIDE_WHIRLWIND  200

// The vents of Aqua Rock and Taopo Swamp (VENT_WORK, shared/vent_*.c): the most
// vents a room has, and the most actors besides the leader their puffs land on.
#define VENT_MAX               16
#define VENT_IDS_MAX           4

// One vent: whether it blows, the ticks to its next puff, its position and its
// gust's speed, in 16.16 pixels a tick.
typedef struct VENT_ENTRY
{
    Sint16 active;
    Sint16 timer;
    FIXED  x;
    FIXED  y;
    FIXED  z;
    FIXED  value;
} VENT_ENTRY;

// The vents of the room, in the inventory snapshot's spare space (VENT_STATE):
// their tick counter, the room's hook run each tick, its vents and the actors
// their puffs land on, besides the leader.
typedef struct VENT_WORK
{
    Sint32     count;
    Sint32     (*hook)(void);
    VENT_ENTRY entries[VENT_MAX];
    Uint16     ids[VENT_IDS_MAX];
} VENT_WORK;

// The vents' state, kept in the inventory snapshot's spare space.
#define VENT_STATE    ((VENT_WORK *)(InventorySnapshot + INVENTORY_SNAPSHOT_SPARE))

// How far apart a and b are, never negative, as a vent's thrown object tests
// whether it rests on another in x and z (scene/shared/actor_vent_bounce.c).
// Each is read twice.
#define DIFF(a, b)    ((a) - (b) >= 0 ? (a) - (b) : (b) - (a))
// The names scene/shared/actor_vent_bounce.c's two functions take in both
// rooms' copies: whether a thrown object rests on another, and its motion.
#define VENT_TOUCHING VentIsTouching
#define VENT_BOUNCE   scVentBounce

// Vent index's entry: `state` moved on by index entries and read as the first,
// as the vents' accessors (scVentSetBlowing, scVentSetGust) read it.
#define VENT_AT(state, index)                                                  \
    ((VENT_WORK *)((Uint8 *)(state) + (index) * sizeof(VENT_ENTRY)))

void          scPaletteCycleSetPausesInScripts(Sint32 value);
void          scJupiterLighthouseLoadPalettes(Sint32 mode);
void          scActorRaiseFromMetatile(Sint32 id);
void          fdWhirlwindCarryLeader(void);
void          scWhirlwindCarryLeaderLower(void);
Sint32        scPosFlatDistance(FIXED *a, FIXED *b);
void          scWhirlwindUpdate(struct ACTOR *self);
struct ACTOR *scWhirlwindSpawn(struct ACTOR *src);
Sint32        scActorEmitSmoke(struct ACTOR *actor);
Sint32        scActorEmitSmokeUnused(struct ACTOR *actor);
void          scJupiterLighthousePlaceRaisedActors(void);
void          scLightSpritesDraw(void);
void          scLightSpritesInitChannelPieces(void);
void          scLightSpritesInitPathGlows(void);
void          scLightSpritesInitEnergyBlockGlow(void);
#if FIX_FUNCTION_SIGNATURES
void scLightSpritesAdd(Sint32 id, Sint32 frame);
#endif
void scLightSpritesAddCounted(Sint32 id, Sint32 frame);
void scLightSpritesSetPriority(Sint32 value);
struct ACTOR *
scPlaceTranslucentBlackActorFX(FIXED x, FIXED y, FIXED z, Sint32 type);
struct ACTOR *scCreateActor(Sint32 x, Sint32 y, Sint32 z, Sint32 kind);
struct ACTOR *scCreateImportedActor(Sint32 x, Sint32 y, Sint32 z, Sint32 type);
void          scRockEndFalling(void);
void          fdGroundParticlesDraw(void);
void          scGroundParticlesSetAnchor(Sint32 id);
Sint32        scVentAdvanceCounter(Sint32 limit);
void          scVentSetGust(Sint32 index, Sint32 value);
void          scVentSetId(Sint32 i, Sint32 id);
#endif
