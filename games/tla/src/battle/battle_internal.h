#ifndef ALCHEMY_BATTLE_INTERNAL_H
#define ALCHEMY_BATTLE_INTERNAL_H

// Battle state, constants and callbacks shared across the battle engine.

#include "battle/battle.h"
#include "battle/battle_side.h"
#include "battle/battle_state.h"
#include "battle/battle_unit.h"
#include "field/stubs.h"

// btEnemyClaimNameLetter returns the letter in ENEMY_LETTER_MASK, with
// ENEMY_LETTER_FIRST_TOO set for the second enemy of a class: its callers then
// give the first one its letter too (btEnemyLetterFirstOfKind) before passing
// the letter to gmBattleUnitSetStub.
#define ENEMY_LETTER_FIRST_TOO       0x8000
#define ENEMY_LETTER_MASK            0x7fff

// A list place code's side bit, set for the enemies' list, and its place in the
// list (btGetUnitAtPlace): PLACE_ENEMY is PLACE_PARTY with the side bit set.
#define PLACE_ENEMY_SIDE             0x80
#define PLACE_INDEX_MASK             0xf

// What an action that comes first adds to its priority (a Djinni that shields,
// guards or defends, an enemy's Counter or Guard Aura stance): more than any
// agility, so it is taken before every other action of the turn.
#define PRIORITY_FIRST_IN_TURN       10000

// In a link battle each console sends LINK_PARTY_SIZE places, at most three
// party members (btLinkBattleSendParty), and the opponent's take the first
// three enemy ids from FIRST_ENEMY_UNIT.
#define LINK_PARTY_SIZE              3

// LinkStatusWork: both consoles are connected.
#define LINK_BOTH_CONNECTED          3

// btAIChooseTarget's results when it picks no one: the side it may target lists
// no one, or no one there is worth the ability.
#define TARGET_PICK_SIDE_EMPTY       -2
#define TARGET_PICK_NONE             -1

// BATTLE_STATE.placement of a unit with no place on the battlefield:
// btUnitRefreshPlacement fills the list with it.
#define BATTLE_OBJECT_NONE           255

// BATTLE_STATE.defeatState: whether the last enemy fell alone, or with others
// before it, or a party member's action ended the battle with a single defeat.
// The messages are "has been downed!" and "'s party goes down!", MsgDowned plus
// the state; DEFEAT_BY_PARTY_MEMBER shows neither.
#define DEFEAT_ONE                   0
#define DEFEAT_SEVERAL               1
#define DEFEAT_BY_PARTY_MEMBER       3

// The game flag of an enemy the party has defeated, set by btEnemyRecordDefeat
// outside the monster battles; the monster battles choose only formations of
// defeated enemies (btFormationAverageLevel).
#define ENEMY_DEFEATED_FLAG(classId) ((classId) + FLAG_ENEMY_DEFEATED_FIRST)
// The enemies that have a defeated flag, the flags 0x600 to 0x7ff.
#define ENEMY_DEFEATED_FLAG_COUNT    512

// The keys that take the player on past a message: A, B, L and R.
#define KEY_ADVANCE                  (KEY_A | KEY_B | KEYS_SHOULDERS)

// gmInventoryGetEquippedItemStub's slot for the weapon.
#define EQUIP_WEAPON                 1

// A group's sprite word (ACTOR_SPRITE_GROUP) points to a table of four sprites.
#define ACTOR_SPRITE_GROUP_SIZE      4

// Where a battle object's resource keeps its sprite slot, above its sprite:
// (slot << RESOURCE_SLOT_SHIFT) | sprite.
#define RESOURCE_SLOT_SHIFT          12

// An HP change that defeats any unit: the Grim Reaper's call deals it, and the
// debug defeat.
#define DEFEAT_HP_CHANGE             0xc0000000

// What btActionRunBuild returns besides 0, which stages the action.
#define ACTION_REPORTED              -1 // the action failed and its message is shown
#define ACTION_NOTHING_TO_SHOW       -2 // nothing to stage or show

// The battle background's colours: BG palettes 6 to 13, filled from
// BATTLE_STATE.palette, darkened or not.
#define BATTLE_BG_PALETTE            ((Uint16 *)&BG_PLTT_COLOR(6, 0))

// BG1 during a battle: 256 colours, priority 3, its map in screen block
// BATTLE_BG1_SCREEN_BLOCK.
#define BATTLE_BG1CNT                                                          \
    (BGCNT_PRIORITY(3) | BGCNT_256_COLORS                                      \
     | BGCNT_SCREEN_BASE(BATTLE_BG1_SCREEN_BLOCK))

// A stat stage changes the stat by an eighth of it (gmUnitCalculate), from half
// at the lowest to one and a half at the highest.
#define STAT_STAGE_MIN     -4
#define STAT_STAGE_MAX     4

#define ENEMY_SPRITE_SLOTS 6

// Cross-unit callbacks shared by the battle translation units.
void          btCameraUpdate(void);
void          btBackgroundShowZoomedPage(void);
Sint32        btAIChooseTarget(Sint32 userId, ABILITY_DEFINITION *action);
UNREAD_RESULT btCameraApplyTransform(void);
void          btClearSerialTransferPayload(void);
void          btDjinnRecoveryReconcile(void);
Sint32        btGetUnitAtPlace(Sint32 taggedPlace);
Sint32        btLinkBattleSyncTurn(void);
void          btMessageWaitForTyping(void);
void          btMotionFlashHit(Sint32 id, Sint32 unusedA, Sint32 unusedB);
void          btMotionShowDowned(Sint32 id);
void          btPartyBattleSetupNoOperation(Sint32 unused);
UNREAD_RESULT btPartyClearBattleStatuses(void);
void          btPartyClearGuards(void);
Bool          btPlacementContainsId(Sint16 *list, Sint32 place);
void btPlaybackGrantDjinnBonus(BATTLE_PLAYBACK_STATE *runtime, Uint32 operand);
Sint32 btPlaybackSchedulePhase(Sint32 ticks);
void   btScriptedBattleRestoreUnits(void);
void   btScriptedBattleSaveUnits(void);
void   btTransitionBuildAffineTilemap(void *tilemap);
void   btTransitionBuildFlatTilemap(Sint32 *dest);
void   btUnitClearStatuses(Sint32 unitId);
void   btUnitCollect(void);
Sint32 btUnitFindStrongestAlly(Uint32 unitId);
Sint32 btUnitGetWeaponSprite(Sint32 owner);
Bool   btUnitKeepsOneHp(Sint32 unitId);

struct ACTOR;
struct BATTLE_ACTION_RECORD;
struct BATTLE_PLAN;
struct BATTLE_PRESENTATION_STATE;
struct SAVED_BATTLE_OBJECT;

// Internal battle helpers across battle_*.c.
void   btPartyInsertUnitCentered(Uint16 *list, Sint32 unit);
void   btCameraAdjustByShoulderKeys(void);
Sint32 btAutoBattleRunApproachAttack(struct BATTLE_ACTION_RECORD *action);
void   btAutoBattleApplyDamage(Uint32 unitId,
                               Sint32 damage,
                               Sint32 showMsg,
                               Uint8 *context);
#if FIX_UNINITIALIZED_READ
void btCameraSetViewAtDepth(Sint32 x, Sint32 depth, Sint32 y, Sint32 zoom);
#else
void btCameraSetViewAtDepth(Sint32 x, Sint32 depth, Sint32 y);
#endif
void          btBrightenAllLayers(void);
FIXED         btMulFX(FIXED a, FIXED b);
void          btMatrixSetUnit(MATRIX matrix);
Sint32        btBackgroundDivideBy16(Sint32 value);
Sint32        btAdjustDebugValue(Sint32 value);
void          btHighlightSetOtherSpriteModes(Sint32 selectedUnitId);
void          btHighlightClearAllSpriteModes(void);
void          btBackgroundStepHighlightBlend(void);
void          btDebugBattleRunForever(void);
void          btDebugStartNoOperation(void);
void          btElementGlowUpdateStarField(void);
UNREAD_RESULT btElementGlowUploadStarField(void);
Sint32        btElementGlowInitStarField(Sint32 element);
Sint32        btElementGlowEnd(Sint32 unused);
void          btElementGlowReservedNoOperation(void);
void          btIRQRemoveVCountHandler(void);
Sint32        btFormationAverageLevel(Sint32 formationId);
Sint32        btFormationSelectLevelMatchedCandidate(Sint32 *outMargin);
UNREAD_RESULT btEnemyAdjustLevel(Sint32 unitId, Sint32 levels);
void          btUnitStrengthen(Sint32 unitId);
Sint32        btLinkBattleReceiveParty(void);
void          btLinkBattleSendParty(void);
Uint8 *
btTextCopyFourCharsUnderscored(Uint32 unusedA, Uint32 unusedB, Uint16 *src);
void          btMotionLeapToward(struct ACTOR **startSlot,
                                 struct ACTOR **endSlot,
                                 Sint32         progress);
void          btMotionRestartLeap(Sint32 id);
void          btMotionMidpointNoOperation(void *pos, Sint32 speed);
void          btMotionApplyPairMidpoint(Sint32 firstId, Sint32 secondId);
void          btMotionPlayHitFlash(Sint32 unitId);
Sint32        btObjectGetAnchor(Sint32 slot, POS *out);
void          btObjectReset(BATTLE_OBJECT *battleObject, Sint32 keep);
void          btPlacementGetStepPair(Sint32 partyPlace, Sint32 *x, Sint32 *y);
void          btPlacementLayoutEnemies(Uint16 *actorIds,
                                       Sint32  count,
                                       Sint32 *xPositions,
                                       Sint32 *zPositions);
void          btDMAStopDMA3(void);
void          btPartySwapInReserves(void);
void          btCameraCreate(void);
void          btPlayFormChange(Sint32 formationId);
Sint32        btTutorialGetDjinnGiveMessage(void);
Sint32        btShiftVRAMTiles(void);
void          btClearBg0Vofs(void);
void          btSummonReservedNoOperation(void);
Uint32        btSpoilsRankItem(Uint32 inventoryEntry);
Sint32        btStringFindFirstDigit(Uint8 *name);
Sint32        btUnitGetWeaponKind(Sint32 itemId);
UNREAD_RESULT btStagingPlanDaedalus(struct BATTLE_ACTION_RECORD *src,
                                    struct BATTLE_PLAN          *plan);
void          btStagingPlanHighImpact(struct BATTLE_PLAN *plan);
void          btStagingPlanAuroraField(struct BATTLE_PLAN *plan);
void          btPartyReturnAllToSpots(void);
struct SAVED_BATTLE_OBJECT                     *
btMotionCallBeast(struct BATTLE_PLAN               *plan,
                                      struct BATTLE_PRESENTATION_STATE *state);
void                btMotionReleaseBuffer(struct SAVED_BATTLE_OBJECT *saved);
void                btMotionDismissBeast(struct SAVED_BATTLE_OBJECT *saved);
void                btTransitionUploadTileVariant(void);
void                btTransitionAdvanceOpening(void);
void                btTransitionDrawRows(void);
void                btTransitionResetBg0Scroll(void);
void                btPaletteCopyWithBrightnessOffset(Sint32 offset);
Bool                btUnitCountDownRegenerate(Sint32 unitId);

// Internal battle tables shared across battle_*.c.
extern const Sint32 BattleObjectEmptyScript[];
extern const Uint16 BattleUnitWeaponAnimationsIsaac[];
extern const Uint16 BattleUnitWeaponAnimationsGaret[];
extern const Uint16 BattleUnitWeaponAnimationsIvan[];
extern const Uint16 BattleUnitWeaponAnimationsMia[];
extern const Uint16 BattleUnitWeaponAnimationsJenna[];
extern const Uint16 BattleUnitWeaponAnimationsFelix[];
extern const Uint16 BattleUnitWeaponAnimationsSheba[];
extern const Uint16 BattleUnitWeaponAnimationsPiers[];
extern Sint8        BattleHighlightBlendRamp[];
extern Uint8        ScriptedBattleSnapshot[];
extern Uint8        ScriptedBattleUnits[];
extern const Sint8  BattleFormationCenteredOffsets[];
extern const FIXED  BattleCameraCommandMatrix[];
extern const Uint8  ElementGlowSparkSizes[];
extern const Sint32 ElementGlowSparkPictures[];
extern const Sint32 ElementGlowRingPictures[];
extern const FIXED  BattleKnockbackAcceleration[];
extern const FIXED  BattleKnockbackSpeedLimit[];
extern const FIXED  BattleKnockbackVelocityY[];
extern const Sint32 BattleKnockbackDistancePercent[];

#endif
