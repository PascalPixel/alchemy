#ifndef ALCHEMY_SYSTEM_EVENT_H
#define ALCHEMY_SYSTEM_EVENT_H

// Keypad masks, events, tick loop and input state, the I/O write queue, stub
// table, and 3D geometry types.

#include "types.h"
#include "fixed_math.h"
#include "edition.h"
#include "static_assert.h"
#include "system/io_reg.h"

// A 0 bit is a held key.
#define REG_KEYINPUT (*(volatile Uint16 *)0x04000130)
// Keys for the keypad IRQ.
#define REG_KEYCNT   (*(volatile Uint16 *)0x04000132)

// The keys' bits as REG_KEYINPUT and REG_KEYCNT lay them out; the game's key
// state (PerWork) holds them set for a pressed key.
typedef enum KEY_MASK
{
    KEY_A           = 0x001,
    KEY_B           = 0x002,
    KEY_SELECT      = 0x004,
    KEY_START       = 0x008,
    KEY_RIGHT       = 0x010,
    KEY_LEFT        = 0x020,
    KEY_UP          = 0x040,
    KEY_DOWN        = 0x080,
    KEY_R           = 0x100,
    KEY_L           = 0x200,
    KEYS_HORIZONTAL = KEY_RIGHT | KEY_LEFT,
    KEYS_VERTICAL   = KEY_UP | KEY_DOWN,
    KEYS_DPAD       = KEYS_HORIZONTAL | KEYS_VERTICAL,
    KEYS_SHOULDERS  = KEY_R | KEY_L
} KEY_MASK;

#define KEYS_MASK         0x3ff // the ten keys' bits; KEYINPUT reads 0 for a held key

// The direction pad's four keys (Up, Down, Left, Right) as an index 0 to 15.
#define DPAD_INDEX(keys)  (((keys) >> 4) & 15)

// KEYCNT values: the interrupt fires when all the listed keys are held at once.
#define KEYCNT_SOFT_RESET 0xc00f // A, B, Select and Start.
#define KEYCNT_SLEEP_WAKE 0xc304 // L, R and Select, which wake the sleep.

// Requires all ten keys together to prevent the reset chord retriggering it.
#define KEYCNT_DISARMED   0xc3ff

// The event group. Events, their priorities and the event table, with room for
// 24 events. How many events can run at once.
typedef enum EVENT_LIMITS
{
    EVENT_COUNT = 24
} EVENT_LIMITS;

typedef void (*EVENT_FUNC)(void);

// An event: its function's address, its priority (see EVENT_PASS_TICK) and its
// flags (EVENT_FLAG_KEEP_RUNNING).
typedef struct EVENT
{
    Uint32 callback;
    Uint16 priority;
    Uint8  flags;
    Uint8  reserved;
} EVENT;

STATIC_ASSERT(sizeof(EVENT) == 8);
STATIC_ASSERT(offsetof(EVENT, priority) == 4);
STATIC_ASSERT(offsetof(EVENT, flags) == 6);

// An event's priority: the high byte picks the pass that runs it, the low byte
// ranks it within the pass (higher runs first). An odd high byte means the
// event is suspended, so no pass matches it.
//
// The two passes: the VBlank handler runs EVENT_PASS_VBLANK's events, and
// slSynch() runs EVENT_PASS_TICK's once a tick. Each ranks 0x80, the middle of
// the low byte, so an event added at EVENT_PASS_TICK + 10 runs before those
// added at EVENT_PASS_TICK.
#define EVENT_PASS_TICK         0x480
#define EVENT_PASS_VBLANK       0xc80
// The highest rank in the VBlank pass: an event added here runs first of the
// VBlank events.
#define EVENT_PASS_VBLANK_FIRST (EVENT_PASS_VBLANK + 127)
// An empty slot's priority, sorted last: the sort reads priorities signed.
#define EVENT_PRIORITY_EMPTY    -1
// A removed event's priority: its odd high byte matches no pass, and as the
// highest priority it sorts to the front of the table.
#define EVENT_PRIORITY_REMOVED  0x7fff

// An event's priority's high byte: the pass it runs in.
#define EVENT_STATE_HIGH(task)  (((Uint8 *)&(task)->priority)[1])
// The bit of an event's high priority byte (EVENT_STATE_HIGH) that suspends it.
#define EVENT_SUSPENDED         1
// The bit of an event's flags that keeps it running while
// slSuspendOverlayEvents suspends the others.
#define EVENT_FLAG_KEEP_RUNNING 1
// Whether the event's function is in EWRAM, where a scene's overlay runs.
#define EVENT_IN_OVERLAY(task)  (((task)->callback >> 24) == EWRAM_START >> 24)

// The stub group. The system module's stub table (system/stubs.s), as the world
// map's tilt reads it. An eight-byte entry of the system module's stub table
// holds the ldr/bx instructions and a target word.
typedef struct STUB
{
    Uint32 stub;
    Uint32 target;
} STUB;

// A system module table entry whose two-argument target the world map's tilt
// calls, the arctangent.
typedef struct ARC_TAN_STUB
{
    Uint32 stub;
    Sint32 (*target)(Sint32 x, Sint32 y);
} ARC_TAN_STUB;

// A system module table entry whose one-argument target the world map's tilt
// calls, the sine or the cosine.
typedef struct TRIG_STUB
{
    Uint32 stub;
    Sint32 (*target)(Sint32 angle);
} TRIG_STUB;

// The start of the system module's stub table, as far as slCos.
typedef struct SYSTEM_STUB_TABLE
{
    STUB         preceding[8];
    ARC_TAN_STUB arcTan2;
    STUB         squareRoots[2];
    TRIG_STUB    sin;
    TRIG_STUB    cos;
} SYSTEM_STUB_TABLE;

// The tick group. The tick loop's globals: the frames a tick takes, the CPU
// load display and the VBlank flags, which slSynch() (system/sl_frame.c) and
// the VBlank handler (system/sl_vblank.c) share. Ticks in a second: the screen
// refreshes about 60 times a second.
#define TICKS_PER_SECOND 60

// The input group. The keypad state the VBlank interrupt keeps. The keypad
// state (PerWork): the keys held, newly pressed and repeating, the D-pad
// direction kept, and the repeat timer.
typedef struct INPUT_STATE
{
    volatile Uint32 data;           // keys down now
    volatile Uint32 push;           // keys that went down this tick
    Uint32          prevVblankData; // held at the previous VBlank
    volatile Uint32 repeat;         // held keys repeating: after 19 ticks, then
                                    // every 6
    volatile Uint32 direction;      // repeat with at most one D-pad direction
    volatile Uint32 prevDirection;  // D-pad direction kept: of several held,
                                    // the one added last
    Uint32          prevData;       // held when the tick loop last read it
    Uint32          pendingPush;    // presses since a reader last cleared it
    volatile Sint32 repeatTimer;    // ticks until held keys repeat; -1 repeats
                                    // at once
} INPUT_STATE;

STATIC_ASSERT(sizeof(INPUT_STATE) == 36);
STATIC_ASSERT(offsetof(INPUT_STATE, data) == 0);
STATIC_ASSERT(offsetof(INPUT_STATE, push) == 4);
STATIC_ASSERT(offsetof(INPUT_STATE, repeat) == 12);
STATIC_ASSERT(offsetof(INPUT_STATE, repeatTimer) == 32);

// The io_write_queue group. The I/O write queue: register writes held until
// VBlank. The writes the queue holds.
#define IO_WRITE_QUEUE_SIZE 32

// The register writes VBlank carries out once the tick loop has finished a
// tick, each its value, address and control word; slIOWriteQueueFlushPending
// empties it.
typedef struct IO_WRITE_QUEUE
{
    Uint16 count;
    Uint16 padding;
    Uint32 entries[IO_WRITE_QUEUE_SIZE][3];
} IO_WRITE_QUEUE;

// A control word's bits 16 and 17 give a register write's width and bits 18 and
// 19 its operation, as slResourceExecuteTransfer reads them
// (system/decompress_tagged_lz.s); a word with no width is a DMA.

// Writes a byte.
#define IO_WRITE_BYTE     (1 << 16)
// Writes a halfword.
#define IO_WRITE_HALFWORD (2 << 16)
// Writes a word.
#define IO_WRITE_WORD     (3 << 16)
// ORs the value into the register instead of storing it.
#define IO_WRITE_SET      (4 << 16)
// Clears the value's bits in the register instead of storing it.
#define IO_WRITE_CLEAR    (8 << 16)

// The matrix group. The current 3D matrix, its one-deep stack, and the unit
// matrix. A transform's twelve 16.16 words: a 3x3 rotation, then the
// translation's x, y and z.
enum
{
    MATRIX_TRANSLATION_X = M30,
    MATRIX_TRANSLATION_Y = M31,
    MATRIX_TRANSLATION_Z = M32,
    MATRIX_WORDS         = 12
};

// The mul_fx group. slMulFXArm, the 16.16 fixed-point multiply. The reciprocal
// of `d` as a 32-bit fraction, rounded up: the high word of v times it is v /
// d, for the small v divided here.
#define RECIPROCAL_OF(d) (0xffffffffU / (d) + 1)

// The point group. A point in 3D space. A position in three coordinates, each
// in 16.16 fixed point.
typedef struct POS
{
    FIXED x; // 16.16 fixed point
    FIXED y; // 16.16 fixed point
    FIXED z; // 16.16 fixed point
} POS;

STATIC_ASSERT(sizeof(POS) == 12);
STATIC_ASSERT(offsetof(POS, x) == 0);
STATIC_ASSERT(offsetof(POS, y) == 4);
STATIC_ASSERT(offsetof(POS, z) == 8);

// The projection group. The 3D projection the battle engine and the field
// engine draw with (slPerspective, slConvert3Dto2D). The 3D projection onto the
// screen: its focal length, near and far depths, and the screen point the view
// centres on.
typedef struct PROJECTION
{
    FIXED  focal;   // 16.16 pixels
    FIXED  near;    // nearest depth drawn, 16.16 pixels
    FIXED  far;     // farthest depth drawn, 16.16 pixels
    Sint32 centerX; // screen pixels
    Sint32 centerY; // screen pixels
} PROJECTION;

// Where the battle engine centres its projection on the screen: across the
// middle, and 120 pixels down, below the screen's middle.
#define BATTLE_PROJECTION_CENTER_X (DISPLAY_WIDTH / 2)
#define BATTLE_PROJECTION_CENTER_Y 120

// The vector3 group. Three coordinates as one value, and their array view.
// Three coordinates, x, y and z: a position, a velocity or a direction.

// A point in view space, and where slConvert3Dto2D puts it on the screen.
typedef struct PROJECTED_POINT
{
    Sint32 x;
    Sint32 y;
    Sint32 z;
} PROJECTED_POINT;

typedef struct VECTOR3
{
#if FIX_POINTER_OUTSIDE_OBJECT
    union
    {
        struct
        {
            Sint32 x;
            Sint32 y;
            Sint32 z;
        };

        Sint32 coordinates[3]; // x, y and z, as slVector3Coordinates returns
                               // them
    };
#else
    Sint32 x;
    Sint32 y;
    Sint32 z;
#endif
} VECTOR3;

STATIC_ASSERT(sizeof(VECTOR3) == 12);
STATIC_ASSERT(offsetof(VECTOR3, x) == 0);
STATIC_ASSERT(offsetof(VECTOR3, y) == 4);
STATIC_ASSERT(offsetof(VECTOR3, z) == 8);

#endif
