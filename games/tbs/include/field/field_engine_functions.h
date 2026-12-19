#ifndef ALCHEMY_FIELD_ENGINE_FUNCTIONS_H
#define ALCHEMY_FIELD_ENGINE_FUNCTIONS_H

// The field-engine module's functions, declared in the order of its stub table.
// field_engine.h includes it for everyone else.

#include "edition.h"
#include "fixed_math.h"
#include "types.h"
#include "field/field_particle.h"

struct ACTOR;
struct ACTOR_PLACE;
struct CUE;
struct SCREEN_TRANSITION_STATE;
struct SPEAKER_DEFINITION;
struct SPR;
struct VECTOR3;
struct WINDOW;

// The field-engine module's functions in the order of its stub table
// (src/field/engine_stubs.s).
Sint32 fdEngineRun(Sint32 entrance);
void   gmMainRoutineRun(Sint32 start);
void   fdScriptWait(Sint32 ticks);
void   fdScriptStart(void);
void   fdScriptEnd(void);
void   fdScriptRunActorUpdateAndWait(struct ACTOR_PLACE *table);
void   fdScriptAppendActorPlacements(struct ACTOR_PLACE *table);
void   fdAssignViewFlags(struct ACTOR_PLACE *entry);
void   fdScriptSetCues(const struct CUE *cues);
void   fdScriptAddPartyMember(Sint32 unit, Sint32 announce);
void   fdScriptAddPartyMemberPair(Sint32 first, Sint32 second);
void   fdPartyRemoveMemberRestored(Sint32 unit);
Sint32 fdPartyInventoryGiveItem(Sint32 item, Sint32 unused);
Sint32
fdInventoryTryAddAndReturnMember(Sint32 item, Sint32 unused, Sint32 unit);
Sint32 fdScriptAskYesNoWithActorAnimation(Sint32 actorId, Sint32 forceBottom);
void   fdPartyLearnAbility(Sint32 unit, Sint32 ability);
struct ACTOR *fdActorGetById(Sint32 actorId);
void          fdActorReleaseById(Sint32 actorId);
void          fdActorSetSpeedParams(Uint32 actorId,
                                    FIXED  speedLimit,
                                    FIXED  acceleration);
void          fdActorSetMovementTypeById(Uint32 actorId, Sint32 movement);
void          fdActorWaitForScriptEndById(Uint32 actorId);
void          fdActorStop(Uint32 actorId);
void fdActorSetMovementTypeAndWaitById(Uint32 actorId, Sint32 movement);
void fdActorSetDestinationById(Uint32 actorId, Sint32 x, Sint32 z);
void fdActorMoveToAndWaitById(Uint32 actorId, Sint32 x, Sint32 z);
void fdActorWalkToById(Uint32 actorId, Sint32 x, Sint32 z);
void fdActorWalkToAndWaitById(Uint32 actorId, Sint32 x, Sint32 z);
void fdActorCenterOnColumn(Uint32 actorId, Sint32 priority, Sint32 zOffset);
void fdActorSetDestinationOffsetById(Uint32 actorId,
                                     Sint32 xOffset,
                                     Sint32 zOffset);
void fdActorWaitForMoveById(Uint32 actorId);
void fdActorSetHorizontalPosWithTerrain(Uint32 actorId, FIXED x, FIXED z);
void fdActorSetPosWithTerrain(Uint32 actorId, FIXED x, FIXED y, FIXED z);
void fdActorSetAnimationById(Uint32 actorId, Sint32 animation);
void fdActorSetAnimationSpeedById(Uint32 actorId, Sint32 steps);
void fdActorSetAnimationAndWait(Uint32 actorId, Sint32 animation);
void fdActorWaitForAnimationChange(Uint32 actorId);
void fdActorNoOperation(void);
void fdActorJump(Uint32 actorId, Sint32 speed, Sint32 ticks);
void fdActorStartRepeatedMotion(Uint32 actorId, Sint32 count);
void fdActorRunRepeatedMotion(Uint32 actorId, Sint32 count);
void fdActorJumpDownLedge(Sint32 actorId, Uint32 pose, Sint32 dustColor);
void fdActorFaceActorById(Sint32 firstId, Sint32 secondId, Sint32 ticks);
void fdActorTurnToFaceEachOther(Sint32 firstId, Sint32 secondId, Sint32 ticks);
void fdActorConfigureSpriteColor(Sint32 actorId, Sint32 color);
void fdActorSetSpriteColor(struct ACTOR *actor, Sint32 color);
void fdActorWatchAndStartScript(Uint32      actorId,
                                Sint32      targetId,
                                const void *script);
void fdScriptSetMessageId(Sint32 msg);
struct WINDOW *fdMessageShowAtActor(Sint32 speaker, Sint32 unusedFlags);
void           fdScriptShowMessageAndWait(Sint32 actorId, Sint32 flags);
void   fdScriptShowMessageThenWait(Sint32 actorId, Sint32 flags, Sint32 ticks);
Sint32 fdScriptAskYesNoAndShowResponse(Sint32 actorId, Sint32 flags);
void   fdScriptShowSpeakerMessage(Sint32 speaker);
void   fdScriptForwardShowMessageAtPos(Sint32 unusedA,
                                       Sint32 unusedB,
                                       Sint32 x,
                                       Sint32 y);
void   fdScriptShowMessageAtPos(Sint32 unusedA,
                                Sint32 unusedB,
                                Sint32 x,
                                Sint32 y);
void   fdActorFaceDirectionById(Sint32 actorId, Sint32 angle, Sint32 ticks);
void   fdActorClearDestinationAndStand(Uint32 actorId);
void   fdActorClosePortrait(Sint32 actorId);
void   fdScriptShowTwoMessagesAndWait(Sint32 first,
                                      Sint32 firstX,
                                      Sint32 firstY,
                                      Sint32 firstPortraitX,
                                      Sint32 firstPortraitY,
                                      Sint32 second,
                                      Sint32 secondX,
                                      Sint32 secondY,
                                      Sint32 secondPortraitX,
                                      Sint32 secondPortraitY);
void   fdMessageSetVoiceFromActor(Sint32 actorId);
void   fdActorSetSpritePriority(Sint32 actorId, Sint32 priority);
void   fdActorShowEmoteById(Sint32 actorId, Sint32 emote, Sint32 ticks);
void   fdEffectSetAttached(Sint32 actorId, Sint32 flags);
void   fdActorCopyGraphics(Uint32 targetId, Uint32 srcId);
// Makes the camera follow actorId; when keepPos is 0, jumps to it and costs
// slSynch(1) before recentering the map grid (0 ticks when keepPos != 0).
void   fdCameraFollowActor(Sint32 actorId, Sint32 keepPos);
void   fdCameraSetSpeedParams(FIXED speedLimit, FIXED acceleration);
// Moves the camera within map bounds: costs slSynch(1) when glide is 0 (cut),
// and 0 ticks when glide != 0 (starts panning).
void   fdCameraMoveWithinMapBounds(FIXED  requestedX,
                                   FIXED  requestedY,
                                   FIXED  requestedZ,
                                   Sint32 glide);
// Waits (at most 600 ticks) for the camera to arrive, then calls
// fdScriptWait(2) (2 trailing ticks).
void   fdCameraWaitForArrival(void);
void   fdCameraMoveToActorById(Sint32 actorId, Sint32 glide);
struct ACTOR *fdCameraGetActor(void);
void          fdMapGridSetCameraBounds(Sint32 minX,
                                       Sint32 minY,
                                       Sint32 maxX,
                                       Sint32 maxY);
void          fdScriptSetDestination(Sint32 sceneId, Sint32 entrance);
void          fdScriptSetRestartPoint(Uint16 sceneId, Uint16 entrance);
void          fdScriptSetExitRequest(Uint16 request);
void          fdRequestBattleFromEncounterTable(Sint32 zone, Sint32 slot);
void          fdRequestDjinnBattle(Sint32 actorAndHop, Sint32 djinni);
void   fdScriptSetAfterBattleDestination(Sint32 sceneId, Sint32 entrance);
void   fdScriptSetDefeatDestination(Sint32 sceneId, Sint32 entrance);
void   fdScriptLeaveFor(Uint16 sceneId, Uint16 entrance);
Sint32 fdActorGetScreenPos(Sint32 actorId, Sint32 *pos);
Sint32 fdActorGetCueMetatileAheadOfCurrent(void);
Sint32 fdPartyGetCharacterSprite(Sint32 character);
void   fdPsynergySteerPushedTarget(Sint32 targetId);
void   fdPsynergyStartCloak(void);
Sint32 fdTryJumpForward(void);
Sint32 fdClimbDown(void);
Sint32 fdClimbUp(void);
void   fdLeaderStopMoving(void);
void   fdWeatherStartRain(void);
void   fdWeatherStartLightning(void);
void   fdWeatherStopLightning(void);
void   fdWeatherLastLightning(void);
void   fdWeatherResumeLightning(void);
void   fdWeatherStartLightningFlash(Sint32 from, Sint32 to);
void   fdMotesStart(void);
void   fdEffectInitSparkles(void);
void   fdScreenTransitionStartHeldWindow(Sint32 mode);
void   fdScreenTransitionStartDissolveHeld(Sint32 mode);
// Opens a scene transition over ticks ticks; costs slSynch(1) in every style.
void   fdScreenTransitionStart(Sint32 mode, Sint32 ticks);
// Closes a scene transition over ticks ticks; costs slSynch(1) for
// TRANSITION_WINDOW and TRANSITION_DISSOLVE, and 0 ticks for the other styles.
void   fdScreenTransitionFinish(Sint32 mode, Sint32 ticks);
void   fdScreenTransitionHideBackgrounds(Sint32 clearBg3,
                                         Sint32 clearBg2,
                                         Sint32 clearBg1);
void   fdPaletteFadeInit(void);
void   fdPaletteFadeSetTarget(Sint32 mode, Sint32 half);
void   fdPaletteFadeSetSource(Sint32 mode, Sint32 half);
void   fdPaletteFadeCalculateSteps(Sint16 *src,
                                   Sint16 *target,
                                   Sint16 *step,
                                   Sint32  ticks);
void   fdPaletteFadeStartInterpolation(Sint32 ticks);
void   fdPaletteFadeRelease(void);
void   fdPaletteFadeSetBackdrop(Uint32 color);
void   fdScriptStartScreenTransition(void);
void   fdScriptFinishScreenTransition(void);
void   fdScriptWaitTransitionTicks(void);

// Starts the ripple: for x and y, the wave's frequency, its step each tick and
// its amplitude.
void   scLineScrollInitWave(Sint32 mode,
                            FIXED  frequencyX,
                            Sint32 stepX,
                            FIXED  ampX,
                            FIXED  frequencyY,
                            Sint32 stepY,
                            FIXED  ampY);
void   fdLineScrollStop(void);
struct ACTOR      *
fdChestOpenAndShowItem(Sint32 actorId, Sint32 target, Sint32 itemId);
void fdItemDisplayShowPicture(struct ACTOR *object, Sint32 flags);
void fdItemDisplayShowItem(Sint32 item, Sint32 flags);
struct ACTOR *fdTreasureSpotGetActor(Sint32 id);
void          fdTreasureSpotOpenChest(Sint32 id);
void          fdTreasureSpotCloseChest(Sint32 id);
void          fdTreasureSpotShowOpened(Sint32 id);
void          fdTreasureSpotSetActorPos(Sint32 id, FIXED x, FIXED z);
void          fdTreasureSpotHide(Sint32 id);
void          fdTreasureSpotMoveLeaderAway(void);
void          fdWorldMapFreeze(void);
void          fdWorldMapUnfreeze(void);
void          fdActorResetForLeader(struct ACTOR_PLACE *table);
void fdScriptSpawnActorPlacements(struct ACTOR_PLACE *entry, Sint32 slot);
void fdActorReleaseAtIndex(Sint32 actorIndex);
struct ACTOR *fdActorLookup(Uint32 actorIndex);
void          fdEffectStartGroundMask(struct ACTOR *object);
void          fdGroundMaskSuspend(void);
void          fdGroundMaskResume(void);
void          fdPsynergyRunHandler(Sint32 kind);
void          fdPsynergyLoadResources(Sint32 abilityId, Sint32 mode);
void          fdPsynergySetupActorPair(Sint32 userId, Sint32 targetId);
void          fdPsynergyStopCasterUpdate(void);
void          fdPsynergyEnd(void);
void          fdPsynergyStartCast(void);
void          fdPsynergyFadeToCastColor(void);
void          fdPsynergyFadeFromCastColor(void);
void          fdEndBusyAndReveal(void);
void          fdPsynergyStartMindReadWave(Sint32 casterId, Sint32 targetId);
void          fdPsynergyStopMindReadWave(void);
void          fdPsynergyGreyMindReadPalette(void);
void          fdPsynergyRestoreMindReadPalette(void);
Bool          fdHasPsynergyCue(Sint32 group);
Uint32        fdHasItemCue(Uint16 item);
struct SPR   *fdSpriteShareVRAMCacheEntry(struct SPR *srcSprite,
                                          struct SPR *sharedSprite);
Sint16        fdBattleBackgroundGetSelected(void);
struct ACTOR *fdEffectSpawnMoveHand(struct ACTOR *caster);
void          fdEffectGrowHandAndWait(struct ACTOR *actor);
void          fdEffectBurstHand(struct ACTOR *hand);
void          fdPartyAddPp(Sint32 amount, Sint32 unused);
void          fdPartyAddHp(Sint32 amount, Sint32 percent);
Sint32        fdVRAMCacheCountFreeBlocks(void);
Sint32        fdYesNoAsk(Sint32 atBottom);
Uint16        fdEncounterGetFormationAtSlot(Sint32 zone, Sint32 slot);
Sint16        fdEncounterGetDjinnFormation(Sint32 djinni);
void          gmPlayMusic(void);
void          fdDjinnJoinParty(Sint32 actorId, Sint32 element, Sint32 djinn);
void          fdParticleUpdate(FIELD_PARTICLE *effect);
Uint32        fdParticleHasPendingTarget(FIELD_PARTICLE *effect);
void          fdParticleSetPos(FIELD_PARTICLE *effect, Sint32 x, Sint32 z);
void          fdParticleSetAnimation(FIELD_PARTICLE *effect, Sint32 mode);
void   fdParticleSetCallback(FIELD_PARTICLE *effect, EFFECT_CALLBACK callback);
void   fdParticleInit(FIELD_PARTICLE *effect, Sint32 kind, Sint32 x, FIXED z);
void   fdParticleFree(FIELD_PARTICLE *effect);
void   fdCameraWorldToScreen(struct VECTOR3 *pos);
Sint32 fdSpeakerGetVoice(Uint32 spriteId);
void   fdPartyClearUnusableShortcuts(void);
void   fdEffectInitSlots(void);
void   fdEffectReleaseSlots(void);
void   fdActorClearOutOfBounds(void);
void   fdActorRespawn(void);
void   fdActorLaunchFromLeader(Uint32 actorId,
                               Sint32 xOffset,
                               Sint32 zOffset,
                               Sint32 facing);
void   fdActorWalkByById(Uint32 actorId, Sint32 xOffset, Sint32 zOffset);
void   fdActorWalkByAndWaitById(Uint32 actorId, Sint32 xOffset, Sint32 zOffset);
void   fdActorWatchAndSetScript(Uint32 actorId, Uint32 watchedActorId);
void   fdPsynergyHaltActor(Sint32 actorId);
void   fdPsynergyResumeHaltedActor(Sint32 actorId);
Sint32 fdActorFindBySprite(Sint32 sprite);
Sint32 fdActorGetSpriteById(Sint32 actorId);
void   fdActorSnapshot(void);
void   fdActorRestore(void);
void   fdWorldMapStartZoom(FIXED zoom, Sint32 ticks);
void   fdScriptWaitForZoomTransition(void);
Sint32 fdAreaGetNameIndex(Sint32 sceneId, Sint32 entrance);
void   fdActorSetMovementType(struct ACTOR *actor, Sint32 movement);
void   fdQueueMusic(Sint32 soundId);
void   fdPlayQueuedMusic(void);
Sint32 fdPartyGetCharacterSpriteForChildhood(Sint32 character,
                                             Sint32 childhood);
#if FIELD_MENU_STOPS_REVEAL_SPARKLES
void fdEffectReleaseRevealSparkles(void);
#endif
void   fdEncounterSelectMapZones(Sint32 useRules);
Sint32 fdEncounterResolveWorldMapZoneAndBackdrop(void *pos);
Sint32 fdEncounterCountStepsAndSelectFormation(Sint32 zone, FIXED steps);
Sint32 fdEncounterRollMapStep(Uint32 terrain, FIXED steps);
Sint32 fdEncounterRollWorldMap(Sint32 pos, FIXED steps);
void   fdChooseMusic(void);
void   fdSetRestartPoint(void);
void   fdBattleBackgroundSelectForMap(void);
void   fdBattleBackgroundSelectForEnvironment(Sint32 behavior);

void   fdEncounterSelectBattleMusic(Sint32 zone, Sint32 slot);
void   fdEffectShrinkActorAndDestroySlow(struct ACTOR *actor);
void   fdEffectShrinkActorAndDestroyFast(struct ACTOR *actor);
void   fdPsynergyLift(void);
void   fdPsynergyCarry(void);
Sint32 fdActorFindLastActiveId(void);
struct ACTOR      **fdActorGetSlotAddress(Uint32 actorIndex);
void                fdActorClearAll(void);
void                fdClearRequests(void);
Sint32              fdCountRequests(void);
Sint32              fdGetCollisionAheadOfLeader(void);
void                fdCheckExitRegions(FIXED posX, FIXED posY, FIXED posZ);
void                fdUpdateWalking(Sint32 layer, FIXED x, FIXED y, FIXED z);
Sint32              fdPartyApplyPoisonDamage(void);
void                fdApplyEntrance(void);
void                fdPaletteEditorRun(void);
struct ACTOR_PLACE *fdFindActorPlacement(Sint32 id);
Sint32              fdGameFlagIsConditionActive(Sint32 condition);
Uint32              fdExamineCueIgnoresCondition(Sint32 flags, Sint32 result);
const struct CUE   *fdFindCue(Sint32 kind, Sint32 target);
void                fdOverlayCallInit(void);
const struct CUE   *fdFindActorTalkCue(Sint32 id);
Sint32              fdTalkToActor(Sint32 id);
Sint32              fdRunRaisedCue(Sint32 value);
Sint32              fdRunStepCueOrExit(Sint32 value);
Sint32              fdRunPushMetatile(Sint32 behavior);
Sint32              fdExamineMetatile(Sint32 tile);
Sint32              fdGetPsynergyTargetRange(Sint32 kind);
Sint32              fdFindNearbyTalkTarget(Sint32 id);
Sint32              fdFindNearbyPsynergyTarget(Sint32 id, Sint32 kind);
void fdActorSetLayersColorMode(struct ACTOR *actor, Sint32 colorModePlusOne);
const struct CUE *fdFindItemCue(Sint32 item);
Sint32            fdUseItem(Sint32 packedItem, Sint32 slot);
const struct CUE        *
fdFindPsynergyCue(Sint32 eventFlags, Sint32 group, Sint32 *target);
Sint32 fdUsePsynergy(Uint32 code);
void   fdActorSnapToTerrain(struct ACTOR *object);
void   fdPlaceTreasureSpots(void);
Sint32 fdTreasureSpotFindSlot(Sint32 id);
void   fdTreasureSpotReservedNoOperation(void);
void   fdTreasureSpotLaunchMimic(Sint32 id);
void   fdItemDisplayEmitSparkles(struct ACTOR *actor);
struct ACTOR *fdItemDisplayShowItemInFront(Sint32 actorId, Sint32 item);
void          fdActorReleaseIfPresent(struct ACTOR *object);
void          fdItemDisplayRaiseAboveLeader(struct ACTOR *actor);
void          fdRevealEmitSparkles(struct ACTOR *actor);
void          fdEffectSpawnRevealMarkers(void);
void          fdScreenTransitionStartWindowHBlankDMA(void);
void          fdScreenTransitionUpdateScanlineTable(void);
void          fdScreenTransitionSuspendCallbacks(void);
struct SCREEN_TRANSITION_STATE *fdScreenTransitionAllocateAndClearState(void);
void                            fdScreenTransitionUpdate(void);
void                            fdScreenTransitionUpdateFromCenter(void);
void                            fdScreenTransitionUpdateScanline(void);
void                            fdScreenTransitionUpdateDissolve(void);
void fdScreenTransitionFillTilemapAndColorTile(Sint32 color);
void fdPaletteFadeUpdate(void);

// UB: script_commands/motes.c calls fdPaletteFadeBuild with no declaration
// in scope, as a function returning int. UBFIX declares it.
#if FIX_FUNCTION_SIGNATURES
void fdPaletteFadeBuild(Uint32 mode, Uint16 *src, Uint16 *dest, Sint32 half);
#endif
Sint32                           fdPaletteFadeClampChannel(Sint32 value);
Sint32                           fdPaletteFadeClampShiftedChannel(Sint32 value);
void                             fdGroundMaskDrawMarks(void);
const struct SPEAKER_DEFINITION *fdSpeakerFindDefinition(Uint32 id);
Sint32                           fdSpeakerGetActorSprite(Sint32 id);
Sint32                           fdSpeakerGetHaltedLines(Sint32 id);
#endif
