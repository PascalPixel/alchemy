#ifndef ALCHEMY_FIELD_FUNCTIONS_H
#define ALCHEMY_FIELD_FUNCTIONS_H

// The field module's functions, declared in the order of its stub table,
// without the tables and types field.h brings in. field.h includes it for
// everyone else.

#include "fixed_math.h"
#include "types.h"

struct ACTOR;
struct FIELD_POS;
struct SCRIPT_OPERANDS;
struct SPR;
struct SPR_ANIMATION;
struct SPR_PLACEMENT;
struct SPR_SCALE;
struct VECTOR3;
struct WORLD_MAP_AFFINE_LINE;
struct WORLD_MAP_AFFINE_PAIR;
struct WORLD_MAP_SCANLINE;
struct WORLD_POS;

// The field module's functions in the order of its stub table
// (src/field/stubs.s).
void        fdActorSystemConfigure(Sint32 mode);
void        fdRenderApplyProjectedPlacement(struct SPR                 *sprite,
                                            const struct SPR_PLACEMENT *pos,
                                            const struct SPR_SCALE     *scale,
                                            Sint32                      facing);
void        fdRenderPlaceProjectedSprite(struct SPR *sprite,
                                         Sint32     *point,
                                         Sint32     *scale,
                                         Sint32      facing,
                                         Sint32      depth);
Sint32      fdSpriteResetAnimations(struct SPR *sprite);
Sint32      fdSpriteStartAnimation(struct SPR *sprite, Sint32 animation);
Sint32      fdSpriteSetAnimationTimers(struct SPR *sprite, Sint32 ticks);
struct SPR *fdSpriteCreate(Sint32 id);
void        fdSpriteDestroy(struct SPR *sprite);
void        fdRenderPlaceSpritePartPair(struct SPR *sprite,
                                        FIXED       screenX,
                                        Sint32      height,
                                        Sint32      screenY,
                                        Sint32      groundHeight,
                                        FIXED      *scale);
Sint32      fdSpriteAddAnimation(struct SPR *sprite, Sint32 id);
void        fdSpriteRemoveAnimation(struct SPR *sprite, Sint32 layer);
void        fdSpriteRemoveAnimationAt(struct SPR *sprite, Uint32 index);
void        fdSpriteAnimationClear(struct SPR_ANIMATION *record);
void        fdSpriteAnimationReset(struct SPR_ANIMATION *layer);
void fdSpriteAnimationStart(struct SPR_ANIMATION *layer, Sint32 animation);
void fdActorSystemInit(Sint32 controlMode);
void fdActorSelectAnimation(void *rawActor, Sint32 value);
void fdActorSetAnimationSpeed(struct ACTOR *actor, Sint32 value);
void fdActorSetAnimationAndSpeed(struct ACTOR *actor,
                                 Sint32        animation,
                                 Sint32        step);
void fdActorStartScript(struct ACTOR *actor, const Sint32 *script);
void fdActorStartPlayerControl(struct ACTOR *actor);
void fdActorStartWorldMapControl(struct ACTOR *actor);
void fdActorStartMoveByKeys(struct ACTOR *actor);
void fdActorStartKeyCheck(struct ACTOR *actor);
struct ACTOR *fdActorFindFree(void);
struct ACTOR *fdActorCreate(Sint32 encodedSprite, FIXED x, FIXED y, FIXED z);
void          fdActorRelease(struct ACTOR *actor);
void          fdActorSetSpriteRotation(struct ACTOR *actor, Uint32 rotation);
void   fdActorStartCamera(struct ACTOR *actor, Sint32 watchedActorHandle);
void   fdActorStartApproachWatched(struct ACTOR *actor,
                                   Sint32        watchedActorHandle);
void   fdActorSetPosAndResetMotion(struct ACTOR *actor,
                                   FIXED         x,
                                   FIXED         y,
                                   FIXED         z);
void   fdSpriteDissolveStep(struct SPR *sprite, Uint32 step);
void   fdSpriteDissolveRun(struct SPR *sprite);
void   fdSpriteDissolveRunMany(struct SPR **sprites, Sint32 count);
Sint32 fdMapGridLoadMap(Sint32 index);
UNREAD_RESULT fdWorldMapInitPerspective(void);
void          fdMapGridSetCameraCenter(FIXED x, FIXED y);
void          fdMapGridCenterOnFollowedPoint(void);
void          fdWorldMapUpdateCurrentTileBlock(void);
void          fdWorldMapLoadGraphics(Sint32 x, Sint32 z);
void          fdActorStartIdle(struct ACTOR *actor);
void          fdActorWaitForScriptEnd(struct ACTOR *actor);
void   fdActorSetMoveTarget(struct ACTOR *actor, FIXED x, FIXED y, FIXED z);
void   fdActorWaitForMove(struct ACTOR *actor);
Sint32 fdMapGridGetScreenRelativePos(struct ACTOR *actor, Sint32 *screenPos);
void   fdWorldMapUpdateView(void);
void   fdWorldMapLoadDefaultMetatilesAndUpdateBlock(void);
void   fdMapGridPlayMapEdit(Uint16 *steps, Sint32 destX, Uint32 destY);
void   fdMapGridCopyMetatileTilesRect(Sint32 srcX,
                                      Sint32 srcY,
                                      Uint32 destX,
                                      Uint32 destY,
                                      Uint32 width,
                                      Uint32 height);
void   fdTilesetAnimationResume(Uint32 channelIndex);
void   fdTilesetAnimationPause(Uint32 channelIndex);
void   fdBlendScriptResume(void);
void   fdBlendScriptSuspend(void);
FIXED  fdMapGridGetTerrainHeight(Sint32 layer, FIXED x, FIXED y);
Sint32 fdMapGridGetMetatileBehaviorAt(Sint32 layer, FIXED x, FIXED y);
void   fdMapGridCopyMetatileRect(Sint32 srcX,
                                 Sint32 srcY,
                                 Sint32 width,
                                 Sint32 height,
                                 Sint32 destX,
                                 Sint32 destY);
void   fdMapGridCopyMetatileAttributeRect(Sint32 srcX,
                                          Sint32 srcY,
                                          Sint32 width,
                                          Sint32 height,
                                          Sint32 destX,
                                          Sint32 destY);
void   fdMapGridCopyMetatileIndexRect(Sint32 srcX,
                                      Sint32 srcY,
                                      Sint32 width,
                                      Sint32 height,
                                      Sint32 destX,
                                      Sint32 destY);
void   fdWorldMapSetGridTile(Sint32 x,
                             Sint32 y,
                             Sint32 metatileX,
                             Sint32 metatileY);
Sint32 fdMapGridCheckCollision(struct ACTOR *actor, struct FIELD_POS *pos);
void   fdActorSetSpriteFlags(struct ACTOR *actor, Uint32 flags);
void   fdActorSetBlendMode(struct ACTOR *actor, Uint32 mode);
void   fdMapGridSetScreenShake(FIXED shakeX, FIXED shakeY, FIXED shakeDecay);
void   fdMapGridWaitForShakeToSettle(void);
void   fdActorSetFirstSpriteAnimation(struct ACTOR *actor, Sint32 animationId);
void   fdActorSystemSuspendProjectionAndShowSprites(void);
void   fdActorSystemResumeProjectionAndHideLayers(void);
void   fdActorSetSpriteScale(struct ACTOR *actor, Uint32 fixedScale);
Sint32 fdMapGridIsWallAt(struct WORLD_POS *pos);
void   fdActorAddSpriteAnimation(struct ACTOR *actor, Sint32 animationId);
void   fdWorldMapStartStillImage(void);
void   fdWorldMapLoadAreaGraphics(void);
void   fdActorSetSpriteColorMode(struct ACTOR *actor, Uint32 colorMode);
void   fdSpriteSetAnimationColorModes(struct SPR *sprite, Uint32 colorMode);
Sint32 fdActorScriptCheckOverlap(struct ACTOR *actor, Sint32 *values);
void   fdMapGridSetShownLayers(Uint32 layerFlags);
Sint32 fdSpriteAnimationSumCommandLengths(Sint32 id,
                                          Uint32 animation,
                                          Sint32 timedCount);
Sint32 fdWorldMapGetBattleEnvironment(struct WORLD_POS *pos, Sint32 *region);
Sint32 fdSpritePictureCacheLoad(Uint32  slot,
                                Uint32 *buf,
                                Sint32  number,
                                Uint32  variant);
void   fdMapGridSetMetatileBehaviorAt(Uint32 layer,
                                      FIXED  x,
                                      FIXED  y,
                                      Uint32 behavior);
void   fdSpriteSetAnimationSpeed(struct SPR *sprite, Sint32 step);
void   fdSpriteColorRemapPixels(Uint8 *bytes, Sint32 byteCount);
void   fdTilesetAnimationSuspendAll(void);
void   fdTilesetAnimationResumeAll(void);
struct ACTOR *fdActorScriptFindOverlappingActor(struct ACTOR *actor,
                                                Sint32       *values);
Sint32        fdMapGridGetTerrainKindAt(Sint32 layer, FIXED x, FIXED y);
void          fdSpriteViewerRun(void);
Uint8        *fdDecompressLZ(const Uint8 *src, Uint8 *dest);
Sint32        fdSpriteComposePicture(struct SPR *sprite, Uint16 direction);
Sint32        fdSpritePictureCacheFindByTag(Sint32 tag);
struct SPR_ANIMATION *fdSpriteAnimationAllocate(Sint32 id);
Sint32                fdActorScriptSetFlagAndTest(struct ACTOR *interpreter);
Sint32                fdActorScriptClearFlagAndTest(struct ACTOR *interpreter);

// The state values of SC_SET, SC_ADD and SC_CMP, one handler each
// (ActorScriptOperandHandlerTable, field/field_script_commands.c): by
// operation, each sets one of the actor's fields to value, adds value to it, or
// compares the two into conditionResult.
void   fdActorScriptSetOrCompareScriptAddress(struct SCRIPT_OPERANDS *state,
                                              Sint32                  operation,
                                              Sint32                  value);
void   fdActorScriptSetOrCompareFacing(struct SCRIPT_OPERANDS *state,
                                       Sint32                  operation,
                                       Sint32                  value);
void   fdActorScriptSetOrCompareX(struct SCRIPT_OPERANDS *state,
                                  Sint32                  operation,
                                  Sint32                  value);
void   fdActorScriptSetOrCompareY(struct SCRIPT_OPERANDS *state,
                                  Sint32                  operation,
                                  Sint32                  value);
void   fdActorScriptSetOrCompareZ(struct SCRIPT_OPERANDS *state,
                                  Sint32                  operation,
                                  Sint32                  value);
void   fdActorScriptSetOrCompareScaleX(struct SCRIPT_OPERANDS *state,
                                       Sint32                  operation,
                                       Sint32                  value);
void   fdActorScriptSetOrCompareScaleY(struct SCRIPT_OPERANDS *state,
                                       Sint32                  operation,
                                       Sint32                  value);
void   fdActorScriptSetOrCompareVelocityX(struct SCRIPT_OPERANDS *state,
                                          Sint32                  operation,
                                          Sint32                  value);
void   fdActorScriptSetOrCompareVelocityY(struct SCRIPT_OPERANDS *state,
                                          Sint32                  operation,
                                          Sint32                  value);
void   fdActorScriptSetOrCompareVelocityZ(struct SCRIPT_OPERANDS *state,
                                          Sint32                  operation,
                                          Sint32                  value);
void   fdActorScriptSetOrCompareSpeedLimit(struct SCRIPT_OPERANDS *state,
                                           Sint32                  operation,
                                           Sint32                  value);
void   fdActorScriptSetOrCompareAcceleration(struct SCRIPT_OPERANDS *state,
                                             Sint32                  operation,
                                             Sint32                  value);
void   fdActorScriptSetOrCompareTargetX(struct SCRIPT_OPERANDS *state,
                                        Sint32                  operation,
                                        Sint32                  value);
void   fdActorScriptSetOrCompareTargetY(struct SCRIPT_OPERANDS *state,
                                        Sint32                  operation,
                                        Sint32                  value);
void   fdActorScriptSetOrCompareTargetZ(struct SCRIPT_OPERANDS *state,
                                        Sint32                  operation,
                                        Sint32                  value);
void   fdActorScriptSetOrCompareBounce(struct SCRIPT_OPERANDS *state,
                                       Sint32                  operation,
                                       Sint32                  value);
void   fdActorScriptSetOrCompareGravity(struct SCRIPT_OPERANDS *state,
                                        Sint32                  operation,
                                        Sint32                  value);
void   fdActorScriptSetOrCompareTerrainHeight(struct SCRIPT_OPERANDS *state,
                                              Sint32                  operation,
                                              Sint32                  value);
void   fdActorScriptSetOrCompareSceneWord(struct SCRIPT_OPERANDS *state,
                                          Sint32                  operation,
                                          Sint32                  value);
void   fdActorScriptSetOrCompareSprite(struct SCRIPT_OPERANDS *state,
                                       Sint32                  operation,
                                       Sint32                  value);
void   fdActorScriptSetOrCompareSpriteStorageKind(struct SCRIPT_OPERANDS *state,
                                                  Sint32 operation,
                                                  Sint32 value);
void   fdActorScriptSetOrCompareMotionFlags(struct SCRIPT_OPERANDS *state,
                                            Sint32                  operation,
                                            Sint32                  value);
void   fdActorScriptSetOrCompareArrivalAxis(struct SCRIPT_OPERANDS *state,
                                            Sint32                  operation,
                                            Sint32                  value);
void   fdActorScriptSetOrCompareConditionResult(struct SCRIPT_OPERANDS *state,
                                                Sint32                  operation,
                                                Sint32                  value);
void   fdActorScriptSetOrCompareSnapToTarget(struct SCRIPT_OPERANDS *state,
                                             Sint32                  operation,
                                             Sint32                  value);
void   fdActorScriptSetOrCompareCollisionFlags(struct SCRIPT_OPERANDS *state,
                                               Sint32                  operation,
                                               Sint32                  value);
void   fdActorScriptSetOrCompareSteeringFlags(struct SCRIPT_OPERANDS *state,
                                              Sint32                  operation,
                                              Sint32                  value);
void   fdActorScriptSetOrComparePaused(struct SCRIPT_OPERANDS *state,
                                       Sint32                  operation,
                                       Sint32                  value);
void   fdActorScriptSetOrCompareRepeatCount(struct SCRIPT_OPERANDS *state,
                                            Sint32                  operation,
                                            Sint32                  value);
void   fdActorScriptSetOrCompareTimer(struct SCRIPT_OPERANDS *state,
                                      Sint32                  operation,
                                      Sint32                  value);
void   fdActorScriptSetOrCompareUserValue(struct SCRIPT_OPERANDS *state,
                                          Sint32                  operation,
                                          Sint32                  value);
void   fdActorScriptSetOrCompareWatchedActor(struct SCRIPT_OPERANDS *state,
                                             Sint32                  operation,
                                             Sint32                  value);
void   fdActorScriptSetOrCompareUpdateAddress(struct SCRIPT_OPERANDS *state,
                                              Sint32                  operation,
                                              Sint32                  value);
void   fdActorScriptSetOrCompareSceneCount(struct SCRIPT_OPERANDS *state,
                                           Sint32                  operation,
                                           Sint32                  value);
void   fdActorScriptSetOrCompareSceneByte(struct SCRIPT_OPERANDS *state,
                                          Sint32                  operation,
                                          Sint32                  value);
void   fdSpriteViewerSetLayerColorMode(Sint32 slot, Sint32 value);
void   fdSpriteViewerSetLayerPriority(Sint32 slot, Sint32 value);
void   fdActorSystemReservedNoOperationA(void);
void   fdActorSystemReservedNoOperationB(void);
Sint32 fdActorReturnTrue(void);
void   fdActorSystemPlaceSprites(void);
Sint32 fdActorCameraReturnTrue(void);
void   fdActorSystemProjectSprites(void);
Sint32 fdActorScriptSetBase(struct ACTOR *interpreter);
Sint32 fdActorScriptHideSprites(struct ACTOR *interpreter);
Sint32 fdActorScriptShowSprite(struct ACTOR *interpreter);
Bool   fdActorIsTargetUnset(struct ACTOR *actor);
void   fdActorUpdateAllOnField(void);
void   fdActorRunUpdateAllFromHeap(void);
void   fdActorUpdateAllMotion(void);
Sint32 fdActorScriptWait(struct ACTOR *interpreter);
Bool   fdActorScriptWaitForArrival(struct ACTOR *interpreter);
Bool   fdActorScriptInvokeCallback(struct ACTOR *interpreter);
Sint32 fdActorScriptFindLabel(struct ACTOR *interpreter, Uint32 labelKey);
Sint32 fdActorScriptRepeatOrJump(struct ACTOR *interpreter);
Sint32 fdActorScriptJumpToLabel(struct ACTOR *interpreter);
Sint32 fdActorScriptJumpIfTrue(struct ACTOR *interpreter);
Sint32 fdActorScriptJumpIfFalse(struct ACTOR *interpreter);
Sint32 fdActorScriptEnd(struct ACTOR *interpreter);
Sint32 fdActorScriptTestFlag(struct ACTOR *interpreter);
Sint32 fdActorScriptToggleFlagAndTest(struct ACTOR *interpreter);
Sint32 fdActorScriptSetAnimation(struct ACTOR *interpreter);
Sint32 fdActorScriptRelease(struct ACTOR *interpreter);
Sint32 fdActorScriptNoOperation(struct ACTOR *interpreter);
Sint32 fdActorScriptPlaySound(struct ACTOR *interpreter);
Sint32 fdActorScriptSetPosAndResetMotion(struct ACTOR *interpreter);
Sint32 fdActorScriptMove(struct ACTOR *interpreter);
Sint32 fdActorScriptMoveBy(struct ACTOR *interpreter);
Sint32 fdActorScriptFaceWatched(struct ACTOR *interpreter);
Sint32 fdActorScriptMoveToWatched(struct ACTOR *interpreter);
Sint32 fdActorScriptMoveLocal(struct ACTOR *interpreter);
Sint32 fdCameraFollowLeaderInBounds(struct ACTOR *interpreter);
Bool   fdActorApproachWatchedActor(struct ACTOR *interpreter);
Bool   fdActorWander(struct ACTOR *interpreter);
Sint32 fdActorScriptWanderNearHome(struct ACTOR *interpreter);
void   fdActorScriptSetOrCompareCursor(struct SCRIPT_OPERANDS *operands,
                                       Sint32                  operation,
                                       Sint32                  value);
void   fdActorScriptSetOrCompareRadius(struct SCRIPT_OPERANDS *state,
                                       Sint32                  operation,
                                       Sint32                  value);
void   fdActorScriptSetOrCompareWait(struct SCRIPT_OPERANDS *state,
                                     Sint32                  operation,
                                     Sint32                  value);
Sint32 fdActorScriptApplyOperandSet(struct ACTOR *interpreter);
Sint32 fdActorScriptApplyOperandAdd(struct ACTOR *interpreter);
Sint32 fdActorScriptApplyOperandCompare(struct ACTOR *interpreter);
void   fdActorSetUpdateValue(struct ACTOR *actor, Sint32 value);
Uint32 fdRequestShortcut(Uint32 encodedAssignment);
Sint32 fdCheckConfiguredKeys(void);
Sint32 fdCheckSpheresOverlap(FIXED *firstPos,
                             Sint32 radiusA,
                             FIXED *secondPos,
                             Sint32 radiusB);
Sint32 fdActorUpdatePlayerControl(struct ACTOR *interpreter);
Sint32 fdActorMoveOnWorldMap(struct ACTOR *interpreter);
Sint32 fdActorScriptCheckKeys(struct ACTOR *interpreter);
Sint32 fdActorMoveByKeys(struct ACTOR *interpreter);
void   fdTileMapDecodeStagedBuffer(Sint32 size);
void   fdTileMapNumberPlaceholderMetatileTiles(void);
void   fdTileMapConvertBuffer(void);
void fdMapGridRenderMetatileTilesRow(Uint32 layer, Sint32 tileX, Sint32 tileY);
void fdMapGridRenderMetatileTilesColumn(Uint32 layer,
                                        Sint32 tileX,
                                        Sint32 tileY);
void fdMapGridUpdateLayerScroll(void);
Sint32 fdWorldMapWriteLayerMetatileTile(
    Sint32 layer, Sint32 x, Sint32 y, Sint32 tile, Sint32 update);
void   fdWorldMapApplyAffinePage(void);
void   fdWorldMapDrawMetatileRow(Uint32 tileRow);
void   fdWorldMapDrawMetatileColumn(Uint32 tileColumn);
void   fdWorldMapPreloadCurrentTileBlock(void);
void   fdWorldMapPresentStillImage(void);
void   fdWorldMapEndStillImage(void);
void   fdTilesetAnimationUpdate(void);
void   fdTilesetAnimationStartAll(const Uint16 *script);
void   fdBlendScriptRun(void);
void   fdBlendScriptStart(Uint16 *script);
void   fdPaletteCycleInit(void);
Sint32 fdPaletteCycleAdd(Sint16 paletteNumber,
                         Sint16 firstColor,
                         Sint16 delay,
                         Sint16 colorCount);
void   fdPaletteCycleStop(void);
void   fdPaletteCycleStart(void);
void   fdPaletteCycleStep(void);
FIXED  fdTerrainGetFlatHeight(const Uint8 *heightBytes,
                              Sint32       pixelX,
                              Sint32       pixelY);
Sint32 fdTerrainGetSlopeXHeight(const Uint8 *heightBytes,
                                Sint32       pixelX,
                                Sint32       pixelY);
Sint32 fdTerrainGetSlopeYHeight(const Uint8 *heightBytes,
                                Sint32       pixelX,
                                Sint32       pixelY);
FIXED  fdTerrainGetStepSumDiagonalHeight(const Uint8 *heightBytes,
                                         Sint32       x,
                                         Sint32       y);
FIXED  fdTerrainGetStepDifferenceDiagonalHeight(const Uint8 *heightBytes,
                                                Sint32       x,
                                                Sint32       y);
FIXED  fdTerrainGetBendSumDiagonalHeight(const Uint8 *heightBytes,
                                         Sint32       x,
                                         Sint32       y);
FIXED  fdTerrainGetBendDifferenceDiagonalHeight(const Uint8 *heightBytes,
                                                Sint32       x,
                                                Sint32       y);
FIXED  fdTerrainGetRoundedSquareHeight(const Uint8 *heightBytes,
                                       Sint32       x,
                                       Sint32       y);
Sint32
fdTerrainGetStepXHeight(const Uint8 *heightBytes, Sint32 pixelX, Sint32 pixelY);
Sint32
fdTerrainGetStepYHeight(const Uint8 *heightBytes, Sint32 pixelX, Sint32 pixelY);
FIXED  fdTerrainGetBendXHeight(const Uint8 *heightBytes,
                               Sint32       pixelX,
                               Sint32       pixelY);
FIXED  fdTerrainGetBendYHeight(const Uint8 *heightBytes,
                               Sint32       pixelX,
                               Sint32       pixelY);
FIXED  fdTerrainGetSampleTableHeight(const Uint8 *heightBytes,
                                     Sint32       pixelX,
                                     Sint32       pixelY);
FIXED  fdTerrainGetSampleTableMirroredHeight(const Uint8 *heightBytes,
                                             Sint32       pixelX,
                                             Sint32       pixelY);
FIXED  fdTerrainGetFlatBHeight(const Uint8 *heightBytes,
                               Sint32       pixelX,
                               Sint32       pixelY);
FIXED  fdTerrainGetFlatCHeight(const Uint8 *heightBytes,
                               Sint32       pixelX,
                               Sint32       pixelY);
Sint32 fdMapGridGetMetatileHighFlags(Sint32 x, Sint32 y);
Sint32 fdWorldMapGetCollision(struct WORLD_POS *pos);
Sint32 fdWorldMapIsWalkable(Sint32 unused, struct WORLD_POS *pos);
void   fdTileMapDrawRowsFromRam(const struct WORLD_MAP_AFFINE_PAIR *lines,
                                Uint8                              *pixels);
void   fdWorldMapBuildScanlineTable(FIXED                      depth,
                                    Sint32                    *pos,
                                    struct WORLD_MAP_SCANLINE *scanline);
void   fdWorldMapUpdateAffineLines(struct VECTOR3               *eye,
                                   struct VECTOR3               *target,
                                   struct WORLD_MAP_SCANLINE    *line,
                                   struct WORLD_MAP_AFFINE_LINE *affine);
Sint32 fdSpriteViewerStepSpriteId(Sint32 spriteId, Sint32 direction);
void   fdSpriteViewerLayOutRing(Sint32                centerX,
                                Sint32                centerY,
                                struct SPR_PLACEMENT *positions);
void   fdSpriteViewerStartStaggeredAnimations(Sint32 layerIndex,
                                              Sint32 animationIndex);
void   fdSpriteViewerSetLayerSprite(Sint32 layerIndex, Sint32 spriteId);
void   fdSpriteViewerPlaceRing(void);
#endif
