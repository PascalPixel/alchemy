// Projecting a point through CurrentMatrix onto the screen.

#include "sl_local.h"

// slConvert3Dto2D's depth drops its low PROJECTION_DEPTH_SHIFT bits, and the
// focal length gains the rest of toFIXED(1)'s, so that the focal length over
// the depth comes out in 16.16 within 32 bits.
#define PROJECTION_DEPTH_SHIFT 11

// Transforms `point` by CurrentMatrix and projects it onto the screen into
// `screen`, returning the scale at its depth; a point outside the near and far
// depths keeps its view coordinates and returns 0.
Sint32 slConvert3Dto2D(const void *rawPoint, void *rawScreen)
{
    const FIXED     *point  = rawPoint;
    PROJECTED_POINT *screen = rawScreen;
    PROJECTED_POINT  view;
    PROJECTION      *projection;
    Sint32           depth;
    Sint32           scale;
    Sint32           x;
    Sint32           y;

    slCalcPoint(point, &view.x);
    depth      = -view.z;
    projection = &ProjectionWork;
    if (depth >= projection->near && depth <= projection->far)
    {
        screen->z = FIXEDtoINT(depth);
        if (projection->focal != 0)
        {
            Uint32 shifted = (Uint32)depth >> PROJECTION_DEPTH_SHIFT;

            scale          = slIntegerDivideUnsigned(
                projection->focal * (toFIXED(1) >> PROJECTION_DEPTH_SHIFT),
                shifted);
        }
        else
        {
            scale = toFIXED(33) / 25; // 1.32
        }
        x         = projection->centerX + slMulFX(view.x, scale) / toFIXED(1);
        y         = projection->centerY - slMulFX(view.y, scale) / toFIXED(1);
        screen->x = x;
        screen->y = y;
        return scale;
    }
    *screen = view;
    return 0;
}

#undef PROJECTION_DEPTH_SHIFT
