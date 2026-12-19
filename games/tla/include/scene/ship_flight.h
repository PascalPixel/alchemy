#ifndef ALCHEMY_SCENE_SHIP_FLIGHT_H
#define ALCHEMY_SCENE_SHIP_FLIGHT_H

// The ship's looks in flight, which the World Map and the staff credits each
// set through their own scActorSetFlightMode.

#include "types.h"

// fdFindCue through the overlay's import row.
Sint32 scSceneCueFindActiveRecord(Sint32 kind, Sint32 target);

// scActorSetFlightMode's mode: the ship plain, flashing as it powers up, or
// glowing in flight.
typedef enum SHIP_FLIGHT_MODE
{
    SHIP_LANDED      = 0,
    SHIP_POWERING_UP = 1,
    SHIP_IN_FLIGHT   = 2
} SHIP_FLIGHT_MODE;

#endif
