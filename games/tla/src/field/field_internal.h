#ifndef ALCHEMY_FIELD_INTERNAL_H
#define ALCHEMY_FIELD_INTERNAL_H

// What every part of the field object shares: its includes and the names two or
// more parts use. field.c includes it before the parts, and each part includes
// it too, so that a part read on its own still resolves. It places no bytes.

#include "fixed_math.h"
#include "types.h"
#include "resource_ids.h"
#include "system.h"
#include "field/sprite.h"
#include "field/perspective.h"
#include "field/world_map_affine.h"
#include "field/actor.h"
#include "field/facing.h"
#include "battle/battle.h"
#include "field/field.h"
#include "field/field_state.h"
#include "game/game.h"
#include "graphics/graphics.h"
#include "menu/menu.h"
#include "sound/sound.h"
#include "field/field_engine.h"
#include "sprite_ids.h"
#include "macros.h"
#include "sounds.h"
#include "edition.h"
#include "field/actor_script.h"
#include "field/map_grid.h"
#include "field/script_operands.h"
#include "field/engine_stubs.h"
#include "field/map.h"
#include "field/world_map.h"
#include "field/curve.h"
#include "graphics/glyph.h"
#include "graphics/palette_buffers.h"
#include "graphics/palette_cycles.h"
#include "battle/battle_camera.h"
#include "window/window.h"
#include "scene/ground_effects.h"

// How far off its heading the leader's pad movement probes for a clear way: a
// sixteenth of a turn, 22.5 degrees, and three times that.
#define FIELD_PROBE_ANGLE      (TRIG_TURN / 16)
// The most a blocked actor turns toward its heading in one tick.
#define FIELD_BLOCKED_TURN_MAX (TRIG_TURN / 16)
// Two 16.16 coordinates fall in the same 16-pixel metatile, rounding to
// nearest.
#define SAME_METATILE(a, b)    ((((a) - (b) + toFIXED(8)) >> 20) == 0)

struct ACTOR;
struct POS;

// field_terrain.c's test of the ground the hovering leader cannot float over,
// which the script commands call before it.
Sint32       fdMapGridCheckCollisionAbove(ACTOR *actor, POS *pos);

// The map converter copied to RAM (fdRenderConvertMapCode), which joins a
// decoded map's planes into its metatile words.
typedef void (*CONVERT_MAP_ROUTINE)(void *destination,
                                    void *source,
                                    void *saved);

// A point the fixed camera looks from or at.
typedef struct ACTOR_CAMERA_POINT
{
    FIXED x; // 16.16 fixed-point pixels
    FIXED y; // 16.16 fixed-point pixels
    FIXED z; // 16.16 fixed-point pixels
} ACTOR_CAMERA_POINT;

// The start of the 3D camera's state (heap slot cameraState), as the fixed
// camera reads it: the eye and target it looks from and at, or the points that
// stand in for them.
typedef struct ACTOR_CAMERA_FIXED
{
    ACTOR_CAMERA_POINT  eye;
    ACTOR_CAMERA_POINT  target;
    ACTOR_CAMERA_POINT *followEye; // when set, used as the eye
    ACTOR_CAMERA_POINT *followPos; // when set, used as the target
} ACTOR_CAMERA_FIXED;

// The leader's sprite, or a ripple's (SPR), as the player's movement sets them,
// a byte at a time, under SPR's names.
typedef struct PLAYER_SPR
{
    // No code names it.
    Uint8          unused[5];
    Uint8          affine     : 2;
    Uint8          objectMode : 2;
    Uint8          mosaic     : 1;
    Uint8          fullColor  : 1;
    Uint8          shape      : 2;
    Uint8          unusedAfterShape[3]; // No code names it.
    // Tile number bits 9..8.
    Uint8          tileHigh : 2;
    Uint8          priority : 2;
    Uint8          palette  : 4;
    Uint8          unusedAfterPalette[7]; // No code names it.
    Uint8          cacheFlags : 2;        // SPR's retainCacheEntry and
                                          // useOwnScale.
    Uint8          sunkRows   : 6;        // The rows SPRITE_FLAG_SUNK sinks the
                                          // sprite by, or SPRITE_FLAG_SHADED
                                          // shades.
    Uint16         rotation;
    // No code names it.
    Uint8          unusedAfterRotation[5];
    Uint8          dirty;
    Uint8          flags;
    Uint8          unusedAfterFlags[17]; // No code names it.
    SPR_ANIMATION *secondLayer;          // The sprite's second animation
                                         // (entries[1]), drawn only at a
                                         // priority of 0 to 3: the world map
                                         // draws the leader's only in forest.
} PLAYER_SPR;

// One background layer's setup in a layout's header: its origin, its parallax
// and drift, and where it wraps.
typedef struct MAP_HEADER_LAYER
{
    Uint8 x;       // 8-pixel tiles
    Uint8 y;       // 8-pixel tiles
    Sint8 scrollX; // sixteenths of the view's motion
    Sint8 scrollY; // sixteenths of the view's motion
    Sint8 speedX;  // 1/16 pixels per tick
    Sint8 speedY;  // 1/16 pixels per tick
    Uint8 periodX; // 8-pixel tiles
    Uint8 periodY; // 8-pixel tiles
} MAP_HEADER_LAYER;

// Where a layout's tileset animation script is decoded, in the map collision
// buffer after the collision, as The Broken Seal's; its blend script follows at
// MAPGRID_BLEND_SCRIPT (field/map_grid.h).
#define MAPGRID_ANIMATION_SCRIPT (RamMapCollision + 4096)

// A layout's header: the camera's bounds, the layers' priorities, tile bases
// and setup, and the offsets, from the header's start, of its packed metatile
// tiles, collision, metatiles, shapes, tileset animation, blend script and
// script.
typedef struct MAP_HEADER
{
    Uint8            cameraBounds[4]; // camera bounds in 8-pixel tiles: left,
                                      // top, right, bottom
    Uint8            priority[3];     // each layer's BG priority, 1 to 3; 0
                                      // leaves the layer off
    Uint8            charBase[3];     // each layer's BG char block
    Uint16           reserved;        // nothing reads it
    MAP_HEADER_LAYER layers[3];
    Sint32           metatileTiles;   // staged and unpacked into the metatile
                                      // tiles buffer
    Sint32           collision;       // into RamMapCollision
    Sint32           metatiles;       // into RamMapMetatileBuffer
    Sint32           shapes;          // into MapShapeGrid
    Sint32           animation;       // the tileset animation script, or 0 for
                                      // none
    Sint32           blend;           // the blend script, or 0 for none
    Sint32           script;          // into RamMapCollision after its
                                      // MAPGRID_SHAPE_TABLE_BYTES
} MAP_HEADER;

// A map layer's scroll position in whole 16-pixel metatiles.
typedef struct MAP_GRID_TILE_POS
{
    Sint32 x, y;
} MAP_GRID_TILE_POS;

// One step of a map edit: the rectangle of metatiles to copy from and the wait
// after it.
typedef struct MAP_EDIT_STEP
{
    Uint16 srcX;                    // The source rectangle's x in metatiles, or
                                    // MAP_EDIT_STEPS_END after the last step.
    Sint16 y, width, height, delay; // The source rectangle's y, width and
                                    // height in metatiles, and the ticks to
                                    // wait after the copy.
} __attribute__((packed, aligned(2))) MAP_EDIT_STEP;

// A sprite (SPR) whose image priority, its layer, is copied a byte at a time,
// under SPR's names: a wading splash's.
typedef struct SPR_LAYER_VIEW
{
    Uint8 unused[9];              // no code names it
    Uint8 tileHigh : 2;           // tile number bits 9..8
    Uint8 layer    : 2;
    Uint8 palette  : 4;
    Uint8 unusedAfterPalette[16]; // no code names it
    Uint8 flags;
} SPR_LAYER_VIEW;

// The actor as SC_SYNC clears it when it gives up waiting: its target, arrival
// axis and blocked count.
typedef struct WAITING_ACTOR
{
    // No code names it.
    Uint8  unused[56];
    Sint32 targetX;
    Sint32 targetY;
    Sint32 targetZ;
    Uint8  unusedAfterTargetZ[18];    // No code names it.
    Uint8  arrivalAxis;
    Uint8  unusedAfterArrivalAxis[9]; // No code names it.
    Uint8  refused;
} WAITING_ACTOR;

// SPR_ANIMATION.kind: the facing table a sprite animation's pictures follow
// (fdSpriteComposePicture), as The Broken Seal names them; this game's five
// pictures cover 64 sectors.
typedef enum ANIMATION_FACING_KIND
{
    ANIM_FACING_NONE                    = 0,  // The script's own picture
                                              // whatever the facing.
    ANIM_FACING_ONE_PICTURE             = 1,  // 8 sectors: one picture,
                                              // mirrored to the left.
    ANIM_FACING_FRONT_BACK              = 2,  // 8 sectors: a front and a back
                                              // picture.
    ANIM_FACING_THREE_PICTURES          = 3,  // 16 sectors: front, side and
                                              // back.
    ANIM_FACING_FOUR_PICTURES           = 4,  // Unused, with no facing table:
                                              // drawn as ANIM_FACING_NONE. The
                                              // sprite viewer rings it ten
                                              // round, as The Broken Seal's
                                              // does its four pictures.
    ANIM_FACING_FIVE_PICTURES           = 5,  // 64 sectors here, 16 in The
                                              // Broken Seal.
    ANIM_FACING_SIX_PICTURES            = 6,  // Unused, with no facing table:
                                              // drawn as ANIM_FACING_NONE. The
                                              // sprite viewer still rings it
                                              // ten round.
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
    ANIM_FACING_EIGHT_NO_TABLE          = 44, // Unused, with no facing table:
                                              // rung as eight facings by the
                                              // sprite viewer, as The Broken
                                              // Seal's is.
    // Unused, with no facing table: The Broken Seal's eight pictures with three
    // mirrored, rung as eight facings by the sprite viewer.
    ANIM_FACING_EIGHT_PICTURES_MIRRORED = 88
} ANIMATION_FACING_KIND;

// A facing table entry's offset of its picture from the base picture.
#define ANIM_FACING_PICTURE_MASK 7
// A facing table entry's bit that mirrors its picture.
#define ANIM_FACING_MIRRORED     (1 << 7)
// The sector a facing angle lies in, a turn cut into `sectors`.
#define FACING_SECTOR(direction, sectors)                                      \
    ((direction) / (TRIG_TURN / (sectors)) % (sectors))

// The field's pool sizes, and a sprite animation's timer step at normal speed.
enum
{
    SPRITE_PICTURE_CACHE_COUNT   = 8,  // ACTOR_SYSTEM_STATE.pictureCaches
    SPRITE_ANIMATION_COUNT       = 4,  // SPR.entries
    RUNNING_LIST_SLOTS           = 14, // the actor slots fdActorListRunning
                                       // reads
    SPRITE_ANIMATION_NORMAL_STEP = 16  // one tick a tick, in sixteenths of a
                                       // tick
};

// What stopped the leader's step this tick (fdActorUpdatePlayerControl,
// fdActorMoveOnWorldMap, fdActorUpdateHoverControl and the climbing and rope
// controls).
typedef enum PLAYER_STEP_BLOCK
{
    PLAYER_STEP_BLOCKED_BY_MAP   = 1, // every heading tried runs into the map
    PLAYER_STEP_BLOCKED_BY_ACTOR = 2, // a solid actor ahead, or one with no
                                      // room to be pushed
    PLAYER_STEP_BLOCKED          = 3, // either of the two
    PLAYER_STEP_STOPPED          = 4  // no step, not blocked: pad not held or
                                      // climb meets a wall
} PLAYER_STEP_BLOCK;

// Layered-map viewport distances in 16.16 pixels. The followed point is below
// the vertical centre; scroll bounds and camera following share this origin.
enum
{
    FIELD_VIEW_FOCUS_X = toFIXED(120), // followed point from the left edge
    FIELD_VIEW_FOCUS_Y = toFIXED(96),  // followed point from the top edge
    FIELD_VIEW_WIDTH   = toFIXED(240), // the screen's width
    FIELD_VIEW_HEIGHT  = toFIXED(160)  // the screen's height
};

// How a layout's metatile tiles data is packed: the method byte
// fdTileMapDecodeStagedBuffer reads before the halfwords.
typedef enum METATILE_TILES_PACKING
{
    METATILE_TILES_PACKING_RAW         = 0, // copied as it is
    METATILE_TILES_PACKING_SPLIT_DELTA = 1, // All the high bytes, then all the
                                            // low bytes; each value is XORed
                                            // with the one before.
    // Each value is XORed with the one before.
    METATILE_TILES_PACKING_DELTA       = 2
} METATILE_TILES_PACKING;

// A row of SpritePictureCacheSources: the packed resource that holds an
// animation number's pictures, which fdSpritePictureCacheLoad decodes into a
// sprite picture cache; a number of 0 ends the table.
typedef struct SPR_PICTURE_CACHE_SOURCE
{
    Uint16 resource;
    Sint16 number;
} SPR_PICTURE_CACHE_SOURCE;

// The size of fdWorldMapUpdateAffineLinesCode, an address equal to the size
// (ld_script.ld).
extern Uint8                    fdWorldMapUpdateAffineLinesCodeSize[];

// The map converter's Thumb entry and ARM code (map_grid_convert.s), copied to
// RAM to run.
extern Uint8                    fdRenderConvertMapCode[];

// The size of fdRenderConvertMapCode (map_grid_convert.s).
extern Uint8                    fdRenderConvertMapCodeSize[];

// Each animation number's packed pictures, ending at number 0
// (sprite_sources.s).
extern SPR_PICTURE_CACHE_SOURCE SpritePictureCacheSources[];

// The sprites' shadow, 16 by 8 at 256 colours, loaded into VRAM cache entry
// VRAM_CACHE_ENTRY_ACTOR_SHADOW (actor_shadow.list.tsv).
extern const Uint8              ActorShadowTiles[];

// The strided copy's Thumb entry and ARM code (map_grid_convert.s), copied to
// RAM to run.
extern Uint8                    fdRenderCopyStridedCode[];

// The size of fdRenderCopyStridedCode (map_grid_convert.s).
extern Uint8                    fdRenderCopyStridedCodeSize[];

// Copies fdRenderDecodePicture into the tick scratch slot, the block sized for
// the function and the colour tables it keeps after its code; the copy stops at
// the tables, which the decoder fills itself. As RAM_CODE_LOAD_SLOT, a
// statement.
#define RENDER_LOAD_DECODER()                                                  \
    do                                                                         \
    {                                                                          \
        slDMAXCopy(fdRenderDecodePictureCode,                                  \
                   slHeapSlotAllocate(HEAP_SLOT_TICK_SCRATCH,                  \
                                      (Sint32)RenderDecodePictureBlockSize),   \
                   DMA_COPY_WORDS((Uint32)(fdRenderDecodePictureCopyEnd        \
                                           - fdRenderDecodePictureCode)        \
                                  >> 2),                                       \
                   REG_DMA3);                                                  \
    } while (0)

// field_view.c's functions, which field_tile_animation.c and field_world_map.c
// call before it.
void fdTileMapDrawRowsFromRam(const WORLD_MAP_AFFINE_PAIR *lines,
                              Uint8                       *pixels);
void fdWorldMapBuildScanlineTable(FIXED               pitchSlope,
                                  Sint32             *pos,
                                  WORLD_MAP_SCANLINE *scanline);

// The footprints the leader leaves in snow and sand, and the leader's userValue
// that asks for the pair next. Every function that moves the leader by the pad
// sets it on a stop.
typedef enum FOOTPRINT_ANIMATION
{
    FOOTPRINT_ONE_FOOT  = 1, // one print, fading
    FOOTPRINT_BOTH_FEET = 2  // two prints side by side, fading: laid first
                             // after a stop
} FOOTPRINT_ANIMATION;

#define ACTOR_WAIT_TICKS_MAX         600

// How far ahead of the leader the field map and the world map test the ground,
// 16.16 pixels.
#define FIELD_PROBE_RADIUS           toFIXED(8)
#define WORLD_MAP_PROBE_RADIUS       toFIXED(8)

// The leader's speeds and accelerations, in pixels a tick as 16.16 fixed point.
#define FIELD_WALK_SPEED             toFIXED(1)       // 1 pixel a tick
#define FIELD_RUN_SPEED              (toFIXED(3) / 2) // 1.5, with a dash key held
#define FIELD_ACCELERATION           (toFIXED(1) / 4) // a quarter pixel faster each tick
#define FIELD_FAST_WALK_SPEED        toFIXED(4) // 4, B held with FLAG_FAST_WALK
#define FIELD_FAST_WALK_ACCELERATION toFIXED(1)
#define WORLD_MAP_WALK_SPEED         (toFIXED(1) / 2) // half a pixel a tick
#define WORLD_MAP_RUN_SPEED          toFIXED(1)       // 1, with a dash key held
#define WORLD_MAP_RUN_ACCELERATION   (toFIXED(1) / 2)
#define WORLD_MAP_ACCELERATION       (toFIXED(1) / 4)

// The world map camera turns toward the pad's yaw by at most about 2.8 degrees
// a tick, snapping within WORLD_MAP_YAW_SNAP.
#define WORLD_MAP_YAW_STEP_MAX       (TRIG_TURN / 128)
#define WORLD_MAP_YAW_SNAP           16

// The world map's two tile maps, of 64 by 64 one-byte tiles: BG3's, the lower
// layer, and BG2's, the upper, right after it (fdWorldMapEndStillImage).
#define WORLD_MAP_LOWER_TILE_MAP     BG_SCREEN_BLOCK(8)
#define WORLD_MAP_UPPER_TILE_MAP     BG_SCREEN_BLOCK(10)
#define WORLD_MAP_TILE_MAP_WIDTH     64
#define WORLD_MAP_VIEW_LAYER_BYTES                                             \
    (WORLD_MAP_VIEW_METATILES * WORLD_MAP_VIEW_METATILES                       \
     * sizeof(WORLD_MAP_METATILE))
#define WORLD_MAP_LAYER_TILES  1024
#define WORLD_MAP_REGION_GROUP 10

// A world map graphics set, a row of WorldMapGraphicsResources.
typedef enum WORLD_MAP_GRAPHICS_RESOURCE
{
    WORLD_MAP_SET_PALETTE,
    WORLD_MAP_SET_ANIMATION,
    WORLD_MAP_SET_METATILE_ATTRIBUTES,
    WORLD_MAP_SET_TILES_1,
    WORLD_MAP_SET_TILES_2,
    WORLD_MAP_SET_TILES_3,
    WORLD_MAP_SET_TILES_4,
    WORLD_MAP_SET_TILES_5,
    WORLD_MAP_SET_TILES_6,
} WORLD_MAP_GRAPHICS_RESOURCE;

// The still image on BG1 (fdWorldMapStartStillImage): 32 by 20 of the map
// screen's tiles, from its fifth row on.
#define STILL_IMAGE_TILES_ACROSS 32
#define STILL_IMAGE_TILE_ROWS    20
#define STILL_IMAGE_FIRST_TILE                                                 \
    (MAP_SCREEN_FIRST_TILE + 4 * STILL_IMAGE_TILES_ACROSS)
#define STILL_IMAGE_WINDOW_TOP           200
#define STILL_IMAGE_WINDOW_BOTTOM        255

// A world map collision tile: 4 by 4 values of 4 bits, each for 4 by 4 pixels,
// in 8 bytes.
#define WORLD_MAP_COLLISION_TILE_BYTES   8
#define WORLD_MAP_COLLISION_TILES        256
#define WORLD_MAP_COLLISION_FLYABLE_LAST 8

// Sets position radius out from actor along heading and tests it with check
// (fdMapGridCheckCollision, fdWorldMapIsSailable and the like, 0 where the way
// is open); true when it is open.
#define PROBE_CLEAR(check, actor, radius, heading, position)                   \
    (SET_POSITION(                                                             \
         position, (actor)->x.fixed, (actor)->y.fixed, (actor)->z.fixed),      \
     slVectorAddPolarOffset(radius, heading, position),                        \
     check(actor, position) == 0)
// The four probes beside heading, FIELD_PROBE_ANGLE and 45 degrees to each
// side, made in probe: true when all four are open, so the actor moving along
// heading grazes nothing it passes.
#define SIDE_PROBES_CLEAR(check, actor, radius, heading, probe)                \
    (PROBE_CLEAR(check, actor, radius, (heading) + FIELD_PROBE_ANGLE, probe)   \
     && PROBE_CLEAR(                                                           \
         check, actor, radius, (heading) - FIELD_PROBE_ANGLE, probe)           \
     && PROBE_CLEAR(check, actor, radius, (heading) + DEGtoANG(45), probe)     \
     && PROBE_CLEAR(check, actor, radius, (heading) - DEGtoANG(45), probe))

// Moving counts down to the next footprint, splash or puff of sand. A timer
// stays at zero until the effect starts it again.
#define FIELD_STEP_TRAIL_TIMER(actor, timer)                                   \
    {                                                                          \
        ACTOR *trailActor = (actor);                                           \
        if (trailActor->timer != 0)                                            \
            trailActor->timer--;                                               \
    }

// Turns a blocked actor toward angle, the heading the pad asks for, by at most
// FIELD_BLOCKED_TURN_MAX.
static inline void fdTurnToward(ACTOR *actor, Uint16 angle)
{
    Sint16 delta = angle - actor->facing;

    if (delta > FIELD_BLOCKED_TURN_MAX)
        delta = FIELD_BLOCKED_TURN_MAX;
    if (delta < -FIELD_BLOCKED_TURN_MAX)
        delta = -FIELD_BLOCKED_TURN_MAX;
    actor->facing += delta;
}

#define WORLD_MAP_TILE(coordinate) ((coordinate) >> 25)
#define WORLD_MAP_TILES_ACROSS     32
#define WORLD_MAP_TILE_INDEX(x, y)                                             \
    ((((y) & (WORLD_MAP_TILES_ACROSS - 1)) << 5)                               \
     + ((x) & (WORLD_MAP_TILES_ACROSS - 1)))

// The world map's four graphics sets, the rows of WorldMapGraphicsResources.
typedef enum WORLD_MAP_GRAPHICS
{
    WORLD_MAP_GRAPHICS_DEFAULT,   // the green lands, deserts and mountains
    WORLD_MAP_GRAPHICS_SNOWFIELD, // Snow and ice: Kalt Island, the Northern
                                  // Reaches, Tundaria.
    WORLD_MAP_GRAPHICS_TROPICAL,  // Palm-covered islands in the seas at the
                                  // world's edges, the Apojii Islands among
                                  // them.
    WORLD_MAP_GRAPHICS_BLIZZARD   // Prox and Mars Lighthouse, snow falling.
} WORLD_MAP_GRAPHICS;

typedef enum WORLD_MAP_REGION_KIND
{
    WORLD_MAP_REGIONS_TROPICAL  = 2,
    WORLD_MAP_REGIONS_BLIZZARD  = 3,
    WORLD_MAP_REGIONS_SNOWFIELD = 4
} WORLD_MAP_REGION_KIND;

// The graphics set a group of world map regions is drawn with.
static inline Sint32 fdWorldMapGetRegionGroupGraphics(Sint32 group)
{
    switch (group)
    {
        case WORLD_MAP_REGIONS_BLIZZARD : return WORLD_MAP_GRAPHICS_BLIZZARD;
        case WORLD_MAP_REGIONS_TROPICAL : return WORLD_MAP_GRAPHICS_TROPICAL;
        case WORLD_MAP_REGIONS_SNOWFIELD: return WORLD_MAP_GRAPHICS_SNOWFIELD;
        default                         : return WORLD_MAP_GRAPHICS_DEFAULT;
    }
}

// Cross-unit internal prototypes shared by the field translation units.
void   fdActorListRunning(ACTOR *actor, ACTOR **out);
Sint32 fdSpriteComposePicture(SPR *sprite, Uint32 direction);
Sint32 fdWorldMapIsFlyable(ACTOR *mover, void *pos);

#endif
