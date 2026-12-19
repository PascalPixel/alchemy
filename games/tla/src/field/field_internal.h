#ifndef ALCHEMY_FIELD_INTERNAL_H
#define ALCHEMY_FIELD_INTERNAL_H

#include "field/field.h"

// The number of actors fdActorListRunning can search.
#define RUNNING_LIST_SLOTS       14
#define ACTOR_WAIT_TICKS_MAX     600

// Where a layout's tileset animation script is decoded, in the map collision
// buffer after the collision, as The Broken Seal's; its blend script follows at
// MAPGRID_BLEND_SCRIPT (field/map_grid.h).
#define MAPGRID_ANIMATION_SCRIPT (RamMapCollision + 4096)

// Layered-map viewport distances in 16.16 pixels. The followed point is below
// the vertical centre; scroll bounds and camera following share this origin.
enum
{
    FIELD_VIEW_FOCUS_X = toFIXED(120), // followed point from the left edge
    FIELD_VIEW_FOCUS_Y = toFIXED(96),  // followed point from the top edge
    FIELD_VIEW_WIDTH   = toFIXED(240), // the screen's width
    FIELD_VIEW_HEIGHT  = toFIXED(160)  // the screen's height
};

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

// A row of SpritePictureCacheSources: the packed resource that holds an
// animation number's pictures, which fdSpritePictureCacheLoad decodes into a
// sprite picture cache; a number of 0 ends the table.
typedef struct SPR_PICTURE_CACHE_SOURCE
{
    Uint16 resource;
    Sint16 number;
} SPR_PICTURE_CACHE_SOURCE;

// Ground height functions, by TERRAIN_KIND: each reads only the arguments it
// needs, so the parameter list is left unspecified.
typedef Sint32                  (*TERRAIN_HEIGHT_FN)();

// Internal field tables, RAM-copied code symbols and tiles (map_grid_data.c,
// facing.c, map_grid_convert.s, sprite_sources.s, actor_shadow.list.tsv,
// ld_script.ld).
extern const SCRIPT_COMMAND_FN  ActorScriptCommandTable[54];
extern const Sint32             ActorScriptCycleTable[32];
extern Uint8                    fdRenderConvertMapCode[];
extern Uint8                    fdRenderConvertMapCodeSize[];
extern SPR_PICTURE_CACHE_SOURCE SpritePictureCacheSources[];
extern const Uint8              ActorShadowTiles[];
extern Uint8                    fdRenderCopyStridedCode[];
extern Uint8                    fdRenderCopyStridedCodeSize[];
extern const Uint16             SpriteViewerBackdropColors[8];
extern const Uint16             SpriteViewerSkipStops[10];
extern const SPR_SCALE          SpriteViewerScale;
extern const TERRAIN_HEIGHT_FN  MapGridTerrainHeightFunctions[16];
extern Uint8                    fdWorldMapUpdateAffineLinesCodeSize[];

void                            fdActorListRunning(ACTOR *actor, ACTOR **out);
Sint32 fdSpriteComposePicture(SPR *sprite, Uint32 direction);
Sint32 fdWorldMapIsFlyable(ACTOR *mover, void *pos);

// Tests the ground the hovering leader cannot float over.
Sint32 fdMapGridCheckCollisionAbove(ACTOR *actor, POS *pos);

// Internal field-module functions shared across field_*.c and map_grid_data.c.
Sint32 fdActorCameraReturnTrue(void);
void   fdActorPlaceSprites(ACTOR *actor, Sint32 angle);
void   fdActorSystemReservedNoOperationA(void);
void   fdActorSystemReservedNoOperationB(void);
Sint32 fdActorReturnTrue(void);
void fdMapGridRenderMetatileTilesRow(Uint32 layer, Sint32 tileX, Sint32 tileY);
void fdMapGridRenderMetatileTilesColumn(Uint32 layer,
                                        Sint32 tileX,
                                        Sint32 tileY);
void fdMapGridCopyMetatileTilesIndicesRect(Sint32 srcX,
                                           Sint32 srcY,
                                           Uint32 destX,
                                           Uint32 destY,
                                           Uint32 width,
                                           Uint32 height);
Sint32 fdActorMoveByKeys(ACTOR *actor);
Sint32 fdActorCrossRope(ACTOR *actor);
Sint32 fdActorCrossTightrope(ACTOR *actor);
void   fdSandJitterGrain(ACTOR *actor);
Bool   fdSandCheckEndKeys(ACTOR *actor);
Sint32 fdActorMoveAsSand(ACTOR *actor);
Sint32 fdActorMoveAsSandOnWorldMap(ACTOR *actor);
Sint32 fdActorMoveOnWorldMap(ACTOR *actor);
Sint32 fdActorScriptCheckKeys(ACTOR *actor);
Sint32 fdActorSailOnMap(ACTOR *actor);
Sint32 fdActorSailOnWorldMap(ACTOR *actor);
Sint32 fdActorFlyOnWorldMap(ACTOR *actor);
Sint32 fdActorUpdateWalkingControl(ACTOR *actor);
Sint32 fdRequestShortcut(Uint32 assignment);
Sint32 fdActorUpdatePlayerControl(ACTOR *actor);
Sint32 fdActorScriptWait(ACTOR *interpreter);
Bool   fdActorScriptWaitForArrival(ACTOR *interpreter);
Bool   fdActorScriptInvokeCallback(ACTOR *interpreter);
Sint32 fdActorScriptFindLabel(ACTOR *interpreter, Uint32 labelKey);
Sint32 fdActorScriptRepeatOrJump(ACTOR *interpreter);
Sint32 fdActorScriptJumpToLabel(ACTOR *interpreter);
Sint32 fdActorScriptJumpIfTrue(ACTOR *interpreter);
Sint32 fdActorScriptJumpIfFalse(ACTOR *interpreter);
Sint32 fdActorScriptEnd(ACTOR *interpreter);
Sint32 fdActorScriptTestFlag(ACTOR *interpreter);
Sint32 fdActorScriptSetFlagAndTest(ACTOR *interpreter);
Sint32 fdActorScriptClearFlagAndTest(ACTOR *interpreter);
Sint32 fdActorScriptToggleFlagAndTest(ACTOR *interpreter);
Sint32 fdActorScriptSetAnimation(ACTOR *interpreter);
Sint32 fdActorScriptRelease(ACTOR *interpreter);
Sint32 fdActorScriptNoOperation(ACTOR *interpreter);
Sint32 fdActorScriptPlaySound(ACTOR *interpreter);
Sint32 fdActorScriptPlaySoundInView(ACTOR *interpreter);
Sint32 fdActorScriptSetPosAndResetMotion(ACTOR *actor);
Sint32 fdActorScriptResetToOrigin(ACTOR *actor);
Sint32 fdActorScriptMove(ACTOR *actor);
Sint32 fdActorScriptMoveXZ(ACTOR *actor);
Sint32 fdActorScriptMoveBy(ACTOR *actor);
Sint32 fdActorScriptFaceWatched(ACTOR *actor);
Sint32 fdActorScriptMoveToWatched(ACTOR *actor);
Sint32 fdActorScriptMoveLocal(ACTOR *actor);
Sint32 fdCameraFollowLeaderInBounds(ACTOR *interpreter);
Sint32 fdCameraFollowWatchedInBounds(ACTOR *camera);
Bool   fdActorApproachWatchedActor(ACTOR *actor);
Bool   fdActorWander(ACTOR *actor);
Sint32 fdActorScriptWanderNearHome(ACTOR *actor);
Sint32 fdActorScriptApplyOperandSet(ACTOR *interpreter);
Sint32 fdActorScriptApplyOperandAdd(ACTOR *interpreter);
Sint32 fdActorScriptApplyOperandCompare(ACTOR *interpreter);
void   fdActorSetUpdate(ACTOR *actor, void (*update)(void));
Bool   fdActorUpdateHoverControl(ACTOR *actor);
FIXED  fdTerrainGetStepDifferenceDiagonalHeight(const Sint8 *samples,
                                                Sint32       x,
                                                Sint32       y);
FIXED  fdTerrainGetBendSumDiagonalHeight(const Sint8 *samples,
                                         Sint32       x,
                                         Sint32       y);
FIXED  fdTerrainGetBendDifferenceDiagonalHeight(const Sint8 *samples,
                                                Sint32       x,
                                                Sint32       y);
FIXED  fdTerrainGetRoundedSquareHeight(const Sint8 *samples,
                                       Sint32       pos,
                                       Sint32       row);
FIXED  fdTerrainGetStepXHeight(const Sint8 *samples, Uint32 pos);
FIXED  fdTerrainGetStepYHeight(const Sint8 *samples, Uint32 unused, Uint32 pos);
FIXED  fdTerrainGetSampleTableTransposedHeight(const Sint8 *samples,
                                               Uint32       pixelX,
                                               Uint32       pixelY);
FIXED  fdTerrainGetSampleTableTransposedMirroredHeight(const Sint8 *samples,
                                                       Uint32       row,
                                                       Uint32       pos);
FIXED  fdTerrainGetSampleTableMirroredHeight(const Sint8 *samples,
                                             Uint32       pos,
                                             Uint32       row);
FIXED  fdTerrainGetSplitTopStepHeight(const Sint8 *samples,
                                      Uint32       column,
                                      Uint32       row);
FIXED  fdTerrainGetSplitBottomStepHeight(const Sint8 *samples,
                                         Uint32       column,
                                         Uint32       row);
FIXED  fdMapGridGetHighestTerrainHeightAround(Sint32 layer,
                                              FIXED  x,
                                              FIXED  z,
                                              FIXED  reach);
Uint8  fdMapGridGetMetatileBehaviorAt(Sint32 layer, FIXED x, FIXED y);
void   fdWorldMapPresentStillImage(void);
void   fdWorldMapEndStillImage(void);
void   fdBlendScriptRun(void);
void   fdWorldMapDrawMetatileRow(Uint32 tileRow);
void   fdWorldMapDrawMetatileColumn(Uint32 tileColumn);

#endif
