// What Jupiter Lighthouse's rooms share (and Mars Lighthouse's towers, which
// copy some of their code): the aerie's angels, archers and well lid, the time
// the angels take to rise, and the calls the overlays make.
#ifndef ALCHEMY_JUPITER_LIGHTHOUSE_AERIE_H
#define ALCHEMY_JUPITER_LIGHTHOUSE_AERIE_H

#include "types.h"
#include "system.h"
#include "game/main_routine_state.h"
#include "field/actor.h"
#include "field/metatile_target.h"
#include "field/scene_tables.h"

// The ticks the aerie's scJupiterLighthouseRaiseAngels takes to raise an angel
// and tilt the lid, and then to lift both angels and the lid off the well once
// both are shot.
#define ANGEL_RISE_TICKS 64
#define LID_LIFT_TICKS   256

// The aerie's placed actors that its two scenes (SceneIdJupiterLighthouseAerie
// and SceneIdJupiterLighthouseAerieBeacon) number alike and
// scJupiterLighthousePlaceRaisedActors moves.
enum
{
    // The angels either side of the lid over the well, and the archer statues
    // that shoot them.
    ACTOR_LEFT_ANGEL = ACTOR_FIRST_PLACED + 1,
    ACTOR_RIGHT_ANGEL,
    ACTOR_LEFT_ARCHER,
    ACTOR_RIGHT_ARCHER,
    ACTOR_LID = ACTOR_FIRST_PLACED + 15, // The round stone lid over the well,
                                         // which the angels lift, and a second
                                         // actor wearing its picture at its
                                         // place, drawn zero wide: unseen, it
                                         // holds the party back at the well's
                                         // rim.
    ACTOR_UNSEEN_LID
};

struct EFFECT_OPTIONS;

void slGameFlagSetByte(Sint32 flag, Sint32 value);
// Hangs a vine from high above an actor down to its feet (fdHangingVinePlace,
// through the overlay's own import row).
void slImportHangingVinePlace(Sint32 id, Sint32 force);

#endif
