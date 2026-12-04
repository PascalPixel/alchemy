// The projection's focal length and depth range.

#include "sl_local.h"

// Sets ProjectionWork from a vertical field of view (1/65536 turns): the focal
// length, in 16.16 pixels, is 80 (half the screen height) over the tangent of
// half the angle.
void slPerspective(Uint32 fieldOfView, FIXED nearDepth, FIXED farDepth)
{
    Sint32 halfAngle;
    FIXED  sine;
    FIXED  focal;

    halfAngle = (Sint32)fieldOfView / 2;
    sine      = slSin(halfAngle);
    // slDivFX(d, v) is v * toFIXED(1) / d: here (DISPLAY_HEIGHT / 2) * cos /
    // sin
    focal     = slDivFX(sine, slCos(halfAngle) * (DISPLAY_HEIGHT / 2));
    ProjectionWork.near  = nearDepth;
    ProjectionWork.focal = focal;
    ProjectionWork.far   = farDepth;
}

// Sets ProjectionWork's focal length and depth range directly.
void slSetScreenDist(Uint32 focal, Uint32 nearDepth, Uint32 farDepth)
{
    PROJECTION *projection = &ProjectionWork;

    projection->focal      = focal;
    projection->near       = nearDepth;
    projection->far        = farDepth;
}
