#ifndef ALCHEMY_CHARACTER_H
#define ALCHEMY_CHARACTER_H

// The definitions of characters, Djinn and enemies, as The Broken Seal's
// character.h has them; an enemy's lacks the ten bytes The Broken Seal's keeps
// before its items.

#include "types.h"
#include "static_assert.h"
#include "battle/battle_unit.h"
#include "battle/battle_side.h"

// Levels between two points of a growth curve.
#define GROWTH_BAND_LEVELS 20
// Points on a growth curve: levels 0 to 100, GROWTH_BAND_LEVELS apart.
#define GROWTH_POINTS      6

// A character's definition: the growth curves of its stats, its element bonus,
// starting level and starting equipment.
typedef struct CHARACTER_DEFINITION
{
    Uint8  reserved[80]; // Twenty words, 0 in every row.
    // The growth curves: each stat at levels 0, 20, 40, 60, 80 and 100.
    Sint16 hp[GROWTH_POINTS];
    Sint16 pp[GROWTH_POINTS];
    Uint16 attack[GROWTH_POINTS];
    Uint16 defense[GROWTH_POINTS];
    Uint16 agility[GROWTH_POINTS];
    Uint8  luck[GROWTH_POINTS];
    Uint8  elementBonus[4]; // The character's own level in each element before
                            // any Djinn, in tenths of a level (54 is level
                            // 5.4); each Djinni set adds a whole level.
    Uint8  startingLevel;   // The level a new game raises the character to.
    Uint8  paddingBeforeItems;
    Uint16 items[13];       // The starting items, each added and equipped at a
                            // new game; the low nine bits are the item.
    Uint8  paddingAfterItems[2];
} CHARACTER_DEFINITION;

STATIC_ASSERT(sizeof(CHARACTER_DEFINITION) == 180);
STATIC_ASSERT(offsetof(CHARACTER_DEFINITION, hp) == 80);
STATIC_ASSERT(offsetof(CHARACTER_DEFINITION, elementBonus) == 146);
STATIC_ASSERT(offsetof(CHARACTER_DEFINITION, items) == 152);

// An ability a class teaches, and the level it is learned at; The Broken Seal's
// holds the ability in one byte.
typedef struct CLASS_ABILITY
{
    Uint16 ability; // the action taught, 0 for none
    Uint8  level;   // the level it is taught at
    Uint8  padding;
} CLASS_ABILITY;

// CLASS_DEFINITION.series, each named by its first class. The ten The Broken
// Seal has are the series a character's elements choose
// (ClassSeriesByElements); 11 is in no row, 12 holds class 0, "NPC", an enemy's
// (CLASS_NONE), and the five after are The Lost Age's own, which
// gmClassDetermine gives for a character or an item.
typedef enum CLASS_SERIES
{
    CLASS_SERIES_SQUIRE = 1,
    CLASS_SERIES_GUARD,
    CLASS_SERIES_SWORDSMAN,
    CLASS_SERIES_BRUTE,
    CLASS_SERIES_APPRENTICE,
    CLASS_SERIES_WATER_SEER,
    CLASS_SERIES_WIND_SEER,
    CLASS_SERIES_SEER,
    CLASS_SERIES_PILGRIM,
    CLASS_SERIES_HERMIT,
    CLASS_SERIES_NPC = 12,   // Class 0, "NPC", an enemy's (CLASS_NONE).
    CLASS_SERIES_FLAME_USER, // Jenna's, where the others are Guards
    CLASS_SERIES_MARINER,    // Piers's, where the others are Water Seers
    CLASS_SERIES_PIERROT,    // with the Mysterious Card equipped
    CLASS_SERIES_TAMER,      // with the Trainer's Whip equipped
    CLASS_SERIES_DARK_MAGE   // with the Tomegathericon equipped
} CLASS_SERIES;

// The caps on a unit's level and stats (gmUnitCalculate).
#define UNIT_LEVEL_MAX        99
#define UNIT_ENEMY_HP_MAX     16383 // maximum HP, an enemy's
#define UNIT_ENEMY_PP_MAX     9999  // maximum PP, an enemy's
#define UNIT_CHARACTER_HP_MAX 1999  // maximum HP and PP, a character's
#define UNIT_STAT_MAX         999   // Attack, Defense and Agility
#define UNIT_LUCK_MAX         99
#define UNIT_ELEMENT_MAX      200   // elemental power and resistance
#define UNIT_HP_REGEN_MAX     10000
#define UNIT_PP_REGEN_MAX     200

// How many actions a class can teach (CLASS_DEFINITION.abilities).
#define CLASS_ABILITY_SLOTS   16

// How many classes ClassDefinitionTable holds.
#define CLASS_COUNT           244

// A class: its series, the element levels it needs, its stat multipliers and
// the abilities it teaches.
typedef struct CLASS_DEFINITION
{
    long          series;                         // the series gmClassDetermine
                                                  // picks from
    Uint8         required[4];                    // the whole level needed in
                                                  // each element
    Uint8         hp;                             // tenths of the base stat
    Uint8         pp;                             // tenths of the base stat
    Uint8         attack;                         // tenths of the base stat
    Uint8         defense;                        // tenths of the base stat
    Uint8         agility;                        // tenths of the base stat
    Uint8         luck;                           // tenths of the base stat
    Uint8         padding[2];
    CLASS_ABILITY abilities[CLASS_ABILITY_SLOTS]; // the Psynergy the class
                                                  // teaches
    Uint8         weakEffects[4];                 // the ability effects the
                                                  // class is weak to
} CLASS_DEFINITION;

extern const CLASS_DEFINITION ClassDefinitionTable[];
STATIC_ASSERT(sizeof(CLASS_DEFINITION) == 84);
// DJINN_RECOVERY_TABLE's layout (battle_side.h), as the Djinn code reads it.
STATIC_ASSERT(offsetof(DJINN_RECOVERY_TABLE, list) == 8);
STATIC_ASSERT(offsetof(DJINN_RECOVERY_TABLE, list.count) == 296);

// A Djinni: its ability and the stat bonuses it gives while set.
typedef struct DJINN_DEFINITION
{
    Uint16 abilityId;               // The action the Djinni unleashes.
    Uint8  reservedAfterAbility[2]; // 0 in every row.
    // Added to the base stats while the Djinni is set, before the class
    // multiplies them.
    Sint8  hp;
    Sint8  pp;
    Sint8  attack;
    Sint8  defense;
    Sint8  agility;
    Sint8  luck;
    Uint8  reservedAfterStats[2]; // 0 in every row.
} DJINN_DEFINITION;

STATIC_ASSERT(sizeof(DJINN_DEFINITION) == 12);

// ENEMY_DEFINITION.targetStrategy: a single-target attacker favours the target
// with the most HP left, the most maximum HP, or no one. The same column steers
// the action choice: with any strategy but TARGET_STRATEGY_MOST_HP an enemy
// skips Psynergy it lacks the PP for, and with TARGET_STRATEGY_RANDOM any
// Psynergy while sealed.
typedef enum ENEMY_TARGET_STRATEGY
{
    TARGET_STRATEGY_MOST_HP     = 0,
    TARGET_STRATEGY_MOST_MAX_HP = 1,
    TARGET_STRATEGY_RANDOM      = 2
} ENEMY_TARGET_STRATEGY;

// ENEMY_DEFINITION.actionStrategy: how btAIChooseAction picks a place in the
// enemy's eight actions. The first three roll against BattleAIActionWeights;
// the next two remember the place in the unit's AI state.
typedef enum ENEMY_ACTION_STRATEGY
{
    ACTION_STRATEGY_EVEN,           // 32 in 256 each
    ACTION_STRATEGY_FALLING,        // from 53 in 256 down to 11
    ACTION_STRATEGY_FIRST_FAVOURED, // the first 113 in 256, down to 5
    ACTION_STRATEGY_RANDOM_START,   // random place first, then each in turn on
                                    // the enemy's turn
    ACTION_STRATEGY_IN_ORDER,       // each in turn from the remembered place
    ACTION_STRATEGY_NEXT_PICK,      // the next place at each new pick, from 0
    ACTION_STRATEGY_SAME            // the place last picked
} ENEMY_ACTION_STRATEGY;

// An enemy's definition: its level and stats, items, element preset, the
// actions it chooses from and its rewards.
typedef struct ENEMY_DEFINITION
{
    Uint8  name[UNIT_NAME_SIZE]; // Blank in every row; the name comes from the
                                 // messages.
    Uint8  level;
    // The base stats copied into the unit.
    Uint16 hp;
    Uint16 pp;
    Uint16 attack;
    Uint16 defense;
    Uint16 agility;
    Uint8  luck;
    Uint8  actionCount;      // Actions a turn.
    Uint8  hpRegen;          // HP restored at each turn's end.
    Uint8  ppRegen;          // PP restored at each turn's end.
    Uint16 carriedItems[4];  // The items the enemy carries into battle, copied
                             // into its unit's inventory to use (itemActions),
                             // 0 for none; they are not the spoils, which are
                             // spoilsItem below.
    Uint8  carriedCounts[4]; // How many of each of carriedItems it carries.
    Uint8  elementPreset;    // Row of EnemyElementPresetTable.
    Sint8  targetStrategy;   // Whom a single-target attack favours.
    Sint8  actionStrategy;   // How the action is chosen from abilities.
    Uint8  itemActions;      // One bit per place in abilities (ITEM_ACTION):
                             // use an item held instead.
    Uint16 abilities[8];     // The abilities the enemy chooses from.
    Uint8  weakEffects[4];   // The ability effects the enemy is weak to.
    Uint16 coins;            // Coins won.
    Sint16 spoilsItem;       // The spoils: the one item it may leave behind
                             // when defeated (btEnemyRecordDefeat), 0 for none.
    Sint16 spoilsChance;     // The chance of the item, as a power of two: 1 in
                             // 2 to the power n - 1 (1 always, 6 one in 32),
                             // four times as likely with btEnemyRecordDefeat's
                             // djinnBonus; 0 for none.
    Uint16 experience;       // Experience won.
    Uint8  padding[2];
} ENEMY_DEFINITION;

STATIC_ASSERT(sizeof(ENEMY_DEFINITION) == 76);
STATIC_ASSERT(offsetof(ENEMY_DEFINITION, carriedItems) == 30);
STATIC_ASSERT(offsetof(ENEMY_DEFINITION, abilities) == 46);
STATIC_ASSERT(offsetof(ENEMY_DEFINITION, coins) == 66);
STATIC_ASSERT(offsetof(ENEMY_DEFINITION, experience) == 72);
// ENEMY_DEFINITION.itemActions' bit for the place in its abilities.
#define ITEM_ACTION(place) (1 << (place))

// An enemy's element preset in EnemyElementPresetTable: the element it attacks
// with, its level in each element, and its base power and resistance in each.
typedef struct ENEMY_ELEMENT_PRESET
{
    Sint32               attackElement;    // The element it attacks with
                                           // (gmEnemyGetAttackElement).
    Uint8                elementLevels[4]; // Its level in each element;
                                           // gmUnitGetElementLevels returns ten
                                           // times each.
    BATTLE_ELEMENT_STATS stats[4];         // Its base power and resistance in
                                           // each element, as
                                           // gmUnitCalculateBaseElements gives
                                           // them to the unit.
} ENEMY_ELEMENT_PRESET;

// The rows of EnemyElementPresetTable (ENEMY_DEFINITION.elementPreset), each
// named by the first enemy that has it, as The Broken Seal names its own. Rows
// 10, 22, 28 and 35 are spares no enemy has.
typedef enum ENEMY_ELEMENT_PRESET_ID
{
    // The row an out-of-range preset reads as, and every enemy's that names
    // none.
    ELEMENT_PRESET_DEFAULT        = 0,
    ELEMENT_PRESET_BANDIT         = 1,
    ELEMENT_PRESET_AZART          = 2,
    ELEMENT_PRESET_CHESTBEATER    = 3,
    ELEMENT_PRESET_GRISLY         = 4,
    ELEMENT_PRESET_PUNCH_ANT      = 5,
    ELEMENT_PRESET_KING_SCORPION  = 6,
    ELEMENT_PRESET_MAD_PLANT      = 7,
    ELEMENT_PRESET_WOOD_WALKER    = 8,
    ELEMENT_PRESET_DRONE_BEE      = 9,
    ELEMENT_PRESET_MOMONGA        = 11,
    ELEMENT_PRESET_PIXIE          = 12,
    ELEMENT_PRESET_MUMMY          = 13,
    ELEMENT_PRESET_SKELETON       = 14,
    ELEMENT_PRESET_GHOST          = 15,
    ELEMENT_PRESET_LIVING_ARMOR   = 16,
    ELEMENT_PRESET_GARGOYLE       = 17,
    ELEMENT_PRESET_SERPENT        = 18,
    ELEMENT_PRESET_AQUA_HYDRA     = 19,
    ELEMENT_PRESET_AVIMANDER      = 20,
    ELEMENT_PRESET_TORNADO_LIZARD = 21,
    ELEMENT_PRESET_VENUS_DJINNI   = 23,
    ELEMENT_PRESET_CUTTLE         = 24,
    ELEMENT_PRESET_MERCURY_DJINNI = 25,
    ELEMENT_PRESET_STONE_SOLDIER  = 26,
    ELEMENT_PRESET_MARS_DJINNI    = 27,
    ELEMENT_PRESET_JUPITER_DJINNI = 29,
    ELEMENT_PRESET_MINI_GOBLIN    = 30,
    ELEMENT_PRESET_ASSASSIN       = 31,
    ELEMENT_PRESET_WOLFKIN_CUB    = 32,
    ELEMENT_PRESET_MERMAN         = 33,
    ELEMENT_PRESET_GNOME          = 34,
    ELEMENT_PRESET_GNOME_MAGE     = 36,
    ELEMENT_PRESET_NIGHTMARE      = 37,
    ELEMENT_PRESET_MIMIC          = 38,
    ELEMENT_PRESET_AGATIO         = 39,
    ELEMENT_PRESET_KARST          = 40,
    ELEMENT_PRESET_FUSION_DRAGON  = 41,
    ELEMENT_PRESET_SENTINEL       = 42,
    ELEMENT_PRESET_GRYPHON        = 43,
    ELEMENT_PRESET_STAR_MAGICIAN  = 44,
    ELEMENT_PRESET_VALUKAR        = 45,
    ELEMENT_PRESET_DULLAHAN       = 46,
    ELEMENT_PRESET_DOOM_DRAGON    = 47
} ENEMY_ELEMENT_PRESET_ID;

// How many element presets EnemyElementPresetTable holds; an enemy naming one
// past the last reads the first.
#define ENEMY_ELEMENT_PRESET_COUNT 48

STATIC_ASSERT(sizeof(ENEMY_ELEMENT_PRESET) == 24);

// A level up's result: the level reached and the gain in each stat. The caller
// provides it; gmUnitLevelUp fills it, and btAwardSpoils reports each gain that
// is not zero.
typedef struct LEVEL_UP_RESULT
{
    Sint16 level;
    // Set to -1 and read by nothing: the battle finds an ability learned by
    // comparing the unit's Psynergy before and after.
    Uint16 ability;
    Uint16 hp;
    Uint16 pp;
    Uint16 attack;
    Uint16 defense;
    Uint16 agility;
    Uint16 luck;
} LEVEL_UP_RESULT;

#endif
