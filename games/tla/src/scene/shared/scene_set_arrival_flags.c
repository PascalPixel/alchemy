// scSetArrivalFlags, compiled inside each Jupiter Lighthouse scene that calls
// it and inside Mars Lighthouse towers, at its place in each overlay.
#include "types.h"
#include "flags.h"
#include "field/field.h"
#include "field/script.h"

// Marks the party as inside Jupiter Lighthouse; once Alex has healed the party
// there, also ends the area's random encounters and blocks Retreat.
void scSetArrivalFlags(Sint32 unused)
{
    slGameFlagSet(FLAG_IN_JUPITER_LIGHTHOUSE);
    if (slGameFlagGet(FLAG_JUPITER_LIGHTHOUSE_ALEX_HEALED_THE_PARTY))
    {
        slGameFlagSet(FLAG_NO_ENCOUNTERS_IN_AREA);
        slGameFlagSet(FLAG_RETREAT_BLOCKED);
    }
}
