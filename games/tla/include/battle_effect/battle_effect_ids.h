#ifndef ALCHEMY_BATTLE_EFFECT_IDS_H
#define ALCHEMY_BATTLE_EFFECT_IDS_H

// The kinds of battle effect, by BATTLE_PLAN.battleEffect's low twelve bits:
// the large effects btEffectRunSummon runs, and the effects the table of
// handlers plays.

// The large effects btEffectRunSummon runs, by kind: the summons, Ramses to
// Iris, and the scenes of Daedalus's second strike, Trident, Cruel Ruin and
// Meteor Blow.
typedef enum SUMMON_EFFECT_ID
{
    SUMMON_EFFECT_NONE,            // runs Meteor's effect
    SUMMON_EFFECT_RAMSES,          // btEffectRunRamses (battle_effect_ramses.c)
    SUMMON_EFFECT_NEREID,          // btEffectRunNereid (battle_effect_nereid.c)
    SUMMON_EFFECT_KIRIN,           // btEffectRunKirin (battle_effect_kirin.c)
    SUMMON_EFFECT_ATALANTA,        // btEffectRunAtalanta
                                   // (battle_effect_atalanta.c)
    SUMMON_EFFECT_CYBELE,          // btEffectRunCybele (battle_effect_cybele.c)
    SUMMON_EFFECT_NEPTUNE,         // btEffectRunNeptune
                                   // (battle_effect_neptune.c)
    SUMMON_EFFECT_TIAMAT,          // btEffectRunTiamat (battle_effect_tiamat.c)
    SUMMON_EFFECT_PROCNE,          // btEffectRunProcne (battle_effect_procne.c)
    SUMMON_EFFECT_JUDGMENT,        // btEffectRunJudgment
                                   // (battle_effect_judgment.c)
    SUMMON_EFFECT_BOREAS,          // btEffectRunBoreas (battle_effect_boreas.c)
    SUMMON_EFFECT_METEOR,          // btEffectRunMeteor
                                   // (battle_effect_starfield_fall.c)
    SUMMON_EFFECT_THOR,            // btEffectRunThor (battle_effect_thor.c)
    SUMMON_EFFECT_ZAGAN,           // btEffectRunZagan
                                   // (battle_effect_djinn_heal.c)
    SUMMON_EFFECT_MEGAERA,         // btEffectRunMegaera
                                   // (battle_effect_thunder_mine.c)
    SUMMON_EFFECT_FLORA,           // btEffectRunFlora (battle_effect_flora.c)
    SUMMON_EFFECT_MOLOCH,          // btEffectRunMoloch (battle_effect_moloch.c)
    SUMMON_EFFECT_ULYSSES,         // btEffectRunUlysses
                                   // (battle_effect_ulysses.c)
    SUMMON_EFFECT_HAURES,          // btEffectRunHaures (battle_effect_haures.c)
    SUMMON_EFFECT_ECLIPSE,         // btEffectRunEclipse
                                   // (battle_effect_canvas.c)
    SUMMON_EFFECT_COATLICUE,       // btEffectRunCoatlicue
                                   // (battle_effect_vengeance.c)
    SUMMON_EFFECT_DAEDALUS,        // btEffectRunDaedalus
                                   // (battle_effect_daedalus.c)
    SUMMON_EFFECT_AZUL,            // btEffectRunAzul (battle_effect_azul.c)
    SUMMON_EFFECT_CATASTROPHE,     // btEffectRunCatastrophe
                                   // (battle_effect_catastrophe.c)
    SUMMON_EFFECT_CHARON,          // btEffectRunCharon (battle_effect_charon.c)
    SUMMON_EFFECT_IRIS,            // btEffectRunIris (battle_effect_moloch.c)
    SUMMON_EFFECT_DAEDALUS_STRIKE, // btEffectRunDaedalusStrike
                                   // (battle_effect_daedalus.c)
    SUMMON_EFFECT_TRIDENT,         // btEffectRunTrident
                                   // (battle_effect_trident.c)
    SUMMON_EFFECT_CRUEL_RUIN,      // btEffectRunCruelRuin
                                   // (battle_effect_cruel_ruin.c)
    SUMMON_EFFECT_METEOR_BLOW      // btEffectRunMeteorBlow
                                   // (battle_effect_meteor_blow.c)
} SUMMON_EFFECT_ID;

// Effect kinds: the kind an ability's AbilityBattleEffects row selects for
// btEffectRunFromTable, by the handler of BattleEffectHandlers that plays it; a
// later kind that shares a handler is named for the ability that uses it, or
// Unused when none does. Kinds without a handler have no name. A row with
// EFFECT_SUMMON holds an SUMMON_EFFECT_ID instead, and one with
// EFFECT_BY_ID_RANGE a number of btEffectRunByIdRange's own.
typedef enum BATTLE_EFFECT_ID
{
    // No effect.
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
    BATTLE_EFFECT_REGENERATE              = 44, // Played by btEffectRunWish.
    BATTLE_EFFECT_REFLECT                 = 45, // Played by btEffectRunWish.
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
    BATTLE_EFFECT_HEARTBREAK              = 69,
    BATTLE_EFFECT_AURA                    = 71,
    BATTLE_EFFECT_FUME                    = 72,
    BATTLE_EFFECT_BEAM                    = 73,
    BATTLE_EFFECT_RAGING_HEAT             = 74,
    BATTLE_EFFECT_COOL                    = 75,
    BATTLE_EFFECT_SABRE_DANCE             = 76,
    BATTLE_EFFECT_BACKSTAB                = 77,
    BATTLE_EFFECT_JUGGLE                  = 78,
    BATTLE_EFFECT_FLAME_CARD              = 79,
    BATTLE_EFFECT_WHIPLASH                = 80,
    BATTLE_EFFECT_POISON_FLOW             = 81,
    BATTLE_EFFECT_FIRE_PUPPET             = 82,
    BATTLE_EFFECT_DIAMOND_DUST            = 83,
    BATTLE_EFFECT_DIAMOND_BERG            = 84,
    BATTLE_EFFECT_PLUME_EDGE              = 85,
    BATTLE_EFFECT_THUNDER_MINE            = 86,
    BATTLE_EFFECT_FROST_CARD              = 87,
    BATTLE_EFFECT_BRAMBLE_CARD            = 88,
    BATTLE_EFFECT_THUNDER_CARD            = 89,
    BATTLE_EFFECT_BAFFLE_CARD             = 90,
    BATTLE_EFFECT_SWORD_CARD              = 91,
    BATTLE_EFFECT_SLEEP_CARD              = 92,
    BATTLE_EFFECT_DEATH_CARD              = 93,
    BATTLE_EFFECT_STONE_JUSTICE           = 100,
    BATTLE_EFFECT_HEAVY_DIVIDE            = 101,
    BATTLE_EFFECT_WYRD_CURSE              = 103,
    BATTLE_EFFECT_ACHERONS_GRIEF          = 104,
    BATTLE_EFFECT_HURRICANE               = 105,
    BATTLE_EFFECT_DREAMTIDE               = 106,
    BATTLE_EFFECT_LETHE_ALBION            = 107,
    BATTLE_EFFECT_RISING_DRAGON           = 108,
    BATTLE_EFFECT_BOOST_HACK              = 109,
    BATTLE_EFFECT_RADIANT_FIRE            = 110,
    BATTLE_EFFECT_FIRE_DANCE              = 111,
    BATTLE_EFFECT_BLAZE_RUSH              = 112,
    BATTLE_EFFECT_SHRED                   = 113,
    BATTLE_EFFECT_PURGATORY               = 114,
    BATTLE_EFFECT_SOUL_SHATTER            = 115,
    BATTLE_EFFECT_AGING_GAS               = 116,
    BATTLE_EFFECT_MAD_ZEPHYR              = 117,
    BATTLE_EFFECT_LUNAR_SLASH             = 118,
    BATTLE_EFFECT_NIRVANA                 = 119,
    BATTLE_EFFECT_LIGHT_SURGE             = 120,
    BATTLE_EFFECT_VOID_BEAM               = 121,
    BATTLE_EFFECT_LEGEND                  = 122,
    BATTLE_EFFECT_LIQUIFIER               = 123,
    BATTLE_EFFECT_MEGIDDO                 = 124,
    BATTLE_EFFECT_ODYSSEY                 = 125,
    BATTLE_EFFECT_VENGEANCE               = 126,
    BATTLE_EFFECT_THORNY_GRAVE            = 127,
    BATTLE_EFFECT_PLANETARY               = 128,
    BATTLE_EFFECT_LIFE_SHEAR              = 129,
    BATTLE_EFFECT_CRUCIBLE_FIRE           = 181, // High Impact, which
                                                 // btStagingPlanHighImpact
                                                 // plans.
    BATTLE_EFFECT_REVERSE_STAR            = 182, // Aurora Field, which
                                                 // btStagingPlanAuroraField
                                                 // plans.
    BATTLE_EFFECT_GRANITE                 = 200,
    // Played by btEffectRunRevive.
    BATTLE_EFFECT_QUARTZ                  = 201,
    BATTLE_EFFECT_VINE                    = 202,
    BATTLE_EFFECT_GROUND                  = 203,
    BATTLE_EFFECT_FIZZ                    = 204, // Played by btEffectRunPly.
    BATTLE_EFFECT_SLEET                   = 205,
    // Played by btEffectRunWish.
    BATTLE_EFFECT_SPRITZ                  = 206,
    BATTLE_EFFECT_HAIL                    = 207,
    BATTLE_EFFECT_TONIC                   = 208,
    BATTLE_EFFECT_DEW                     = 209,
    BATTLE_EFFECT_FORGE                   = 210, // Played by btEffectRunImpact.
                                                 // Played by btEffectRunGuard.
    BATTLE_EFFECT_CORONA                  = 211,
    BATTLE_EFFECT_PSY_CRYSTAL             = 212,
    BATTLE_EFFECT_FLASH                   = 213,
    BATTLE_EFFECT_TORCH                   = 214,
    // Played by btEffectRunWard.
    BATTLE_EFFECT_BREEZE                  = 215,
    BATTLE_EFFECT_ZEPHYR                  = 216,
    BATTLE_EFFECT_KITE                    = 217,
    // Played by btEffectRunBind.
    BATTLE_EFFECT_LUFF                    = 218,
    BATTLE_EFFECT_GUST                    = 219,
    BATTLE_EFFECT_IRON                    = 220,
    BATTLE_EFFECT_STEAM                   = 221,
    BATTLE_EFFECT_SHADE                   = 222,
    BATTLE_EFFECT_KINDLE                  = 223, // Played by btEffectRunImpact.
    BATTLE_EFFECT_COAL                    = 224,
    // Played by btEffectRunCure.
    BATTLE_EFFECT_FLOWER                  = 225,
    BATTLE_EFFECT_SALT                    = 226,
    BATTLE_EFFECT_SPRING                  = 227,
    BATTLE_EFFECT_BREATH                  = 228,
    BATTLE_EFFECT_ETHER                   = 229,
    BATTLE_EFFECT_BALM                    = 230,
    BATTLE_EFFECT_TINDER                  = 231,
    BATTLE_EFFECT_WHORL                   = 232,
    BATTLE_EFFECT_GALE                    = 233,
    BATTLE_EFFECT_WAFT                    = 234,
    BATTLE_EFFECT_CORE                    = 236,
    BATTLE_EFFECT_MUD                     = 237,
    BATTLE_EFFECT_HAZE                    = 238,
    BATTLE_EFFECT_PETRA                   = 239,
    BATTLE_EFFECT_RIME                    = 240,
    BATTLE_EFFECT_LULL                    = 241,
    BATTLE_EFFECT_GASP                    = 242,
    BATTLE_EFFECT_FUGUE                   = 243,
    BATTLE_EFFECT_CRYSTAL                 = 244,
    BATTLE_EFFECT_EDDY                    = 245,
    BATTLE_EFFECT_CANNON                  = 246,
    BATTLE_EFFECT_AROMA                   = 247,
    BATTLE_EFFECT_REFLUX                  = 248,
    BATTLE_EFFECT_DJINN_COUNTER           = 249,
    BATTLE_EFFECT_MOLD                    = 250,
    BATTLE_EFFECT_MELD                    = 251,
    BATTLE_EFFECT_SHINE                   = 252,
    BATTLE_EFFECT_GEODE                   = 253,
    BATTLE_EFFECT_SERAC                   = 254,
    BATTLE_EFFECT_SPARK                   = 255,
    BATTLE_EFFECT_FURY                    = 256,
    BATTLE_EFFECT_CHAR                    = 257,
    BATTLE_EFFECT_VENUS                   = 280,
    BATTLE_EFFECT_MERCURY                 = 281,
    BATTLE_EFFECT_MARS                    = 282,
    BATTLE_EFFECT_JUPITER                 = 283,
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
    // Played by btEffectRunGust.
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
    // Played by btEffectRunPoisonousBite.
    BATTLE_EFFECT_POISON_FANG             = 323,
    BATTLE_EFFECT_ELECTRIC_BITE           = 324,
    BATTLE_EFFECT_POISON_TAIL             = 325,
    BATTLE_EFFECT_ONSLAUGHT               = 326,
    BATTLE_EFFECT_VAMPIRIC_FANG           = 327,
    BATTLE_EFFECT_BACTERIA_RUSH           = 328,
    // Played by btEffectRunFlyingAttack.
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
    BATTLE_EFFECT_COUNTERSTRIKE           = 342, // Played by
                                                 // btEffectRunBearClaw.
                                       // Played by btEffectRunRansack.
    BATTLE_EFFECT_MAD_DASH                = 343,
    BATTLE_EFFECT_SOOTHING_STAR           = 344,
    BATTLE_EFFECT_SPIDER_WEB              = 345,
    // Played by btEffectRunHeartrender.
    BATTLE_EFFECT_HEARTRENDER             = 346,
    BATTLE_EFFECT_MAD_SPATTER             = 347,
    BATTLE_EFFECT_SPASM                   = 348,
    BATTLE_EFFECT_SLEEP_STAR              = 349,
    BATTLE_EFFECT_DECOMPOSE               = 350,
    BATTLE_EFFECT_HAUNTING                = 351,
    BATTLE_EFFECT_WORMS                   = 352, // Played by btEffectRunCure.
    BATTLE_EFFECT_BERSERK                 = 353,
    // Played by btEffectRunCurse.
    BATTLE_EFFECT_LUCID_PROPHECY          = 354,
    BATTLE_EFFECT_SMOKE_BOMB              = 380,
    BATTLE_EFFECT_WING_STROKE             = 381,
    BATTLE_EFFECT_POISON_BEAT             = 382,
    BATTLE_EFFECT_SPINNING_BEAT           = 383,
    BATTLE_EFFECT_OUTER_SPACE             = 384,
    BATTLE_EFFECT_DRAGON_DRIVER           = 385,
    BATTLE_EFFECT_DRAIN_FANG              = 386,
    BATTLE_EFFECT_SEVERE_BLOW             = 387,
    BATTLE_EFFECT_THRASH                  = 388,
    BATTLE_EFFECT_RECOVERY                = 389,
    BATTLE_EFFECT_ECHO_CUT                = 390,
    BATTLE_EFFECT_WATERY_GRAVE            = 391,
    BATTLE_EFFECT_RAGING_FLOOD            = 392,
    BATTLE_EFFECT_HYDRO_SLASH             = 393,
    BATTLE_EFFECT_MIGHTY_PRESS            = 394,
    BATTLE_EFFECT_SLAVER                  = 395,
    BATTLE_EFFECT_COUNTER_RUSH            = 396,
    BATTLE_EFFECT_DJINNFEST               = 397,
    BATTLE_EFFECT_HEAT_KISS               = 398,
    BATTLE_EFFECT_ANGLE_SPIKE             = 399,
    BATTLE_EFFECT_FIRE_BREATH             = 400,
    BATTLE_EFFECT_WATER_BREATH            = 401,
    BATTLE_EFFECT_ICE_BLESSING            = 402,
    BATTLE_EFFECT_DARK_BREATH             = 403,
    BATTLE_EFFECT_ACID_BREATH             = 404,
    BATTLE_EFFECT_STORM_BREATH            = 405,
    BATTLE_EFFECT_EVIL_BLESSING           = 406,
    BATTLE_EFFECT_DEADLY_GAS              = 407,
    BATTLE_EFFECT_SAND_BREATH             = 408,
    BATTLE_EFFECT_DESERT_GASP             = 409,
    BATTLE_EFFECT_BLACK_ICE               = 410,
    BATTLE_EFFECT_TYPHOON_BLOW            = 411,
    BATTLE_EFFECT_TOXIC_BREATH            = 412,
    BATTLE_EFFECT_GRAVEL_BLOW             = 413,
    BATTLE_EFFECT_BLAST_BREATH            = 414,
    BATTLE_EFFECT_DARKSOL_GASP            = 415,
    // Played by btEffectRunFireBreath.
    BATTLE_EFFECT_FLAME_BREATH            = 416,
    BATTLE_EFFECT_MANEATER                = 421,
    BATTLE_EFFECT_UR_FLASH                = 422,
    BATTLE_EFFECT_CRUSHER_GRIP            = 423,
    BATTLE_EFFECT_VANISH_CLAW             = 424,
    BATTLE_EFFECT_TWIN_SHEAR              = 425,
    BATTLE_EFFECT_TRIPLE_CHOMP            = 426,
    BATTLE_EFFECT_DOUBLESTEP              = 427,
    BATTLE_EFFECT_POISON_GEL              = 428,
    // Played by btEffectRunDelude.
    BATTLE_EFFECT_MUCOUS_GEL              = 429,
    BATTLE_EFFECT_RISING_VENOM            = 430,
    BATTLE_EFFECT_SACK                    = 431,
    BATTLE_EFFECT_FIRE_DANCE_PHOENIX      = 432,
    BATTLE_EFFECT_STUN_MUSCLE             = 433,
    BATTLE_EFFECT_ROLLING_FLAME           = 434,
    BATTLE_EFFECT_CAGE                    = 435,
    BATTLE_EFFECT_PHOENIX                 = 436,
    BATTLE_EFFECT_HUMAN_HUNT              = 437,
    BATTLE_EFFECT_UNUSED_HEAVY_BITE       = 438, // No ability uses it.
    BATTLE_EFFECT_UNUSED_FLASH_BITE =
        439,                                     // No ability uses it.
             // ABILITY_POISON_STING, played by btEffectRunPoisonTail.
    BATTLE_EFFECT_POISON_STING_TAIL   = 440,
    BATTLE_EFFECT_KILL_STING          = 441,
    BATTLE_EFFECT_BEAST_NEEDLE        = 442,
    BATTLE_EFFECT_POISON_STING        = 443,
    BATTLE_EFFECT_STUN_STING          = 444,
    BATTLE_EFFECT_DEMON_EYE           = 445,
    BATTLE_EFFECT_EMU                 = 446,
    BATTLE_EFFECT_OCEAN_FIST          = 447,
    BATTLE_EFFECT_CALL_DULLAHAN       = 448,
    BATTLE_EFFECT_GHOST_SOLDIER       = 449,
    BATTLE_EFFECT_RISING_DRAGON_ENEMY = 450,
    BATTLE_EFFECT_TRUE_COLLIDE        = 451,
    BATTLE_EFFECT_STAR_MINE           = 452,
    BATTLE_EFFECT_FORMIC_ACID         = 453,
    BATTLE_EFFECT_CLAW_ATTACK         = 454,
    BATTLE_EFFECT_BEAT_DANCE          = 455,
    // No ability uses it.
    BATTLE_EFFECT_UNUSED_SPARK_BITE   = 456,
    BATTLE_EFFECT_LIVING_ARMOR        = 457,
    BATTLE_EFFECT_HEAT_STUN           = 458,
    BATTLE_EFFECT_EARTH_FORCE         = 459,
    BATTLE_EFFECT_GUARD_AURA          = 460,
    BATTLE_EFFECT_DJINN_BLAST         = 461,
    BATTLE_EFFECT_DJINN_STORM         = 462,
    BATTLE_EFFECT_MINE_BALL           = 463,
    BATTLE_EFFECT_ELEMENT_SWAP        = 464,
    BATTLE_EFFECT_DJINN_STUN          = 465,
    BATTLE_EFFECT_MYSTIC_CALL         = 466,
    BATTLE_EFFECT_CLARION_CRY         = 467,
    BATTLE_EFFECT_PSY_BOOST           = 468,
    BATTLE_EFFECT_STRONG_HIT          = 469,
    BATTLE_EFFECT_CHILL_BREATH        = 470,
    BATTLE_EFFECT_STORM_BREATH_STRONG = 471,
    // One more than the last kind.
    BATTLE_EFFECT_COUNT               = 472
} BATTLE_EFFECT_ID;

#endif
