#ifndef ALCHEMY_FIELD_H
#define ALCHEMY_FIELD_H

// The field engine's shared functions, globals and actor scripts.

#include "edition.h"
#include "fixed_math.h"
#include "static_assert.h"
#include "types.h"
#include "field/actor.h"
#include "field/field_functions.h"
#include "field/scene_tables.h"
#include "system/globals.h"
#include "window/menu_list.h"

struct ACTOR;

// An IWRAM word the scrolling camera's setup clears; nothing in the tree reads
// it.
extern Sint32       CameraUnreadWordA;
// The second IWRAM word the scrolling camera's setup clears; also unread. With
// no reader to give them a role, the two are numbered in IWRAM order.
extern Sint32       CameraUnreadWordB;
extern const Sint32 ActorDefaultScript[];
extern const Uint8  WorldMapBattleEnvironments[];
// The size of fdRenderDecodePicture, copied to HEAP_SLOT_TICK_SCRATCH; an
// address equal to the size (ld_script.ld).
extern Uint8        RenderDecodePictureCodeSize[];
// Four 256-byte colour tables (remap0 to remap3), indexed by pixel: the
// SPR_COL_MODE tables after SpriteColorTables' five, the first also remapping
// the command icons (fdSpriteColorRemapPixels).
extern const Uint8  SpriteColorGreyTable[];

struct BATTLE_EFFECT_PARM;
struct FIELD_POS;
struct MENU_SPR;
struct CUE;
struct ACTOR_PLACE;

// The Colosso opponent's path player, at the start of SceneLocalState: the path
// in COLOSSO_RACE_STATE is played back or recorded by
// scColossoUpdatePathOpponent.
typedef struct PATH_RECORDER
{
    Sint16 mode;      // a PATH_RECORDER_MODE (scene/colosso_setup.h)
    Sint16 mirror;    // nonzero mirrors the path across the finish
    Sint16 actorId;   // the actor id moved along the path
    Uint16 pathIndex; // the next halfword of COLOSSO_RACE_STATE.path, x then z
    Sint16 still;     // ticks the actor has not moved; from 3 it stands
                      // (ANIM_STAND)
} PATH_RECORDER;

// A Venus Lighthouse switch or pillar socket's map metatile.
typedef struct SWITCH_METATILE
{
    Uint32 x; // 16-pixel map metatiles
    Uint32 z; // 16-pixel map metatiles
} SWITCH_METATILE;

// One of a ledge jump's dust puffs (fdEffectSpawnDustPuff): SC_WAIT(1) looped
// 38 times, then SC_RELEASE.
extern const Sint32 DustPuffLongScript[];
// The other dust puff: the same, looped 18 times.
extern const Sint32 DustPuffShortScript[];
extern Uint32       WorldMapGraphicsResources[][6];
// SC_WAIT(40), then SC_RELEASE: the one-off attached effect that ends by itself
// (fdEffectSetAttached, ATTACHED_EFFECT_ONCE).
extern const Sint32 ActorWaitScript[];
// The sparkles' 16 by 16 tiles, packed (fdEffectInitSparkles).
extern const Uint8  FieldEffectSparkleTiles[];
extern const Uint8  FieldExamineCueMessageOffsets[];
// The motes of light's 16 by 16 tiles, packed (fdMotesStart).
extern const Uint8  FieldEffectMoteTiles[];
extern Sint32       DjinnFiguresSpriteIds[];
extern Sint32       ShipRoomsShakeTimer;
struct FLOODGATE_LOG;
// The ACTOR_COUNT actors (HEAP_SLOT_ACTORS), 112 bytes each.
#define ActorsWork (*(ACTOR **)&HeapSlots[HEAP_SLOT_ACTORS])
// The lighthouse transition's pictures, packed (tagged LZ), decoded 4 KB after
// the tiles (scWorldMapPlayLighthouseTransition).
extern const Uint8 WorldMapPackedPictures[];
// The lighthouse transition's tiles, packed (tagged LZ).
extern const Uint8 WorldMapPackedTiles[];
// The lighthouse transitions' palettes, 32 bytes each, loaded as BG palette 14;
// indexed by WORLD_MAP_LIGHTHOUSE.
extern const Uint8 WorldMapPalettes[];

// The lighthouse whose beacon the world map shows lit
// (scWorldMapPlayLighthouseTransition), as WorldMapPalettes orders their
// colours.
typedef enum WORLD_MAP_LIGHTHOUSE
{
    WORLD_MAP_LIGHTHOUSE_MERCURY,
    WORLD_MAP_LIGHTHOUSE_VENUS,
} WORLD_MAP_LIGHTHOUSE;

// The race gauge's 16 colours, loaded as OBJ palette 14 (scColossoDrawGauge).
extern Uint16       ColossoGaugePalette[];
// Ticks in a row the chase has found a suspect cornered; at
// LOG_ROOMS_A_CORNERED_TICKS the chase raises its script.
extern Uint16       LogRoomsACorneredTicks;
// The size of fdActorUpdateAll's code, an address equal to the size
// (ld_script.ld).
extern Uint8        fdActorUpdateAllCodeSize[];
extern const Uint8  ActorBlinkSpriteColors[];
// The actor motion scripts: movement types 1 to 7, which fdActorSetMovementType
// starts by number, and two turning scripts with no movement type number.
// Movement type 1: a lone SC_END.
extern const Sint32 MovementTypeStandScript[];
// Movement type 2: wanders within 16 pixels of home (SC_WANDER_HOME) at half a
// pixel a tick.
extern const Sint32 MovementTypeWanderScript[];
// Movement type 3: the same within 8 pixels of home.
extern const Sint32 MovementTypeWanderNearScript[];
// Movement type 4: wanders within 6 pixels of home at 0.4 pixels a tick.
extern const Sint32 MovementTypeWanderCloseScript[];
// Waits to arrive, then turns by fdActorStepAngle until it faces the kept angle
// (fdActorLaunchFromLeader).
extern const Sint32 ActorLaunchScript[];
// Movement type 5: fdActorMoveTowardTarget every tick, forever.
extern const Sint32 MovementTypeFollowWatchedScript[];
// Movement type 7: fdActorClearSpriteAndCollisionFlags once, then SC_END.
extern const Sint32 MovementTypeResetActionScript[];
// Turns by fdActorStepAngle until it faces the kept angle, then SC_END.
extern const Sint32 ActorStepAngleScript[];
// Movement type 6: turns toward the leader every tick, forever.
extern const Sint32 MovementTypeFaceLeaderScript[];
extern const Sint32 RepeatedSquashScript[];
// Lamakan Desert's heat gauge (scHeatGaugeStart and scHeatGaugeDraw). The
// gauge's tiles, packed (tagged LZ).
extern Uint8        HeatGaugeTiles[];
// The gauge's 16 colours, loaded as OBJ palette 14.
extern const Uint16 HeatGaugePalette[16];
// The sprite picture decoder, ARM code run from a copy in
// HEAP_SLOT_TICK_SCRATCH.
extern Uint8        fdRenderDecodePicture[];
// The statue scene's three scrolling strips, packed (slDecompressByteLZ).
extern Uint8        SolSanctumStatueSpriteRowsGraphics[];
// The six large things' sprite animations, which pick their rectangles in
// PushedActorRectangles; each scene with them defines its own.
extern Uint32       PushedActorRectangleKinds[];
// The tilemap row drawer, run from a copy in HEAP_SLOT_RAM_CODE_TEMP.
extern const Uint8  fdTileMapDrawRows[];
// The size of fdTileMapDrawRows (picture_decode.s).
extern Uint8        fdTileMapDrawRowsCodeSize[];
// The size of fdWorldMapUpdateAffineLines, copied to HEAP_SLOT_RAM_CODE; an
// address equal to the size (ld_script.ld).
extern Uint8        fdWorldMapUpdateAffineLinesCodeSize;
extern const Sint32 WorldMapFootprintActions[6];
// The direction pad's headings, defined as Uint16 in facing.c. Declared here
// with the sign, so Up's three quarters of a turn reads negative; the player's
// steps keep each one as a Uint16 again, the same heading.
extern const Sint16 WorldMapKeyHeadings[16];

// The field effects' scripts and tables (field_engine_tables.c,
// actor_scripts.c, field_effect_tables.c and
// graphics/field_effects/field_effects.list.tsv).
extern const Uint16 InputDpadAngles[];
extern const Sint8  HaltFlickerColorModes[];
// The 32 by 16 spark of Avoid's falling arcs (arc_spark.png), 4 bits a pixel;
// fdPsynergyAvoid loads it.
extern const Uint8  FieldEffectArcSparkTiles[];
extern const Sint32 GrowthLeafScript[];
// Waits to arrive, sets off fdEffectSpawnHeavyImpact and releases the actor:
// Force's fist as it lands.
extern const Sint32 ForceFistScript[];
// The emote bubble's script (fdActorShowEmoteById): eight 2-tick steps of
// squash and stretch (SC_ADD to SW_SCALE_X and SW_SCALE_Y), 30 ticks still,
// then SC_RELEASE.
extern const Sint32 EmoteBubbleScript[];
extern const Sint32 FieldEffectParticleScript[];
extern const Uint32 FieldEffectPulseScales[];
extern const Sint32 FieldEffectSourceHoldScript[];
extern const Sint16 FieldEffectTargetRangeByMode[];
// A lone SC_RELEASE: an actor that has arrived releases itself
// (fdMindReadUpdateCrescent).
extern const Sint32 FieldEffectUntargetedActorScript[];
// The 32 by 16 spark a field Psynergy's particles draw (spark.png), 4 bits a
// pixel; fdPsynergyLoadResources loads it.
extern const Uint8  FieldEffectSparkTiles[];
extern const Uint8  FieldEffectQuadrantModes[];
// The eight tints (PALETTE_TINT_CUSTOM and an RGB555 colour) a field Psynergy
// fades the palettes toward, picked by the tick counter or by the
// FLAG_PSYNERGY_TINT flags (fdPsynergyFadeToCastColor).
extern const Sint32 FieldPsynergyCastColors[];
extern const Sint16 WeatherRainSplashFrames[];
// The ground particles' 16 by 16 tiles, packed (slDecompressByteLZ).
extern const Uint8  WeatherParticleTiles[];

// The first five 256-byte colour tables of SPR_COL_MODE, indexed by pixel.
extern const Uint8  SpriteColorTables[][256];
// The sprites' shadow, 16 by 8 at 256 colours, loaded into VRAM cache entry 93.
extern const Uint8  ActorShadowTiles[];

#include "graphics/render_placement.h"

struct SPR_ANIMATION;
struct SPR;
struct ACTOR;
struct FIELD_POS;
struct WORLD_MAP_AFFINE_PAIR;
struct WORLD_MAP_SCANLINE;
struct SCRIPT_OPERANDS;
struct WORLD_POS;

// How the actor system runs (fdActorSystemInit): which camera follows the
// actors and which update moves them.
typedef enum ACTOR_SYSTEM_MODE
{
    ACTOR_SYSTEM_MAP       = 2, // A town, a dungeon or the sprite viewer: the
                                // scrolling camera.
    ACTOR_SYSTEM_WORLD_MAP = 3, // The world map: the fixed camera, which
                                // projects 3D points onto the screen.
    // A battle: the fixed camera, and the battle's own motion update.
    ACTOR_SYSTEM_BATTLE    = 4
} ACTOR_SYSTEM_MODE;

// SPR_ANIMATION.kind: the facing table a sprite animation's pictures follow
// (fdSpriteComposePicture, facing.c).
typedef enum ANIMATION_FACING_KIND
{
    ANIM_FACING_NONE                    = 0,  // The animation script's own
                                              // picture whatever the facing;
                                              // zero also marks a free sprite
                                              // animation.
    ANIM_FACING_ONE_PICTURE             = 1,  // 8 sectors: one picture,
                                              // mirrored to the left.
    ANIM_FACING_FRONT_BACK              = 2,  // 8 sectors: a front and a back
                                              // picture.
    ANIM_FACING_THREE_PICTURES          = 3,  // 16 sectors: front, side and
                                              // back.
    ANIM_FACING_FOUR_PICTURES           = 4,  // 64 sectors, with four pictures.
    ANIM_FACING_FIVE_PICTURES           = 5,  // 16 sectors, with five pictures.
    ANIM_FACING_SIX_PICTURES            = 6,  // 64 sectors, with six pictures.
    ANIM_FACING_EIGHT_PICTURES          = 8,  // 8 sectors centred on the
                                              // compass directions, a picture
                                              // for each.
    ANIM_FACING_TWO_PART                = 20, // ANIM_FACING_FRONT_BACK's table
                                              // for a sprite drawn in two
                                              // parts, the second the next
                                              // sprite id (the sprite viewer).
    ANIM_FACING_FRONT_BACK_SWAPPED      = 22, // As ANIM_FACING_FRONT_BACK, with
                                              // the front picture mirrored the
                                              // other way.
    ANIM_FACING_EIGHT_NO_TABLE          = 44, // Unused: no sprite's metadata or
                                              // animation takes this kind.
                                              // Ringed as eight facings by the
                                              // sprite viewer, but with no
                                              // facing table:
                                              // fdSpriteComposePicture draws it
                                              // as ANIM_FACING_NONE.
    // As ANIM_FACING_EIGHT_PICTURES, with three of the pictures mirrored.
    ANIM_FACING_EIGHT_PICTURES_MIRRORED = 88
} ANIMATION_FACING_KIND;

// SPR_ANIMATION.mode, from the metadata's pictureCodec: how a sprite
// animation's pictures are stored. Any other value is raw, for the picture
// decoder.
typedef enum SPR_PICTURE_CODEC
{
    SPRITE_PICTURE_RAW       = 0,
    SPRITE_PICTURE_TAGGED_LZ = 1, // slDecompressTaggedLZ's format
    SPRITE_PICTURE_LZ        = 3  // LZ-compressed
} SPR_PICTURE_CODEC;

// SPR.flags.
typedef enum SPR_FLAG
{
    SPRITE_FLAG_SHADOW   = 1 << 0, // its shadow is drawn; set when created
    // Drawn as an outline, in ACTOR_SYSTEM_STATE's edge and fill colours.
    SPRITE_FLAG_OUTLINED = 1 << 1
} SPR_FLAG;

// ACTOR.spriteStorageKind, its low four bits: what the actor's sprite pointer
// holds.
typedef enum ACTOR_SPR_KIND
{
    ACTOR_SPRITE_NONE  = 0, // nothing drawn
    ACTOR_SPRITE_ONE   = 1,
    ACTOR_SPRITE_GROUP = 2  // a list of up to four sprites, empty ones null
} ACTOR_SPR_KIND;

// ACTOR.spriteStorageKind's low four bits, its ACTOR_SPR_KIND.
#define ACTOR_SPRITE_KIND_MASK 15

// fdActorCreate's id / 4096: what sprites the actor is made with.
typedef enum ACTOR_CREATE
{
    ACTOR_CREATE_ONE_SPRITE = 0, // the id's sprite (ACTOR_SPRITE_ONE)
    ACTOR_CREATE_GROUP      = 2, // The sprites of the id and id + 1
                                 // (ACTOR_SPRITE_GROUP).
    // No sprite: any kind but the two above, and the one the camera actor
    // takes.
    ACTOR_CREATE_NO_SPRITE  = 8
} ACTOR_CREATE;

// An fdActorCreate id of ACTOR_CREATE `kind`, above its sprite.
#define ACTOR_CREATE_KIND(kind)  ((kind) << 12)

// The sprite id in fdActorCreate's id, below its ACTOR_CREATE (id / 4096).
#define ACTOR_CREATE_SPRITE_MASK 0xfff

// The world map's collision values (fdWorldMapGetCollision), 1 to 15; each
// indexes a row of WorldMapBattleEnvironments.
typedef enum WORLD_MAP_COLLISION
{
    WORLD_MAP_COLLISION_WALKABLE_FIRST =
        5,                                 // The party walks only on
                                           // WORLD_MAP_COLLISION_WALKABLE_FIRST
                                           // to
                                           // WORLD_MAP_COLLISION_WALKABLE_LAST
                                           // (fdWorldMapIsWalkable).
    WORLD_MAP_COLLISION_SHALLOW_WATER = 6, // Shallow water: a ripple follows
                                           // the leader as it walks.
    WORLD_MAP_COLLISION_DEFAULT       = 7, // Where neither collision layer has
                                           // a value.
    WORLD_MAP_COLLISION_FOREST        = 9, // Forest: the leader's sprite shows
                                           // its second layer and no shadow,
                                           // and encounters take a region's
                                           // forest zone.
    WORLD_MAP_COLLISION_WALKABLE_LAST = 12
} WORLD_MAP_COLLISION;

// A world map battle environment (WorldMapBattleEnvironments,
// fdWorldMapGetBattleEnvironment): what its ground means for battles, named by
// the battle background fdBattleBackgroundSelectForEnvironment gives it.
typedef enum BATTLE_ENVIRONMENT
{
    BATTLE_ENVIRONMENT_NONE        = 0, // Sol Sanctum's background.
    BATTLE_ENVIRONMENT_GRASSLAND   = 1, // ResourceIdGrasslandBackdrop.
    BATTLE_ENVIRONMENT_FOREST      = 2, // ResourceIdForestBackdrop; encounters
                                        // take a region's forest zone.
    BATTLE_ENVIRONMENT_DESERT      = 3, // ResourceIdDesertBackdrop.
    BATTLE_ENVIRONMENT_BEACH       = 4, // ResourceIdBeachBackdrop.
    BATTLE_ENVIRONMENT_SNOWFIELD   = 5, // ResourceIdSnowfieldBackdrop.
    BATTLE_ENVIRONMENT_SNOW_FOREST = 6, // ResourceIdSnowfieldBackdrop, for the
                                        // snowfield's forest.
    // ResourceIdBeachBackdrop, for shallow water
    // (WORLD_MAP_COLLISION_SHALLOW_WATER).
    BATTLE_ENVIRONMENT_SHALLOWS    = 7
} BATTLE_ENVIRONMENT;

// A world map metatile's encounter region (bits 30..24 of its block word),
// which picks its encounter zones (WorldMapEncounterRules), each named for the
// places whose entrances lie in it.
typedef enum WORLD_MAP_ENCOUNTER_REGION
{
    WORLD_MAP_ENCOUNTER_REGION_VALE_VAULT     = 1, // also Lunpa and Goma Cave
    WORLD_MAP_ENCOUNTER_REGION_BILIBIN_KOLIMA = 2, // Also Bilibin Cave and the
                                                   // bridge out of Goma Cave.
    WORLD_MAP_ENCOUNTER_REGION_XIAN_ALTIN     = 3, // Also Lama Temple and the
                                                   // Alpine Crossing.
    WORLD_MAP_ENCOUNTER_REGION_KALAY          = 4, // Also the Lamakan Desert's
                                                   // cave and Gondowan Cave's
                                                   // north end.
    WORLD_MAP_ENCOUNTER_REGION_TOLBI          = 5, // Also Kalay's docks,
                                                   // Altmiller Cave and the
                                                   // Gondowan Passage's north
                                                   // end.
    WORLD_MAP_ENCOUNTER_REGION_SUHALLA        = 6, // Also Lalivero, the Venus
                                                   // Lighthouse and the road to
                                                   // Babi Lighthouse.
    WORLD_MAP_ENCOUNTER_REGION_SNOWFIELD = 21,     // Takes the second world map
                                                   // graphics set
    // (fdWorldMapLoadGraphics) and
    // the snowfield's battle
    // environments
    // (fdWorldMapGetBattleEnvironment).
    // Fuchin Temple, the sign before Mogall Forest and the north end of Kolima
    // Bridge.
    WORLD_MAP_ENCOUNTER_REGION_FUCHIN    = 31
} WORLD_MAP_ENCOUNTER_REGION;

// A map metatile's terrain kind: the low four bits of its shape's first byte,
// which pick its height function from MapGridTerrainHeightFunctions.
typedef enum TERRAIN_KIND
{
    TERRAIN_FLAT                     = 0,  // the first sample everywhere
    TERRAIN_SLOPE_X                  = 1,  // from the first sample at x 0
                                           // towards the second
    TERRAIN_SLOPE_Y                  = 2,  // from the first sample at y 0
                                           // towards the second
    TERRAIN_STEP_SUM_DIAGONAL        = 3,  // step across diagonal x + y = 15,
                                           // higher sample on it
    TERRAIN_STEP_DIFFERENCE_DIAGONAL = 4,  // step across diagonal x = y, higher
                                           // sample on it
    TERRAIN_BEND_SUM_DIAGONAL        = 5,  // three samples, bending on the
                                           // diagonal x + y = 15
    TERRAIN_BEND_DIFFERENCE_DIAGONAL = 6,  // three samples, bending on the
                                           // diagonal x = y
    TERRAIN_ROUNDED_SQUARE           = 7,  // raised or sunken
                                           // (TerrainRoundedSquareMask)
    TERRAIN_STEP_X                   = 8,  // the first sample for x below 8,
                                           // then the second
    TERRAIN_STEP_Y                   = 9,  // the first sample for y below 8,
                                           // then the second
    TERRAIN_BEND_X                   = 10, // three samples along x, bending at
                                           // the middle
    TERRAIN_BEND_Y                   = 11, // three samples along y, read
                                           // unsigned
    TERRAIN_SAMPLE_TABLE             = 12, // sample TerrainSampleIndexTable
                                           // picks for each pixel
    TERRAIN_SAMPLE_TABLE_MIRRORED    = 13, // as TERRAIN_SAMPLE_TABLE, mirrored
                                           // left to right
    TERRAIN_FLAT_B                   = 14, // flat as TERRAIN_FLAT, by a copy of
                                           // its function
    TERRAIN_FLAT_C                   = 15, // flat as TERRAIN_FLAT, by another
                                           // copy
    TERRAIN_KIND_COUNT               = 16
} TERRAIN_KIND;

// What fdMapGridCheckCollision says of a step to a position.
typedef enum COLLISION
{
    COLLISION_TOO_LOW    = -1, // the ground there is more than 12 pixels lower
    COLLISION_NONE       = 0,  // the actor can step there
    COLLISION_TOO_HIGH   = 1,  // the ground there is more than 8 pixels higher
    COLLISION_IMPASSABLE = 2   // the metatile there is a wall
                               // (METATILE_BEHAVIOR_WALL)
} COLLISION;

// A screen shake's component left as it is; any negative value does.
#define SHAKE_KEEP (-1)

// The built-in scripts an actor script can hand its actor to: key checks, the
// player, the world map and the camera (actor_script.c).
extern const Sint32 ActorKeyCheckScript[];
extern const Sint32 ActorKeysScript[];
extern const Sint32 ActorPlayerScript[];
extern const Sint32 ActorWorldMapScript[];
extern const Sint32 ActorCameraScript[];
extern const Sint32 ActorApproachWatchedScript[];
extern const Sint32 ActorIdleScript[];

// The line scroll's state: two pages of BG1 to BG3 scroll offsets for each of
// the 160 scanlines, and the sine wave that bends them on each axis.
typedef struct LINE_SCROLL_STATE
{
    BG_SCROLL rows[2][160][3]; // per page and scanline: BG3, BG2, BG1
    Uint8     page;            // the page the HBlank DMA shows; the other is
                               // built
    Uint8     mode;            // set at the start; not read by name
    Uint16    frame;           // ticks built so far, added to BG3's y for the
                               // wave's phase
    Uint8     unused[4];       // zeroed with the block; nothing reads or writes
                               // it
    FIXED     frequencyX;      // phase per tick and per BG3 row, 16.16 wave
                               // table entries
    FIXED     frequencyY;      // phase per tick and per BG3 row, 16.16 wave
                               // table entries
    FIXED     stepX;           // 16.16 wave table entries a scanline, 256 a
                               // cycle
    FIXED     stepY;           // 16.16 wave table entries a scanline, 256 a
                               // cycle
    FIXED     ampX;            // 16.16 scale on the sine entry, which is then
                               // divided by 256
    FIXED     ampY;            // 16.16 scale on the sine entry, which is then
                               // divided by 256
} LINE_SCROLL_STATE;

STATIC_ASSERT(sizeof(LINE_SCROLL_STATE) == 3872);
STATIC_ASSERT(offsetof(LINE_SCROLL_STATE, page) == 3840);
STATIC_ASSERT(offsetof(LINE_SCROLL_STATE, frequencyX) == 3848);

// The line scroll's state, HEAP_SLOT_LINE_SCROLL under its own name, which
// scLineScrollInitWave takes for a scene's wave.
#define LineScroll (*(LINE_SCROLL_STATE **)&HeapSlots[HEAP_SLOT_LINE_SCROLL])

// One cycle of sine in 256 entries, 4.12 fixed point (4096 at the peak).
extern const Sint16 LineScrollWaveSine[];

// The entries of a wave's sine, one cycle.
#define LINE_SCROLL_WAVE_ENTRIES 256

// A wave's offset is its sine entry times its 16.16 amplitude, over this: an
// amplitude of toFIXED(1) swings 16 pixels each way.
#define LINE_SCROLL_WAVE_SCALE   256

// The entries of LineScrollWaveSine, which the Lemurian ship's ripple keeps
// again in its overlay.
#define LINE_SCROLL_WAVE_SINE                                                  \
    0, 100, 200, 301, 401, 501, 601, 700, 799, 897, 995, 1092, 1189, 1284,     \
        1379, 1474, 1567, 1659, 1751, 1841, 1930, 2018, 2105, 2191, 2275,      \
        2358, 2439, 2519, 2598, 2675, 2750, 2824, 2896, 2966, 3034, 3101,      \
        3166, 3229, 3289, 3348, 3405, 3460, 3513, 3563, 3612, 3658, 3702,      \
        3744, 3784, 3821, 3856, 3889, 3919, 3947, 3973, 3996, 4017, 4035,      \
        4051, 4065, 4076, 4084, 4091, 4094, 4096, 4094, 4091, 4084, 4076,      \
        4065, 4051, 4035, 4017, 3996, 3973, 3947, 3919, 3889, 3856, 3821,      \
        3784, 3744, 3702, 3658, 3612, 3563, 3513, 3460, 3405, 3348, 3289,      \
        3229, 3166, 3101, 3034, 2966, 2896, 2824, 2750, 2675, 2598, 2519,      \
        2439, 2358, 2275, 2191, 2105, 2018, 1930, 1841, 1751, 1659, 1567,      \
        1474, 1379, 1284, 1189, 1092, 995, 897, 799, 700, 601, 501, 401, 301,  \
        200, 100, 0, -100, -200, -301, -401, -501, -601, -700, -799, -897,     \
        -995, -1092, -1189, -1284, -1379, -1474, -1567, -1659, -1751, -1841,   \
        -1930, -2018, -2105, -2191, -2275, -2358, -2439, -2519, -2598, -2675,  \
        -2750, -2824, -2896, -2966, -3034, -3101, -3166, -3229, -3289, -3348,  \
        -3405, -3460, -3513, -3563, -3612, -3658, -3702, -3744, -3784, -3821,  \
        -3856, -3889, -3919, -3947, -3973, -3996, -4017, -4035, -4051, -4065,  \
        -4076, -4084, -4091, -4094, -4096, -4094, -4091, -4084, -4076, -4065,  \
        -4051, -4035, -4017, -3996, -3973, -3947, -3919, -3889, -3856, -3821,  \
        -3784, -3744, -3702, -3658, -3612, -3563, -3513, -3460, -3405, -3348,  \
        -3289, -3229, -3166, -3101, -3034, -2966, -2896, -2824, -2750, -2675,  \
        -2598, -2519, -2439, -2358, -2275, -2191, -2105, -2018, -1930, -1841,  \
        -1751, -1659, -1567, -1474, -1379, -1284, -1189, -1092, -995, -897,    \
        -799, -700, -601, -501, -401, -301, -200, -100

// Read as a halfword by fdActorSetOthersPaused: the actor id of the player's
// actor, which it leaves alone.
extern Uint8 PlayerActorId[];

#endif
