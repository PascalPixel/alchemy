// The register write queue that VBlank carries out after each finished tick.

#include "sl_local.h"

// The queued register writers: each adds a write of `value` to `addr` that the
// VBlank handler carries out once the tick loop has finished the tick.
#define IO_QUEUE_DEFINE_WRITE(name, control)                                   \
    void name(Uint32 addr, Uint32 value)                                       \
    {                                                                          \
        IO_WRITE_QUEUE_PUSH(addr, value, control);                             \
    }

// Queues a byte store.
IO_QUEUE_DEFINE_WRITE(slIOWriteQueueStore8, IO_WRITE_BYTE)
// Queues a halfword store.
IO_QUEUE_DEFINE_WRITE(slIOWriteQueueStore16, IO_WRITE_HALFWORD)
// Queues a word store.
IO_QUEUE_DEFINE_WRITE(slIOWriteQueueStore32, IO_WRITE_WORD)
// Queues setting a byte register's bits.
IO_QUEUE_DEFINE_WRITE(slIOWriteQueueSetBits8, IO_WRITE_SET | IO_WRITE_BYTE)
// Queues setting a halfword register's bits.
IO_QUEUE_DEFINE_WRITE(slIOWriteQueueSetBits16, IO_WRITE_SET | IO_WRITE_HALFWORD)
// Queues setting a word register's bits.
IO_QUEUE_DEFINE_WRITE(slIOWriteQueueSetBits32, IO_WRITE_SET | IO_WRITE_WORD)
// Queues clearing a byte register's bits.
IO_QUEUE_DEFINE_WRITE(slIOWriteQueueClearBits8, IO_WRITE_CLEAR | IO_WRITE_BYTE)
// Queues clearing a halfword register's bits.
IO_QUEUE_DEFINE_WRITE(slIOWriteQueueClearBits16,
                      IO_WRITE_CLEAR | IO_WRITE_HALFWORD)
// Queues clearing a word register's bits.
IO_QUEUE_DEFINE_WRITE(slIOWriteQueueClearBits32, IO_WRITE_CLEAR | IO_WRITE_WORD)

// Runs the queued register writes and empties the queue, with a copy of the
// executor function on the stack.
typedef void (*QUEUE_FLUSH_ROUTINE)(IO_WRITE_QUEUE *queue, Uint32 count);

void         slIOWriteQueueFlushPending(void)
{
    IO_WRITE_QUEUE *queue;
    Uint32          count;

    queue = &IoWriteQueueWork;
    count = queue->count;
    if (count != 0)
    {
        QUEUE_FLUSH_ROUTINE routine;

        {
            Uint8 routineBytes[(Uint32)slResourceExecuteTransferCodeSize];

            // The function runs from its copy on the stack, which lasts until
            // it ends.
            routine = (QUEUE_FLUSH_ROUTINE)routineBytes;
            slDMAXCopy(slResourceExecuteTransferCode,
                       (void *)routine,
                       DMA_COPY_WORDS(sizeof(routineBytes) / 4),
                       REG_DMA3);
            routine(queue, count);
            queue->count = 0;
        }
    }
}

#undef IO_QUEUE_DEFINE_WRITE
