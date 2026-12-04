#ifndef ALCHEMY_BATTLE_INTERNAL_H
#define ALCHEMY_BATTLE_INTERNAL_H

// What every part of the battle object shares: its includes, in their original
// order, and the names two or more parts use. battle.c includes it before the
// parts, and each part includes it too, so that a part read on its own still
// resolves. It places no bytes.

#include "types.h"
#include "sprite_ids.h"
#include "ability_ids.h"
#include "djinn_ids.h"
#include "game/character.h"
#include "system.h"
#include "game/main_routine_state.h"
#include "battle/battle_camera.h"
#include "battle/battle_state.h"
#include "text/msg_ids.h"
#include "battle/battle_side.h"
#include "battle/battle_effect_params.h"
#include "battle/battle.h"
#include "window/window.h"
#include "window/battle_status.h"
#include "debug/debug.h"
#include "field/field.h"
#include "game/game.h"
#include "graphics/graphics.h"
#include "menu/menu.h"
#include "sound/sound.h"
#include "sound/sound_driver_symbols.h"
#include "battle/battle_action_run.h"
#include "battle/ability_staging.h"
#include "battle/debug_parameter_set.h"
#include "battle/weapon_kind.h"
#include "battle/battle_sprites.h"
#include "battle/battle_unit.h"
#include "edition_values.h"
#include "edition.h"
#include "battle/battle_action.h"
#include "battle/battle_actor.h"
#include "macros.h"
#include "fixed_math.h"
#include "game/character_ids.h"
#include "field/sprite.h"
#include "field/actor.h"
#include "field/stubs.h"
#include "battle/battle_random.h"
#include "battle/playback_queue.h"
#include "battle/first_strike.h"
#include "game/item.h"
#include "field/field_script.h"
#include "battle/range_falloff.h"
#include "battle/blitter.h"
#include "battle/battle_effect_state.h"
#include "battle_effect/battle_effect_ids.h"
#include "battle_effect/stubs.h"
#include "game/stubs.h"
#include "window/stubs.h"
#include "window/screens.h"
#include "menu/djinn_menu.h"
#include "field/particle.h"
#include "battle/formations.h"
#include "enemy_ids.h"
#include "item_ids.h"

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

// The length of a unit's name, its terminator excluded.
#define UNIT_NAME_LENGTH             14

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

// Stub calls the parts make, each passing its own view of the record:
// fdSpriteAddAnimation and fdSpriteAnimationStart (field.c, resource_slot/)
// take the metadata slot state and the animation entry. Adds a sprite animation
// to a sprite in its first free slot; returns it, 0 when none could be taken,
// or -1 when all four are in use.
Sint32 fdSpriteAddAnimationStub(void *state, Sint32 id);
// Removes a sprite animation from a sprite and clears it.
void   fdSpriteRemoveAnimationStub(void *state, Sint32 handle);

// A unit's HP and PP as btScriptedBattleSaveUnits keeps them.
typedef struct SNAPSHOT_VITALS
{
    Uint16 hp;
    Uint16 pp;
} SNAPSHOT_VITALS;

// A unit's 25 status bytes, from its curse to its challenge, kept between the
// scripted battles.
typedef struct SNAPSHOT_COPY
{
    Sint8 curse;
    Sint8 poison;
    Uint8 attackTurns;
    Sint8 attackStage;
    Uint8 defenseTurns;
    Sint8 defenseStage;
    Uint8 resistanceTurns;
    Sint8 resistanceStage;
    Uint8 delusion;
    Sint8 confusion;
    Uint8 charm;
    Uint8 stun;
    Uint8 sleep;
    Uint8 psySeal;
    Uint8 regenerate;
    Sint8 reflect;
    Uint8 haunt;
    Uint8 grimReaper;
    Uint8 equipBonus[2];
    Uint8 ready;
    Uint8 immobile;
    Uint8 agilityTurns;
    Sint8 agilityStage;
    Sint8 challenge;
} SNAPSHOT_COPY;

// What btScriptedBattleSaveUnits keeps of the five units of the scripted
// battles between them: whether each was listed, the first three's summon
// boosts, each one's statuses and the last two's HP and PP.
typedef struct SNAPSHOT
{
    Uint8           listed[8];
    Sint8           summonBoosts[3][ELEMENT_COUNT];
    SNAPSHOT_COPY   statuses[5]; // One row a unit: 25 status bytes, 28 with the
                                 // struct's padding.
    SNAPSHOT_VITALS vitals[2];   // The HP and PP of the last two units (i = 3
                                 // and 4).
} SNAPSHOT;

STATIC_ASSERT(offsetof(SNAPSHOT, vitals) == 160);
STATIC_ASSERT(sizeof(SNAPSHOT) == 168);

// The packet the two consoles exchange each turn of a link battle: how many
// actions follow, a random check, and the random seed both sides then use.
typedef struct BATTLE_LINK_HEADER
{
    Sint32 count;
    Sint32 check;
    Sint32 seed;
    Uint8  unused[28]; // no code names it
} BATTLE_LINK_HEADER;

// The camera's yaw while a party member acts, and while an enemy does, in
// 1/65536 turns: an eighth of a turn either side of 0.
#define YAW_PARTY_ACTION       (DEGtoANG(45))
#define YAW_ENEMY_ACTION       (-(DEGtoANG(45)))

// The camera's yaw from behind the enemies, which an enemy's staged effect and
// cast take in place of YAW_ENEMY_ACTION.
#define YAW_BEHIND_ENEMIES     (TRIG_TURN * 5 / 16)

// REG_BLDCNT: blend the semi-transparent sprites over every layer, to fade
// them.
#define BLEND_SPRITES_OVER_ALL (BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL)

// Runs a battle effect by its ability's effect word (Ability.battleEffect):
// with EFFECT_BY_ID_RANGE from the second range of kinds
// (btEffectRunByIdRangeStub), otherwise from the handler table.
#define BATTLE_EFFECT_RUN(args, battleEffect)                                  \
    ((battleEffect) & EFFECT_BY_ID_RANGE ? btEffectRunByIdRangeStub(args)      \
                                         : btEffectRunFromTableStub(args))

// The keys that take the player on past a message: A, B, L and R.
#define KEY_ADVANCE             (KEY_A | KEY_B | KEYS_SHOULDERS)

// gmInventoryGetEquippedItemStub's slot for the weapon.
#define EQUIP_WEAPON            1

// A group's sprite word (ACTOR_SPRITE_GROUP) points to a table of four sprites.
#define ACTOR_SPRITE_GROUP_SIZE 4

// Where a battle object's resource keeps its sprite slot, above its sprite:
// (slot << RESOURCE_SLOT_SHIFT) | sprite.
#define RESOURCE_SLOT_SHIFT     12

// An HP change that defeats any unit: the Grim Reaper's call deals it, and the
// debug defeat.
#define DEFEAT_HP_CHANGE        0xc0000000

// What btActionRunBuild returns besides 0, which stages the action.
#define ACTION_REPORTED         -1 // the action failed and its message is shown
#define ACTION_NOTHING_TO_SHOW  -2 // nothing to stage or show

// The bit decoder btBackgroundLoad copies to RAM and runs. It returns the
// source after the last halfword it read.
typedef const Uint8 *(*MODEL_DECODER)(const Uint8 *source, void *destination);

// What btMotionCallBeast saves of the battle object a called beast borrows, for
// btMotionDismissBeast to put back.
typedef struct SAVED_BATTLE_OBJECT
{
    BATTLE_OBJECT object;     // The borrowed object, copied whole.
    Uint32       *buf;        // The beast's pictures: a heap block of its own,
                              // or ActorSpriteSlots when the object borrowed is
                              // another side's.
    Uint8         unitId;     // The unit whose battle object the beast borrows.
    Uint8         single;     // 1 when the caster and its first target are on
                              // opposite sides: the beast takes the caster's
                              // own object.
    Uint8         reactivate; // 1 when the borrowed object had to be made
                              // first.
    Uint16        classId;    // The beast's enemy id (ENEMY_WILD_WOLF and so
                              // on).
} SAVED_BATTLE_OBJECT;

// An ENEMY_DEFINITION as btAIChooseAction reads its abilities: through a
// pointer two bytes past its start.
typedef struct AI_ENEMY_REST
{
    Uint8  unused[44];   // the rest of the definition before its abilities
    Uint16 abilities[8]; // ENEMY_DEFINITION.abilities
} AI_ENEMY_REST;

// btStagingRunFullScreen's mode bit that hides the acting unit too, as the
// summons do.
#define STAGING_HIDE_ACTOR  1
// btStagingRunFullScreen's mode bit for Daedalus's strike at the turn's end:
// the acting unit plays no cast, with no pose, sound or star field.
#define STAGING_NO_CAST     2

// btStagingRunAttack's mode bit for Meld: BATTLE_PLAN.partnerId runs in beside
// the attacker.
#define ATTACK_WITH_PARTNER 32

// How btStagingRunPsynergyCast shows the caster.
typedef enum BATTLE_CAST_KIND
{
    CAST_PSYNERGY = 0, // the star field gathers on the caster
    CAST_DJINNI   = 1, // no glow; the effect plays its prelude
    CAST_ENEMY    = 2  // the element's streaks
} BATTLE_CAST_KIND;

// The scripted battles' snapshot (btScriptedBattleSaveUnits), reached by its
// fixed address: the 168 bytes of EWRAM below the map's cell buffer.
#ifdef MODERN
extern Uint8 ScriptedBattleSnapshot[];
#endif
#define RamScriptedBattleSnapshot                                              \
    FIXED_ADDRESS((SNAPSHOT *), 0x0200ff58, ScriptedBattleSnapshot)

// The five units Karst and Agatio's battle carries over between its parts:
// Felix, Piers and Jenna, and the first two enemies.
extern Uint8        ScriptedBattleUnits[];

// A knocked-back unit's motion by variant, which btMotionApplyKnockback reads,
// as The Broken Seal's.
extern const Sint32 BattleKnockbackAcceleration[]; // acceleration

extern const Sint32 BattleKnockbackSpeedLimit[];   // speed limit

extern const Sint32 BattleKnockbackVelocityY[];    // upward velocity

// distance, in percent of the anchor's x
extern const Sint32 BattleKnockbackDistancePercent[];

// The tilt the battle camera adds while commands are chosen
// (btCameraApplyTransform).
extern const FIXED  BattleCameraCommandMatrix[];

// The script a battle object starts with: none.
extern const Sint32 BattleObjectEmptyScript[];

// The order enemies of a fixed formation take from the centre out: 0, -1, 1,
// -2, 2 and on.
extern const Sint8  BattleFormationCenteredOffsets[];

// Each character's battle sprite for each weapon kind (btUnitGetWeaponSprite).
extern const Uint16 BattleUnitWeaponAnimationsIsaac[];

extern const Uint16 BattleUnitWeaponAnimationsGaret[];

extern const Uint16 BattleUnitWeaponAnimationsIvan[];

extern const Uint16 BattleUnitWeaponAnimationsMia[];

extern const Uint16 BattleUnitWeaponAnimationsJenna[];

extern const Uint16 BattleUnitWeaponAnimationsFelix[];

extern const Uint16 BattleUnitWeaponAnimationsSheba[];

extern const Uint16 BattleUnitWeaponAnimationsPiers[];

// The battle background's colours: BG palettes 6 to 13, filled from
// BATTLE_STATE.palette, darkened or not.
#define BATTLE_BG_PALETTE ((Uint16 *)&BG_PLTT_COLOR(6, 0))

// BG1 during a battle: 256 colours, priority 3, its map in screen block
// BATTLE_BG1_SCREEN_BLOCK.
#define BATTLE_BG1CNT                                                          \
    (BGCNT_PRIORITY(3) | BGCNT_256_COLORS                                      \
     | BGCNT_SCREEN_BASE(BATTLE_BG1_SCREEN_BLOCK))

// BATTLE_ACTION_RECORD.target of a held unit's lost action (COMMAND_NONE, from
// btBuildEnemyActions): as a place code, place 0 of the other side, the party's
// for an enemy and the enemies' for a party member.
#define TARGET_NONE_ENEMY  PLACE_PARTY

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

#endif
