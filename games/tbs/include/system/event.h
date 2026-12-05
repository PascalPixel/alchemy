#ifndef ALCHEMY_SYSTEM_EVENT_H
#define ALCHEMY_SYSTEM_EVENT_H

// Keypad masks, events, tick loop constants, the I/O write queue, stub table,
// and 3D geometry types.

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
// state (PerData and the rest) holds them set for a pressed key.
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

// The direction pad's four keys (KEY_RIGHT to KEY_DOWN) as a number 0 to 15, to
// index a table with a row for each combination held.
#define DPAD_INDEX(keys)  (((keys) >> 4) & 15)

// KEYCNT values: the interrupt fires when all the listed keys are held at once.
#define KEYCNT_SOFT_RESET 0xc00f     // A, B, Select and Start
#define KEYCNT_DISARMED                                                        \
    0xc3ff                           // all ten keys, preventing the reset chord
                                     // retriggering it
#define KEYCNT_SHOULDERS_WAKE 0xc300 // L and R, which wake the sleep

// The event group. Events, their priorities and the event runner's state. The
// most events that can run at once.
typedef enum EVENT_LIMITS
{
    EVENT_COUNT = 20
} EVENT_LIMITS;

typedef void (*EVENT_FUNC)(void);

// An event: its function's address, its priority (see EVENT_PASS_) and its
// flags, where EVENT_FLAG_KEEP_RUNNING keeps it running while overlay events
// are suspended.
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
#define EVENT_PASS_VBLANK       0x480
#define EVENT_PASS_TICK         0xc80
// The highest rank in the VBlank pass: an event added here runs first of the
// VBlank events, before the tick's first line is drawn.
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

// The stub group. The system library's stub table (system/stubs.s), seen as the
// entries the world map's tilt calls through it. An entry of the system
// library's stub table: a stub that jumps to its target, and the target.
typedef struct STUB
{
    Uint32 stub;
    Uint32 target;
} STUB;

// An entry of the system library's table whose two-argument target the world
// map's tilt calls, the arctangent.
typedef struct ARC_TAN_STUB
{
    Uint32 stub;
    Sint32 (*target)(Sint32 x, Sint32 y);
} ARC_TAN_STUB;

// An entry of the system library's table whose one-argument target the world
// map's tilt calls, the sine or the cosine.
typedef struct TRIG_STUB
{
    Uint32 stub;
    Sint32 (*target)(Sint32 angle);
} TRIG_STUB;

// The start of the system library's stub table, as far as slCos.
typedef struct SYSTEM_STUB_TABLE
{
    STUB         preceding[8];
    ARC_TAN_STUB arcTan2;
    STUB         squareRoots[2];
    TRIG_STUB    sin;
    TRIG_STUB    cos;
} SYSTEM_STUB_TABLE;

STATIC_ASSERT(sizeof(STUB) == 8);
STATIC_ASSERT(sizeof(ARC_TAN_STUB) == 8);
STATIC_ASSERT(sizeof(TRIG_STUB) == 8);
STATIC_ASSERT(offsetof(SYSTEM_STUB_TABLE, arcTan2) == 64);
STATIC_ASSERT(offsetof(SYSTEM_STUB_TABLE, sin) == 88);
STATIC_ASSERT(offsetof(SYSTEM_STUB_TABLE, cos) == 96);

// The tick group. The tick loop's globals: the frames a tick takes, the CPU
// load display and the VBlank flags.
//
// slSynch() (system/sl_frame.c) and the VBlank handler (system/sl_vblank.c)
// share these globals; those marked volatile are changed by an interrupt or
// counted by slSynch() while other code reads them. Ticks in a second: the
// screen refreshes about 60 times a second.
#define TICKS_PER_SECOND 60

// The io_write_queue group. The register write queue that VBlank carries out
// after each finished tick. The register writes VBlank carries out once the
// tick loop has finished a tick; slIOWriteQueueFlushPending empties it.
typedef struct IO_WRITE_QUEUE
{
    Uint16 count;          // Entries waiting, at most 32.
    Uint16 pad;
    Uint32 entries[32][3]; // Each entry is the value, the address and the
                           // control word, in that order.
} IO_WRITE_QUEUE;

// A control word's bits 16 and 17 give a register write's width and bits 18 and
// 19 its operation; slResourceExecuteTransfer reads them.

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

// The matrix group. The 3D transform and its stack. A transform's twelve 16.16
// words: a 3x3 rotation, then the translation's x, y and z.
enum
{
    MATRIX_TRANSLATION_X = M30,
    MATRIX_TRANSLATION_Y = M31,
    MATRIX_TRANSLATION_Z = M32,
    MATRIX_WORDS         = 12
};

// The point group. Point, a position in 16.16 fixed point. A position in three
// coordinates, each in 16.16 fixed point.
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

// The projection group. The 3D projection. The 3D projection onto the screen:
// its focal length (80, half the screen height, over the tangent of half the
// vertical field of view, slPerspective), near and far depths, and the screen
// point the view centres on.
typedef struct PROJECTION
{
    FIXED  focal;   // 16.16 pixels (slPerspective)
    FIXED  near;    // nearer points are not drawn; 16.16 along the view axis
    FIXED  far;     // farther points are not drawn; 16.16 along the view axis
    Sint32 centerX; // screen pixels
    Sint32 centerY; // screen pixels
} PROJECTION;

STATIC_ASSERT(sizeof(PROJECTION) == 20);
STATIC_ASSERT(offsetof(PROJECTION, centerX) == 12);
STATIC_ASSERT(offsetof(PROJECTION, centerY) == 16);

// Where the battle centres its projection on the screen: across the middle, and
// 120 pixels down, below the screen's middle.
#define BATTLE_PROJECTION_CENTER_X (DISPLAY_WIDTH / 2)
#define BATTLE_PROJECTION_CENTER_Y 120

// The vector3 group. Vector3, a three-coordinate vector. Three coordinates, x,
// y and z: a position, a velocity or a direction.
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
