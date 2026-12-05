// Projecting a point through CurrentMatrix onto the screen.

#include "sl_local.h"

// slConvert3Dto2D's depth drops its low PROJECTION_DEPTH_SHIFT bits, and the
// focal length gains the rest of toFIXED(1)'s, so that the focal length over
// the depth comes out in 16.16 within 32 bits.
#define PROJECTION_DEPTH_SHIFT 11

// Reads three word-aligned coordinates from `point`, transforms them by
// CurrentMatrix and projects them to the screen: screen[0] and screen[1] are
// its pixel position and screen[2] its whole-unit depth. Returns the scale the
// point is drawn at, in 16.16, or 0 when it lies outside the projection's depth
// range and the screen position is not written.
Sint32 slConvert3Dto2D(const void *rawPoint, void *rawScreen)
{
    const FIXED *point  = rawPoint;
    Sint32      *screen = rawScreen;
    PROJECTION  *projection;
    Sint32       depth;
    Sint32       scale;
    Sint32       result;

    slCalcPoint(point, screen);
    projection = &ProjectionWork;
    // The camera looks down -z, so a point in front of it has a negative z.
    depth      = -screen[2];
    result     = 0;
    if (depth >= projection->near && depth <= projection->far)
    {
        screen[2] = FIXEDtoINT(depth);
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
        screen[0] =
            projection->centerX + slMulFX(screen[0], scale) / toFIXED(1);
        screen[1] =
            projection->centerY - slMulFX(screen[1], scale) / toFIXED(1);
        result = scale;
    }
    return result;
}

#undef PROJECTION_DEPTH_SHIFT
