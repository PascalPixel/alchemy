// The sites of the three Colosso finals matches (Colosseum Final 1, 2 and 3): a
// helper for the race gauge that no scene calls.

#include "scene/colosso_gauge.h"
#include "scene/colosso_setup.h"
#include "system.h"

// Sets the race gauge's hold, which keeps the gauge on the screen.
void scColossoSetGaugeHold(Sint16 hold)
{
    COLOSSO_GAUGE_STATE *gauge = HEAP_SLOT_BLOCK(HEAP_SLOT_COLOSSO_RACE);

    gauge->hold                = hold;
}
