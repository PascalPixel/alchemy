// The 3D transform, its stack and the look-at matrix.

#include "sl_local.h"

// The 3D transform. CurrentMatrix is MATRIX_WORDS Sint32 in 16.16 fixed point
// (1.0 is toFIXED(1)): M00 to M22 a 3x3 rotation, then the translation.

#define MATRIX_DMA       (DMA_COPY_WORDS(MATRIX_WORDS)) // one matrix

// slMatrixBuildLookAt's reciprocals divide toFIXED(1) << RECIPROCAL_SHIFT,
// 2^31, the most a Uint32 holds: the quotient shifted right by RECIPROCAL_SHIFT
// is toFIXED(1) over a whole-number divisor, and doubled it is the 16.16
// reciprocal of a 16.16 divisor.
#define RECIPROCAL_SHIFT 15

typedef Sint32 (*DOT3_FN)(
    Sint32 ax, Sint32 bx, Sint32 ay, Sint32 by, Sint32 az, Sint32 bz);

// Allocates the one-level save area (heap slot HEAP_SLOT_MATRIX_STACK), clears
// MatrixStackDepth and resets CurrentMatrix to the unit matrix.
void slInitMatrix(void)
{
    MatrixStackTop =
        slHeapSlotAllocateEWRAM(HEAP_SLOT_MATRIX_STACK, sizeof(CurrentMatrix));
    MatrixStackDepth = 0;
    slUnitMatrixCurrentInline();
}

// Saves CurrentMatrix into the save area (one level deep; a second save is
// ignored).
void slPushMatrix(void)
{
    if (MatrixStackDepth <= 0)
    {
        slDMAXCopy(CurrentMatrix, MatrixStackTop, MATRIX_DMA, REG_DMA3);
        MatrixStackDepth++;
        MatrixStackTop += sizeof(CurrentMatrix);
    }
}

// Copies CurrentMatrix to `dest`.
void slGetMatrix(MATRIX dest)
{
    slDMAXCopy(CurrentMatrix, dest, MATRIX_DMA, REG_DMA3);
}

// Copies the matrix at `src` into CurrentMatrix.
void slLoadMatrix(const MATRIX src)
{
    slDMAXCopy(src, CurrentMatrix, MATRIX_DMA, REG_DMA3);
}

// Restores CurrentMatrix from the save area, if slPushMatrix saved it.
void slPopMatrix(void)
{
    if (MatrixStackDepth > 0)
    {
        --MatrixStackDepth;
        MatrixStackTop -= sizeof(CurrentMatrix);
        slDMAXCopy(MatrixStackTop, CurrentMatrix, MATRIX_DMA, REG_DMA3);
    }
}

// Resets CurrentMatrix to the unit matrix. Reached through the stub call table.
void slUnitMatrixCurrent(void)
{
    slUnitMatrixCurrentInline();
}

// Rotates CurrentMatrix by angles[0], angles[1] and angles[2] about the X, Y
// and Z axes, in that order, with one combined matrix.
void slMatrixRotate(Sint32 *angles)
{
    FIXED  sinX, cosX, sinY, cosY, sinZ, cosZ;
    MATRIX matrix;

    sinX        = slSin(angles[0]);
    cosX        = slCos(angles[0]);
    sinY        = slSin(angles[1]);
    cosY        = slCos(angles[1]);
    sinZ        = slSin(angles[2]);
    cosZ        = slCos(angles[2]);
    matrix[M00] = slMulFX(cosY, cosZ);
    matrix[M01] = slMulFX(cosY, sinZ);
    matrix[M02] = -sinY;
    matrix[M10] = slMulFX(slMulFX(sinX, sinY), cosZ) - slMulFX(cosX, sinZ);
    matrix[M11] = slMulFX(slMulFX(sinX, sinY), sinZ) + slMulFX(cosX, cosZ);
    matrix[M12] = slMulFX(sinX, cosY);
    matrix[M20] = slMulFX(slMulFX(cosX, sinY), cosZ) + slMulFX(sinX, sinZ);
    matrix[M21] = slMulFX(slMulFX(cosX, sinY), sinZ) - slMulFX(sinX, cosZ);
    matrix[M22] = slMulFX(cosX, cosY);
    matrix[MATRIX_TRANSLATION_X] = 0;
    matrix[MATRIX_TRANSLATION_Y] = 0;
    matrix[MATRIX_TRANSLATION_Z] = 0;
    slMultiMatrix(matrix);
}

// Rotates CurrentMatrix about the X axis by `angle`.
void slRotX(ANGLE angle)
{
    MATRIX matrix;
    FIXED  sine   = slSin(angle);
    FIXED  cosine = slCos(angle);

    slUnitMatrix(matrix);
    matrix[M11] = cosine;
    matrix[M12] = sine;
    matrix[M21] = -sine;
    matrix[M22] = cosine;
    slMultiMatrix(matrix);
}

// Rotates CurrentMatrix about the Y axis by `angle`.
void slRotY(ANGLE angle)
{
    MATRIX matrix;
    FIXED  sine   = slSin(angle);
    FIXED  cosine = slCos(angle);

    slUnitMatrix(matrix);
    matrix[M00] = cosine;
    matrix[M02] = -sine;
    matrix[M20] = sine;
    matrix[M22] = cosine;
    slMultiMatrix(matrix);
}

// Rotates CurrentMatrix about the Z axis by `angle`.
void slRotZ(ANGLE angle)
{
    MATRIX matrix;
    FIXED  sine   = slSin(angle);
    FIXED  cosine = slCos(angle);

    slUnitMatrix(matrix);
    matrix[M00] = cosine;
    matrix[M01] = sine;
    matrix[M10] = -sine;
    matrix[M11] = cosine;
    slMultiMatrix(matrix);
}

// Translates CurrentMatrix by `pos` (x, y, z in 16.16).
void slMatrixTranslateVector(const FIXED *pos)
{
    MATRIX matrix;

    slUnitMatrix(matrix);
    matrix[MATRIX_TRANSLATION_X] = pos[0];
    matrix[MATRIX_TRANSLATION_Y] = pos[1];
    matrix[MATRIX_TRANSLATION_Z] = pos[2];
    slMultiMatrix(matrix);
}

// Scales CurrentMatrix by `scale` (x, y, z factors in 16.16).
void slMatrixScaleVector(const VECTOR scale)
{
    MATRIX matrix;

    slUnitMatrix(matrix);
    matrix[M00] = scale[0];
    matrix[M11] = scale[1];
    matrix[M22] = scale[2];
    slMultiMatrix(matrix);
}

// Rotates CurrentMatrix by `angles` and translates it by `pos` in one matrix.
// Reached through the stub table.
void slMatrixRotateTranslate(Sint32 *angles, POINT pos)
{
    FIXED  sinX, cosX, sinY, cosY, sinZ, cosZ;
    MATRIX matrix;

    sinX        = slSin(angles[0]);
    cosX        = slCos(angles[0]);
    sinY        = slSin(angles[1]);
    cosY        = slCos(angles[1]);
    sinZ        = slSin(angles[2]);
    cosZ        = slCos(angles[2]);
    matrix[M00] = slMulFX(cosY, cosZ);
    matrix[M01] = slMulFX(cosY, sinZ);
    matrix[M02] = -sinY;
    matrix[M10] = slMulFX(slMulFX(sinX, sinY), cosZ) - slMulFX(cosX, sinZ);
    matrix[M11] = slMulFX(slMulFX(sinX, sinY), sinZ) + slMulFX(cosX, cosZ);
    matrix[M12] = slMulFX(sinX, cosY);
    matrix[M20] = slMulFX(slMulFX(cosX, sinY), cosZ) + slMulFX(sinX, sinZ);
    matrix[M21] = slMulFX(slMulFX(cosX, sinY), sinZ) - slMulFX(sinX, cosZ);
    matrix[M22] = slMulFX(cosX, cosY);
    matrix[MATRIX_TRANSLATION_X] = pos[0];
    matrix[MATRIX_TRANSLATION_Y] = pos[1];
    matrix[MATRIX_TRANSLATION_Z] = pos[2];
    slMultiMatrix(matrix);
}

// Rotates by `angles`, scales each rotation row by `scale` and translates by
// `pos`, in one matrix.
void slMatrixRotateTranslateScale(Sint32 *angles, POINT pos, VECTOR scale)
{
    FIXED  sinX, cosX, sinY, cosY, sinZ, cosZ;
    FIXED  axisScale;
    MATRIX matrix;

    sinX        = slSin(angles[0]);
    cosX        = slCos(angles[0]);
    sinY        = slSin(angles[1]);
    cosY        = slCos(angles[1]);
    sinZ        = slSin(angles[2]);
    cosZ        = slCos(angles[2]);
    axisScale   = scale[0];
    matrix[M00] = slMulFX(axisScale, slMulFX(cosY, cosZ));
    matrix[M01] = slMulFX(axisScale, slMulFX(cosY, sinZ));
    matrix[M02] = slMulFX(axisScale, -sinY);
    axisScale   = scale[1];
    matrix[M10] = slMulFX(
        axisScale, slMulFX(slMulFX(sinX, sinY), cosZ) - slMulFX(cosX, sinZ));
    matrix[M11] = slMulFX(
        axisScale, slMulFX(slMulFX(sinX, sinY), sinZ) + slMulFX(cosX, cosZ));
    matrix[M12] = slMulFX(axisScale, slMulFX(sinX, cosY));
    axisScale   = scale[2];
    matrix[M20] = slMulFX(
        axisScale, slMulFX(slMulFX(cosX, sinY), cosZ) + slMulFX(sinX, sinZ));
    matrix[M21] = slMulFX(
        axisScale, slMulFX(slMulFX(cosX, sinY), sinZ) - slMulFX(sinX, cosZ));
    matrix[M22]                  = slMulFX(axisScale, slMulFX(cosX, cosY));
    matrix[MATRIX_TRANSLATION_X] = pos[0];
    matrix[MATRIX_TRANSLATION_Y] = pos[1];
    matrix[MATRIX_TRANSLATION_Z] = pos[2];
    slMultiMatrix(matrix);
}

// Builds in `out` the camera matrix of an eye at `eye` looking at `target`. The
// camera's sideways axis is kept level (no Y component).
void slMatrixBuildLookAt(POINT eye, POINT target, MATRIX out)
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
    slDMAXCopy(RelocatedInnerProduct, code, DMA_COPY_WORDS(7), REG_DMA3);

    // The view axis d, pointing from the target back to the eye, normalized:
    // its length in whole pixels, and toFIXED(1) over it, negated.
    dx = target[0] - eye[0];
    dy = target[1] - eye[1];
    dz = target[2] - eye[2];
    t  = slSquartIWRAM(
        dot(dx >> 8, dx >> 8, dy >> 8, dy >> 8, dz >> 8, dz >> 8));
    scale = slIntegerDivideUnsigned(dividend, t) >> RECIPROCAL_SHIFT;
    scale = -scale;
    dx    = slMulFX(dx, scale);
    dy    = slMulFX(dy, scale);
    dz    = slMulFX(dz, scale);
    uz    = -dx;

    // The sideways axis u = (dz, 0, -dx), normalized, unless d is vertical.
    do
    {
        t     = slMulFX(dy, dy);
        scale = toFIXED(1);
        if (scale - t <= 0)
            break;
        scale = slIntegerDivideUnsigned(dividend, slSquartFX(scale - t)) << 1;
    } while (0);
    ux    = slMulFX(dz, scale);
    uz    = slMulFX(uz, scale);

    // The up axis v, the cross product of d and u, normalized.
    vx    = slMulFX(dy, uz);
    vy    = slMulFX(dz, ux) - slMulFX(dx, uz);
    vz    = -slMulFX(dy, ux);
    scale = slIntegerDivideUnsigned(dividend,
                                    slSquartFX(dot(vx, vx, vy, vy, vz, vz)))
         << 1;
    vx                        = slMulFX(vx, scale);
    vy                        = slMulFX(vy, scale);
    vz                        = slMulFX(vz, scale);

    // The three axes are the matrix columns; the translation is each axis's dot
    // product with the eye, negated.
    ex                        = eye[0];
    ey                        = eye[1];
    ez                        = eye[2];
    out[M00]                  = ux;
    out[M10]                  = uy;
    out[M20]                  = uz;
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
void slLookAtLoad(POINT eye, POINT target)
{
    slMatrixBuildLookAt(eye, target, CurrentMatrix);
}

// Multiplies the camera at `eye` looking at `target` into CurrentMatrix.
void slLookAt(POINT eye, POINT target)
{
    MATRIX work;

    slMatrixBuildLookAt(eye, target, work);
    slMultiMatrix(work);
}

#undef MATRIX_DMA
#undef RECIPROCAL_SHIFT
