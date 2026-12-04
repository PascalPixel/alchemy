#ifndef ALCHEMY_MAP_GRID_H
#define ALCHEMY_MAP_GRID_H

// Map grids: their metatiles, layers, animations and blend scripts, and the map
// grid state.

#include "fixed_math.h"
#include "static_assert.h"
#include "types.h"
#include "field/field.h"
#include "system.h"

// A map metatile's metatile behavior (`MAP_GRID_METATILE.behavior`): what
// stepping on, pushing against or searching the metatile does.
typedef enum METATILE_BEHAVIOR
{
    METATILE_BEHAVIOR_NORMAL             = 0,   // Open ground: nothing happens
                                                // there.
    METATILE_BEHAVIOR_CUE_FIRST          = 1,   // 1 to 239: the scene's own
                                                // scripts, step cue or exit
                                                // when stepped on
                                                // (fdRunStepCueOrExit), examine
                                                // cue when the player presses A
                                                // facing the metatile.
    METATILE_BEHAVIOR_CUE_LAST           = 239,
    METATILE_BEHAVIOR_ENCOUNTER_GROUND_A = 240, // Ground with encounters of its
                                                // own: grounds 1 and 2 of the
                                                // map's zones.
    METATILE_BEHAVIOR_ENCOUNTER_GROUND_B = 241,
    // 242 to 247: examine cues with lines of their own, the same on every map
    // (fdExamineMetatile, FieldExamineCueMessageOffsets).
    METATILE_BEHAVIOR_JAR                = 242,
    METATILE_BEHAVIOR_BARREL             = 243,
    METATILE_BEHAVIOR_WOODEN_BOX         = 244,
    METATILE_BEHAVIOR_GRAVE              = 245,
    METATILE_BEHAVIOR_BOOKS              = 246,
    METATILE_BEHAVIOR_WELL               = 247,
    METATILE_BEHAVIOR_JUMP_FORWARD_UNREACHED =
        249,                              // Jumps forward like
                                          // METATILE_BEHAVIOR_JUMP_FORWARD, but
                                          // fdUpdateWalking never passes it to
                                          // fdRunPushMetatile.
    METATILE_BEHAVIOR_DESERT_SAND  = 250, // Ground that hurts the party over
                                          // time: the Lamakan Desert's sand.
    METATILE_BEHAVIOR_CLOAK        = 251, // Ground Cloak keeps the leader
                                          // hidden on; stepping off it ends
                                          // Cloak.
    // 252 to 254: metatiles the leader pushes against (fdRunPushMetatile).

    METATILE_BEHAVIOR_LEDGE        = 252, // Jumped down with Down held.
    METATILE_BEHAVIOR_CLIMB        = 253, // Climbed up or down with Up or Down
                                          // held.
    METATILE_BEHAVIOR_JUMP_FORWARD = 254, // Jumped across.
    // Blocks whatever the heights.
    METATILE_BEHAVIOR_WALL         = 255
} METATILE_BEHAVIOR;

// One metatile of a map layer: its metatile tiles and flags, its metatile
// behavior and its shape, an index into the shape table.
typedef struct MAP_GRID_METATILE
{
    Uint16 metatileTilesAndFlags; // bits: 15..14 the priority an actor standing
                                  // on it takes, if not 0 (also read by
                                  // fdMapGridGetMetatileHighFlags) | 13..12 the
                                  // layer such an actor takes, + 1, if not 0 |
                                  // 11..0 metatile tiles (ACTOR_CAMERA_TILE)
    Uint8  behavior;              // an METATILE_BEHAVIOR
    Uint8  shape;                 // Indexes the 4-byte shape table
                                  // (MapGridShapes): the shape's kind in the
                                  // first byte's low four bits, then its height
                                  // samples.
} MAP_GRID_METATILE;

STATIC_ASSERT(sizeof(MAP_GRID_METATILE) == 4);
STATIC_ASSERT(offsetof(MAP_GRID_METATILE, behavior) == 2);
STATIC_ASSERT(offsetof(MAP_GRID_METATILE, shape) == 3);

// The number of the metatile tiles a map metatile draws, in its low 12 bits.
#define MAPGRID_METATILE_TILES_ID_MASK 0x00000fff

// The map's running blend script, which sets the blend registers over time
// (fdBlendScriptRun, each tick from fdBlendScriptStart).
typedef struct BLEND_SCRIPT_STATE
{
    Uint16 *script; // where 0xffff loops back to; null for none
    Uint16 *cursor; // the next command
    Uint16  delay;  // ticks left before the next command
    Uint16  paused; // nonzero holds the script where it is
} BLEND_SCRIPT_STATE;

// One of the 16 tileset animations, which copy tiles into VRAM by script
// (fdTilesetAnimationUpdate): groups of four halfwords, the source tile, the
// count, the destination tile and the ticks to wait.
typedef struct TILESET_ANIM
{
    const Uint16 *start;  // where 0xffff loops back to; null for none
    const Uint16 *cursor; // the next group
    Uint16        timer;  // ticks left of the current wait
    Uint16        paused; // nonzero, set by a scene, holds the animation
} TILESET_ANIM;

// A layout's three layers, by what they hold. Most layouts give them priorities
// 3, 2 and 1.
typedef enum MAP_GRID_LAYER_INDEX
{
    MAPGRID_LAYER_GROUND   = 0, // `BG3`: the ground, at the back
    MAPGRID_LAYER_MIDDLE   = 1, // `BG2`: walls and edges, under the actors
    MAPGRID_LAYER_OVERHEAD = 2, // `BG1`: roofs and tree tops, over the actors
    MAPGRID_LAYER_COUNT    = 3
} MAP_GRID_LAYER_INDEX;

STATIC_ASSERT(sizeof(TILESET_ANIM) == 12);

// A position on the world map, as its walkability check reads it.
typedef struct WORLD_POS
{
    FIXED x;      // 16.16 fixed-point pixels
    FIXED height; // 16.16 fixed-point pixels
    FIXED y;      // 16.16 fixed-point pixels
} WORLD_POS;

// The layout's metatile tiles, 32 KB of EWRAM at 0x02020000: each metatile's
// tiles 8 bytes, its four tile entries. fdMapGridLoadMap decodes them in.
extern Uint32 MetatileTiles[];
// The World Map's 32-pixel blocks, 32 to a row of MetatileTiles, wrapping
// round: a 16.16 coordinate shifted down this far is a block.
#define WORLD_MAP_BLOCK_SHIFT   21
#define WORLD_MAP_BLOCK_PIXELS  32
#define WORLD_MAP_BLOCKS_ACROSS 32

// The tileset animations' tiles, 16 KB of EWRAM at 0x02028000.
extern Uint8 MapGridAnimationTiles[];

// The map's shape table, 16 KB of EWRAM at 0x0202c000: 4-byte entries that
// MAP_GRID_METATILE.shape indexes.
extern Uint8 MapGridShapes[];

// 32 KB of EWRAM at 0x02038000 holding background tiles, such as the world
// map's char blocks 2 and 3, which fdWorldMapEndStillImage copies back after
// the still image.
extern Uint8 BgTileBuffer[];

// The map grid: 128 by 128 metatiles, each 16 pixels square, wrapping at its
// edges.
#define MAPGRID_SIZE                128
// A map grid row, MAPGRID_SIZE metatiles, as a shift.
#define MAPGRID_ROW_SHIFT           7
#define MAPGRID_METATILE_PIXELS     16
// The map grid's metatiles, row by row, in RamMapGridMetatileBuffer
// (system/definitions.h): the metatile at column x, row y is
// MAPGRID_METATILES[y * MAPGRID_SIZE + x].
#define MAPGRID_METATILES           ((MAP_GRID_METATILE *)RamMapGridMetatileBuffer)
// A whole pixel coordinate's map metatile, in pixels.
#define MAPGRID_METATILE_PIXEL_MASK 0xfff0
// The low four bits of a shape's first byte: its kind, which height function
// reads its samples (MapGridTerrainHeightFunctions).
#define MAPGRID_SHAPE_KIND_MASK     0xf

// HEAP_SLOT_WORLD_MAP_AFFINE under its own name, which no code reads; the world
// map keeps its WORLD_MAP_AFFINE_STATE in the slot.
#define WorldMapAffineStateWork                                                \
    (*(Uint8 **)&HeapSlots[HEAP_SLOT_WORLD_MAP_AFFINE])

// A row of MapsWork: a layout's resources, each counted from
// ResourceIdEmptyMap.
typedef struct MAP_RESOURCES
{
    Uint16 header;
    Uint16 palette;
    Uint16 tiles[3];       // For char blocks 1, 2 and 3.
    Uint16 animationTiles; // Into MapGridAnimationTiles.
} MAP_RESOURCES;

STATIC_ASSERT(sizeof(MAP_RESOURCES) == 12);
STATIC_ASSERT(offsetof(MAP_RESOURCES, tiles) == 4);
STATIC_ASSERT(offsetof(MAP_RESOURCES, animationTiles) == 10);

// Every layout's resources, by map number (src/map/resources.s).
extern const MAP_RESOURCES MapsWork[];

// A terrain kind's ground height: from a metatile's height samples and a pixel
// (pixelX, pixelY) within the 16 by 16 metatile, the height in 16.16 pixels.
typedef Sint32             (*TERRAIN_HEIGHT_FN)(const Uint8 *heightBytes,
                                    Sint32       pixelX,
                                    Sint32       pixelY);
extern const TERRAIN_HEIGHT_FN
                    MapGridTerrainHeightFunctions[TERRAIN_KIND_COUNT];
extern const Sint8  WorldMapDirectionOffsets[8][2];
extern const Uint32 WorldMapUnitScale[2];

// One background layer of the field map: its scroll position, origin, parallax
// against the view, drift and wrap, and its first map metatile.
typedef struct MAP_GRID_LAYER_SCROLL
{
    FIXED              x, y;             // 16.16 fixed-point pixels
    FIXED              offsetX, offsetY; // 16.16 fixed-point pixels
    FIXED              scaleX, scaleY;   // 16.16 fixed point, toFIXED(1) moves
                                         // with the view
    FIXED              speedX, speedY;   // 16.16 fixed-point pixels per tick
    FIXED              phaseX, phaseY;   // 16.16 fixed-point pixels
    Uint16             maskX, maskY;     // a drifting layer's wrap mask, in
                                         // 8-pixel tiles
    MAP_GRID_METATILE *metatiles;        // the layer's first metatile in the
                                         // map metatile buffer
} MAP_GRID_LAYER_SCROLL;

// The field map's state: the followed position, screen shake, tileset
// animations, blend script, view and its bounds, and three scrolling layers.
typedef struct MAP_GRID_SCROLL_STATE
{
    FIXED                *origin;                     // The followed point,
                                                      // read as x, height and z
                                                      // in 16.16 fixed-point
                                                      // pixels;
                                                      // fdCameraFollowActor
                                                      // points it at the
                                                      // camera's position.
    FIXED                 shakeX, shakeY, shakeDecay; // Screen shake amplitudes
                                                      // in 16.16 fixed-point
                                                      // pixels, and the 16.16
                                                      // factor that scales them
                                                      // each tick.
    Uint8                *markers;                    // The layout's treasure
                                                      // spots, for
                                                      // fdPlaceTreasureSpots.
    Uint16                flags;                      // REG_DISPCNT bits:
                                                      // sprites and the BG1 to
                                                      // BG3 shown.
    Uint8                 wideTiles;                  // Nonzero: tileset
                                                      // animations copy 64-byte
                                                      // tiles.
    // Nonzero: the leader leaves footprints.
    Uint8                 footprints;
    TILESET_ANIM          animations[16];
    BLEND_SCRIPT_STATE    blend;
    FIXED                 view[2];                // The view's top left, x then
                                                  // y, 16.16 fixed-point
                                                  // pixels.
    FIXED                 minX, minY, maxX, maxY; // 16.16 fixed-point pixels.
    Sint8                 animationActive;        // Set while a BG1 animation
                                                  // runs; the tileset
                                                  // animations are then neither
                                                  // suspended nor resumed.
    Uint8                 unused[3];
    Uint8                 enabled[3];             // Each layer's BG priority,
                                                  // written into its BGCNT;
                                                  // zero hides the layer.
    Uint8                 blendControl;           // The last BLDCNT the blend
                                                  // script set; with mode 1 in
                                                  // bits 7..6 its values go to
                                                  // BLDALPHA, else to BLDY.
    MAP_GRID_LAYER_SCROLL layers[3];              // BG3, BG2 and BG1, in that
                                                  // order.
} MAP_GRID_SCROLL_STATE;

// The map's view position (MAP_GRID_SCROLL_STATE.view): its left and its top, x
// then y, in 16.16 fixed-point pixels.
static inline FIXED *fdMapGridScrollStateView(MAP_GRID_SCROLL_STATE *grid)
{
    return grid->view;
}

#include "field/perspective.h"

STATIC_ASSERT(sizeof(MAP_GRID_LAYER_SCROLL) == 48);
STATIC_ASSERT(offsetof(MAP_GRID_LAYER_SCROLL, metatiles) == 44);
STATIC_ASSERT(sizeof(MAP_GRID_SCROLL_STATE) == 404);
STATIC_ASSERT(offsetof(MAP_GRID_SCROLL_STATE, animations) == 24);
STATIC_ASSERT(offsetof(MAP_GRID_SCROLL_STATE, blend) == 216);
STATIC_ASSERT(offsetof(MAP_GRID_SCROLL_STATE, view) == 228);
STATIC_ASSERT(offsetof(MAP_GRID_SCROLL_STATE, animationActive) == 252);
STATIC_ASSERT(offsetof(MAP_GRID_SCROLL_STATE, layers) == 260);

#endif
