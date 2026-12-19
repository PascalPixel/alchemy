// The script of a stone head bursting out of Gaia Rock's walls
// (scStoneHeadBurstOut), which its outside and inside keep a copy of.

#include "fixed_math.h"
#include "field/actor_script.h"
#include "scene/gaia_rock.h"

// The head swells by half and settles back in three steps, three times over,
// then rests 20 ticks: three rounds in all.
Sint32 StoneHeadRiseScript[] = {
    SC_ADD(SW_SCALE_X, toFIXED(1) / 2),
    SC_ADD(SW_SCALE_Y, toFIXED(1) / 2),
    SC_WAIT(2),
    SC_ADD(SW_SCALE_X, -toFIXED(1) / 4),
    SC_ADD(SW_SCALE_Y, -toFIXED(1) / 4),
    SC_WAIT(2),
    SC_ADD(SW_SCALE_X, -toFIXED(1) / 8),
    SC_ADD(SW_SCALE_Y, -toFIXED(1) / 8),
    SC_WAIT(2),
    SC_ADD(SW_SCALE_X, -toFIXED(1) / 8),
    SC_ADD(SW_SCALE_Y, -toFIXED(1) / 8),
    SC_WAIT(4),
    SC_ADD(SW_SCALE_X, toFIXED(1) / 2),
    SC_ADD(SW_SCALE_Y, toFIXED(1) / 2),
    SC_WAIT(2),
    SC_ADD(SW_SCALE_X, -toFIXED(1) / 4),
    SC_ADD(SW_SCALE_Y, -toFIXED(1) / 4),
    SC_WAIT(2),
    SC_ADD(SW_SCALE_X, -toFIXED(1) / 8),
    SC_ADD(SW_SCALE_Y, -toFIXED(1) / 8),
    SC_WAIT(2),
    SC_ADD(SW_SCALE_X, -toFIXED(1) / 8),
    SC_ADD(SW_SCALE_Y, -toFIXED(1) / 8),
    SC_WAIT(4),
    SC_ADD(SW_SCALE_X, toFIXED(1) / 2),
    SC_ADD(SW_SCALE_Y, toFIXED(1) / 2),
    SC_WAIT(2),
    SC_ADD(SW_SCALE_X, -toFIXED(1) / 4),
    SC_ADD(SW_SCALE_Y, -toFIXED(1) / 4),
    SC_WAIT(2),
    SC_ADD(SW_SCALE_X, -toFIXED(1) / 8),
    SC_ADD(SW_SCALE_Y, -toFIXED(1) / 8),
    SC_WAIT(2),
    SC_ADD(SW_SCALE_X, -toFIXED(1) / 8),
    SC_ADD(SW_SCALE_Y, -toFIXED(1) / 8),
    SC_WAIT(4),
    SC_WAIT(20),
    SC_LOOP(3, SC_TOP),
    SC_END,
};
