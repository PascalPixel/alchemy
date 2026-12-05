#ifndef ALCHEMY_GAME_H
#define ALCHEMY_GAME_H

// The game's rules and the tables they read: items, summons, abilities, Djinn,
// classes, elements, enemies, the game flags and the shops' rare item stock.

#include "types.h"
#include "edition.h"
#include "battle/battle_sprites.h"
#include "battle/battle_unit.h"
#include "game/item.h"
#include "game/character_ids.h"
#include "game/character.h"
#include "game/game_functions.h"

struct ABILITY_DEFINITION;
struct BATTLE_ELEMENT_STATS;
struct CHARACTER_DEFINITION;
struct CLASS_DEFINITION;
struct DJINN_DEFINITION;
struct ENEMY_DEFINITION;
struct ENEMY_ELEMENT_PRESET;
struct ITEM_DEFINITION;
struct LEVEL_UP_RESULT;
struct SUMMON_DEFINITION;
struct UNIT;

// The 324 items by item id (item_table.c), read through gmItemGetDefinition.
extern const ITEM_DEFINITION    ItemDefinitionTable[];
// The 16 summons (summon_table.c) by summon id, the numbers SummonOrderList
// lists; read through gmSummonDefinitionGetNearStub.
extern const SUMMON_DEFINITION  SummonDefinitionTable[];

// The 519 abilities by ability id (ability_table.c).
extern const ABILITY_DEFINITION AbilityDefinitions[];

// The lighthouses inside which a character's PP is refilled at an aerie
// (gmPartyRestorePpInLighthouse).
typedef enum LIGHTHOUSE_GROUP
{
    LIGHTHOUSE_GROUP_VENUS_MARS,     // Isaac, Garet, Felix and Jenna
    LIGHTHOUSE_GROUP_MERCURY_JUPITER // Ivan, Mia, Sheba and Piers
} LIGHTHOUSE_GROUP;

// Each character's LIGHTHOUSE_GROUP.
extern const Uint8  CharacterLighthouseGroupTable[];
// The experience each character needs for levels 1 to 99, 99 words a character
// (gmUnitGetExperienceForLevel).
extern const Uint32 CharacterLevelExpTable[];

// Isaac, Garet, Ivan, Mia and Jenna, ended by -1: the characters
// gmPartyInitCharacters equips with their definitions' items at a new game.
extern const Sint32 CharacterNewGameIds[6];

// The Djinni sprite of each element, SPRITE_VENUS_DJINNI to
// SPRITE_JUPITER_DJINNI, whose picture mnDjinnShowJoinedMessage shows as the
// portrait.
extern const Sint16 DjinnElementSprites[];

// The elemental power and resistance of one element level, in
// ElementPowerResistByLevel, which gmUnitCalculateBaseElements reads by whole
// level, 0 to 15.
typedef struct ELEMENT_LEVEL_BONUS
{
    Uint16 power;      // base power, before the tenths of a level
    Uint16 resistance; // base resistance, likewise
} ELEMENT_LEVEL_BONUS;

// The power and resistance by element level (element_table.c); nothing writes
// it, though it is not declared const.
#ifdef MODERN
extern const ELEMENT_LEVEL_BONUS ElementPowerResistByLevel[16];
#else
extern ELEMENT_LEVEL_BONUS ElementPowerResistByLevel[16];
#endif
// The class series by a character's strongest and second element, a 4 by 4
// table read as [strongest
// * 4 + second] (gmClassGetSeries).
extern const Sint32           ClassSeriesByElements[];
// The 80 Djinn, 20 of each element in element order (djinn_table.c).
extern const DJINN_DEFINITION DjinnDefinitionTable[];
// gmPartySumDjinnCounts's element for a count of every element's Djinn.
#define DJINN_ALL_ELEMENTS -1
// Pairs of an element difference (power less resistance) and what it adds to
// the multiplier in 256ths (256 = 1x), from 200 (+256) down to -200 (-256);
// gmBattleGetElementMultiplier interpolates and adds 256.
extern const Sint16 ElementPowerResistCurve[5][2];
// The enemies' rows (enemy_table.c), from ENEMY_ID_FIRST to the last Djinni,
// then a closing row named 0xff.
#define ENEMY_DEFINITION_COUNT 165
extern const ENEMY_DEFINITION     EnemyDefinitions[ENEMY_DEFINITION_COUNT];
// The enemies' element presets (element_table.c): attack element, levels and
// base power and resistance.
extern const ENEMY_ELEMENT_PRESET EnemyElementPresetTable[];
// The game flags, 4096 bits in 512 bytes, saved with the game: flag n is bit n
// & 7 of byte GAME_FLAG_BYTE(n).
extern Uint8                      GameFlagBytes[];
// The party's equipment put aside while the Colosso takes it away: a sentinel,
// four 15-slot inventories, the two shortcuts and the party order.
extern Uint16                     InventorySnapshotWork[];

// How many rare items the shops keep a stock of, and the most of each.
enum
{
    RARE_ITEM_STOCK_COUNT = 128,
    RARE_ITEM_STOCK_MAX   = 99
};

// How many of each rare item the shops' Artifacts offer, 0 to
// RARE_ITEM_STOCK_MAX, by stock number (ItemRareItemStockIndex;
// gmRareItemStockAdjust).
extern Uint8        RareItemStock[RARE_ITEM_STOCK_COUNT];
// The 64-byte save stamp, in the first half of the save buffer, that the Battle
// Arena writes into the current file alone.
extern Uint8        BattleArenaSaveStamp[];
// Each item's place in RareItemStock plus one, or 0 for an item the shops keep
// no stock of (gmItemAdjustRareItemStock).
extern const Uint8  ItemRareItemStockIndex[];
// Each party member's sprite, by character; Piers, who has none, keeps his
// character number.
extern const Sint16 CharacterSpriteTable[];
// Each party member's sprite during the prologue (FLAG_CHILDHOOD):
// SPRITE_ISAAC_CHILD, SPRITE_GARET_CHILD, SPRITE_FELIX_CHILD and
// SPRITE_JENNA_CHILD in place of their own.
extern const Sint16 CharacterChildSpriteTable[];
// The summon ids in menu order (gmSummonListLearned).
extern const Uint8  SummonOrderList[16];
// Ends a list of summon ids (gmSummonListLearned); the battle summon list also
// writes it over each summon it has moved to the front.
#define SUMMON_END 32

void                        gmMemoryCopyBytesDirectional(Uint8 *first,
                                                         Uint8 *second,
                                                         Sint32 count,
                                                         Sint32 direction);

const ITEM_DEFINITION      *gmInventoryGetEquippedDefinition(UNIT  *unit,
                                                             Sint32 type);
Sint32                      gmRareItemStockAdjust(Sint32 index, Sint32 delta);
const CHARACTER_DEFINITION *gmCharacterGetDefinition(Sint32 characterId);
LEVEL_UP_RESULT *gmUnitLevelUp(Sint32 unitId, LEVEL_UP_RESULT *gains);

Sint32 gmClassGetSeries(Sint32 primaryElement, Sint32 secondaryElement);
Sint32
gmUnitGetElementLevels(Sint32 unitId, const Uint8 *djinnHeld, Sint32 output[4]);
Sint32 gmEnemyGetAttackElement(UNIT *unit);
UNREAD_RESULT
gmUnitCalculateBaseElements(Sint32 unitId, BATTLE_ELEMENT_STATS *dest);
Sint32            gmClassDetermine(Sint32 character, const Uint8 *djinn);
CLASS_DEFINITION *gmClassGetDefinition(Sint32 classId);

Sint32            gmBattleGetElementMultiplier(Sint32 difference, Sint32 halve);
Uint32            gmBattleRandomPercent(void);
// The element power at which gmBattleCalculateRecovery's healing is neither
// stronger nor weaker: each point above it counts as two points of element
// difference.
#define HEALING_BASE_POWER    100
// The battle's multipliers are 256ths: this one keeps an amount as it is.
#define BATTLE_MULTIPLIER_ONE 256
Sint32 gmBattleGetEffectBaseSuccessRate(Sint32 effectId);
Bool   gmBattleAbilityIsWeakToEffect(const UNIT *target, Sint32 effectId);

const DJINN_DEFINITION *gmDjinnGetDefinition(Uint32 element, Uint32 djinni);

void                    gmInventoryAddAndEquip(Sint32 unitId, Sint32 itemId);

#endif
