#ifndef ALCHEMY_BATTLE_EFFECT_IDS_H
#define ALCHEMY_BATTLE_EFFECT_IDS_H

// The kinds of battle effect, by AbilityBattleEffects' low twelve bits: the
// large effects btEffectRunSummon runs, and the effects the table of handlers
// plays.

// The large effects btEffectRunSummon runs, by kind: the twelve summons. A
// summon's row of AbilityBattleEffects has EFFECT_SUMMON plus its kind.
typedef enum SUMMON_EFFECT_ID
{
    SUMMON_EFFECT_NONE,     // no row uses it; runs Meteor's effect too
    SUMMON_EFFECT_RAMSES,   // btEffectRunRamses (battle_effect_ramses.c)
    SUMMON_EFFECT_NEREID,   // btEffectRunNereid (battle_effect_nereid.c)
    SUMMON_EFFECT_KIRIN,    // btEffectRunKirin (battle_effect_kirin.c)
    SUMMON_EFFECT_ATALANTA, // btEffectRunAtalanta (battle_effect_atalanta.c)
    SUMMON_EFFECT_CYBELE,   // btEffectRunCybele (battle_effect_cybele.c)
    SUMMON_EFFECT_NEPTUNE,  // btEffectRunNeptune (battle_effect_neptune.c)
    SUMMON_EFFECT_TIAMAT,   // btEffectRunTiamat (battle_effect_tiamat.c)
    SUMMON_EFFECT_PROCNE,   // btEffectRunProcne (battle_effect_procne.c)
    SUMMON_EFFECT_JUDGMENT, // btEffectRunJudgment (battle_effect_judgment.c)
    SUMMON_EFFECT_BOREAS,   // btEffectRunBoreas (battle_effect_boreas.c)
    SUMMON_EFFECT_METEOR,   // btEffectRunMeteor
                            // (battle_effect_starfield_fall.c)
    SUMMON_EFFECT_THOR      // btEffectRunThor (battle_effect_thor.c)
} SUMMON_EFFECT_ID;

// Effect kinds: the kind an ability's AbilityBattleEffects entry selects, by
// the handler that plays it; a later kind that shares a handler is named for
// the ability that uses it (the Djinn from 200, the monsters' abilities from
// 300), or Unused when none does. Kinds without a handler have no name.
typedef enum BATTLE_EFFECT_ID
{
    // No effect: the dispatcher only clears the variant.
    BATTLE_EFFECT_NONE                    = 0,
    BATTLE_EFFECT_QUAKE                   = 1,
    BATTLE_EFFECT_SPIRE                   = 2,
    BATTLE_EFFECT_GAIA                    = 3,
    BATTLE_EFFECT_GROWTH                  = 4,
    BATTLE_EFFECT_THORN                   = 5,
    BATTLE_EFFECT_FROST                   = 6,
    BATTLE_EFFECT_ICE                     = 7,
    BATTLE_EFFECT_PRISM                   = 8,
    BATTLE_EFFECT_DOUSE                   = 9,
    BATTLE_EFFECT_FROTH                   = 10,
    BATTLE_EFFECT_FLARE                   = 11,
    BATTLE_EFFECT_FIRE                    = 12,
    BATTLE_EFFECT_VOLCANO                 = 13,
    BATTLE_EFFECT_BLAST                   = 14,
    BATTLE_EFFECT_NOVA                    = 15,
    BATTLE_EFFECT_BOLT                    = 16,
    BATTLE_EFFECT_RAY                     = 17,
    BATTLE_EFFECT_PLASMA                  = 18,
    BATTLE_EFFECT_SLASH                   = 19,
    BATTLE_EFFECT_WHIRLWIND               = 20,
    BATTLE_EFFECT_CURE                    = 21,
    BATTLE_EFFECT_PLY                     = 22,
    BATTLE_EFFECT_WISH                    = 23,
    BATTLE_EFFECT_CURE_POISON             = 24,
    BATTLE_EFFECT_REVIVE                  = 25,
    BATTLE_EFFECT_IMPACT                  = 26,
    BATTLE_EFFECT_DULL                    = 27,
    BATTLE_EFFECT_GUARD                   = 28,
    BATTLE_EFFECT_IMPAIR                  = 29,
    BATTLE_EFFECT_WARD                    = 30,
    BATTLE_EFFECT_WEAKEN                  = 31,
    BATTLE_EFFECT_TAINT                   = 32,
    BATTLE_EFFECT_DELUDE                  = 33,
    BATTLE_EFFECT_UNUSED_ORBITING_SPIRALS = 34, // No ability uses it.
                                                // No ability uses it.
    BATTLE_EFFECT_UNUSED_HEARTRENDER      = 35,
    BATTLE_EFFECT_PARALYZE                = 36,
    BATTLE_EFFECT_SLEEP                   = 37,
    BATTLE_EFFECT_BIND                    = 38,
    BATTLE_EFFECT_HAUNT                   = 39,
    BATTLE_EFFECT_CONDEMN                 = 40,
    BATTLE_EFFECT_CURSE                   = 41,
    BATTLE_EFFECT_DRAIN                   = 42,
    BATTLE_EFFECT_BREAK                   = 43,
    BATTLE_EFFECT_REGENERATE              = 44,
    BATTLE_EFFECT_REFLECT                 = 45,
    BATTLE_EFFECT_UNUSED_IMPACT           = 46, // No ability uses it.
                                                // No ability uses it.
    BATTLE_EFFECT_UNUSED_IMPAIR           = 47,
    BATTLE_EFFECT_DRAGON_CLOUD            = 49,
    BATTLE_EFFECT_DEMON_NIGHT             = 50,
    BATTLE_EFFECT_HELM_SPLITTER           = 51,
    BATTLE_EFFECT_QUICK_STRIKE            = 52,
    BATTLE_EFFECT_DEATH_PLUNGE            = 53,
    BATTLE_EFFECT_SHURIKEN                = 54,
    BATTLE_EFFECT_ANNIHILATION            = 55,
    BATTLE_EFFECT_PUNJI                   = 56,
    BATTLE_EFFECT_CUTTING_EDGE            = 57,
    BATTLE_EFFECT_RAGNAROK                = 58,
    BATTLE_EFFECT_HEAT_WAVE               = 59,
    BATTLE_EFFECT_PLANET_DIVER            = 60,
    BATTLE_EFFECT_TITAN_BLADE             = 61,
    BATTLE_EFFECT_SHINING_STAR            = 62,
    BATTLE_EFFECT_BLIZZARD                = 63,
    BATTLE_EFFECT_DEMON_FIRE              = 64,
    BATTLE_EFFECT_VORPAL_SLASH            = 65,
    BATTLE_EFFECT_DROWN                   = 66,
    // No ability uses it.
    BATTLE_EFFECT_UNUSED_TRIANGLE_STRIKE  = 67,
    BATTLE_EFFECT_ASTRAL_BLAST            = 68,
    BATTLE_EFFECT_GRANITE                 = 200,
    BATTLE_EFFECT_QUARTZ                  = 201,
    BATTLE_EFFECT_VINE                    = 202,
    BATTLE_EFFECT_GROUND                  = 203,
    BATTLE_EFFECT_FIZZ                    = 204,
    BATTLE_EFFECT_SLEET                   = 205,
    BATTLE_EFFECT_SPRITZ                  = 206,
    BATTLE_EFFECT_HAIL                    = 207,
    BATTLE_EFFECT_TONIC                   = 208,
    BATTLE_EFFECT_DEW                     = 209,
    BATTLE_EFFECT_FORGE                   = 210,
    BATTLE_EFFECT_CORONA                  = 211,
    BATTLE_EFFECT_PSY_CRYSTAL             = 212,
    BATTLE_EFFECT_FLASH                   = 213,
    BATTLE_EFFECT_TORCH                   = 214,
    BATTLE_EFFECT_BREEZE                  = 215,
    BATTLE_EFFECT_ZEPHYR                  = 216,
    BATTLE_EFFECT_KITE                    = 217,
    BATTLE_EFFECT_LUFF                    = 218,
    BATTLE_EFFECT_GUST                    = 219,
    BATTLE_EFFECT_VENUS                   = 250,
    BATTLE_EFFECT_MERCURY                 = 251,
    BATTLE_EFFECT_MARS                    = 252,
    BATTLE_EFFECT_JUPITER                 = 253,
    BATTLE_EFFECT_SONIC_WAVE              = 300,
    BATTLE_EFFECT_SHRIEK                  = 301,
    BATTLE_EFFECT_BANSHEE_HOWL            = 302,
    BATTLE_EFFECT_CRAZY_VOICE             = 303,
    BATTLE_EFFECT_WAR_CRY                 = 304,
    BATTLE_EFFECT_WICKED_HOWL             = 305,
    BATTLE_EFFECT_WING_BEAT               = 306,
    BATTLE_EFFECT_WING_FLUTTER            = 307,
    BATTLE_EFFECT_RUMBLE                  = 308,
    BATTLE_EFFECT_BONE_CHILLER            = 309,
    BATTLE_EFFECT_RAPID_SMASH             = 310,
    BATTLE_EFFECT_BONE_CHARGE             = 311,
    BATTLE_EFFECT_MYSTIC_FLAME            = 312,
    BATTLE_EFFECT_NUMBING_STING           = 313,
    BATTLE_EFFECT_BRUTE_FORCE             = 314,
    BATTLE_EFFECT_STICKY_GOO              = 315,
    BATTLE_EFFECT_CANNIBAL_FANG           = 316,
    BATTLE_EFFECT_BEAR_CLAW               = 317,
    BATTLE_EFFECT_POISONOUS_BITE          = 318,
    BATTLE_EFFECT_FLYING_ATTACK           = 319,
    BATTLE_EFFECT_UNDEAD_SWORD            = 320,
    BATTLE_EFFECT_RANSACK                 = 321,
    BATTLE_EFFECT_STICKY_POISON           = 322,
    BATTLE_EFFECT_POISON_FANG             = 323,
    BATTLE_EFFECT_ELECTRIC_BITE           = 324,
    BATTLE_EFFECT_POISON_TAIL             = 325,
    BATTLE_EFFECT_ONSLAUGHT               = 326,
    BATTLE_EFFECT_VAMPIRIC_FANG           = 327,
    BATTLE_EFFECT_BACTERIA_RUSH           = 328,
    BATTLE_EFFECT_SWIFT_STRIKE            = 329,
    BATTLE_EFFECT_ROTTEN_BLOOD            = 330,
    BATTLE_EFFECT_DOUBLE_FANG             = 332,
    BATTLE_EFFECT_MORTAL_BLOW             = 333,
    BATTLE_EFFECT_FREEBITE_RUSH           = 334,
    BATTLE_EFFECT_TWIN_BEAKS              = 335,
    BATTLE_EFFECT_RABID_FANG              = 336,
    BATTLE_EFFECT_ACID_BITE               = 337,
    BATTLE_EFFECT_DYNAMITE                = 338,
    BATTLE_EFFECT_HEADBUTT                = 339,
    BATTLE_EFFECT_POISON_INK              = 340,
    BATTLE_EFFECT_COUNTERSTRIKE           = 342,
    BATTLE_EFFECT_MAD_DASH                = 343,
    BATTLE_EFFECT_SOOTHING_STAR           = 344,
    BATTLE_EFFECT_SPIDER_WEB              = 345,
    BATTLE_EFFECT_HEARTRENDER             = 346,
    BATTLE_EFFECT_MAD_SPATTER             = 347,
    BATTLE_EFFECT_SPASM                   = 348,
    BATTLE_EFFECT_SLEEP_STAR              = 349,
    BATTLE_EFFECT_DECOMPOSE               = 350,
    BATTLE_EFFECT_HAUNTING                = 351,
    BATTLE_EFFECT_WORMS                   = 352,
    BATTLE_EFFECT_BERSERK                 = 353,
    BATTLE_EFFECT_LUCID_PROPHECY          = 354,
    BATTLE_EFFECT_SMOKE_BOMB              = 380,
    BATTLE_EFFECT_WING_STROKE             = 381,
    BATTLE_EFFECT_POISON_BEAT             = 382,
    BATTLE_EFFECT_SPINNING_BEAT           = 383,
    BATTLE_EFFECT_OUTER_SPACE             = 384,
    BATTLE_EFFECT_DRAGON_DRIVER           = 385,
    BATTLE_EFFECT_DRAIN_FANG              = 386,
    // No ability uses it; The Lost Age's Severe Blow does.
    BATTLE_EFFECT_UNUSED_SEVERE_BLOW_LEAP = 387,
    BATTLE_EFFECT_THRASH                  = 388,
    BATTLE_EFFECT_RECOVERY                = 389,
    BATTLE_EFFECT_FIRE_BLESSING           = 400,
    BATTLE_EFFECT_WATER_BLESSING          = 401,
    BATTLE_EFFECT_ICE_BLESSING            = 402,
    BATTLE_EFFECT_DARK_BLESSING           = 403,
    BATTLE_EFFECT_ACID_BLESSING           = 404,
    BATTLE_EFFECT_STORM_BLESSING          = 405,
    BATTLE_EFFECT_EVIL_BLESSING           = 406,
    BATTLE_EFFECT_DEADLY_GAS              = 407,
    // One more than the last kind.
    BATTLE_EFFECT_COUNT                   = 408
} BATTLE_EFFECT_ID;
#endif
