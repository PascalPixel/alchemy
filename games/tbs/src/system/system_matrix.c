// The 3D transform, its stack, the look-at matrix and the projection. Part of system.c.

// The 3D transform. CurrentMatrix is MATRIX_WORDS Sint32 in 16.16 fixed point (1.0 is toFIXED(1)):
// M00 to M22 a 3x3 rotation, then the translation.

#define MATRIX_DMA             (DMA_COPY_WORDS(MATRIX_WORDS)) // one matrix

// syMatrixBuildLookAt's reciprocals divide toFIXED(1) << RECIPROCAL_SHIFT, 2^31, the most a Uint32
// holds: the quotient shifted right by RECIPROCAL_SHIFT is toFIXED(1) over a whole-number divisor,
// and doubled it is the 16.16 reciprocal of a 16.16 divisor.
#define RECIPROCAL_SHIFT       15

// syConvert3Dto2D's depth drops its low PROJECTION_DEPTH_SHIFT bits, and the focal length gains the
// rest of toFIXED(1)'s, so that the focal length over the depth comes out in 16.16 within 32 bits.
#define PROJECTION_DEPTH_SHIFT 11

typedef Sint32 (*DOT3_FN)(Sint32 ax, Sint32 bx, Sint32 ay, Sint32 by, Sint32 az, Sint32 bz);

// Allocates the one-level save area (heap slot HEAP_SLOT_MATRIX_STACK), clears MatrixStackDepth and
// resets CurrentMatrix to the unit matrix.
void           syInitMatrix(void)
{
    MatrixStackTop   = syHeapSlotAllocateEWRAM(HEAP_SLOT_MATRIX_STACK, sizeof(CurrentMatrix));
    MatrixStackDepth = 0;
    syUnitMatrixCurrentInline();
}

// Saves CurrentMatrix into the save area (one level deep; a second save is ignored).
void syPushMatrix(void)
{
    if (MatrixStackDepth <= 0)
    {
        syDMAXCopy(CurrentMatrix, MatrixStackTop, MATRIX_DMA, REG_DMA3);
        MatrixStackDepth++;
        MatrixStackTop += sizeof(CurrentMatrix);
    }
}

// Copies CurrentMatrix to `dest`.
void syGetMatrix(MATRIX dest)
{
    syDMAXCopy(CurrentMatrix, dest, MATRIX_DMA, REG_DMA3);
}

// Copies the matrix at `src` into CurrentMatrix.
void syLoadMatrix(const MATRIX src)
{
    syDMAXCopy(src, CurrentMatrix, MATRIX_DMA, REG_DMA3);
}

// Restores CurrentMatrix from the save area, if syPushMatrix saved it.
void syPopMatrix(void)
{
    if (MatrixStackDepth > 0)
    {
        --MatrixStackDepth;
        MatrixStackTop -= sizeof(CurrentMatrix);
        syDMAXCopy(MatrixStackTop, CurrentMatrix, MATRIX_DMA, REG_DMA3);
    }
}

// Resets CurrentMatrix to the unit matrix. Reached through the stub call table.
void syUnitMatrixCurrent(void)
{
    syUnitMatrixCurrentInline();
}

// Rotates CurrentMatrix by angles[0], angles[1] and angles[2] about the X, Y and Z axes, in that
// order, with one combined matrix.
void syMatrixRotate(Sint32 *angles)
{
    FIXED  sinX, cosX, sinY, cosY, sinZ, cosZ;
    MATRIX matrix;

    sinX                         = sySin(angles[0]);
    cosX                         = syCos(angles[0]);
    sinY                         = sySin(angles[1]);
    cosY                         = syCos(angles[1]);
    sinZ                         = sySin(angles[2]);
    cosZ                         = syCos(angles[2]);
    matrix[M00]                  = syMulFX(cosY, cosZ);
    matrix[M01]                  = syMulFX(cosY, sinZ);
    matrix[M02]                  = -sinY;
    matrix[M10]                  = syMulFX(syMulFX(sinX, sinY), cosZ) - syMulFX(cosX, sinZ);
    matrix[M11]                  = syMulFX(syMulFX(sinX, sinY), sinZ) + syMulFX(cosX, cosZ);
    matrix[M12]                  = syMulFX(sinX, cosY);
    matrix[M20]                  = syMulFX(syMulFX(cosX, sinY), cosZ) + syMulFX(sinX, sinZ);
    matrix[M21]                  = syMulFX(syMulFX(cosX, sinY), sinZ) - syMulFX(sinX, cosZ);
    matrix[M22]                  = syMulFX(cosX, cosY);
    matrix[MATRIX_TRANSLATION_X] = 0;
    matrix[MATRIX_TRANSLATION_Y] = 0;
    matrix[MATRIX_TRANSLATION_Z] = 0;
    syMultiMatrix(matrix);
}

// Rotates CurrentMatrix about the X axis by `angle`.
void syRotX(ANGLE angle)
{
    MATRIX matrix;
    FIXED  sine   = sySin(angle);
    FIXED  cosine = syCos(angle);

    syUnitMatrix(matrix);
    matrix[M11] = cosine;
    matrix[M12] = sine;
    matrix[M21] = -sine;
    matrix[M22] = cosine;
    syMultiMatrix(matrix);
}

// Rotates CurrentMatrix about the Y axis by `angle`.
void syRotY(ANGLE angle)
{
    MATRIX matrix;
    FIXED  sine   = sySin(angle);
    FIXED  cosine = syCos(angle);

    syUnitMatrix(matrix);
    matrix[M00] = cosine;
    matrix[M02] = -sine;
    matrix[M20] = sine;
    matrix[M22] = cosine;
    syMultiMatrix(matrix);
}

// Rotates CurrentMatrix about the Z axis by `angle`.
void syRotZ(ANGLE angle)
{
    MATRIX matrix;
    FIXED  sine   = sySin(angle);
    FIXED  cosine = syCos(angle);

    syUnitMatrix(matrix);
    matrix[M00] = cosine;
    matrix[M01] = sine;
    matrix[M10] = -sine;
    matrix[M11] = cosine;
    syMultiMatrix(matrix);
}

// Translates CurrentMatrix by `pos` (x, y, z in 16.16).
void syMatrixTranslateVector(const POINT pos)
{
    MATRIX matrix;

    syUnitMatrix(matrix);
    matrix[MATRIX_TRANSLATION_X] = pos[0];
    matrix[MATRIX_TRANSLATION_Y] = pos[1];
    matrix[MATRIX_TRANSLATION_Z] = pos[2];
    syMultiMatrix(matrix);
}

// Scales CurrentMatrix by `scale` (x, y, z factors in 16.16).
void syMatrixScaleVector(const VECTOR scale)
{
    MATRIX matrix;

    syUnitMatrix(matrix);
    matrix[M00] = scale[0];
    matrix[M11] = scale[1];
    matrix[M22] = scale[2];
    syMultiMatrix(matrix);
}

// Rotates CurrentMatrix by `angles` and translates it by `pos` in one matrix. Reached through the
// stub table.
void syMatrixRotateTranslate(Sint32 *angles, POINT pos)
{
    FIXED  sinX, cosX, sinY, cosY, sinZ, cosZ;
    MATRIX matrix;

    sinX                         = sySin(angles[0]);
    cosX                         = syCos(angles[0]);
    sinY                         = sySin(angles[1]);
    cosY                         = syCos(angles[1]);
    sinZ                         = sySin(angles[2]);
    cosZ                         = syCos(angles[2]);
    matrix[M00]                  = syMulFX(cosY, cosZ);
    matrix[M01]                  = syMulFX(cosY, sinZ);
    matrix[M02]                  = -sinY;
    matrix[M10]                  = syMulFX(syMulFX(sinX, sinY), cosZ) - syMulFX(cosX, sinZ);
    matrix[M11]                  = syMulFX(syMulFX(sinX, sinY), sinZ) + syMulFX(cosX, cosZ);
    matrix[M12]                  = syMulFX(sinX, cosY);
    matrix[M20]                  = syMulFX(syMulFX(cosX, sinY), cosZ) + syMulFX(sinX, sinZ);
    matrix[M21]                  = syMulFX(syMulFX(cosX, sinY), sinZ) - syMulFX(sinX, cosZ);
    matrix[M22]                  = syMulFX(cosX, cosY);
    matrix[MATRIX_TRANSLATION_X] = pos[0];
    matrix[MATRIX_TRANSLATION_Y] = pos[1];
    matrix[MATRIX_TRANSLATION_Z] = pos[2];
    syMultiMatrix(matrix);
}

// Rotates by `angles`, scales each rotation row by `scale` and translates by `pos`, in one matrix.
void syMatrixRotateTranslateScale(Sint32 *angles, POINT pos, VECTOR scale)
{
    FIXED  sinX, cosX, sinY, cosY, sinZ, cosZ;
    FIXED  axisScale;
    MATRIX matrix;

    sinX        = sySin(angles[0]);
    cosX        = syCos(angles[0]);
    sinY        = sySin(angles[1]);
    cosY        = syCos(angles[1]);
    sinZ        = sySin(angles[2]);
    cosZ        = syCos(angles[2]);
    axisScale   = scale[0];
    matrix[M00] = syMulFX(axisScale, syMulFX(cosY, cosZ));
    matrix[M01] = syMulFX(axisScale, syMulFX(cosY, sinZ));
    matrix[M02] = syMulFX(axisScale, -sinY);
    axisScale   = scale[1];
    matrix[M10] = syMulFX(axisScale, syMulFX(syMulFX(sinX, sinY), cosZ) - syMulFX(cosX, sinZ));
    matrix[M11] = syMulFX(axisScale, syMulFX(syMulFX(sinX, sinY), sinZ) + syMulFX(cosX, cosZ));
    matrix[M12] = syMulFX(axisScale, syMulFX(sinX, cosY));
    axisScale   = scale[2];
    matrix[M20] = syMulFX(axisScale, syMulFX(syMulFX(cosX, sinY), cosZ) + syMulFX(sinX, sinZ));
    matrix[M21] = syMulFX(axisScale, syMulFX(syMulFX(cosX, sinY), sinZ) - syMulFX(sinX, cosZ));
    matrix[M22] = syMulFX(axisScale, syMulFX(cosX, cosY));
    matrix[MATRIX_TRANSLATION_X] = pos[0];
    matrix[MATRIX_TRANSLATION_Y] = pos[1];
    matrix[MATRIX_TRANSLATION_Z] = pos[2];
    syMultiMatrix(matrix);
}

// Builds in `out` the camera matrix of an eye at `eye` looking at `target`. The camera's sideways
// axis is kept level (no Y component).
void syMatrixBuildLookAt(POINT eye, POINT target, MATRIX out)
{
    Uint32  code[7];
    Sint32  dx, dy, dz;
    FIXED   ux;
    Sint32  uy = 0; // the sideways axis is kept level
    Sint32  ex;
    DOT3_FN dot;
    Sint32  ey;
    FIXED   uz;
    FIXED   vx, vy, vz;
    Sint32  scale;
    Sint32  ez;
    Sint32  t;
    Uint32  dividend = (Uint32)toFIXED(1) << RECIPROCAL_SHIFT;

    // Copy the dot product function to the stack and call it there.
    dot              = (DOT3_FN)code;
    syDMAXCopy(RelocatedInnerProduct, code, DMA_COPY_WORDS(7), REG_DMA3);

    // The view axis d, pointing from the target back to the eye, normalized: its length in whole
    // pixels, and toFIXED(1) over it, negated.
    dx    = target[0] - eye[0];
    dy    = target[1] - eye[1];
    dz    = target[2] - eye[2];
    t     = sySquartIWRAM(dot(dx >> 8, dx >> 8, dy >> 8, dy >> 8, dz >> 8, dz >> 8));
    scale = syIntegerDivideUnsigned(dividend, t) >> RECIPROCAL_SHIFT;
    scale = -scale;
    dx    = syMulFX(dx, scale);
    dy    = syMulFX(dy, scale);
    dz    = syMulFX(dz, scale);
    uz    = -dx;

    // The sideways axis u = (dz, 0, -dx), normalized, unless d is vertical.
    do
    {
        t     = syMulFX(dy, dy);
        scale = toFIXED(1);
        if (scale - t <= 0)
            break;
        scale = syIntegerDivideUnsigned(dividend, sySquartFX(scale - t)) << 1;
    } while (0);
    ux       = syMulFX(dz, scale);
    uz       = syMulFX(uz, scale);

    // The up axis v, the cross product of d and u, normalized.
    vx       = syMulFX(dy, uz);
    vy       = syMulFX(dz, ux) - syMulFX(dx, uz);
    vz       = -syMulFX(dy, ux);
    scale    = syIntegerDivideUnsigned(dividend, sySquartFX(dot(vx, vx, vy, vy, vz, vz))) << 1;
    vx       = syMulFX(vx, scale);
    vy       = syMulFX(vy, scale);
    vz       = syMulFX(vz, scale);

    // The three axes are the matrix columns; the translation is each axis's dot product with the
    // eye, negated.
    ex       = eye[0];
    ey       = eye[1];
    ez       = eye[2];
    out[M00] = ux;
    out[M10] = uy;
    out[M20] = uz;
    out[MATRIX_TRANSLATION_X] = -dot(ex, ux, ez, uz, uy, uy);
    out[M11]                  = vy;
    out[M21]                  = vz;
    out[M01]                  = vx;
    out[MATRIX_TRANSLATION_Y] = -dot(ex, vx, ey, vy, ez, vz);
    out[M02]                  = dx;
    out[M12]                  = dy;
    out[M22]                  = dz;
    out[MATRIX_TRANSLATION_Z] = -dot(ex, dx, ey, dy, ez, dz);
}

// Makes the camera at `eye` looking at `target` the whole of CurrentMatrix.
void syLookAtLoad(POINT eye, POINT target)
{
    syMatrixBuildLookAt(eye, target, CurrentMatrix);
}

// Multiplies the camera at `eye` looking at `target` into CurrentMatrix.
void syLookAt(POINT eye, POINT target)
{
    MATRIX work;

    syMatrixBuildLookAt(eye, target, work);
    syMultiMatrix(work);
}

// Sets ProjectionWork from a vertical field of view (1/65536 turns): the focal length, in 16.16
// pixels, is 80 (half the screen height) over the tangent of half the angle.
void syPerspective(Uint32 fieldOfView, FIXED nearDepth, FIXED farDepth)
{
    Sint32 halfAngle;
    FIXED  sine;
    FIXED  focal;

    halfAngle            = (Sint32)fieldOfView / 2;
    sine                 = sySin(halfAngle);
    // syDivFX(d, v) is v * toFIXED(1) / d: here (DISPLAY_HEIGHT / 2) * cos / sin
    focal                = syDivFX(sine, syCos(halfAngle) * (DISPLAY_HEIGHT / 2));
    ProjectionWork.near  = nearDepth;
    ProjectionWork.focal = focal;
    ProjectionWork.far   = farDepth;
}

// Sets ProjectionWork's focal length and depth range directly.
void sySetScreenDist(Uint32 focal, Uint32 nearDepth, Uint32 farDepth)
{
    PROJECTION *projection = &ProjectionWork;

    projection->focal      = focal;
    projection->near       = nearDepth;
    projection->far        = farDepth;
}

// Reads three word-aligned coordinates from `point`, transforms them by CurrentMatrix and projects
// them to the screen: screen[0] and screen[1] are its pixel position and screen[2] its whole-unit
// depth. Returns the scale the point is drawn at, in 16.16, or 0 when it lies outside the
// projection's depth range and the screen position is not written.
Sint32 syConvert3Dto2D(const POINT point, Sint32 *screen)
{
    PROJECTION *projection;
    Sint32      depth;
    Sint32      scale;
    Sint32      result;

    syCalcPoint(point, screen);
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

            scale          = syIntegerDivideUnsigned(
                projection->focal * (toFIXED(1) >> PROJECTION_DEPTH_SHIFT), shifted);
        }
        else
        {
            scale = toFIXED(33) / 25; // 1.32
        }
        screen[0] = projection->centerX + syMulFX(screen[0], scale) / toFIXED(1);
        screen[1] = projection->centerY - syMulFX(screen[1], scale) / toFIXED(1);
        result    = scale;
    }
    return result;
}

#undef MATRIX_DMA
#undef RECIPROCAL_SHIFT
#undef PROJECTION_DEPTH_SHIFT
