// Resource decoding, through RAM copies of ARM code.

#include "sl_local.h"

// Decompresses the halfword LZ stream at `src` to `dest`, with a copy of the
// ARM decoder on the stack.
void slDecompressHalfwords(const void *src, void *dest)
{
    Uint8 routine[(Uint32)slDecompressHalfwordsCodeSize];

    slDMAXCopy((const void *)slDecompressHalfwordLZ,
               routine,
               DMA_COPY_WORDS((Uint32)slDecompressHalfwordsCodeSize >> 2),
               REG_DMA3);
    ((void (*)(const void *, void *))routine)(src, dest);
}

// Decompresses the tagged LZ data at `src` to `dest` with a heap copy of its
// ARM decoder, and returns what the decoder returns.
Sint32 slDecompressTaggedLZ(const void *src, void *dest)
{
    Sint32 (*routine)(const void *, void *);
    Sint32 result;

    RAM_CODE_LOAD(
        routine, slDecompressTaggedLZArmCode, slDecompressTaggedLZCodeSize);
    result = routine(src, dest);
    slHeapRelease(routine);
    return result;
}

// As slDecompressTaggedLZ, with the move-to-front LZ decoder.
Sint32 slDecompressMoveToFrontLZ(const void *src, void *dest)
{
    Sint32 (*routine)(const void *, void *);
    Sint32 result;

    RAM_CODE_LOAD(routine,
                  slDecompressMoveToFrontLZCommandsCode,
                  DecompressMoveToFrontLzCommandsCodeSize);
    result = routine(src, dest);
    slHeapRelease(routine);
    return result;
}

// As slDecompressTaggedLZ, with the byte LZ decoder.
Sint32 slDecompressByteLZ(const void *src, void *dest)
{
    Sint32 (*routine)(const void *, void *);
    Sint32 result;

    RAM_CODE_LOAD(
        routine, slDecompressByteLZArmCode, slDecompressByteLZCodeSize);
    result = routine(src, dest);
    slHeapRelease(routine);
    return result;
}
