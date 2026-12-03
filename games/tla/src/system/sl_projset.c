// The projection's focal length and depth range. Part of system.c.

// Sets the projection from a vertical field of view (1/65536 turns): the focal
// length, in 16.16 pixels, is half the screen's height over the tangent of half
// the angle.
void slPerspective(Sint32 fieldOfView, FIXED nearDepth, FIXED farDepth)
{
    Sint32 halfAngle;
    FIXED  sine;
    FIXED  focal;

    halfAngle            = fieldOfView / 2;
    sine                 = slSin(halfAngle);
    focal                = slDivFX(sine, COS(halfAngle) * (DISPLAY_HEIGHT / 2));
    ProjectionWork.near  = nearDepth;
    ProjectionWork.focal = focal;
    ProjectionWork.far   = farDepth;
}

// Sets the projection's focal length and depth range directly.
void slSetScreenDist(Uint32 focal, Uint32 nearDepth, Uint32 farDepth)
{
    PROJECTION *projection = &ProjectionWork;

    projection->focal      = focal;
    projection->near       = nearDepth;
    projection->far        = farDepth;
}

#undef COS
