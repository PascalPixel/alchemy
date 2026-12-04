// The script of a piece of rubble or a cloud of dust thrown out as stone breaks
// or a pillar crumbles, which Dehkan Plateau, the Izumo ruins, Magma Rock, the
// Trial Road and Tundaria Tower keep a copy of (scDustScatter).
//
// An includer whose overlay places the script after its pictures defines
// DUST_SCRIPT_SECTION as LATE_DATA first.

#include "field/actor_script.h"
#include "types.h"

#ifndef DUST_SCRIPT_SECTION
#    define DUST_SCRIPT_SECTION
#endif

// It lasts 33 ticks, then stops and is gone.
DUST_SCRIPT_SECTION Uint32 DustScatterScript[] = {
    SC_WAIT(33),
    SC_SET(SW_HOOK, 0),
    SC_POSITION(0, 0, 0),
    SC_WAIT(1),
    SC_RELEASE,
};
