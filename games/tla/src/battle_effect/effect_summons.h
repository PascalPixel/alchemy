#ifndef ALCHEMY_EFFECT_SUMMONS_H
#define ALCHEMY_EFFECT_SUMMONS_H

// Shared attack and formation code for summons.

#include "battle_effect_internal.h"

// Three summons open alike (Eclipse, Daedalus and Flora): the battle flashes
// away over SUMMON_OPENING_TICKS, and at SUMMON_OPENING_LOAD_TICK their sky and
// their sprites load.
#define SUMMON_OPENING_TICKS       52
#define SUMMON_OPENING_LOAD_TICK   27

// Where the summons centre the projection while their figures fly, lower than
// the battle's BATTLE_PROJECTION_CENTER_Y.
#define SUMMON_PROJECTION_CENTER_Y 240

// Nereid's drops burst up, in btEffectRunNereid and in the unused copy of it:
// every free one of the first NEREID_BURST_DROPS as the columns gather, then
// NEREID_DROPS_A_TICK a tick while they rise.
#define NEREID_BURST_DROPS         256
#define NEREID_DROPS_A_TICK        16
// The sprites that draw Megaera, in her summon and in her formation.
#define MEGAERA_OBJECTS            11

// Shared Nereid / Starfield-fall sheet offsets and counts.
#define NEREID_TICKS               124
#define NEREID_COLUMNS_TICK        32
#define NEREID_COLUMNS_END_TICK    80
#define NEREID_OBJECTS             12
#define NEREID_COLUMNS             3
#define NEREID_DROPS               PARTICLE_POOL_COUNT
#define NEREID_COLUMN_PICTURE      1764
#define NEREID_WAVES_Y             104
#define NEREID_UNREAD_FIRST        24
#define NEREID_UNREAD_COUNT        16

void btIrisWipeScreen(Uint8 side, Uint8 speed, void (*midpoint)(void));
void btIrisRestoreBattle(void);
void btEffectBuildSteepShadeRampWave(Uint8 *table,
                                     Uint32 count,
                                     Uint32 repeats,
                                     Sint32 scale);

void btEffectRunTiamat(BATTLE_EFFECT_PARM *args);
void btEffectRunZagan(BATTLE_EFFECT_PARM *args);

#endif
