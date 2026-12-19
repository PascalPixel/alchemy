// Drawing models: transforming and projecting their corners, the model list,
// textures copied to IWRAM, and an unused run of the ARM fill kernel.

#include "effect_models.h"
#include "battle_effect/battle_effect.h"
#include "macros.h"
#include "system.h"

// The model renderer's ARM functions, which run from IWRAM, each with its size
// in bytes (CodeSize) and, for three of them, in DMA words (CodeWords).
// btRenderFillMeshKernel is an ARM build of btRenderFillMesh, which
// btRenderRunFillMeshKernel runs; btRenderTransformKernel is the vertex
// transform btRenderTransformVertices runs.
extern const Uint8 btRenderFillMeshKernel[];
extern Uint8       btRenderFillMeshKernelCodeSize[];
extern const Uint8 btRenderTransformKernel[];
extern Uint8       btRenderTransformKernelCodeSize[];

// The rasterizer kernels btRenderDrawModelList copies into IWRAM, one for each
// MODEL_KIND, with their sizes in bytes and, for three of them, in DMA words.

// MODEL_SOLID
extern const Uint8 btRenderSolidKernel[];
// MODEL_SOLID_MAX
extern const Uint8 btRenderSolidMaxKernel[];
// MODEL_SOLID_ADDITIVE
extern const Uint8 btRenderSolidAdditiveKernel[];
// MODEL_TEXTURED
extern const Uint8 btRenderTexturedKernel[];
// MODEL_TEXTURED_MAX
extern const Uint8 btRenderTexturedMaxKernel[];
// MODEL_TEXTURED_ADDITIVE
extern const Uint8 btRenderTexturedAdditiveKernel[];
// MODEL_SHADED_MAX
extern const Uint8 btRenderShadedMaxKernel[];
// MODEL_SHADED_ADDITIVE
extern const Uint8 btRenderShadedAdditiveKernel[];
// MODEL_SHADED
extern const Uint8 btRenderShadedKernel[];
// MODEL_TEXTURED_NARROW
extern const Uint8 btRenderTexturedNarrowKernel[];
// MODEL_SOLID_NARROW
extern const Uint8 btRenderSolidNarrowKernel[];
extern Uint8       btRenderSolidKernelCodeSize[];
extern Uint8       btRenderSolidMaxKernelCodeSize[];
extern Uint8       btRenderSolidAdditiveKernelCodeSize[];
extern Uint8       btRenderTexturedKernelCodeSize[];
extern Uint8       btRenderTexturedMaxKernelCodeSize[];
extern Uint8       btRenderTexturedAdditiveKernelCodeSize[];
extern Uint8       btRenderShadedMaxKernelCodeSize[];
extern Uint8       btRenderShadedAdditiveKernelCodeSize[];
extern Uint8       btRenderShadedKernelCodeSize[];
extern Uint8       btRenderTexturedNarrowKernelCodeSize[];
extern Uint8       btRenderSolidNarrowKernelCodeSize[];
extern Uint8       btRenderTexturedKernelCodeWords[];
extern Uint8       btRenderShadedKernelCodeWords[];
extern Uint8       btRenderTexturedNarrowKernelCodeWords[];

// The IWRAM bytes left to allocate, declared unsigned here because
// btRenderCopyTextureToIWRAM compares it as unsigned, though the function
// returns a signed number.
Uint32             slHeapGetRemainingIWRAM(void);

// Unused: nothing calls it. Copies btRenderFillMeshKernel
// (render_fill_mesh_kernels.s), an ARM build of btRenderFillMesh: the same
// transform of vertexCount points centred at (64, 64), back faces dropped and
// each triangle sorted by y with XOR swaps, into a heap block (DMA 3, words),
// runs it there and frees the block.
UNUSED void btRenderRunFillMeshKernel(Sint32 vertexCount, Sint32 faceCount)
{
    void (*routine)(Sint32, Sint32);

    RAM_CODE_LOAD(
        routine, btRenderFillMeshKernel, btRenderFillMeshKernelCodeSize);
    routine(vertexCount, faceCount);
    slHeapRelease(routine);
}

// Copies the ARM vertex kernel into a heap block and runs it: count packed
// Sint8 vertices through the current transform into screen coordinates.
void btRenderTransformVertices(const void *corners,
                               void       *vertices,
                               Sint32      count)
{
    void (*routine)(const void *, void *, Sint32);

    RAM_CODE_LOAD(
        routine, btRenderTransformKernel, btRenderTransformKernelCodeSize);
    routine(corners, vertices, count);
    slHeapRelease(routine);
}

// Projects count model vertices through slConvert3Dto2D into screen
// coordinates.
void btRenderProjectVertices(const MODEL_VERTEX *vertices,
                             PROJECTED_VERTEX   *screen,
                             Sint32              count)
{
    Sint32 point[3];

    for (; count != 0; count--)
    {
        SET_VECTOR(point,
                   toFIXED(vertices->x),
                   toFIXED(vertices->y),
                   toFIXED(vertices->z));
        slConvert3Dto2D(point, point);
        screen->x     = point[0];
        screen->y     = point[1];
        screen->depth = point[2];
        vertices++;
        screen++;
    }
}

// A RENDER_MODEL as btRenderAllocateModelList clears it: head and next over its
// kind and flags, tail over its texture scroll and the padding after it, one
// word.
typedef struct POOL_ENTRY
{
    Sint32 head;
    Sint32 next;
    Uint8  unused[16]; // nothing reads or writes them
    Sint32 tail;
} POOL_ENTRY;

// Allocates count model entries plus a cleared one that ends the list.
RENDER_MODEL *btRenderAllocateModelList(Sint32 count)
{
    POOL_ENTRY *entries = slHeapAllocateEWRAM((count + 1) * sizeof(POOL_ENTRY));
    Sint32      i;

    for (i = 0; i < count + 1; i++)
    {
        entries[i].head = 0;
        entries[i].next = 0;
        entries[i].tail = 0;
    }
    return (RENDER_MODEL *)entries;
}

// Copies a texture's pixels into a heap block when IWRAM has room for them;
// returns 1 with copy set up, 0 when there is no room.
Bool btRenderCopyTextureToIWRAM(TEXTURE *src, TEXTURE *copy)
{
    Sint32 size = (1 << src->logWidth) << src->logHeight;
    Uint32 pixels;
    Sint32 misalign;

    if (slHeapGetRemainingIWRAM() < size + 8)
        return FALSE;
    *(Uint16 *)copy = *(Uint16 *)src;
    copy->pixels    = slHeapAllocate(size + 8);
    pixels          = (Uint32)src->pixels;
    misalign        = pixels & 3;
    slWordsCopyEntry(
        copy->pixels, (void *)(pixels - misalign), (size + misalign + 3) & -4);
    copy->pixels = (Uint8 *)copy->pixels + misalign;
    return TRUE;
}

// The texture stays where it is, even when IWRAM has room for a copy.
#define MODEL_TEXTURE_IN_PLACE 4

typedef void (*MODEL_KERNEL)(RENDER_MODEL *model);

// Copies a kernel whose DMA control is a word of its own.
#define LOAD_KERNEL_WORDS(to, code, bytes, words)                              \
    {                                                                          \
        (to) = slHeapAllocate((Uint32)(bytes));                                \
        slDMAXCopy(                                                            \
            (code), (to), DMA_COPY_WORDS(0) + (Uint32)(words), REG_DMA3);      \
    }

// Copies the model's texture into IWRAM unless it is to stay in place.
#define COPY_TEXTURE()                                                         \
    {                                                                          \
        if (!(model->flags & MODEL_TEXTURE_IN_PLACE)                           \
            && btRenderCopyTextureToIWRAM((TEXTURE *)texture,                  \
                                          (TEXTURE *)&copy))                   \
            model->texture = &copy;                                            \
    }

// Draws a list of models. A run of models of one kind loads that kind's
// rasterizer into IWRAM once, and it is freed when the kind changes. Before a
// textured model is drawn, its texture is copied into IWRAM where there is
// room, and the copy is freed after the model is drawn.
void btRenderDrawModelList(RENDER_MODEL *model)
{
    MODEL_KERNEL   code     = NULL;
    Sint32         lastKind = 0;
    MODEL_TEXTURE  copy;
    MODEL_TEXTURE *texture;

    for (;;)
    {
        texture = model->texture;
        if (model->kind != lastKind && code != NULL)
            slHeapRelease(code);
        if (model->kind == MODEL_END)
            break;
        switch (model->kind)
        {
            case MODEL_SOLID:
                if (model->kind != lastKind)
                    RAM_CODE_LOAD(
                        code, btRenderSolidKernel, btRenderSolidKernelCodeSize);
                code(model);
                break;
            case MODEL_SOLID_NARROW:
                if (model->kind != lastKind)
                    RAM_CODE_LOAD(code,
                                  btRenderSolidNarrowKernel,
                                  btRenderSolidNarrowKernelCodeSize);
                code(model);
                break;
            case MODEL_SOLID_MAX:
                if (model->kind != lastKind)
                    RAM_CODE_LOAD(code,
                                  btRenderSolidMaxKernel,
                                  btRenderSolidMaxKernelCodeSize);
                code(model);
                break;
            case MODEL_SOLID_ADDITIVE:
                if (model->kind != lastKind)
                    RAM_CODE_LOAD(code,
                                  btRenderSolidAdditiveKernel,
                                  btRenderSolidAdditiveKernelCodeSize);
                code(model);
                break;
            case MODEL_TEXTURED:
                if (model->kind != lastKind)
                    LOAD_KERNEL_WORDS(code,
                                      btRenderTexturedKernel,
                                      btRenderTexturedKernelCodeSize,
                                      btRenderTexturedKernelCodeWords);
                COPY_TEXTURE();
                code(model);
                break;
            case MODEL_SHADED:
                if (model->kind != lastKind)
                    LOAD_KERNEL_WORDS(code,
                                      btRenderShadedKernel,
                                      btRenderShadedKernelCodeSize,
                                      btRenderShadedKernelCodeWords);
                COPY_TEXTURE();
                code(model);
                break;
            case MODEL_TEXTURED_NARROW:
                if (model->kind != lastKind)
                    LOAD_KERNEL_WORDS(code,
                                      btRenderTexturedNarrowKernel,
                                      btRenderTexturedNarrowKernelCodeSize,
                                      btRenderTexturedNarrowKernelCodeWords);
                COPY_TEXTURE();
                code(model);
                break;
            case MODEL_TEXTURED_MAX:
                if (model->kind != lastKind)
                    RAM_CODE_LOAD(code,
                                  btRenderTexturedMaxKernel,
                                  btRenderTexturedMaxKernelCodeSize);
                COPY_TEXTURE();
                code(model);
                break;
            case MODEL_TEXTURED_ADDITIVE:
                if (model->kind != lastKind)
                    RAM_CODE_LOAD(code,
                                  btRenderTexturedAdditiveKernel,
                                  btRenderTexturedAdditiveKernelCodeSize);
                COPY_TEXTURE();
                code(model);
                break;
            case MODEL_SHADED_MAX:
                if (model->kind != lastKind)
                    RAM_CODE_LOAD(code,
                                  btRenderShadedMaxKernel,
                                  btRenderShadedMaxKernelCodeSize);
                COPY_TEXTURE();
                code(model);
                break;
            case MODEL_SHADED_ADDITIVE:
                if (model->kind != lastKind)
                    RAM_CODE_LOAD(code,
                                  btRenderShadedAdditiveKernel,
                                  btRenderShadedAdditiveKernelCodeSize);
                COPY_TEXTURE();
                code(model);
                break;
        }
        lastKind = model->kind;
        if (model->texture == &copy)
        {
            slHeapRelease((void *)((Uint32)model->texture->pixels & ~3));
            model->texture = texture;
        }
        model++;
    }
}
