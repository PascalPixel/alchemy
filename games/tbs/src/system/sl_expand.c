// Resource decoding, through RAM copies of ARM code.

#include "sl_local.h"

// Decompresses the halfword LZ stream at `src` to `dest`, with a copy of the
// ARM decoder on the stack.
void slDecompressHalfwords(const void *src, void *dest)
{
    Uint32 words = (Uint32)slDecompressHalfwordsCodeSize >> 2;
    Uint32 routine[words];
    slDMAXCopy(
        slDecompressHalfwordLZ, routine, DMA_COPY_WORDS(words), REG_DMA3);
    ((void (*)(const void *, void *))routine)(src, dest);
}

// Each decoder copies its ARM function `code` to RAM, runs it and frees the
// copy, and returns the number of bytes it decoded.
#define RESOURCE_DEFINE_DECODE(name, code, bytes)                              \
    Sint32 name(const void *src, void *dest)                                   \
    {                                                                          \
        Sint32 (*routine)(const void *, void *);                               \
        Sint32 result;                                                         \
        RAM_CODE_LOAD(routine, code, bytes);                                   \
        result = routine(src, dest);                                           \
        slHeapRelease(routine);                                                \
        return result;                                                         \
    }

// Decodes a tagged LZ resource (a first byte of 0 for the general form, 1 for
// the palette form) and returns its unpacked byte count.
RESOURCE_DEFINE_DECODE(slDecompressTaggedLZ,
                       slDecompressTaggedLZArm,
                       slDecompressTaggedLZCodeSize)
// Decodes a move-to-front LZ resource (a first byte of 2) and returns its
// unpacked byte count.
RESOURCE_DEFINE_DECODE(slDecompressMoveToFrontLZ,
                       slDecompressMoveToFrontLZCommands,
                       DecompressMoveToFrontLzCommandsCodeSize)
// Decodes a byte-oriented LZ resource and returns its unpacked byte count.
RESOURCE_DEFINE_DECODE(slDecompressByteLZ,
                       slDecompressByteLZArm,
                       slDecompressByteLZCodeSize)
#undef RESOURCE_DEFINE_DECODE
