#ifndef ALCHEMY_EFFECT_MODELS_H
#define ALCHEMY_EFFECT_MODELS_H

// Faces, drawing modes and mesh data shared by the 3D effects.

#include "battle_effect/render_model.h"

// A model's shade (RENDER_MODEL.shade) is added to each of its pixels' canvas
// levels: at this or below, nothing of the model is left to draw, and the
// effects skip it.
#define MODEL_SHADE_INVISIBLE (-64)

// RENDER_MODEL.kind: the rasterizer kernel btRenderDrawModelList copies into
// IWRAM to draw a model, and how it puts each pixel on the canvas. A solid
// model fills its faces with their colours; a textured one maps its texture; a
// shaded one adds the model's shade to each texel and skips those it leaves at
// 0 or below. The narrow kernels draw into a target half the canvas's width.
typedef enum MODEL_KIND
{
    MODEL_END,               // ends the list
    MODEL_SOLID,             // btRenderSolidKernel: the colour replaces the
                             // canvas
    MODEL_SOLID_MAX,         // the colour where it is brighter
    MODEL_SOLID_ADDITIVE,    // the colour added, up to the brightest level
    MODEL_TEXTURED_MAX,      // the texel where it is brighter
    MODEL_TEXTURED_ADDITIVE, // the texel added, up to the brightest level
    MODEL_SHADED_MAX,        // the shaded texel where it is brighter
    MODEL_SHADED_ADDITIVE,   // the shaded texel added, up to the brightest
    MODEL_TEXTURED,          // the texel replaces the canvas
    MODEL_SHADED,            // the shaded texel replaces the canvas
    MODEL_TEXTURED_NARROW,   // MODEL_TEXTURED into a narrow target
    MODEL_SOLID_NARROW       // MODEL_SOLID into a narrow target
} MODEL_KIND;

// RENDER_MODEL.flags that the rasterizer kernels read: a one-sided model draws
// only the faces wound one way round on the screen, clockwise with
// MODEL_CLOCKWISE and anticlockwise without it, and skips the others.
#define MODEL_ONE_SIDED 2
#define MODEL_CLOCKWISE 1

// A mesh triangle: its three vertex numbers and the texture coordinates of each
// corner. A strip quad is two of them; a triangle whose three vertices are 0
// ends a list.
typedef struct MESH_TRIANGLE
{
    Uint8 vertex[3];
    Uint8 unusedA;    // nothing reads or writes it
    Uint8 uv[3][2];
    Uint8 unusedB[2]; // nothing reads or writes them
} MESH_TRIANGLE;

// One corner of a strip in signed bytes (shared by fume.c and star_mine.c).
typedef struct CORNER
{
    Sint8 x;
    Sint8 y;
    Sint8 z;
} CORNER;

// A corner of a 3D mesh strip in signed bytes (shared by catastrophe.c and
// haures.c).
typedef struct MESH_VERTEX
{
    Sint8 x;
    Sint8 y;
    Sint8 z;
} MESH_VERTEX;

// Two corners of Haures's mound strip: its upper edge, then its lower.
typedef struct MOUND_VERTEX
{
    MODEL_VERTEX upper;
    MODEL_VERTEX lower;
} MOUND_VERTEX;

// Haures's mound strip corners, rebuilt each tick in the map cell buffer
// (defined in ld_script.ld).
extern MOUND_VERTEX       HauresMoundCorners[];

// Models several effects share: a band's and a cylinder's corners.
extern const MODEL_VERTEX BattleEffectOctagonBandCorners[];
extern const MODEL_VERTEX BattleEffectCylinderCorners[];
// The cylinder's mesh, the ripples and rings several effects spread.
extern const Uint16       BattleEffectCylinderMesh[];
// Models several effects share: a ring, a triangle, beams and squares, their
// corners and meshes.
extern const MODEL_VERTEX BattleEffectRingCorners[];
extern const Uint16       BattleEffectRingMesh[];
extern const Uint16       BattleEffectTriangleMesh[];
extern const MODEL_VERTEX BattleEffectTriangleCorners[];
extern const MODEL_VERTEX BattleEffectTaperedBeamCorners[];
extern const MODEL_VERTEX BattleEffectBeamCorners[];
extern const MODEL_VERTEX BattleEffectLongBeamCorners[];
extern const MODEL_VERTEX BattleEffectSquareCorners[];
extern const MODEL_VERTEX BattleEffectStandingSquareCorners[];
// Models several effects share: a square on the ground, and the meshes of small
// squares and a column.
extern const MODEL_VERTEX BattleEffectGroundSquareCorners[];
extern const Uint16       BattleEffectSmallSquareMesh[];
extern const Uint16       BattleEffectSmallSquareMeshReversed[];
extern const Uint16       BattleEffectColumnMesh[];
// A tall quad's mesh.
extern const Uint16       BattleEffectTallMesh[];
// The square meshes several effects share.
extern const Uint16       BattleEffectSquareMesh[];
extern const Uint16       BattleEffectLargeSquareMesh[];

// The model renderer's ARM functions (render_fill_mesh_kernels.s and
// render_kernels.s), which run from IWRAM, each with its size in bytes
// (CodeSize) and, for three of them, in DMA words (CodeWords).
extern const Uint8        btRenderFillMeshKernel[];
extern Uint8              btRenderFillMeshKernelCodeSize[];
extern const Uint8        btRenderTransformKernel[];
extern Uint8              btRenderTransformKernelCodeSize[];

// The rasterizer kernels btRenderDrawModelList copies into IWRAM, one for each
// MODEL_KIND, with their sizes in bytes and, for three of them, in DMA words.
extern const Uint8        btRenderSolidKernel[];
extern const Uint8        btRenderSolidMaxKernel[];
extern const Uint8        btRenderSolidAdditiveKernel[];
extern const Uint8        btRenderTexturedKernel[];
extern const Uint8        btRenderTexturedMaxKernel[];
extern const Uint8        btRenderTexturedAdditiveKernel[];
extern const Uint8        btRenderShadedMaxKernel[];
extern const Uint8        btRenderShadedAdditiveKernel[];
extern const Uint8        btRenderShadedKernel[];
extern const Uint8        btRenderTexturedNarrowKernel[];
extern const Uint8        btRenderSolidNarrowKernel[];
extern Uint8              btRenderSolidKernelCodeSize[];
extern Uint8              btRenderSolidMaxKernelCodeSize[];
extern Uint8              btRenderSolidAdditiveKernelCodeSize[];
extern Uint8              btRenderTexturedKernelCodeSize[];
extern Uint8              btRenderTexturedMaxKernelCodeSize[];
extern Uint8              btRenderTexturedAdditiveKernelCodeSize[];
extern Uint8              btRenderShadedMaxKernelCodeSize[];
extern Uint8              btRenderShadedAdditiveKernelCodeSize[];
extern Uint8              btRenderShadedKernelCodeSize[];
extern Uint8              btRenderTexturedNarrowKernelCodeSize[];
extern Uint8              btRenderSolidNarrowKernelCodeSize[];
extern Uint8              btRenderTexturedKernelCodeWords[];
extern Uint8              btRenderShadedKernelCodeWords[];
extern Uint8              btRenderTexturedNarrowKernelCodeWords[];

struct TEXTURE;

void btRenderRunFillMeshKernel(Sint32 vertexCount, Sint32 faceCount);
Bool btRenderCopyTextureToIWRAM(struct TEXTURE *src, struct TEXTURE *copy);

#endif
