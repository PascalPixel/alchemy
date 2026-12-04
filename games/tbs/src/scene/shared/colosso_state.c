// The sites of the three Colosso finals matches (Colosseum Final 1, 2 and 3):
// the state of the shared Colosso code, in the order each scene's memory lays
// it out. The shared files that use it say what each holds: the guide's pointer
// (colosso_guide.c), the lettering (colosso_task.c) and where Isaac stood
// before he was shown on a stage (colosso_guide.c).

#include "fixed_math.h"
#include "macros.h"
#include "scene/colosso_guide.h"
#include "types.h"

Sint16 ColossoPointerStep                     BSS_DATA;
Sint16 ColossoLetteringScaleDuration BSS_DATA ALIGNED(4);
Sint16 ColossoPointerFlip BSS_DATA            ALIGNED(4);
// Isaac's z before he is shown on the stage, 16.16 fixed-point pixels.
FIXED ColossoWarriorStartZ                    BSS_DATA;
Sint16 ColossoPointerEndX                     BSS_DATA;
Sint16 ColossoLetteringParameter BSS_DATA     ALIGNED(4);
Sint16 ColossoLetteringScaleStart BSS_DATA    ALIGNED(4);
Sint16 ColossoLetteringMoveDuration BSS_DATA  ALIGNED(4);
Sint32 ColossoLetteringPosition               BSS_DATA;
Sint16 ColossoPointerBlink                    BSS_DATA;
Sint16 ColossoLetteringScaleTarget BSS_DATA   ALIGNED(4);
Sint16 ColossoLetteringMoveStep BSS_DATA      ALIGNED(4);
Sint16 ColossoPointerY BSS_DATA               ALIGNED(4);
Sint16 ColossoLetteringFadeStep BSS_DATA      ALIGNED(4);
// Isaac's facing before scColossoFadeInWarrior, which scColossoRestoreWarrior
// puts back.
Sint32 ColossoWarriorStartAngle               BSS_DATA;
Sint16 ColossoPointerSteps                    BSS_DATA;
Sint16 ColossoLetteringMode BSS_DATA          ALIGNED(4);
Sint16 ColossoLetteringFadeTarget BSS_DATA    ALIGNED(4);
Sint16 ColossoLetteringFadeStart BSS_DATA     ALIGNED(4);
Sint16 ColossoLetteringTimer BSS_DATA         ALIGNED(4);
Sint16 *ColossoLetteringScript                BSS_DATA;
POINTER_COORDINATE ColossoPointerStartX       BSS_DATA;
Sint16 ColossoLetteringFadeDuration BSS_DATA  ALIGNED(4);
// Unused: six bytes after the fade duration that nothing reads.
Uint8  ColossoUnusedAfterFadeDuration[6] BSS_DATA;
// The blinking pointer's sprite part: the queue link and attributes 0 to 2.
Sint32 ColossoPointerOam[3] BSS_DATA;
POINTER_COORDINATE ColossoPointerStartY    BSS_DATA;
// The lettering's sprite parts, three words each, written every tick.
Uint32                                     ColossoLetteringSprites[12] BSS_DATA;
Sint16 ColossoLetteringMoveStart           BSS_DATA;
Sint16 ColossoPointerX BSS_DATA            ALIGNED(4);
Sint16 ColossoLetteringMoveTarget BSS_DATA ALIGNED(4);
Sint16 ColossoLetteringScaleStep BSS_DATA  ALIGNED(4);
Sint16 ColossoPointerEndY BSS_DATA         ALIGNED(4);
// Isaac's x before he is shown on the stage, 16.16 fixed-point pixels.
FIXED ColossoWarriorStartX                 BSS_DATA;
