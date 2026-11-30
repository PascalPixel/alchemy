#ifndef ALCHEMY_MAIN_ROUTINE_STATE_H
#define ALCHEMY_MAIN_ROUTINE_STATE_H

// The main routine's state: the transition data the main routine reads between engines and the
// state every engine shares, which a save file keeps.

#include "fixed_math.h"
#include "static_assert.h"
#include "types.h"
#include "battle/battle_unit.h"

// A scene's type (SCENE.sceneType, copied to MAIN_ROUTINE_STATE.sceneType).
typedef enum SCENE_TYPE
{
    SCENE_TYPE_OTHER = 1, // every other scene: dungeons, the world map
    // Towns and their rooms, where walking restores no PP, recovers no Djinn and does no poison
    // damage, Retreat is blocked, Avoid does not wear off and FLAG_IN_TOWN is set.
    SCENE_TYPE_TOWN  = 2
} SCENE_TYPE;

// MainRoutineStateWork.hazardMode: what advances the hazard count (fdUpdateWalking).
typedef enum HAZARD_MODE
{
    // The distance the leader walks on METATILE_BEHAVIOR_DESERT_SAND ground.
    HAZARD_COUNT_ON_METATILES = 0,
    // One each tick the field engine runs; no code in the game sets it.
    HAZARD_COUNT_TICKS        = 1
} HAZARD_MODE;

// MainRoutineStateWork.hazardDamage's bit 8: its low byte is a percentage of maximum HP rather than
// HP.
#define HAZARD_DAMAGE_PERCENT 0x100

// MainRoutineStateWork.battleType: how the next battle starts (SET_BATTLE_TYPE); it is set back to
// BATTLE_TYPE_NORMAL as the battle ends.
typedef enum BATTLE_TYPE
{
    BATTLE_TYPE_NORMAL    = 0,
    // A battle the party cannot run from: a Mimic's (field/field_engine_cues.c) and the travelers'
    // fight in Vale (scValePlazaFightTravelers, scene/vale_plaza.c).
    BATTLE_TYPE_NO_ESCAPE = 2,
    // The battles a script starts.
    BATTLE_TYPE_SCRIPTED  = 3,
    BATTLE_TYPE_LINK      = 4, // a link battle (btRun, scene/battle_arena.c)
    // The debug battle menu's mark (btDebugBattleRunMenu), which no code tests by value; it still
    // lets the party run.
    BATTLE_TYPE_DEBUG     = 5
} BATTLE_TYPE;

// The most coins the party carries, and the most shop credit.
#define COIN_MAX       999999

// The most Game Tickets counted in PARTY_HOLDINGS.shopGifts, the last of the Game Ticket's credit
// costs that is used.
#define SHOP_GIFTS_MAX 28

// What the party holds apart from its items: its summons, coins and Djinn, and what Tolbi's shops
// and games keep for it. gmDjinnGetRecoveryTable returns it as the party's DJINN_RECOVERY_TABLE,
// and Lucky Wheels writes the prizes it wins through it.
typedef struct PARTY_HOLDINGS
{
    // The summons the party can call, bit n for summon n: the DJINN_RECOVERY_TABLE's summonMask.
    Uint32 summonMask;
    // 0 to COIN_MAX (gmPartyAdjustCoins).
    Uint32 coins;
    // The party's Djinn recovery list (DJINN_RECOVERY_LIST), read through gmDjinnGetRecoveryTable.
    Uint8  djinnRecovery[260];
    // Spent on a Game Ticket.
    Sint32 shopCredit;
    // Indexes the Game Ticket's credit cost.
    Sint8  shopGifts;
    // The spring game's prize weights, three prizes to each of 4, 8, 16, 32 and 64 on a new game.
    Sint8  prizeWeights[15];
    // Lucky Wheels: 0 to 7 the prize categories won, ended by -1 (-2 once awarded); 8 on the last
    // variant given of each category.
    Sint8  wonPrizes[16];
} PARTY_HOLDINGS;

// The main routine's state: the transition data the main routine reads between engines (the scene
// and entrance it runs next, engineResult, the return point, the after-battle and defeat
// destinations and the restart point), and what every engine shares (the party, coins, Djinn, play
// time and options).
typedef struct MAIN_ROUTINE_STATE
{
    // gmBuildStampGetTime's value when the game was last saved; its low half goes into the file's
    // summary.
    Uint32         buildStamp;
    // Ticks, copied from PlayTimeTicks when saving.
    Uint32         playTime;
    Uint8          unused[4];
    PARTY_HOLDINGS holdings;
    Uint8          unusedAfterPrizes[132];
    // What the main routine runs next: a scene (a SceneId row of ScenesWork), which means the field
    // engine running that scene, or an ENGINE_ value above the table's rows for another engine.
    Sint16         next;
    // The destination's entrance; in ENGINE_BATTLE, the formation to fight.
    Sint16         entrance;
    // The restart point, usually the last Sanctum: read after a defeat with no defeat destination,
    // and by the File Screen.
    Sint16         restartScene;
    // The restart point's entrance.
    Sint16         restartEntrance;
    // The return point: the scene that was running when a battle or minigame started, where
    // gmReturnFromEngine returns unless an after-battle destination is set.
    Sint16         returnScene;
    // The return point's entrance.
    Sint16         returnEntrance;
    // The current scene's area; a new one resets its flags.
    Sint16         area;
    // The after-battle destination, -1 for none: read by gmReturnFromEngine when the party was not
    // defeated, before the return point (a minigame's return reads it too), and cleared as each
    // scene starts.
    Sint16         afterBattleScene;
    // Its entrance; -1 for none.
    Sint16         afterBattleEntrance;
    // The defeat destination, -1 for none: read by gmReturnFromEngine after a defeat, before the
    // restart point.
    Sint16         defeatScene;
    // Its entrance; -1 for none.
    Sint16         defeatEntrance;
    // The battle background chosen for the scene or battle environment.
    Sint16         battleBg;
    Uint8          unusedAfterBg[2];
    // The scene's map (SCENE.mapIndex); the World Map's is MAP_INDEX_WORLD.
    Sint16         mapId;
    // 16.16 fixed-point pixels.
    FIXED          x;
    // 16.16 fixed-point pixels.
    FIXED          y;
    // 16.16 fixed-point pixels.
    FIXED          z;
    // 1/65536 turns.
    Uint32         heading;
    // The leader's layer, kept with its position.
    Uint16         layer;
    // The battle music chosen for the encounter.
    Sint16         battleMusic;
    // The current scene's field music.
    Sint16         sceneMusic;
    // 1 while the leader is climbing, 0 otherwise.
    Uint8          movementMode;
    // The leader: its unit and its actor.
    Sint32         leaderActorId;
    // The party in order.
    Uint8          party[8];
    Uint8          unusedAfterParty[5];
    // The "Window color" setting, 0 to 23.
    Uint8          windowHue;
    // The "Window brightness" setting, 0 to 14.
    Uint8          windowBrightness;
    Uint8          unusedAfterBrightness[3];
    // The voice sound option: 1, as on a new game, plays each speaker's voice sound as their
    // message types (fdSpeakerGetVoice).
    Uint8          speech;
    // 1 on a new game; nothing reads it.
    Uint8          unusedAfterSpeech;
    // 0 to 2; 1 on a new game.
    Uint8          msgSpeed;
    Uint8          unusedAfterMsgSpeed[2];
    // Set on saving at the end of the game, marking the file cleared: its data can be sent. Copied
    // to the file's summary as sendFlag.
    Uint8          sendFlag;
    // The buttons for each field command, as KEY_ masks; read with PerPush except dashKeys, held.

    // Examine; KEY_A.
    Uint16         aKeys;
    Uint16         bKeys;
    // The menu; KEY_SELECT.
    Uint16         selectKeys;
    Uint16         startKeys;
    Uint16         firstShortcutKeys;
    Uint16         secondShortcutKeys;
    Uint16         dashKeys;
    // Music playing when the field left; -1 for none.
    Sint16         returnMusic;
    // The shortcuts' assignments. bits: 15..14 kind (0 Psynergy, 1 an item) | 13..0 which one.
    Uint16         firstShortcut;
    Uint16         secondShortcut;
    // Set to 1 on the world map.
    Uint8          perspectiveMap;
    Uint8          unusedAfterPerspective[5];
    // The option, saved from IdleSleepEnabled.
    Uint8          idleSleepEnabled;
    // An BATTLE_TYPE.
    Uint8          battleType;
    // Hazardous ground (the Lamakan Desert's heat): when hazardSteps reaches hazardLimit the party
    // takes hazardDamage and the count starts again. Pixels walked on hazard metatiles, or ticks,
    // by hazardMode.
    Sint16         hazardLimit;
    // An HAZARD_MODE.
    Sint16         hazardMode;
    // bits: 8 the amount is a percentage of maximum HP | 7..0 the amount
    Sint16         hazardDamage;
    // Reset on entering a new area.
    Sint16         hazardSteps;
    // The Djinni battle pending (DJINNI_BATTLE_SCRIPT_FIRST plus its number, flags in bits 15 to
    // 11), resolved on returning to the field.
    Sint16         pendingDjinni;
    // The last battle's result; -1 for a defeat.
    Sint16         engineResult;
    // The encounter count, reset with a new area.
    Sint32         encounterSteps;
    // Given on returning to the field if the party has room.
    Uint16         pendingItem;
    // The current scene's variant from its row in ScenesWork.
    Sint16         sceneType;
    // Where Retreat goes: the scene and entrance the party came into the area by.
    Sint16         retreatScene;
    Sint16         retreatEntrance;
    // Distance left of Avoid, 16.16 pixels; 0 when off.
    FIXED          avoidDistance;
    // Avoid came from an item (the Sacred Feather).
    Sint8          avoidByItem;
    // Halt: the stopped actor's sprite colour mode, which Halt flickers and puts back when the
    // actor resumes.
    Sint8          haltedColorMode;
    // Halt: the stopped actor; -1 for none.
    Sint16         haltedActor;
    // 1 under Cloak, which prevents battles.
    Sint16         cloaked;
    // Halt: the stopped actor's per-tick update, put back when it resumes.
    Uint32         haltedUpdate;
    Uint8          unusedAfterHalt[80];
    // The Battle Arena's tallies: 4 the total wins and 7 the consecutive wins it reports, 3 cleared
    // on choosing a monster battle; the others not named by the game.
    Uint16         linkTallies[8];
    Uint8          unusedAfterTallies[4];
    // gmBuildStampGetTime's value at a new game.
    Uint32         startStamp;
    Uint8          unusedAfterStartStamp[4];
} MAIN_ROUTINE_STATE;

STATIC_ASSERT(offsetof(MAIN_ROUTINE_STATE, buildStamp) == 0);
STATIC_ASSERT(offsetof(MAIN_ROUTINE_STATE, playTime) == 4);
STATIC_ASSERT(offsetof(MAIN_ROUTINE_STATE, idleSleepEnabled) == 554);
STATIC_ASSERT(offsetof(MAIN_ROUTINE_STATE, holdings.coins) == 16);
STATIC_ASSERT(offsetof(MAIN_ROUTINE_STATE, holdings.shopCredit) == 280);
STATIC_ASSERT(offsetof(MAIN_ROUTINE_STATE, holdings.shopGifts) == 284);
STATIC_ASSERT(sizeof(MAIN_ROUTINE_STATE) == 704);
STATIC_ASSERT(offsetof(MAIN_ROUTINE_STATE, holdings.wonPrizes) == 300);
STATIC_ASSERT(offsetof(MAIN_ROUTINE_STATE, area) == 460);
STATIC_ASSERT(offsetof(MAIN_ROUTINE_STATE, dashKeys) == 540);
STATIC_ASSERT(offsetof(MAIN_ROUTINE_STATE, avoidDistance) == 580);
STATIC_ASSERT(offsetof(MAIN_ROUTINE_STATE, entrance) == 450);
STATIC_ASSERT(offsetof(MAIN_ROUTINE_STATE, battleBg) == 470);
STATIC_ASSERT(offsetof(MAIN_ROUTINE_STATE, x) == 476);
STATIC_ASSERT(offsetof(MAIN_ROUTINE_STATE, movementMode) == 498);
STATIC_ASSERT(offsetof(MAIN_ROUTINE_STATE, leaderActorId) == 500);
STATIC_ASSERT(offsetof(MAIN_ROUTINE_STATE, party) == 504);
STATIC_ASSERT(offsetof(MAIN_ROUTINE_STATE, speech) == 522);
STATIC_ASSERT(offsetof(MAIN_ROUTINE_STATE, msgSpeed) == 524);
STATIC_ASSERT(offsetof(MAIN_ROUTINE_STATE, aKeys) == 528);
STATIC_ASSERT(offsetof(MAIN_ROUTINE_STATE, firstShortcutKeys) == 536);
STATIC_ASSERT(offsetof(MAIN_ROUTINE_STATE, secondShortcutKeys) == 538);
STATIC_ASSERT(offsetof(MAIN_ROUTINE_STATE, firstShortcut) == 544);
STATIC_ASSERT(offsetof(MAIN_ROUTINE_STATE, retreatEntrance) == 578);
STATIC_ASSERT(offsetof(MAIN_ROUTINE_STATE, cloaked) == 588);
STATIC_ASSERT(offsetof(MAIN_ROUTINE_STATE, linkTallies) == 676);
STATIC_ASSERT(offsetof(MAIN_ROUTINE_STATE, startStamp) == 696);

// The game's state (system/ewram.s).
extern MAIN_ROUTINE_STATE MainRoutineStateWork;
// The eight characters' units, which follow it (gmUnitGet).
extern UNIT               CharacterUnits[8];

// Says what kind of battle comes next (a BATTLE_TYPE_), as a script or a battle cue does before
// starting one.
#define SET_BATTLE_TYPE(mode)                                                                      \
    do                                                                                             \
    {                                                                                              \
        MainRoutineStateWork.battleType = (mode);                                                  \
    } while (0)

#endif
