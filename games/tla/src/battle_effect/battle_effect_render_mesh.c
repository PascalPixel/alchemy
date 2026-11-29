// C software mesh renderers: filled, textured and wireframe meshes. Part of battle_effect.c.

// Swaps two integers without a temporary.
#define XOR_SWAP(a, b)                                                                             \
    {                                                                                              \
        (a) ^= (b);                                                                                \
        (b) ^= (a);                                                                                \
        (a) ^= (b);                                                                                \
    }

// A triangle of the model: where its three corners start in the vertex buffer (in words) and its
// colour.
typedef struct SOLID_FACE
{
    Sint32 corner[3];
    Uint8  unread[12]; // the renderer skips them
    Uint8  color;
    Uint8  padding[3];
} SOLID_FACE;

// Fills one scanline of the canvas (8x8 tiles, 16 to a row) from xa to xb, keeping the brighter of
// each pixel's colour and color.
#define FILL_SPAN(row, xa, xb)                                                                     \
    {                                                                                              \
        Sint32 left  = FIXEDtoINT(xa);                                                             \
        Sint32 right = FIXEDtoINT(xb);                                                             \
        Sint32 rowOffset;                                                                          \
        Sint32 x;                                                                                  \
        if (left > right)                                                                          \
            XOR_SWAP(left, right);                                                                 \
        rowOffset = CANVAS_ROW_OFFSET(row);                                                        \
        for (x = left; x != right; x++)                                                            \
        {                                                                                          \
            Sint32 pixel = ((x >> 3) << 6) + (x & 7) + rowOffset;                                  \
            if (canvas[pixel] < color)                                                             \
                canvas[pixel] = color;                                                             \
        }                                                                                          \
    }

// Unused: nothing calls it. A solid renderer, the filled twin of btRenderDrawMeshWireframe.
// Transforms the vertexCount points in the sheet block by the current matrix, then fills every face
// of the effect state's list that faces the camera into the canvas, centred at (64, 64), keeping
// the brighter colour where faces overlap. Each triangle is sorted by y and filled in two halves,
// top to middle and middle to bottom, along 16.16 edge slopes.
UNUSED void btRenderFillMesh(Sint32 vertexCount, Sint32 faceCount)
{
    Uint8      *canvas   = RamHeapSlots->battleCanvas;
    Sint32     *vertices = RamHeapSlots->battleSheet;
    SOLID_FACE *faces    = (SOLID_FACE *)RamHeapSlots->battleEffect;
    Sint32      i;
    Sint32     *ax, *bx, *cx, *cy, *ay, *by;
    Sint32      facing;
    Sint32      (*mul)(Sint32, Sint32);
    FIXED       slopeA, slopeB;
    Sint32      top, middle, bottom;
    Uint8       color;
    FIXED       edgeA, edgeB;
    Sint32      row;

    // From here on, the count of words: three to a point.
    vertexCount *= 3;
    for (i = 0; i != vertexCount; i += 3)
        syCalcPoint(&vertices[i], &vertices[i]);

    for (i = 0; i != faceCount; i++)
    {
        // The three corners of each face are copied after the vertices.
        ax  = (Sint32 *)(vertexCount * 4 + (Sint32)vertices);
        bx  = ax + 3;
        cx  = ax + 6;
        cy  = ax + 7;
        ay  = ax + 1;
        by  = ax + 4;
        mul = syMulFX;
        syDMAXCopy(&vertices[faces[i].corner[0]], ax, DMA_COPY_WORDS(3), REG_DMA3);
        syDMAXCopy(&vertices[faces[i].corner[1]], bx, DMA_COPY_WORDS(3), REG_DMA3);
        syDMAXCopy(&vertices[faces[i].corner[2]], cx, DMA_COPY_WORDS(3), REG_DMA3);

        // The z of the edges' cross product: negative for a face turned away.
        facing = mul(*bx - *ax, *cy - *ay) - mul(*cx - *ax, *by - *ay);
        if (facing >= 0)
        {
            color  = faces[i].color;
            *ax   += toFIXED(64);
            *ay   += toFIXED(64);
            *bx   += toFIXED(64);
            *by   += toFIXED(64);
            *cx   += toFIXED(64);
            *cy   += toFIXED(64);

            if (*ay > *by)
            {
                XOR_SWAP(*ax, *bx);
                *ay   ^= *by;
                bx[1]  = *by ^ *ay;
                *ay   ^= bx[1];
            }
            if (*by > *cy)
            {
                XOR_SWAP(*bx, *cx);
                bx[1]  = *by ^ *cy;
                cx[1]  = *cy ^ bx[1];
                *by   ^= cx[1];
                if (*ay > *by)
                {
                    XOR_SWAP(*ax, *bx);
                    *ay   ^= *by;
                    bx[1]  = *by ^ *ay;
                    *ay   ^= bx[1];
                }
            }

            top    = FIXEDtoINT(ax[1]);
            middle = FIXEDtoINT(ax[4]);
            bottom = FIXED_INTEGER_PART(ax[7]);
            if (top != middle)
                slopeA = syDivFX(ax[4] - ax[1], ax[3] - ax[0]);
            if (top != bottom)
                slopeB = syDivFX(ax[7] - ax[1], ax[6] - ax[0]);

            // The upper half, between the short edge and the long one.
            edgeB = ax[0];
            edgeA = ax[0];
            for (row = top; row != middle; row++)
            {
                FILL_SPAN(row, edgeA, edgeB);
                edgeA += slopeA;
                edgeB += slopeB;
            }

            // The lower half, from the middle corner.
            if (middle != bottom)
                slopeA = syDivFX(ax[7] - ax[4], ax[6] - ax[3]);
            edgeA = ax[3];
            for (row = middle; row != bottom; row++)
            {
                FILL_SPAN(row, edgeA, edgeB);
                edgeA += slopeA;
                edgeB += slopeB;
            }
        }
    }
}

// One mesh face: its three corners as word offsets into the vertex buffer (vertex index * 3),
// padded to an effect step's 28 bytes.
typedef struct MESH_POLYGON
{
    Sint32 vertex[3];
    Sint32 padding[4];
} MESH_POLYGON;

// The size of v.
#define DIFF_ABS(v) ((v) >= 0 ? (v) : -(v))

// One textured scanline at canvas row y, from xA to xB, keeping the brighter of the canvas and
// texture colour.
#define DRAW_SPAN(y)                                                                               \
    {                                                                                              \
        Uint8 *row = state->sheet;                                                                 \
        Sint32 left, right, u, v;                                                                  \
        Sint32 rowOffset;                                                                          \
        Sint32 x;                                                                                  \
        row   += ((FIXEDtoINT(vA)) << textureShift) + (FIXEDtoINT(uA));                            \
        left   = FIXEDtoINT(xA);                                                                   \
        right  = FIXEDtoINT(xB);                                                                   \
        u      = 0;                                                                                \
        v      = 0;                                                                                \
        if (left > right)                                                                          \
            XOR_SWAP(left, right);                                                                 \
        rowOffset = CANVAS_ROW_OFFSET(y);                                                          \
        for (x = left; x != right; x++)                                                            \
        {                                                                                          \
            Sint32 texel = (FIXEDtoINT(u)) + ((FIXEDtoINT(v)) << textureShift);                    \
            Sint32 at    = ((x >> 3) << 6) + (x & 7) + rowOffset;                                  \
            if (canvas[at] < row[texel])                                                           \
                canvas[at] = row[texel];                                                           \
            u += dudx;                                                                             \
            v += dvdx;                                                                             \
        }                                                                                          \
    }

// The texture steps along a scanline, from the middle corner's row.
#define STEP_RIGHTWARD()                                                                           \
    {                                                                                              \
        width = DIFF_ABS(ax[3] - ax[0] - syMulFX(dxB, ax[4] - ax[1]));                             \
        dudx  = syDivFX(width, uv[1][0] - uv[0][0] - syMulFX(duB, ax[4] - ax[1]));                 \
        dvdx  = syDivFX(width, uv[1][1] - uv[0][1] - syMulFX(dvB, ax[4] - ax[1]));                 \
        XOR_SWAP(duA, duB);                                                                        \
        XOR_SWAP(dvA, dvB);                                                                        \
    }
#define STEP_LEFTWARD()                                                                            \
    {                                                                                              \
        width = DIFF_ABS(syMulFX(dxB, ax[4] - ax[1]) - (ax[3] - ax[0]));                           \
        dudx  = syDivFX(width, syMulFX(duB, ax[4] - ax[1]) - (uv[1][0] - uv[0][0]));               \
        dvdx  = syDivFX(width, syMulFX(dvB, ax[4] - ax[1]) - (uv[1][1] - uv[0][1]));               \
    }

// Unused: nothing calls it. Transforms vertexCount vertices (16.16 x, y, z in the heap's vertex
// buffer) in place, then draws each front-facing face of the mesh at the start of the effect state
// as an affine-textured triangle: uvs gives each face's three texture corners (16.16), the texture
// is the effect sprite sheet, textureShift its row length as a power of two. Coordinates are offset
// by 64 pixels into the canvas.
UNUSED void btRenderDrawTexturedMesh(Sint32 vertexCount,
                                     Sint32 faceCount,
                                     Sint32 (*uvs)[3][2],
                                     Sint32 textureShift)
{
    Sint32               i;
    Sint32              *vertices;
    Uint8               *canvas;
    MESH_POLYGON        *faces;
    Sint32              *ax, *bx, *cx, *cy, *ay, *by;
    Sint32               uv[3][2];
    Sint32               width;
    FIXED                dxA, dxB, duA, dvA, duB, dvB;
    FIXED                xA, xB, uA, vA, uB, vB;
    Sint32               top, middle, bottom;
    Sint32               dudx, dvdx;
    BATTLE_EFFECT_STATE *state;
    Uint32               y;

    vertices     = RamHeapSlots->battleSheet;
    faces        = (MESH_POLYGON *)RamHeapSlots->battleEffect;
    canvas       = RamHeapSlots->battleCanvas;
    vertexCount *= 3;
    for (i = 0; i != vertexCount; i += 3)
        syCalcPoint(&vertices[i], &vertices[i]);

    for (i = 0; i != faceCount; i++)
    {
        // The three corners of each face are copied after the vertices.
        ax = (Sint32 *)(vertexCount * 4 + (Sint32)vertices);
        bx = &vertices[vertexCount + 3];
        cx = &vertices[vertexCount + 6];
        cy = &vertices[vertexCount + 7];
        ay = &vertices[vertexCount + 1];
        by = &vertices[vertexCount + 4];
        syDMAXCopy(&vertices[faces[i].vertex[0]], ax, DMA_COPY_WORDS(3), REG_DMA3);
        syDMAXCopy(&vertices[faces[i].vertex[1]], bx, DMA_COPY_WORDS(3), REG_DMA3);
        syDMAXCopy(&vertices[faces[i].vertex[2]], cx, DMA_COPY_WORDS(3), REG_DMA3);

        // Back faces are skipped.
        if (syMulFX(*bx - *ax, *cy - *ay) - syMulFX(*cx - *ax, *by - *ay) >= 0)
        {
            state = RamHeapSlots->battleEffect;
            syDMAXCopy(uvs[i], uv, DMA_COPY_WORDS(6), REG_DMA3);
            *ax += toFIXED(64);
            *ay += toFIXED(64);
            *bx += toFIXED(64);
            *by += toFIXED(64);
            *cx += toFIXED(64);
            *cy += toFIXED(64);

            // Sort the corners from top to bottom. bx[1] is *by and cx[1] is *cy.
            if (*ay > *by)
            {
                XOR_SWAP(*ax, *bx);
                *ay   ^= *by;
                bx[1]  = *by ^ *ay;
                *ay   ^= bx[1];
                XOR_SWAP(uv[0][0], uv[1][0]);
                XOR_SWAP(uv[0][1], uv[1][1]);
            }
            if (*by > *cy)
            {
                XOR_SWAP(*bx, *cx);
                bx[1]  = *by ^ *cy;
                cx[1]  = *cy ^ bx[1];
                *by   ^= cx[1];
                XOR_SWAP(uv[1][0], uv[2][0]);
                XOR_SWAP(uv[1][1], uv[2][1]);
                if (*ay > *by)
                {
                    XOR_SWAP(*ax, *bx);
                    *ay   ^= *by;
                    bx[1]  = *by ^ *ay;
                    *ay   ^= bx[1];
                    XOR_SWAP(uv[0][0], uv[1][0]);
                    XOR_SWAP(uv[0][1], uv[1][1]);
                }
            }

            top    = FIXEDtoINT(ax[1]);
            middle = FIXEDtoINT(ax[4]);
            bottom = FIXEDtoINT(ax[7]);
            if (top != middle)
            {
                Sint32 height = ax[4] - ax[1];

                dxA           = syDivFX(height, ax[3] - ax[0]);
                duA           = syDivFX(height, uv[1][0] - uv[0][0]);
                dvA           = syDivFX(height, uv[1][1] - uv[0][1]);
            }
            if (top != bottom)
            {
                Sint32 height = ax[7] - ax[1];

                dxB           = syDivFX(height, ax[6] - ax[0]);
                duB           = syDivFX(height, uv[2][0] - uv[0][0]);
                dvB           = syDivFX(height, uv[2][1] - uv[0][1]);
            }
            xB = xA = ax[0];
            uA = uB = uv[0][0];
            vA = vB = uv[0][1];

            if (ax[3] >= ax[6])
            {
                STEP_RIGHTWARD();
            }
            else
            {
                STEP_LEFTWARD();
            }

            // The upper half.
            for (y = top; y != middle; y++)
            {
                DRAW_SPAN(y);
                xA += dxA;
                xB += dxB;
                uA += duA;
                vA += dvA;
                uB += duB;
                vB += dvB;
            }

            // The lower half: edge A now runs from the middle corner to the bottom.
            if (middle != bottom)
            {
                Sint32 height = ax[7] - ax[4];

                dxA           = syDivFX(height, ax[6] - ax[3]);
                if (ax[3] >= ax[6])
                {
                    duB = duA;
                    dvB = dvA;
                    uB  = uA;
                    vB  = vA;
                }
                duA = syDivFX(height, uv[2][0] - uv[1][0]);
                dvA = syDivFX(height, uv[2][1] - uv[1][1]);
                xA  = ax[3];
                uA  = uv[1][0];
                vA  = uv[1][1];
                if (ax[0] <= xA)
                {
                    STEP_RIGHTWARD();
                    uA = uB;
                    vA = vB;
                }
                else
                {
                    STEP_LEFTWARD();
                }
                for (y = middle; y != bottom; y++)
                {
                    DRAW_SPAN(y);
                    xA += dxA;
                    xB += dxB;
                    uA += duA;
                    vA += dvA;
                    // LEFTOVER(template): edge B's steps, as btRenderFillMesh's
                    // * lower half steps both its edges and this routine's upper
                    // * half steps all six values, idle here; as the loop without
                    // * them.
                    uB += duB;
                    vB += dvB;
                }
            }
        }
    }
}

// A triangle of the wireframe model: where its three corners start in the vertex buffer (in words)
// and the colour its edges are drawn in.
typedef struct WIRE_FACE
{
    Sint32 corner[3];
    Uint8  unread[12]; // the renderer skips them
    Uint8  color;
    Uint8  padding[3];
} WIRE_FACE;

// Unused: nothing calls it. A wireframe renderer. Transforms the vertexCount points in the sheet
// block by the current matrix, then draws the three edges of every face of the effect state's list
// that faces the camera (its corners run counter-clockwise on screen) as clipped lines into the
// canvas, centred at (64, 64).
UNUSED void btRenderDrawMeshWireframe(Sint32 vertexCount, Sint32 faceCount)
{
    Sint32    *vertices = RamHeapSlots->battleSheet;
    WIRE_FACE *faces    = (WIRE_FACE *)RamHeapSlots->battleEffect;
    Sint32     i;
    Sint32     facing;
    Sint32     color;

    vertexCount *= 3;
    for (i = 0; i != vertexCount; i += 3)
        syCalcPoint(&vertices[i], &vertices[i]);

    // The three corners of each face are copied after the vertices.
    for (i = 0; i != faceCount; i++)
    {
        Sint32 *x0 = (Sint32 *)(vertexCount * 4 + (Sint32)vertices);
        Sint32 *x1 = x0 + 3;
        Sint32 *x2 = x0 + 6;
        Sint32 *y2 = x0 + 7;
        Sint32 *y0 = x0 + 1;
        Sint32 *y1 = x0 + 4;

        syDMAXCopy(&vertices[faces[i].corner[0]], x0, DMA_COPY_WORDS(3), REG_DMA3);
        syDMAXCopy(&vertices[faces[i].corner[1]], x1, DMA_COPY_WORDS(3), REG_DMA3);
        syDMAXCopy(&vertices[faces[i].corner[2]], x2, DMA_COPY_WORDS(3), REG_DMA3);

        // The z of the edges' cross product: negative for a face turned away.
        facing = syMulFX(*x1 - *x0, *y2 - *y0) - syMulFX(*x2 - *x0, *y1 - *y0);
        if (facing >= 0)
        {
            color  = faces[i].color;
            *x0   += toFIXED(64);
            *y0   += toFIXED(64);
            *x1   += toFIXED(64);
            *y1   += toFIXED(64);
            *x2   += toFIXED(64);
            *y2   += toFIXED(64);
            btEffectDrawClippedCanvasLine(FIXED_INTEGER_PART(*x0),
                                          FIXED_INTEGER_PART(*y0),
                                          FIXED_INTEGER_PART(*x1),
                                          FIXED_INTEGER_PART(*y1),
                                          color);
            btEffectDrawClippedCanvasLine(FIXED_INTEGER_PART(*x1),
                                          FIXED_INTEGER_PART(*y1),
                                          FIXED_INTEGER_PART(*x2),
                                          FIXED_INTEGER_PART(*y2),
                                          color);
            btEffectDrawClippedCanvasLine(FIXED_INTEGER_PART(*x0),
                                          FIXED_INTEGER_PART(*y0),
                                          FIXED_INTEGER_PART(*x2),
                                          FIXED_INTEGER_PART(*y2),
                                          color);
        }
    }
}

#undef XOR_SWAP
#undef FILL_SPAN
#undef DIFF_ABS
#undef DRAW_SPAN
#undef STEP_RIGHTWARD
#undef STEP_LEFTWARD
