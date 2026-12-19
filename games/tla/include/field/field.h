#ifndef ALCHEMY_FIELD_H
#define ALCHEMY_FIELD_H

// The field engine's routines, tables and types that other files share: the
// actors and their scripts, the sprites, the map grid and the World Map,
// entering and leaving a scene, field Psynergy and its effects, the ropes and
// tightropes, and the other modules' routines the field calls.

#include "fixed_math.h"
#include "types.h"
#include "edition.h"
#include "field/actor.h"
#include "system.h"
#include "resource_ids.h"
#include "field/particle.h"
#include "field/sprite.h"
#include "field/script_commands.h"
#include "edition_values.h"
#include "field/field_functions.h"

struct ACTOR;
struct SCREEN_POINT;
struct SPR;
struct PARTICLE;
struct SCENE_ENTRANCE;
struct CUE;
struct ACTOR_PLACE;
struct SCENE_REGION;
struct CUE_VIEW;
struct BATTLE_EFFECT_PARM;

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

// The sprite id in fdActorCreate's id, below its ACTOR_CREATE (id / 4096).
#define ACTOR_CREATE_SPRITE_MASK 0xfff
// An fdActorCreate id of ACTOR_CREATE `kind`, above its sprite.
#define ACTOR_CREATE_KIND(kind)  ((kind) << 12)

// The actor system: each tick's motion and sprites, the actor table, and what
// the scenes ask of an actor through the field's stubs.
void                fdActorUpdateAllMotion(void);
void                fdActorUpdateAllOnField(void);
void                fdActorMoveWithCarriers(void);
void                fdActorSystemProjectSprites(void);
void                fdActorSystemPlaceSprites(void);
Sint32              fdActorFindLastActiveId(void);
void                fdActorTableClear(void);
Bool                fdActorIsTargetUnset(ACTOR *actor);
void                fdActorTurnPairToFaceEachOther(ACTOR *first, ACTOR *second);
void                fdActorUpdateBlink(ACTOR *actor);
void                fdActorStartCameraStub(void *actor, void *effect);
Sint32              fdActorPlaySoundInViewStub(ACTOR *actor, Sint32 sound);
void                fdActorSpawnWaterSplashStub(ACTOR *actor, Sint32 kind);
void                fdActorSetSquareSprite(Uint32 objectId);
Sint32              fdActorGetSpriteShape(Uint32 objectId);
void                fdSpriteAnimationClearStub(void *record);
void                scSetActorSpritePriority(void *actor, Sint32 priority);

// The actors fdActorTableSnapshot saved, up to 32, after their slot numbers.
extern ACTOR        SnapshotObjects[];
extern const Uint8  ActorBlinkSpriteColors[4];

// An actor script command's handler: it takes the actor and returns nonzero to
// go on with the script this tick, zero to stop. The handlers take different
// views of the actor, so the type leaves the parameters unspecified.
typedef Sint32      (*SCRIPT_COMMAND_FN)();

// The actor scripts the field starts: the idle script, the camera, and one for
// each way the leader moves, each looping on one of the leader's controls
// (SC_PLAYER and those after it).
extern const Sint32 ActorScriptIdleScript[];
// A script that ends at once.
extern const Sint32 ActorScriptEndScript[];
// The camera following the leader within the map's bounds.
extern const Sint32 ActorCameraScript[];
extern const Sint32 ActorStepAngleScript[];
extern const Sint32 ActorApproachWatchedScript[];
extern const Sint32 ActorKeyCheckScript[];
extern const Sint32 ActorPlayerScript[];
extern const Sint32 ActorWalkingScript[];
extern const Sint32 ActorKeysScript[];
extern const Sint32 ActorRopeScript[];
extern const Sint32 ActorTightropeScript[];
extern const Sint32 ActorSandScript[];
extern const Sint32 ActorHoverScript[];
extern const Sint32 ActorSailOnMapScript[];
extern const Sint32 ActorWorldMapScript[];
extern const Sint32 ActorSailScript[];
extern const Sint32 ActorFlyScript[];
extern const Sint32 ActorSandOnWorldMapScript[];
// An emote bubble popping up tilted; each scene that shows one keeps its own
// copy.
extern Uint32       EmotePopTiltedScript[];

// The depth slot fdRenderApplyProjectedPlacement gives an actor's sprite on a
// scrolling map: its screen row on from this slot, so a sprite lower on the
// screen draws in front and those up to this many rows above it keep their
// order; its shadow takes two slots behind.
#define PLACEMENT_IMAGE_DEPTH 62

// The routines a field sprite's picture is drawn through: the sprite
// animation's picture decoder (src, the packed picture, into dest at param, its
// colour mode), the uploader copying the w by h pixel picture to its VRAM tiles
// (HEAP_SLOT_PICTURE_UPLOADER), and the outliner ringing the opaque pixels with
// colour edge (fdGridDrawOutlineCode).
typedef void (*DRAW_FN)(const void *src, void *dest, Sint32 param);
typedef void (*UPLOAD_FN)(const void *src, Uint32 w, Uint32 h, void *vram);
typedef void (*OUTLINE_FN)(
    Uint32 w, Uint32 h, void *pixels, Uint32 edge, Uint32 fill);

// An affine sprite's matrix, of the 32, in its attr01 word.
#define OBJ_AFFINE_MATRIX(n) ((n) << 25)

// fdRenderDecodePicture's Thumb entry and ARM code (picture_decode.s), which
// RENDER_LOAD_DECODER copies into the tick scratch slot.
extern Uint8       fdRenderDecodePictureCode[];

// The end of the colour tables kept after fdRenderDecodePicture's code, where
// its copy stops (picture_decode.s).
extern Uint8       fdRenderDecodePictureCopyEnd[];

// The size of the tick scratch block for fdRenderDecodePicture and its tables,
// an address equal to the size (ld_script.ld).
extern Uint8       RenderDecodePictureBlockSize[];

// The grid outliner's Thumb entry and ARM code (field_arm_entries.s), which
// RAM_CODE_LOAD copies to RAM.
extern const Uint8 fdGridDrawOutlineCode[];

// The size of fdGridDrawOutlineCode, an address equal to the size
// (ld_script.ld).
extern Uint8       GridDrawOutlineCodeSize[];

Uint8             *fdDecompressLZ(const Uint8 *src, Uint8 *dest);

// fdSpriteDissolveStep clears one pixel of each 8-bit tile a step, in
// SpriteDissolvePixelOrder's order, so a tile is gone after this many.
#define DISSOLVE_TILE_PIXELS 64
// The step the first tile starts to dissolve at; each tile after it starts a
// step sooner.
#define DISSOLVE_FIRST_STEP  64
// The steps a dissolve takes, four a tick: in the field, fdSpriteDissolveRun
// and fdSpriteDissolveRunMany's, and in battle a felled enemy's (PLAY_FELLED).
#define DISSOLVE_STEPS       (DISSOLVE_FIRST_STEP + DISSOLVE_TILE_PIXELS)

// The sprites' colour tables: the order a dissolve clears each tile's pixels
// in, the grey a sprite turns, and the tint of a shaded sprite's foot.
extern const Uint8        SpriteDissolvePixelOrder[];
extern const Uint8        SpriteColorGreyTable[];
extern const Uint8        SpriteColorTintTables[][256];

// Every sprite animation's metadata, by number (graphics/sprite/sprites.s).
extern ANIMATION_METADATA SpriteAnimationMetadata[];

// A map metatile's terrain kind: the low four bits of its shape's first byte,
// which pick its height function.
typedef enum TERRAIN_KIND
{
    TERRAIN_FLAT                     = 0,
    TERRAIN_SLOPE_X                  = 1,
    TERRAIN_SLOPE_Y                  = 2,
    TERRAIN_STEP_SUM_DIAGONAL        = 3,
    TERRAIN_STEP_DIFFERENCE_DIAGONAL = 4,
    TERRAIN_BEND_SUM_DIAGONAL        = 5,
    TERRAIN_BEND_DIFFERENCE_DIAGONAL = 6,
    TERRAIN_ROUNDED_SQUARE           = 7,
    TERRAIN_STEP_X                   = 8,
    TERRAIN_STEP_Y                   = 9,
    TERRAIN_SAMPLE_TABLE_TRANSPOSED  = 10, // As TERRAIN_SAMPLE_TABLE
                                           // with x and y swapped.
    TERRAIN_SAMPLE_TABLE_TRANSPOSED_MIRRORED =
        11,                                // As TERRAIN_SAMPLE_TABLE_MIRRORED
                                           // with x and y swapped.
    TERRAIN_SAMPLE_TABLE          = 12,    // The sample TerrainSampleIndexTable
                                           // picks for each pixel.
    TERRAIN_SAMPLE_TABLE_MIRRORED = 13,    // As TERRAIN_SAMPLE_TABLE, mirrored
                                           // left to right.
    TERRAIN_SPLIT_TOP_STEP        = 14,    // Above y 8, the first sample left
                                           // of x 8 and the second right of it;
                                           // below, the third.
    TERRAIN_SPLIT_BOTTOM_STEP     = 15,    // Above y 8, the first
                                           // sample; below, the second
                                           // left of x 8 and the third
                                           // right of it.
    TERRAIN_KIND_COUNT            = 16,
    // Not a shape's kind: what fdMapGridGetTerrainKindOrBumpAt gives for a
    // TERRAIN_ROUNDED_SQUARE whose two samples differ, a bump or a hollow.
    TERRAIN_BUMP                  = 99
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

// The map grid: the ground under a point, collisions, the camera and screen
// shake, and the map's tiles, scroll and flag edits.
FIXED  fdMapGridGetTerrainHeightStub(Sint32 layer, FIXED x, FIXED z);
Uint32 fdMapGridGetTerrainKindStub(Sint32 terrain, Sint32 x, Sint32 z);
Sint32 fdMapGridGetTerrainKindAtStub(Sint32 layer, Sint32 x, Sint32 z);
Sint32 fdMapGridGetMetatileBehaviorAtStub(Sint32 layer, Sint32 x, Sint32 z);
void   fdMapGridSetMetatileBehaviorAtStub(Sint32 terrain,
                                          Sint32 x,
                                          Sint32 z,
                                          Sint32 value);
Sint32 fdMapGridIsWallAtStub(Sint32 *pos);
Sint32 fdMapGridCheckCollisionStub(ACTOR *actor, void *pos);
Sint32
fdCheckSpheresOverlapStub(Sint32 *a, Sint32 radiusA, Sint32 *b, Sint32 radiusB);
void   fdMapGridCenterOnFollowedPointStub(void);
void   fdMapGridSetScreenShakeStub(Sint32 x, Sint32 y, Sint32 decay);
void   fdMapGridUpdateLayerScroll(void);
void   fdTileMapDecodeStagedBuffer(Sint32 size);
void   fdTileMapConvertBuffer(void);
void   fdTilesetAnimationStartAll(const Uint16 *script);
Uint32 fdMapReadEditU16(Uint8 **cursor);
void   fdMapApplyFlagEdits(Sint32 flag, Sint32 attributes);

// The World Map's metatiles in view (RamMapBlocks, and the blocks in
// MetatileTiles): 32 by 32 metatiles of 32 pixels, found by a position's
// metatile modulo 32 each way.
#define WORLD_MAP_VIEW_METATILES  32
#define WORLD_MAP_METATILE_PIXELS 32

// One 32-pixel metatile of the World Map: its tile and its encounter region;
// RamMapBlocks holds WORLD_MAP_VIEW_METATILES by WORLD_MAP_VIEW_METATILES of
// them.
typedef struct WORLD_MAP_METATILE
{
    Uint32 tile   : 24; // Low halfword: the metatile tiles.
    Uint32 region : 6;  // Passed to fdWorldMapUpdateRegionTint; region / 10
                        // picks the graphics set.
    Uint32 unused : 1;  // No code names it.
    Uint32 beach  : 1;  // A beach: fdWorldMapGetBattleEnvironment fights on it
                        // from WorldMapTerrainBehaviorTable's beach bank.
} WORLD_MAP_METATILE;

// The world map's still image (story.list.tsv): its tiles, packed (tagged LZ).
extern Uint8       WorldMapPackedTiles[];
// The still image's tile map, packed (tagged LZ), decoded after its tiles.
extern Uint8       WorldMapPackedPictures[];
// The still image's palettes, one for each of its modes.
extern Uint8       WorldMapPalettes[];

// The terrain each World Map metatile fights on
// (fdWorldMapGetBattleEnvironment).
extern const Uint8 WorldMapTerrainBehaviorTable[];
// The World Map's collisions, its affine page, its places visited and its
// metatile tiles.
Sint32             fdWorldMapGetCollisionStub(Sint32 *pos);
void               fdWorldMapApplyAffinePage(void);
void               fdWorldMapMarkPlaceVisited(Sint32 id, Sint32 variant);
Sint32             fdWorldMapWriteLayerMetatileTile(
                Sint32 layer, Sint32 x, Sint32 y, Sint32 tile, Sint32 update);

// The arrival fdEntrancePlayArrival played, for the way the last scene was
// left.
typedef enum ENTRANCE_ARRIVAL
{
    ARRIVAL_NONE        = 0, // none: the scene plays its own
    ARRIVAL_STAIRS_UP   = 1, // up stairs, ANIM_LEADER_ARRIVE
    ARRIVAL_STAIRS_DOWN = 2, // down stairs, ANIM_LEADER_ARRIVE_ALTERNATE
    ARRIVAL_FALLING     = 3  // falling in from above
} ENTRANCE_ARRIVAL;

// Arriving in a scene, and the band over the leader's sprite as it leaves
// through a hidden layer (EXIT_STYLE_HIDDEN_LAYER).
Sint32        fdEntrancePlayArrival(void);
void          fdExitAddHiddenLeaderLayer(void);

// Entering a scene and what happens in it: the party's place, the cues the
// leader raises, steps on, pushes and examines, the exits, and the keys the
// player has set.
extern Uint32 SceneExits[];
Uint32        fdStreamReadU16(Uint8 **cursor);
Sint16        fdStreamReadS16(Uint8 **cursor);
void          fdApplyEntrance(void);
void          fdEntranceEndArrivalAnimation(Sint32 effect);
void          fdExitPrepareAnimation(Sint32 effect);
void          scSetArrivalFlags(Sint32 unused);
Sint32        fdRunRaisedCue(Sint32 id);
Sint32        fdRunStepCueOrExit(Sint32 value);
Sint32        fdRunPushMetatile(Sint32 keys);
Sint32        fdExamineMetatile(Sint32 id);
Sint32        fdCheckConfiguredKeys(void);
Sint32        fdPartyCheckShortcut(Uint32 shortcut);

// A party member's unit as the field reads it: its gauges and its HP and PP.
typedef struct FIELD_UNIT
{
    Uint8  unused[20];             // no code names it
    Sint16 hpGauge;
    Sint16 ppGauge;
    Uint8  unusedAfterPpGauge[28]; // no code names it
    Sint16 hpMax;
    Sint16 ppMax;
    Sint16 hp;
    Sint16 pp;
} FIELD_UNIT;

// The party on the field: the leader's actor, poison as it walks, and its
// battles' backdrop and music.
ACTOR *fdGetPartyActor(void);
Sint32 fdPartyApplyPoisonDamage(void);
void   fdBattleBackgroundSelectForMap(void);
void   fdEncounterSelectBattleMusic(Sint32 row, Sint32 column);

// fdPartyAddPp's amount that fills every member's PP: "Everyone's PP was
// replenished!"
#define PARTY_PP_REPLENISH 999

// The Lucky Dice and Super Lucky Dice games, and the Lucky Wheels' sparks.
extern const Uint8  SuperLuckyDiceFaceTiles[];
extern const Uint16 LuckyWheelsSparkPictureOffsets[];
void                fdSuperLuckyDiceRun(void);
void                fdCameraResetViewDefaults(void);
Sint32              fdLuckyDiceScaleRGB555Buffer(Uint16 *src,
                                                 Uint16 *dest,
                                                 FIXED   scale,
                                                 Sint32  count);
Sint32              fdSuperLuckyDiceScaleRGB555Buffer(Uint16 *src,
                                                      Uint16 *dest,
                                                      Sint32  scale,
                                                      Sint32  count);
void                fdSuperLuckyDiceBrightenColors(Uint16 *src,
                                                   Uint16 *dest,
                                                   Uint32  count,
                                                   Sint32  angle);
Sint32              fdSuperLuckyDiceScoreDice(Sint32 *dice);
Sint32              fdSuperLuckyDiceDrawNumber(Sint32 sprite,
                                               Sint32 x,
                                               Sint32 y,
                                               Sint32 value,
                                               Sint32 palette,
                                               Sint32 digits);
Sint32              fdSuperLuckyDiceDrawLargeNumber(Sint32 sprite,
                                                    Sint32 x,
                                                    Sint32 y,
                                                    Sint32 value,
                                                    Sint32 palette,
                                                    Sint32 digits);

// The link lobby's slots: the column each one's word is kept in, and the words.
extern Uint8        LinkLobbySlotColumns[];
extern Sint32       LinkLobbySlotValues[];

// How far a field Psynergy reaches from its caster, one row a kind in
// FieldPsynergyReach, ended by -1: fdMeasurePsynergyHeight and
// fdMeasurePsynergyReach read it.
typedef struct FIELD_PSYNERGY_REACH
{
    Sint16 fieldPsynergy; // FIELD_PSY; -1 ends the table
    Sint16 range;         // pixels over the ground
    Sint16 height;        // pixels above or below the caster
    Sint16 width;         // either side of the caster's facing, 1/65536 turns
} FIELD_PSYNERGY_REACH;

extern const FIELD_PSYNERGY_REACH FieldPsynergyReach[];
// Added to a field Psynergy's kind, the FieldPsynergyReach row for the actors
// its shaking reaches (Tremor's, REACH_SHAKEN_OBJECTS + FIELD_PSYNERGY_TREMOR).
#define REACH_SHAKEN_OBJECTS 256

// Field Psynergy: casting one, running it, and what it does as it ends.
Sint32  fdUsePsynergy(Uint32 code);
void    fdPsynergyDispatch(void);
void    fdPsynergyRun(void);
void    fdPsynergyRunEnd(void);
void    fdPsynergyFinishMindRead(void);
Sint32  fdMeasurePsynergyHeight(Sint32 id, ACTOR *actor, Sint32 *pos);

// The scene's items: the treasure spots placed on its map, and the chests and
// Mimics they open into.
Sint16 *fdSceneItemGetRows(void);
Sint32  fdSceneItemFindPos(Sint32 value, Sint32 *out);
void    fdPlaceTreasureSpots(void);
void    fdTreasureSpotLaunchMimic(Uint32 objectId);
void    fdTreasureSpotOpenEmptyChest(Uint32 objectId);

// The palette fade and the debug palette editor.
Sint32  fdPaletteFadeSetTargetStub(Sint32 mode, Sint32 half);
Sint32  fdPaletteFadeStartInterpolationStub(Sint32 ticks);
void    fdPaletteFadeLoadPaletteStub(void *palette);
void    fdPaletteEditorRun(void);

// A colour channel clamped to RGB_LEVEL_MAX, held as it is or where blue is.
Sint32  fdPaletteFadeClampComponent(Sint32 value);
Sint32  fdPaletteFadeClampShiftedComponent(Sint32 value);

// One rising particle: its sprite, world position, drift and ticks left.
typedef struct RISING_PARTICLE
{
    union // The sprite: set as three words by the start, drawn field by field.
    {
        Uint32 words[3];

        struct
        {
            Uint8  unusedAfterWords[4]; // No code names it.
            // OAM attributes 0 to 2, x and y in screen pixels.
            Uint16 y           : 8;
            Uint16 affine      : 2;
            Uint16 objectMode  : 2;
            Uint16 mosaic      : 1;
            Uint16 fullColor   : 1;
            Uint16 shape       : 2;
            Uint16 x           : 9;
            Uint16 affineIndex : 5;
            Uint16 size        : 2;
            Uint16 tile        : 10;
            Uint16 priority    : 2;
            Uint16 palette     : 4;
            Uint8  unusedAfterPalette[2]; // No code names it.
        } attributes;
    } sprite;

    Sint32 posX;
    Sint32 posY;
    Sint32 posZ;
    Sint32 drift;
    Uint16 timer;
    Uint8  unusedAfterTimer[2]; // no code names it
} RISING_PARTICLE;

// HEAP_SLOT_WEATHER while the rising particles run: their tiles' VRAM cache
// entry and first tile, and the particles.
typedef struct RISING_PARTICLE_STATE
{
    Sint32          vramEntry;
    Sint32          tile;
    RISING_PARTICLE particles[64];
} RISING_PARTICLE_STATE;

// The field effects' scripts, pictures and tables.
extern const Sint32          GrowthLeafScript[];
extern const Sint32          FieldEffectShortEffectScript[];
extern const Sint32          FieldEffectMediumEffectScript[];
extern const Sint32          FieldEffectLongEffectScript[];
extern const Uint32          FieldEffectPulseScales[];
extern const Sint16          LineScrollWaveSine[];
extern const Sint16          WeatherRainSplashFrames[];
extern const Sint16          WeatherRainStreakOffsets[];
extern const SPARKLE_PICTURE FieldEffectSparklePictures[];
// The ground particles' tiles, byte LZ (field_effect_particles.list.tsv).
extern const Uint8           WeatherParticleTiles[];
// The motes' tiles, byte LZ (field_effect_particles.list.tsv).
extern const Uint8           FieldEffectMoteTiles[];
// The streaks' tiles, byte LZ (field_effect_particles.list.tsv).
extern const Uint8           FieldEffectStreakTiles[];
// The sparkles' tiles, byte LZ (field_effect_particles.list.tsv).
extern const Uint8           FieldEffectSparkleTiles[];

// An actor (ACTOR) as the Mars Djinni's sparks read the leader: its position
// and its sprite, typed.
typedef struct EFFECT_OWNER
{
    Uint8   unused[8];          // no code names it
    VECTOR3 pos;
    Uint8   unusedAfterPos[60]; // no code names it
    SPR    *sprite;
} EFFECT_OWNER;

// The line scroll's state: two pages of BG1 to BG3 scroll offsets for each of
// the 160 scanlines, and the sine wave that bends them on each axis.
typedef struct LINE_SCROLL_STATE
{
    BG_SCROLL rows[2][160][3]; // per page and scanline: BG3, BG2, BG1
    Uint8     page;            // the page the HBlank DMA shows; the other is
                               // built
    Uint8     mode;            // LINE_SCROLL_ALL_LAYERS, or any other to wave
                               // BG3 alone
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

// The field effects the Psynergy and the found items show.
Sint32
fdPsynergyCheckOverlap(Sint32 *a, Sint32 radiusA, Sint32 *b, Sint32 radiusB);
void          fdPsynergyGrowFromCaster(struct ACTOR *actor,
                                       Sint32        x,
                                       Sint32        y,
                                       Sint32        z);
void          fdPsynergyDrawCanvasSprite(void);
void          fdPsynergyReleaseSceneSprite(void);
struct ACTOR *fdBattleEffectSpawnScatterParticle(Sint32 x, Sint32 y, Sint32 z);
void          fdEffectSpawnRevealMarkers(void);
void          fdEffectShrinkActorAndDestroyFast(void *object);
void          fdEffectShrinkActorAndDestroySlow(void *object);
void          fdEffectUpdateRadialSpread(struct FIELD_PARTICLE *effect);
void          fdEffectPulseActorScale(struct ACTOR *actor);
void          fdEffectAdvanceAngleWithRamp(struct ACTOR *actor);
void          fdEffectUpdateMarsSpark(struct FIELD_PARTICLE *effect);
void          fdItemDisplayEmitSparkles(struct ACTOR *emitter);

// A Djinni's hop as its battle starts, and its spin as it joins.
void          fdDjinnRunBattleStartHop(Sint32 djinniId);
void          fdDjinnAdvanceSpinAngle(struct ACTOR *djinni);

// One node of a tightrope (fdTightropeInit's state): a point on the rope, and
// the sprite fdTightropeDraw puts between it and the next node.
typedef struct TIGHTROPE_NODE
{
    struct TIGHTROPE_NODE *next;
    Sint32                 x;
    Sint32                 y;
    Sint32                 z;
    Sint8                  kind;               // ROPE_NODE_KIND
    Sint8                  slot;               // tightrope index + 1 while
                                               // thrown, else 0
    Uint8                  unusedAfterSlot[2]; // no code names it
    ANIMATION_SPR_PART     sprite;
} TIGHTROPE_NODE;

// One of the eight tightropes: the two posts it runs between and its wobble.
typedef struct TIGHTROPE_SLOT
{
    Sint16          first;
    Sint16          second;
    Uint32          direction;               // the sprites' turn, along the
                                             // tightrope
    Sint32          amplitude;               // the wobble's size, decaying each
                                             // tick
    Uint8           unusedAfterAmplitude[4]; // no code names it
    Sint32          phase;
    Sint32          wobbling;
    TIGHTROPE_NODE *head;
} TIGHTROPE_SLOT;

// The ropes', tightropes' and hanging vines' states each keep eight slots, each
// a chain of nodes from one pool of 128.
#define ROPE_SLOT_COUNT         8
#define ROPE_NODE_COUNT         128
// A squared distance in pixels beyond any rope node, to start a search for the
// nearest.
#define ROPE_NODE_DISTANCE_NONE (1 << 28)

// The tightropes' state (HEAP_SLOT_TIGHTROPE).
typedef struct TIGHTROPE_WORK
{
    ACTOR         *recoilFrom; // the posts fdTightropeUntie gives
                               // fdTightropeRecoil
    ACTOR         *recoilTo;
    Sint32         vramEntry;  // the nodes' picture
    TIGHTROPE_SLOT slots[ROPE_SLOT_COUNT];
    TIGHTROPE_NODE nodes[ROPE_NODE_COUNT];
} TIGHTROPE_WORK;

#define TIGHTROPE_STATE ((TIGHTROPE_WORK *)RamHeapSlots->tightrope)

// ROPE_NODE.kind and TIGHTROPE_NODE.kind.
typedef enum ROPE_NODE_KIND
{
    ROPE_NODE_FREE,       // in the pool, on no rope
    ROPE_NODE_CROSSABLE,  // laid along a rope, for the leader to step onto
    ROPE_NODE_UNCROSSABLE // laid, uncrossable: coil, tied rope's far-post end,
                          // settled tightrope
} ROPE_NODE_KIND;

// One node of a rope Lash throws and ties (fdRopeInit's state): a point on the
// rope, and the sprite fdRopeDraw puts between it and the next node.
typedef struct ROPE_NODE
{
    struct ROPE_NODE  *next;
    Sint32             x;
    Sint32             y;
    Sint32             z;
    Uint16             angle; // the sprite's turn, along the rope
    Sint8              kind;  // ROPE_NODE_KIND
    Sint8              slot;  // the rope's index plus one while it is thrown,
                              // else 0
    ANIMATION_SPR_PART sprite;
} ROPE_NODE;

// One of the eight ropes: the two posts it runs between and its swing.
typedef struct ROPE_SLOT
{
    Sint16     first;                   // the post it coils at
    Sint16     second;                  // the post it is tied to
    Sint16     segments;                // its nodes, less one
    Sint16     priority;                // the sprites', the first post's
    Sint16     flags;                   // set while the rope is tied
    Sint16     state;                   // 1 once thrown or tied
    Sint32     amplitude;
    Uint8      unusedAfterAmplitude[4]; // no code names it
    Sint32     phase;
    Sint32     swinging;
    ROPE_NODE *head;
} ROPE_SLOT;

// The ropes' state (HEAP_SLOT_ROPE).
typedef struct ROPE_WORK
{
    ACTOR    *recoilFrom; // the posts fdRopeUntie gives fdRopeRecoil
    ACTOR    *recoilTo;
    Sint32    vramEntry;  // the nodes' picture
    ROPE_SLOT slots[ROPE_SLOT_COUNT];
    ROPE_NODE nodes[ROPE_NODE_COUNT];
} ROPE_WORK;

// The hook a rope post marked ROPE_POST_HOOKED keeps in its watchedActor: given
// the post, it moves the x and z Lash throws the rope to.
typedef void (*TARGET_HOOK)(ACTOR *post, Sint32 *x, Sint32 *z);

#define ROPE_STATE      ((ROPE_WORK *)RamHeapSlots->rope)

// A step along a rope or a hop onto one reaches 32 pixels.
#define ROPE_NODE_REACH 32

// Scan a pool of ROPE_NODE or TIGHTROPE_NODE from its first node. Keep the
// first node at the shortest distance within reach. The differences are
// 8.8 fixed point so slMulFX gives whole pixels squared.
#define FIND_ROPE_NODE(cursor, nearest, bestSquared, px, py, pz)               \
    {                                                                          \
        Sint32 index_;                                                         \
        for (index_ = 0; index_ < ROPE_NODE_COUNT; index_++, (cursor)++)       \
        {                                                                      \
            if ((cursor)->kind == ROPE_NODE_CROSSABLE)                         \
            {                                                                  \
                Sint32 dx = ((px) - (cursor)->x) >> 8;                         \
                Sint32 dy = ((py) - (cursor)->y) >> 8;                         \
                Sint32 dz = ((pz) - (cursor)->z) >> 8;                         \
                Sint32 distance =                                              \
                    slMulFX(dx, dx) + slMulFX(dy, dy) + slMulFX(dz, dz);       \
                if (distance <= ROPE_NODE_REACH * ROPE_NODE_REACH              \
                    && (bestSquared) > distance)                               \
                {                                                              \
                    (bestSquared) = distance;                                  \
                    (nearest)     = (cursor);                                  \
                }                                                              \
            }                                                                  \
        }                                                                      \
    }

// The ropes' and tightropes' pictures, and the headings the +Control Pad steps
// off them toward. The rope's tiles, tagged LZ (rope_vine_pictures.list.tsv).
extern const Uint8  RopeTiles[];
// The bottom link of a hanging vine's chain, tagged LZ
// (rope_vine_pictures.list.tsv).
extern const Uint8  HangingVineChainBottomPicture[];
extern const Uint16 RopeKeyHeadings[];
extern const Uint16 InputDpadAngles[];

// A rope's state (ROPE_SLOT.state), which fdRopeGetState returns.
typedef enum ROPE_SLOT_STATE
{
    ROPE_COILED, // at its first post, or pulled back there
    ROPE_THROWN  // thrown or laid tied from post to post
} ROPE_SLOT_STATE;

// The ropes Lash throws and ties between two posts.
Sint32 fdRopeFindById(Sint32 id, Sint32 *otherPost, Sint32 *index);
void fdRopeSwingBetween(Sint32 index, Sint32 fromId, Sint32 toId, FIXED height);
Bool fdRopeIsLeaderAtEnd(Sint32 firstId, Sint32 secondId);
Sint32 fdRopeLayTied(Sint32 index,
                     Sint32 x1,
                     Sint32 y1,
                     Sint32 z1,
                     Sint32 x2,
                     Sint32 y2,
                     Sint32 z2);
Sint32 fdRopeLayCoil(Sint32 index,
                     Sint32 x,
                     Sint32 y,
                     Sint32 z,
                     Sint32 toX,
                     Sint32 toY,
                     Sint32 toZ);
Sint32 fdRopeLayBowed(Sint32 index,
                      Sint32 x,
                      Sint32 y,
                      Sint32 z,
                      Sint32 toX,
                      Sint32 toY,
                      Sint32 toZ,
                      FIXED  height);
void   fdRopeDraw(void);
void   fdRopeUpdate(void);

// The tightropes the party walks across, laid between two points or two posts
// as the ropes are.
void   fdTightropeWobbleBetween(Sint32 index,
                                Sint32 fromId,
                                Sint32 toId,
                                FIXED  height);
Sint32 fdTightropeLay(Sint32 index,
                      Sint32 x,
                      Sint32 y,
                      Sint32 z,
                      Sint32 toX,
                      Sint32 toY,
                      Sint32 toZ);
Sint32 fdTightropeLayBowed(Sint32 index,
                           Sint32 x,
                           Sint32 y,
                           Sint32 z,
                           Sint32 toX,
                           Sint32 toY,
                           Sint32 toZ,
                           FIXED  height);
Sint32 fdTightropeLayCoil(Sint32 index,
                          Sint32 x,
                          Sint32 y,
                          Sint32 z,
                          Sint32 toX,
                          Sint32 toY,
                          Sint32 toZ);
Sint32 fdTightropeRecoil(Sint32 slot,
                         Sint32 x1,
                         Sint32 y1,
                         Sint32 z1,
                         Sint32 x2,
                         Sint32 y2,
                         Sint32 z2,
                         Sint32 wave);
void   fdTightropeDraw(void);
void   fdTightropeUpdate(void);

// The battle module's routines the field calls: projecting a unit or battle
// object onto the screen, the Flurry effect, and the blitter.
Sint32 btUnitProjectToScreen(Sint32 unit, Sint32 *screen);
void   btMotionProjectPosStub(Sint32 id, Sint32 *projected);
Sint32 btMotionProjectScaledPosStub(Sint32 unitId, Sint32 *screen);
void   btEffectRunFlurry(struct BATTLE_EFFECT_PARM *effect, Sint32 variant);
Sint32 btEffectBuildBlitterStub(Sint32 slot,
                                Sint32 widthShift,
                                Sint32 heightShift,
                                Sint32 flags,
                                Uint32 mode);

// The game module's routines the field calls through their stubs: the party's
// members, their Psynergy, and the Lure Cap's flag.
Sint32 gmPartyAddMemberStub(Sint32 unitId);
void   gmPartyRemoveMemberStub(Sint32 owner);
Sint32 gmUnitKnowsPsynergyStub(Sint32 group, Sint32 entry);
void   gmFlagRefreshLureCapStub(void);

// The window module's routines the field calls through their stubs: messages,
// the area name, portraits, item icons, and the messages as someone joins the
// party.
struct WINDOW        *
mnMessageOpenWindowStub(Sint32 msg, Sint32 x, Sint32 y, Sint32 packed);
Sint32 mnWindowIsClosedStub(Sint32 window);
void   mnAreaNameWindowHideStub(void);
void   mnPortraitCloseWindowStub(Sint32 sprite);
void   mnIconDrawItemStub(Sint32 item);
Sint32 mnPartyShowJoinedMessageStub(Sint32 member, Sint32 value);
Sint32 mnPartyShowPairJoinedMessageStub(Sint32 first, Sint32 second);
void mnDjinnShowJoinedMessageStub(Sint32 owner, Sint32 element, Sint32 djinni);

#endif
