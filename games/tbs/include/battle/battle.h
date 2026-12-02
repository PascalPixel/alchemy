#ifndef ALCHEMY_BATTLE_H
#define ALCHEMY_BATTLE_H

// The battle module's functions and globals, as the other modules see them: its
// tables, types and constants, then its functions, grouped by the part of
// battle.c that holds them.

#include "fixed_math.h"
#include "types.h"
#include "edition.h"
#include "system.h"
#include "field/speaker.h"

struct ABILITY_DEFINITION;
struct ACTOR;
struct BATTLE_ACTION;
struct BATTLE_ACTION_RUN;
struct BATTLE_BACKGROUND_STATE;
struct BATTLE_EFFECT_PARM;
struct BATTLE_OBJECT;
struct BATTLE_PLAYBACK_STATE;
struct BATTLE_SIDE_ORDER;
struct DJINN_RECOVERY_TABLE;
struct MIND_READ_STATE;
struct POS;
struct SPR;
struct SPR_ANIMATION;
struct SPR_SCALE;

// Battlefield (x, y) pixel pairs by place: 0 to 3 the party's column at x 80,
// 32 pixels apart, and 5 to 10 a column at x -80, 20 apart (battle_tables.c).
extern const Sint8                    BattlePlacementSpots[];
// Each weapon's kind: bits 15..9 the kind, which indexes each member's weapon
// animation table (BattleUnitWeaponAnimationsIsaac and the rest), and 8..0 the
// item id; ended by 0xffff (btUnitGetWeaponKind).
extern const Uint16                   BattleUnitWeaponKinds[];
// The weights an enemy picks among its eight actions by, one table for each
// weighted action strategy (ENEMY_ACTION_STRATEGY, battle_internal.h): even,
// falling by 6, or falling steeply from 113 to 5.
extern const Uint8                    BattleAIActionWeights[3][8];
// The knockback's speed gained each tick by variant (BATTLE_KNOCKBACK), 16.16
// pixels a tick: 1, but 8 for KNOCKBACK_HURL.
extern FIXED                          BattleKnockbackAcceleration[];
// The knockback's reach by variant, in percent of the unit's distance from the
// centre: 140 to 200, 100 for KNOCKBACK_BOUNCE and KNOCKBACK_JOLT.
extern Sint32                         BattleKnockbackDistancePercent[];
// The knockback's top speed by variant, 16.16 pixels a tick: 4, but 20 for
// KNOCKBACK_HURL.
extern FIXED                          BattleKnockbackSpeedLimit[];
// The knockback's hop by variant, 16.16 pixels a tick upward: 2 to 10.
extern FIXED                          BattleKnockbackVelocityY[];
// A fixed formation's places by order, as offsets from the middle place: 0, -1,
// 1, -2, 2 and so on out to 4.
extern const Sint8                    BattleFormationCenteredOffsets[];
// Turn-end effects go to the party (BATTLE_SIDE_MASK_PARTY), then the enemies
// (BATTLE_SIDE_MASK_ENEMIES).
extern const struct BATTLE_SIDE_ORDER BattleTurnEndSideOrder;
// A lone SC_END: a battle unit's actor script, which btObjectMake starts.
extern const Sint32                   BattleObjectEmptyScript[];
// The advance arrow beside a battle message: eight 128-byte pictures of a
// 256-colour sprite, one every four ticks.
extern Uint8                          BattleMessageAdvanceArrowTiles[];
// One picture of the advance arrow: 8 by 16 pixels, a byte a pixel.
#define ADVANCE_ARROW_PICTURE_BYTES 128
// The battle transition's curtain tiles, 32 bytes (one 4-bit tile) each.
extern const Uint8  BattleTransitionCurtainTiles[];
// Eight curtain tiles, 32 bytes each, of which the transition copies one at a
// time into the curtain's first tile.
extern const Uint8  BattleTransitionCurtainVariants[];
// Garet's weapon sprite by weapon kind (btUnitGetWeaponSprite).
extern const Uint16 BattleUnitWeaponAnimationsGaret[];
// Ivan's weapon sprite by weapon kind.
extern const Uint16 BattleUnitWeaponAnimationsIvan[];
// Mia's weapon sprite by weapon kind.
extern const Uint16 BattleUnitWeaponAnimationsMia[];
// Jenna's weapon sprite by weapon kind; Felix draws none.
extern const Uint16 BattleUnitWeaponAnimationsJenna[];
// The size of btBitDecoderDecodeImage, which btBackgroundLoad copies to
// HEAP_SLOT_RAM_CODE_TEMP; ld_script.ld defines it as an address equal to the
// size.
extern Uint8        BitDecoderSize[];
// The extra matrix the battle camera's projection applies first while commands
// are chosen (FLAG_CHOOSING_COMMANDS), in 16.16 words.
extern const FIXED  BattleCameraCommandMatrix[];
// Where SPARK_STATE.sheet holds the spark's square picture for each tick of
// life left, 0 to 6: byte offsets, a byte a pixel.
extern Sint32       ElementGlowSparkPictures[];
// The spark's width and height in pixels by ticks of life left: 2 to 4, 4 from
// three; a spark with no life left is not drawn.
extern Uint8        ElementGlowSparkSizes[];
// Where SPARK_STATE.sheet holds the ring's four 32 by 32 ticks: byte offsets,
// 1,024 apart.
extern Sint32       ElementGlowRingPictures[];
// The highlighted units' BLDY lightening: 15 down to 0 once, then the second
// sixteen (a pulse up to 8 and back) over and over.
extern Sint8        BattleHighlightBlendRamp[];
// The 104 encounter zones (encounter_zones.c), read as ENCOUNTER_ZONE rows.
extern Uint16       EncounterZones[];
// The HEAP_SLOT_MIND_READ heap slot: Mind Read's wave state while its effect
// runs.
#define MindReadStateWork                                                      \
    (*(struct MIND_READ_STATE **)&HeapSlots[HEAP_SLOT_MIND_READ])
// The heap slots from HEAP_SLOT_BATTLE_EFFECT, then the canvas and sprite
// sheet: the running battle effect's BATTLE_EFFECT_STATE first.
#define BattleEffectStateWork                                                  \
    (*(void *(*)[]) & HeapSlots[HEAP_SLOT_BATTLE_EFFECT])
// The HEAP_SLOT_ENEMY_UNITS heap slot: the six enemy battle units,
// BATTLE_UNIT_SIZE bytes each, that gmUnitGet returns for unit ids 128 to 133
// during a battle.
#define EnemyUnits (*(Uint8 **)&HeapSlots[HEAP_SLOT_ENEMY_UNITS])
// The HEAP_SLOT_BATTLE_BACKGROUND heap slot: the camera's turn, which
// battle_staging.c, battle_auto_battle.c and battle_turn.c set for each action,
// and the background's display mode.
#define BattleBackgroundStateWork                                              \
    (*(struct BATTLE_BACKGROUND_STATE *                                        \
           *)&HeapSlots[HEAP_SLOT_BATTLE_BACKGROUND])
// Isaac's weapon sprite by weapon kind (btUnitGetWeaponSprite).
extern const Uint16 BattleUnitWeaponAnimationsIsaac[];

// One of the star field's three rings, moving outward on the effect canvas.
typedef struct RING
{
    Sint32 x;         // 1/1024 canvas pixels
    Sint32 y;         // 1/1024 canvas pixels
    Sint32 velocityX; // 1/1024 canvas pixels per tick
    Sint32 velocityY; // 1/1024 canvas pixels per tick
    Sint32 age;       // ticks
} RING;

// btMotionApplyKnockback's knockbacks, the columns of the BattleKnockback*
// tables in knockback_tables.c. Each is named by how far and how high it sends
// the unit, as percent of its spot's distance from the centre and its hop in
// pixels a tick; all but KNOCKBACK_HURL accelerate by 1 pixel a tick to at most
// 4.
typedef enum BATTLE_KNOCKBACK
{
    KNOCKBACK_NUDGE,  // 140 percent, a hop of 3
    KNOCKBACK_HOP,    // 140 percent, a hop of 6
    KNOCKBACK_LEAP,   // 150 percent, a hop of 7
    KNOCKBACK_LAUNCH, // 200 percent, a hop of 10
    KNOCKBACK_HURL,   // 200 percent, a hop of 5; hardest (+8 pixels/tick, max
                      // 20)
    KNOCKBACK_SKID,   // 150 percent, a hop of 2 (airborne units from here on
                      // take the new hop)
    KNOCKBACK_BOUNCE, // the spot itself, a hop of 3
    KNOCKBACK_JOLT    // the spot itself, a hop of 5.5
} BATTLE_KNOCKBACK;

// The battle sprites' animations (fdSpriteStartAnimation numbers) that the
// battle code picks by name.
typedef enum BATTLE_POSE
{
    POSE_STILL      = 0, // first standing picture held, no breathing:
                         // asleep/stunned/held enemy
    POSE_STANDING   = 1,
    POSE_LEAP       = 2, // running up to a target and leaping
    POSE_CAST       = 3, // a hand raised to cast or use an item
    POSE_PARTY_HELD = 4, // asleep, stunned or held; also a downed party member
    POSE_DAMAGE     = 5, // taking damage
    POSE_ENEMY_DOWN = 5  // a downed enemy stays in its damage pose
} BATTLE_POSE;

// A battle unit's sprites' OBJ mode, as btHighlightSetSpriteMode sets it: faded
// units are semi-transparent, and the battle's blends act on them.
typedef enum BATTLE_SPR_MODE
{
    SPRITE_OPAQUE,
    SPRITE_SEMI_TRANSPARENT
} BATTLE_SPR_MODE;

// btHighlightSetModes' mode, kept in BATTLE_STATE.highlightMode: whether the
// selected units are highlighted, every other unit faded.
typedef enum BATTLE_HIGHLIGHT
{
    HIGHLIGHT_OFF,
    HIGHLIGHT_SELECTED
} BATTLE_HIGHLIGHT;

// The glows btElementGlowPlay plays about a unit in its element.
typedef enum BATTLE_ELEMENT_GLOW
{
    GLOW_STAR_FIELD, // The star field gathering on the unit while the
                     // background darkens: a cast
    GLOW_STREAKS,    // the element's streaks: an enemy's cast
    GLOW_PILLAR,     // the element's pillar, at a strength: a summon's boost
    GLOW_BURST       // the element's burst: a Djinni set
} BATTLE_ELEMENT_GLOW;

// btRun's results besides the number of enemies defeated.
#define BATTLE_OUTCOME_LOST        -1
#define BATTLE_OUTCOME_FLED        999

// BG1's map during a battle, a screen block: the battle background's, where the
// command row also places its icons' tiles.
#define BATTLE_BG1_SCREEN_BLOCK    31
// BG1's vertical scroll that sets the battle background in the battle view.
#define BATTLE_BACKGROUND_SCROLL_Y 32
// btCameraSetView's zoom, in percent, for the battle's usual view.
#define BATTLE_ZOOM_NORMAL         100

// Pushes a message to show, waiting for the player to read it.
#define PUSH_MESSAGE(message)      btPlaybackPush(PLAYBACK_MESSAGE, (message))

// Defines a function that turns the battle camera a 128th of a turn each tick L
// or R is held, and centres the background's zoom unless a view holds it. Two
// such functions exist, one each in battle_auto_battle.c and battle_turn.c.
#define DEFINE_ADJUST_CAMERA(name)                                             \
    void name(void)                                                            \
    {                                                                          \
        struct BATTLE_CAMERA *camera = HEAP_SLOT_BLOCK(HEAP_SLOT_CAMERA);      \
        struct BATTLE_BACKGROUND_STATE *view =                                 \
            HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_BACKGROUND);                      \
        if ((PerData & KEY_L) != 0)                                            \
        {                                                                      \
            camera->yaw += 512;                                                \
        }                                                                      \
        if ((PerData & KEY_R) != 0)                                            \
        {                                                                      \
            camera->yaw -= 512;                                                \
        }                                                                      \
        if (view->keepRange == 0)                                              \
        {                                                                      \
            btCameraSetRange(toFIXED(120), toFIXED(120), 0, 0, toFIXED(1));    \
        }                                                                      \
    }

// A whole battle and the lists of the units in it (battle_run.c).
Sint32                       btRun(Sint32 enemyGroup);
Sint32                       btUnitListIds(Sint32 sideMask, Uint16 *unitIds);
Sint32                       btUnitListLiving(Sint32 sideMask, Uint16 *unitIds);
Sint32                       btPartyPrepareMembers(Uint16 *unitIds);
Sint32                       btEnemyList(Sint16 *unitIds);

// The battle's opening and the party's state and Djinn as a battle starts and
// ends (battle_setup.c).
void                         btCameraUpdate(void);
void                         btIntroAnnounceEncounter(Sint32 enemyCount);
void                         btUnitCollect(void);
Sint32                       btShiftVRAMTiles(void);
void                         btClearBg0Vofs(void);
void                         btPartyBattleSetupNoOperation(Sint32 unused);
UNREAD_RESULT                btPartyClearBattleStatuses(void);
UNREAD_RESULT                btDjinnRecoveryReconcile(void);
struct DJINN_RECOVERY_TABLE *btSummonUpdateAvailability(void);
void                         btSummonReservedNoOperation(void);

// A turn's actions, chosen and put in action order (battle_turn.c).
Sint32                       btGatherActions(struct BATTLE_ACTION *actions);
Sint32                       btBuildPartyActions(struct BATTLE_ACTION *entries);
Sint32                       btBuildEnemyActions(struct BATTLE_ACTION *entries);
Sint32 btAppendLinkedActions(struct BATTLE_ACTION *actions, Sint32 count);
void   btActionOrderSort(struct BATTLE_ACTION *entries, Sint32 count);
Sint32 btFleeCheckSuccess(void);
Sint32 btGetUnitAtPlace(Sint32 taggedPlace);
Sint32 btFindUnitPlace(Uint32 unitId);
void   btUnitResetGuardLevels(void);
void   btCameraSetCommandView(Sint32 verticalOffset);
void   btCameraAdjustByShoulderKeysAlternate(void);
void   btPaletteUpdatePulseBrightness(void);
void   btPaletteCopyWithBrightnessOffset(Sint32 offset);
void   btTurnStartNoOperation(void);

// The enemies' choices (battle_enemy_ai.c, battle_targeting.c).
UNREAD_RESULT btAIChooseAction(struct BATTLE_ACTION *request, Sint32 acting);
Sint32 btAIChooseTarget(Sint32 userId, struct ABILITY_DEFINITION *action);
Sint32 btAIChooseRandomTarget(Sint32 requireLivingUnit);

// An action built for its targets (battle_action.c), staged (battle_staging.c)
// and applied to each target (battle_ability.c).
Sint32 btActionRunBuild(struct BATTLE_ACTION     *request,
                        struct BATTLE_ACTION_RUN *plan);
Uint32 btUnitIsListed(Uint32 unitId);
Sint32 btDjinnCountStandby(Uint32 unitId, Uint8 *counts);
Sint32 btStagingDispatchAction(struct BATTLE_ACTION *request, Sint32 delay);
UNREAD_RESULT btStagingBuildTargetList(struct BATTLE_ACTION_RUN  *plan,
                                       struct BATTLE_EFFECT_PARM *args);
Sint32        btStagingRunFlee(struct BATTLE_ACTION_RUN *plan);
Sint32 btStagingRunFullScreen(struct BATTLE_ACTION_RUN *plan, Sint32 mode);
UNREAD_RESULT btStagingRunMessages(struct BATTLE_ACTION_RUN *plan,
                                   Sint32                    unused);
Sint32        btStagingRunAttack(struct BATTLE_ACTION_RUN *plan, Sint32 mode);
Sint32 btStagingRunPlainAttack(struct BATTLE_ACTION_RUN *input, Sint32 flags);
Sint32 btStagingRunItem(struct BATTLE_ACTION_RUN *plan,
                        Sint32                    unused,
                        struct BATTLE_ACTION     *selection);
Sint32 btStagingRunPsynergyCast(struct BATTLE_ACTION_RUN *plan, Sint32 mode);
UNREAD_RESULT btObjectSetColorMode(struct ACTOR *actor, Sint32 palette);
void          btMotionFlashHit(Sint32 unitId, Sint32 unusedA, Sint32 unusedB);
void          btObjectRemoveFromLists(Sint32 unitId);
void          btMotionShowDowned(Sint32 unitId);
UNREAD_RESULT btAbilityApplyToTarget(struct BATTLE_ACTION_RUN *plan,
                                     Sint32                    slot);
Bool          btAbilityEffectAppliesToDowned(Sint32 effect);
Uint32        btAbilityIsPsynergy(Sint32 abilityId);

// Playback: what an action shows over the ticks after it is applied, and the
// messages the player waits on (battle_playback.c, battle_playback_queue.c).
void          btPlaybackStart(Sint32 sound);
void          btPlaybackRun(void);
Sint32        btPlaybackSchedulePhase(Sint32 ticks);
void          btPlaybackReset(void);
UNREAD_RESULT btPlaybackWaitForReady(void);
void          btDMAStopDMA3(void);
Uint32        btPlaybackPush(Uint32 opcode, Uint32 operand);
#if FIX_FUNCTION_SIGNATURES
void btPlaybackRunAll(void);
#else
Uint32 btPlaybackRunAll(void);
#endif
void          btPlaybackMarkMessage(void);
void          btPlaybackGrantDjinnBonus(struct BATTLE_PLAYBACK_STATE *runtime,
                                        Uint32                        unused);
UNREAD_RESULT btMessageWaitForAdvance(void);
UNREAD_RESULT btMessageWaitForAdvanceAt(Sint32 x, Sint32 y);
UNREAD_RESULT btUnitClearStatuses(Sint32 unitId);
UNREAD_RESULT btUnitRemoveEnemy(Sint32 unitId);

// The end of an action and of a turn: statuses counting down and Djinn
// recovering (battle_turn_end.c).
UNREAD_RESULT btUnitProcessActionEnd(struct BATTLE_ACTION_RUN *plan);
UNREAD_RESULT btProcessTurnEnd(void);
Bool   btUnitRollCounterEarlyEnd(Sint32 unitId, Sint32 turns, Sint32 bias);
Bool   btUnitCountDownAttackStage(Sint32 unitId);
Sint32 btUnitCountDownDefenseStage(Sint32 unitId);
Sint32 btUnitCountDownResistanceStage(Sint32 unitId);
Bool   btUnitCountDownAgilityStage(Sint32 unitId);
Sint32 btUnitCountDownDelusion(Sint32 unitId);
Sint32 btUnitCountDownConfusion(Sint32 unitId);
Sint32 btUnitCountDownCharm(Sint32 unitId);
Sint32 btUnitCountDownStun(Sint32 unitId);
Sint32 btUnitCountDownSleep(Sint32 unitId);
Bool   btUnitCountDownPsynergySeal(Sint32 unitId);
Bool   btUnitCountDownRegenerate(Sint32 unitId);
Bool   btUnitCountDownReflect(Sint32 unitId);
Sint32 btDjinnRecoveryCountDown(void);
Sint32 btDjinnRecoverAll(void);
void   btTurnEndNoOperation(void);

// Auto battle, the battle test menu's mode (battle_auto_battle.c).
Sint32 btAutoBattleBuildActions(struct BATTLE_ACTION *entries);
Sint32 btAutoBattleRunAction(struct BATTLE_ACTION *action);
Sint32 btAutoBattleShowDefend(const struct BATTLE_ACTION *action);
Sint32 btAutoBattleRunPsynergy(struct BATTLE_ACTION *action);
Sint32 btAutoBattleRunApproachAttack(struct BATTLE_ACTION *input);
Sint32 btAutoBattleRunAttackOrItem(struct BATTLE_ACTION *action);
void   btAutoBattleApplyDamage(Uint32 unitId,
                               Sint32 damage,
                               Sint32 showMsg,
                               Uint8 *context);
Sint32 btAbilityReplaceDefeated(const struct BATTLE_ACTION *action);
Sint32 btObjectIsValidId(Uint32 unitId);
Bool   btFleePlayRun(struct BATTLE_ACTION *action);
void   btMotionPlayFall(Sint32 unitId);
void   btCameraAdjustByShoulderKeys(void);

// The battle objects: each unit's place, sprites, pose and status icons
// (battle_objects.c, battle_placement.c, battle_sprite_slots.c).
struct BATTLE_OBJECT *btObjectGet(Sint32 unitId);
void          btObjectSpawnObjectsForList(Sint16 *unitIds, Sint32 refreshPoses);
UNREAD_RESULT btObjectUpdatePose(Sint32 unitId);
void          btObjectUpdateSpritePriorities(void);
UNREAD_RESULT btUnitBuildStatusFlags(Sint32                unitId,
                                     struct BATTLE_OBJECT *battleObject);
UNREAD_RESULT btStatusIconCycle(struct BATTLE_OBJECT *battleObject);
void          btObjectDestroySprites(Sint32 unitId);
#if FIX_FUNCTION_SIGNATURES
void btObjectDestroyAll(void);
#else
void *btObjectDestroyAll(void);
#endif
Sint32        btObjectMarkForRelease(Sint32 unitId);
Sint32        btObjectGetAnchor(Sint32 place, POS *pos);
void         *btActorGetSprite(struct ACTOR *actor, Sint32 spriteIndex);
void          btSpriteDetachScripts(void *sprite);
void          btActorDetachSpriteScripts(struct ACTOR *actor);
UNREAD_RESULT btCameraApplyTransform(void);
void          btCameraSetDefaultView(void);
Sint32        btMotionProjectPos(Sint32 unitId, Sint32 *projected);
void          btObjectMake(struct BATTLE_OBJECT *battleObject,
                           Sint32                unitId,
                           Sint32                x,
                           Sint32                y);
void          btPlacementGetStepPair(Sint32 partyPlace, Sint32 *x, Sint32 *y);
void          btPlacementLayoutEnemies(Uint16 *unitIds,
                                       Sint32  count,
                                       Sint32 *xPositions,
                                       Sint32 *zPositions);
UNREAD_RESULT btPlacementRelayoutEnemies(void);
Bool          btPlacementContainsId(Sint16 *list, Sint32 place);
void          btUnitRefreshPlacement(void);
Sint32        btEnemyGetFreeUnitId(void);
void          btObjectPut(void);
void          btObjectPutKeepingPoses(void);
Sint32        btObjectGetPalette(Sint32 id);
UNREAD_RESULT btObjectReleaseSpriteSlots(Sint32 unitId);
Sint32        btEnemyHasSpriteRoom(Sint32 enemyId);
Sint32        btEnemySpriteLoadIntoSlots(Sint32 unitId);
Sint32        btUnitGetWeaponKind(Sint32 itemId);
Sint32        btUnitGetWeaponSprite(Sint32 unitId);

// A battle sprite's own figures: its effect height, hop, sounds and palette
// (battle_sprite.c).
Sint32        btSpriteGetEffectHeight(Sint32 index);
Sint32        btSpriteHasHeavyImpact(Sint32 index);
Uint32        btSpriteGetAttackHop(Uint32 index);
Sint32        btSpriteIsSmall(Sint32 index);
Uint32        btSpriteGetDefeatSound(Sint32 index);
Sint32        btSpriteGetSprite(Sint32 index);
Sint32        btSpriteGetPalette(Sint32 index);
Uint32        btSpriteGetAttackEffect(Uint32 index);

// The units' movements: running up, leaping, knocked back and returning
// (battle_motion.c).
void          btMotionApproachTarget(Sint32 unitId,
                                     Sint32 targetId,
                                     Sint32 ticks,
                                     Sint32 initVelocityY);
void          btMotionLeapBack(Sint32 unitId);
void          btMotionLeapToward(struct BATTLE_OBJECT *startSlot,
                                 struct BATTLE_OBJECT *endSlot,
                                 Sint32                progress);
void          btMotionRestartLeap(Sint32 unitId);
void          btMotionHopBack(Sint32 unitId);
void          btMotionApplyKnockback(Sint32 unitId, Sint32 variant);
void          btMotionReturnToSpot(Sint32 unitId);
void          btMotionReturnObjectToSpot(struct BATTLE_OBJECT *battleObject);
void          btMotionSetupEscapeObject(Sint32 unitId);
void          btMotionApplyPairMidpoint(Sint32 firstId, Sint32 secondId);
void          btMotionMidpointNoOperation();
void          btMotionPlayHitFlash(Sint32 unitId);
Sint32        btMotionProjectScaledPos(Sint32 unitId, Sint32 *projected);
Sint32        btMotionProjectCursorPoint(Sint32 unitId, Sint32 *projected);
Sint32        btUnitGetEffectHeight(Sint32 unitId);

// The opening transition (battle_transition.c).
void          btTransitionRun(Sint32 enemyCount, Sint32 encounterId);
Sint32        btTransitionRunMosaicFadeOut(void);
void          btTransitionBuildAffineTilemap(void *tilemap);
void          btTransitionBuildFlatTilemap(void *tilemap);
void          btTransitionUploadTileVariant(void);
void          btTransitionAdvanceOpening(void);
void          btTransitionDrawRows(void);
void          btTransitionClearBg0Vofs(void);
void          btBackgroundShowZoomedPage(void);

// The battle background, the camera's view and the units' highlights
// (battle_background.c).
void          btBackgroundInit(void);
void          btBackgroundFree(void);
void          btBackgroundLoad(Sint32 mode, Sint32 resourceId, Sint32 level);
// The ARM decoder for a battle background's image, which btBackgroundLoad
// copies to RAM and runs as a BIT_DECODER.
void          btBitDecoderDecodeImage(void);
void   btBackgroundSetMode(Sint32 mode, Sint32 unusedResource, Sint32 fade);
void   btBackgroundSetPaletteLevel(Sint32 unused, Sint32 level);
void   btBackgroundFadeAlphaOut(void);
void   btBackgroundFadeAlphaIn(void);
void   btBackgroundSetBlendControl(void);
void   btBackgroundStepHighlightBlend(void);
Sint32 btBackgroundDivideBy16(Sint32 value);
void   btCameraSetView(Sint32 x, Sint32 depth, Sint32 y, Sint32 zoom);
void   btCameraSetViewAtPairMidpoint(Sint32 firstUnitId,
                                     Sint32 secondUnitId,
                                     Sint32 zoom);
#if FIX_UNINITIALIZED_READ
void btCameraSetViewAtDepth(Sint32 x, Sint32 depth, Sint32 y, Sint32 zoom);
#else
void btCameraSetViewAtDepth(Sint32 x, Sint32 depth, Sint32 y);
#endif
void btCameraSetRange(
    FIXED centerX, FIXED centerY, Sint32 offsetX, Sint32 offsetY, FIXED scale);
void   btHighlightSetModes(Uint16 *selectedUnits, Sint32 mode);
void   btHighlightSetSpriteMode(Sint32 unitId, Sint32 mode);
void   btHighlightSetOtherSpriteModes(Sint32 selectedUnitId);
void   btHighlightClearAllSpriteModes(void);
void   btMatrixSetUnit(MATRIX matrix);
Sint32 btAdjustDebugValue(Sint32 selectedValue);

// The glows about a unit in its element (battle_element_glow.c). UB: without
// UBFIX, btElementGlowPlay's callers see no prototype and take it to return
// int; it is defined returning nothing.
#if FIX_FUNCTION_SIGNATURES
void btElementGlowPlay(Sint32 unitId,
                       Sint32 element,
                       Sint32 mode,
                       Sint32 variant);
#endif
Sint32        btElementGlowInitStarField(Sint32 element);
UNREAD_RESULT btElementGlowUpdateStarField(void);
#if FIX_FUNCTION_SIGNATURES
void btElementGlowUploadStarField(void);
#else
Uint32 btElementGlowUploadStarField(void);
#endif
Sint32 btElementGlowEnd(Sint32 unused);
Sint32 btGraphicsScaleRGB555Clamped(Uint16 *src,
                                    Uint16 *dest,
                                    FIXED   scale,
                                    Sint32  count);
void   btBackgroundRestorePalette(void);
void   btIRQRemoveVCountHandler(void);

// Formations and the enemies' levels and name letters (battle_formation.c).
Sint32 btFormationBuildEnemyList(Sint32 formationId);
Sint32 btFormationGetRandomMember(Sint32 formationId);
Sint32 btFormationAverageLevel(Sint32 formationId);
Sint32 btFormationSelectLevelMatchedCandidate(Sint32 *outMargin);
#if FIX_FUNCTION_SIGNATURES
void btEnemyAdjustLevel(Sint32 unitId, Sint32 levels);
#else
Sint32 btEnemyAdjustLevel(Sint32 unitId, Sint32 levels);
#endif
Sint32        btEnemyClaimNameLetter(Sint32 enemyId, Sint32 unused);
UNREAD_RESULT btEnemyReleaseNameLetter(Sint32 unitId);
UNREAD_RESULT btEnemyLetterFirstOfKind(Sint32 enemyId);

// Link battles (battle_link.c).
UNREAD_RESULT btLinkBattleSendParty(void);
Sint32        btLinkBattleReceiveParty(void);
Sint32        btLinkBattleWaitSync(void);
Sint32        btLinkBattleSyncTurn(void);
UNREAD_RESULT btPartyAssignOpponentSlots(void);
Sint32        btClearSerialTransferPayload(void);
Uint8 *
btTextCopyFourCharsUnderscored(Uint32 unusedA, Uint32 unusedB, Uint16 *src);

// Spoils (battle_spoils.c).
Sint32 btEnemyRecordDefeat(Sint32 unitId, Sint32 djinnBonus);
void   btAwardSpoils(void);
void   btSpoilsClear(void);
Uint32 btSpoilsRankItem(Uint32 inventoryEntry);

// Debug: the battle test menu, its parameter sets and message viewer
// (battle_debug.c), and Select in its chooser, which does nothing
// (battle_spoils.c).
void   btDebugBattleRunMenu(void);
Sint32 btDebugParamSetLoad(Sint32 set);
void   btDebugBattleViewMessages(void);
void   btDebugSelectNoOperation(void);

#endif
