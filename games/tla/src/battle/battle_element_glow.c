// A unit's element glow: the star field of a cast, the streaks, the pillar and
// the burst, and restoring the background palette.

#include "battle_internal.h"
#include "battle/battle_camera.h"
#include "battle/battle_effect_state.h"
#include "battle/blitter.h"
#include "battle_effect/stubs.h"
#include "field/field.h"

// One of the star field's sparks, drawn inward to the centre. Sixteen live in
// STAR_FIELD_STATE.sparks; a spent one starts again while the field is young.
struct SPARK
{
    Sint32 motion[6]; // x, y, z, then their velocities, in STAR_FIELD_PIXEL
                      // units
    Sint32 life;      // ticks left
};

// A ring of the star field leaving its centre: its place, its speed and its
// age.
struct RING
{
    Sint32 x;
    Sint32 y;
    Sint32 velocityX;
    Sint32 velocityY;
    Sint32 age;
};

// The star field's sparks and rings, and the ticks in which a spent spark
// starts again.
#define STAR_FIELD_SPARKS         16
#define STAR_FIELD_RINGS          3
#define STAR_FIELD_SPAWN_TICKS    25

// The canvas's width and height in pixels.
#define STAR_FIELD_SIZE           128
#define STAR_FIELD_CENTER         (STAR_FIELD_SIZE / 2)
#define STAR_FIELD_RING_SIZE      32

// The ticks a cast's glow lasts.
#define STAR_FIELD_TICKS          45

// The ticks the background darkens through as the star field gathers, a
// BACKGROUND_LEVEL_STEP each.
#define STAR_FIELD_DARKEN_TICKS   25

// The ticks an enemy's cast shows its element's streaks.
#define ELEMENT_STREAK_TICKS      40

// The blue ring sprite sheet's colours, before its pictures; an element's
// palette replaces them.
#define STAR_FIELD_COLORS         64

// A spark's pictures, by ticks of life left: the rows of ElementGlowSparkSizes.
#define STAR_FIELD_SPARK_PICTURES 7

// The sparks and rings move in 1/1024 canvas pixels: STAR_FIELD_PIXEL to a
// pixel.
#define STAR_FIELD_PIXEL_SHIFT    10
#define STAR_FIELD_PIXEL          (1 << STAR_FIELD_PIXEL_SHIFT)

// The star field's state, for the 45 ticks of a cast's glow.
struct STAR_FIELD_STATE
{
    // The blue ring sprite sheet's pictures, the sparks' and the rings'.
    Uint8        sheet[4544];
    struct SPARK sparks[STAR_FIELD_SPARKS];
    struct RING  rings[STAR_FIELD_RINGS];
    Sint32       ticks;         // Ticks drawn; new sparks start only in the
                                // first STAR_FIELD_SPAWN_TICKS.
    Sint32       ready;         // 1 when a drawn tick waits for
                                // btElementGlowUploadStarField.
    Sint32       originX;       // Where BG2 shows the 128 by 128 canvas, in 8.8
                                // pixels: btElementGlowPlay keeps it on the
                                // unit.
    Sint32       originY;
    Sint32       originPending; // 1 once the origin is queued for REG_BG2X.
};

// The star tables: each picture's size and sprite sheet offset, and the ring's
// four pictures.
extern const Uint8  ElementGlowSparkSizes[];
extern const Sint32 ElementGlowSparkPictures[];
extern const Sint32 ElementGlowRingPictures[];

// Draws the star field's next tick: each spark falls towards the centre and
// shrinks as its life runs out, a spent one starting again while the field is
// young, and the three rings move outward.
void                btElementGlowUpdateStarField(void)
{
    Sint32                   ringsLeft;
    Sint32                   picture;
    Uint32                   size;
    Sint32                   ringX;
    Sint32                   ringY;
    Sint32                   phase;
    void                    *dest;
    Sint32                   i;
    struct STAR_FIELD_STATE *state;
    DRAW_RECTANGLE           draw;
    struct SPARK            *spark;
    struct RING             *ring;
    Sint32                  *axis;
    Sint32                   axisIndex;
    FIXED                    distance;
    FIXED                    scale;
    Sint32                   step;
    Uint32                   radius;
    Sint32                   angle;
    Uint32                   half;
    Sint32                   x;
    Sint32                   y;
    Sint32                   life;
    Sint32                   (*mulFX)(Sint32 a, Sint32 b);

    dest         = RamHeapSlots->battleCanvas;
    state        = (struct STAR_FIELD_STATE *)RamHeapSlots->battleEffect;
    state->ready = 0;
    draw         = RamHeapSlots->ramCode;
    for (i = 0; i < STAR_FIELD_SPARKS; i++)
    {
        spark = &state->sparks[i];
        life  = spark->life;
        if (life != 0)
        {
            // The motion's first three words are the spark's place, the last
            // three its velocity: each tick it is pulled toward the centre by
            // the same amount whatever its distance, and its velocity loses
            // 1/128.
            distance =
                slSquartFX((spark->motion[0] >> 8) * (spark->motion[0] >> 8)
                           + (spark->motion[1] >> 8) * (spark->motion[1] >> 8)
                           + (spark->motion[2] >> 8) * (spark->motion[2] >> 8));
            if (distance <= toFIXED(1) / 16 - 1)
            {
                spark->life = 0;
            }
            else
            {
                scale = slDivFX(distance, toFIXED(1));
                spark->life--;
                mulFX = slMulFX;
                axis  = spark->motion;
                for (axisIndex = 0; axisIndex < 3; axisIndex++)
                {
                    step = mulFX(mulFX(-*axis >> 8, scale), toFIXED(19) / 16);
                    axis[3]  = axis[3] - (axis[3] >> 7) + step;
                    *axis   += axis[3];
                    axis++;
                }
            }
            life = spark->life;
        }
        if (life == 0 && state->ticks < STAR_FIELD_SPAWN_TICKS)
        {
            angle            = slRandom();
            radius           = slRandom() + toFIXED(1);
            half             = radius >> 1;
            spark->motion[0] = slMulFX(slCos(angle), half);
            spark->motion[1] = slMulFX(slSin(angle), half);
            if (spark->motion[0] & 1)
                spark->motion[0] = -spark->motion[0];
            if (spark->motion[1] & 1)
                spark->motion[1] = -spark->motion[1];
            spark->motion[2] = (Uint32)(slRandom() + toFIXED(0.5)) >> 2;
            spark->motion[3] =
                (-spark->motion[0] >> 7) + (spark->motion[1] >> 8);
            spark->motion[4] =
                (-spark->motion[1] >> 7) + (-spark->motion[0] >> 8);
            spark->motion[5] = 0;
            life = spark->life = radius / (8 * STAR_FIELD_PIXEL) + 1;
        }
        if (life != 0)
        {
            x = (spark->motion[0] >> STAR_FIELD_PIXEL_SHIFT)
              + STAR_FIELD_CENTER;
            y = (spark->motion[1] >> STAR_FIELD_PIXEL_SHIFT)
              + STAR_FIELD_CENTER;
            picture = life;
            if (picture < 0)
                picture = 0;
            else if (picture > STAR_FIELD_SPARK_PICTURES - 1)
                picture = STAR_FIELD_SPARK_PICTURES - 1;
            size = ElementGlowSparkSizes[picture];
            draw(dest,
                 (Uint8 *)state + ElementGlowSparkPictures[picture],
                 x - (size >> 1),
                 y - (size >> 1),
                 size,
                 size);
        }
    }
    draw = RamHeapSlots->ramCodePaired;
    for (ring = state->rings, ringsLeft = STAR_FIELD_RINGS - 1; ringsLeft >= 0;
         ringsLeft--, ring++)
    {
        ring->x += ring->velocityX;
        ring->y += ring->velocityY;
        ringX    = ring->x >> STAR_FIELD_PIXEL_SHIFT;
        ringY    = ring->y >> STAR_FIELD_PIXEL_SHIFT;
        phase    = 3 - ring->age / 8;
        if (phase >= 0)
        {
            ring->age++;
            DRAW_CENTERED_RECTANGLE(draw,
                                    dest,
                                    (Uint8 *)state
                                        + ElementGlowRingPictures[phase],
                                    ringX + STAR_FIELD_CENTER,
                                    ringY + STAR_FIELD_CENTER,
                                    STAR_FIELD_RING_SIZE,
                                    STAR_FIELD_RING_SIZE);
        }
    }
    state->ticks++;
    state->ready = 1;
}

// Copies the drawn canvas to BG2's tiles, at three quarters of its brightness.
UNREAD_RESULT btElementGlowUploadStarField(void)
{
    void                    *src   = RamHeapSlots->battleCanvas;
    struct STAR_FIELD_STATE *state = RamHeapSlots->battleEffect;

    if (src != 0)
    {
        if (state->ready != 0)
        {
            state->ready = 0;
            RETURN_UNREAD(slColorBufferScaleThreeQuarters(
                src, (void *)BG_CHAR_BLOCK(1), BG_CHAR_SIZE));
        }
    }
    RETURN_UNREAD((Sint32)src);
}

// Returns the x of the point at angle and radius from the origin.
static __inline__ Sint32 PolarX(Sint32 angle, Sint32 radius)
{
    return slMulFX(slCos(angle), radius);
}

// Returns the y of the point at angle and radius from the origin.
static __inline__ Sint32 PolarY(Sint32 angle, Sint32 radius)
{
    return slMulFX(slSin(angle), radius);
}

// Starts a star field of the element: sixteen sparks on random rings and three
// rings 120 degrees apart, in the element's colours. Returns the upload event's
// index.
Sint32 btElementGlowInitStarField(Sint32 element)
{
    struct STAR_FIELD_STATE *state;
    struct SPARK            *spark;
    struct RING             *ring;
    Sint32                   i;
    Uint8                   *data;

    RamHeapSlots->battleBg->mode = BATTLE_BACKGROUND_FIXED;
    state = slHeapSlotAllocateEWRAM(HEAP_SLOT_BATTLE_EFFECT, sizeof *state);
    slHeapSlotAllocate(HEAP_SLOT_BATTLE_CANVAS, CANVAS_BYTES);
    for (i = 0; i < STAR_FIELD_SPARKS; i++)
    {
        Sint32 angle     = slRandom();
        Uint32 radius    = slRandom() + toFIXED(1);
        Uint32 half      = radius >> 1;

        spark            = &state->sparks[i];
        spark->motion[0] = slMulFX(slCos(angle), half);
        spark->motion[1] = slMulFX(slSin(angle), half);
        if (spark->motion[0] & 1)
            spark->motion[0] = -spark->motion[0];
        if (spark->motion[1] & 1)
            spark->motion[1] = -spark->motion[1];
        spark->motion[2] = (Uint32)(slRandom() + toFIXED(0.5)) >> 2;
        spark->motion[3] = (-spark->motion[0] >> 7) + (spark->motion[1] >> 8);
        spark->motion[4] = (-spark->motion[1] >> 7) + (-spark->motion[0] >> 8);
        spark->motion[5] = 0;
        spark->life      = radius / (8 * STAR_FIELD_PIXEL) + 1;
    }
    for (i = 0; i < STAR_FIELD_RINGS; i++)
    {
        Sint32 radius = 4 * STAR_FIELD_PIXEL;
        Sint32 angle;

        ring            = &state->rings[i];
        angle           = i * (DEGtoANG(120));
        ring->x         = PolarX(angle, radius);
        ring->y         = PolarY(angle, radius);
        ring->velocityX = PolarX(angle, STAR_FIELD_PIXEL / 2);
        ring->velocityY = PolarY(angle, STAR_FIELD_PIXEL / 2);
        ring->age       = 0;
    }
    state->ticks         = 0;
    state->ready         = 0;
    state->originPending = 0;
    slWordsClearEntry(RamHeapSlots->battleCanvas,
                      STAR_FIELD_SIZE * STAR_FIELD_SIZE);
    data = slResourceGetTableEntry(RESOURCE_BLUE_RING_SHEET);
    slWordsCopyEntry((void *)BG_PLTT, data, STAR_FIELD_COLORS * 2);
    data += STAR_FIELD_COLORS * 2;
    slDecompressTaggedLZ(data, state);
    switch (element)
    {
        case ELEMENT_VENUS:
            data = slResourceGetTableEntry(RESOURCE_YELLOW_PALETTE_B);
            break;
        case ELEMENT_MERCURY:
            data = slResourceGetTableEntry(RESOURCE_BLUE_RING_SHEET);
            break;
        case ELEMENT_MARS:
            data = slResourceGetTableEntry(RESOURCE_RED_PALETTE_C);
            break;
        default:
            data = slResourceGetTableEntry(RESOURCE_VIOLET_PALETTE_D);
            break;
    }
    slDMAXCopy(
        data, (void *)BG_PLTT, DMA_COPY_WORDS(STAR_FIELD_COLORS / 2), REG_DMA3);
    IO_WRITE32(0, &REG_BG2X);
    IO_WRITE32(0, &REG_BG2Y);
    IO_WRITE16(Q_8_8(1), &REG_BG2PA);
    IO_WRITE16(0, &REG_BG2PB);
    IO_WRITE16(0, &REG_BG2PC);
    IO_WRITE16(Q_8_8(1), &REG_BG2PD);
    // LEFTOVER(frame): the twin's five-argument btEffectBuildBlitterStub, never
    // taken here; the ROM's frame still reserves its fifth argument and never
    // touches it; as the call left out.
    if (0)
        btEffectBuildBlitterStub(HEAP_SLOT_RAM_CODE, 7, 7, 3, 3);
    // Clipped to the canvas, the additive blitter and then the one that keeps
    // the brighter colour, packed as btEffectLoadBlitter takes them.
    btEffectLoadBlitterStub(HEAP_SLOT_RAM_CODE,
                            COMPOSITE_CLIP_X | COMPOSITE_CLIP_Y
                                | BLITTER_ADDITIVE << 4);
    btEffectLoadBlitterStub(HEAP_SLOT_RAM_CODE_PAIRED,
                            COMPOSITE_CLIP_X | COMPOSITE_CLIP_Y
                                | BLITTER_MAX << 4);
    slSetEvent(btElementGlowUpdateStarField, EVENT_PASS_TICK);
    return slSetEvent(btElementGlowUploadStarField, EVENT_PASS_TICK);
}

// Ends a star field and turns BG2 off.
Sint32 btElementGlowEnd(Sint32 unused)
{
    slWordsClearEntry((void *)BG_CHAR_BLOCK(1), BG_CHAR_SIZE);
    slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
    slHeapSlotRelease(HEAP_SLOT_RAM_CODE);
    slHeapSlotRelease(HEAP_SLOT_BATTLE_CANVAS);
    slHeapSlotRelease(HEAP_SLOT_BATTLE_EFFECT);
    REG_DISPCNT = DISPCNT_OBJ_ON | DISPCNT_BG1_ON | DISPCNT_BG0_ON
                | DISPCNT_OBJ_1D_MAP | DISPCNT_MODE_1;
    slCloseEvent(btElementGlowUploadStarField);
    return slCloseEvent(btElementGlowUpdateStarField);
}

// Unused: does nothing.
UNUSED void btElementGlowReservedNoOperation(void)
{
}

// Plays a glow of the element about a unit, and returns when it is over: the
// star field, the streaks, the pillar or the burst.
void btElementGlowPlay(Sint32 unitId,
                       Sint32 element,
                       Sint32 mode,
                       Sint32 variant)
{
    SCREEN_POINT              starPos;
    SCREEN_POINT              streakPos;
    BATTLE_PRESENTATION_STATE pillarLaunch;
    BATTLE_PRESENTATION_STATE burstLaunch;
    Sint32                    origin[2];
    BATTLE_STATE             *battle = RamHeapSlots->battleState;
    volatile Uint16          *ime;
    struct STAR_FIELD_STATE  *state;
    Sint32                    tick;
    Sint32                   *brightness;

    SCREEN_POINT             *pos;
    slSynch(1);
    btBackgroundSetMode(BATTLE_BACKGROUND_FIXED, battle->bg, 0);
    slWordsClearEntry((void *)BG_CHAR_BLOCK(1), BG_CHAR_SIZE);
    slIOWriteQueueStore16((Uint32)&REG_DISPCNT,
                          DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP | DISPCNT_BG0_ON
                              | DISPCNT_BG1_ON | DISPCNT_BG2_ON | DISPCNT_OBJ_ON
                              | DISPCNT_WIN0_ON);
    slIOWriteQueueStore16((Uint32)&REG_BG2CNT,
                          BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS
                              | BGCNT_SCREEN_BASE(7));
    slIOWriteQueueStore16((Uint32)&REG_BLDCNT,
                          BLDCNT_TGT1_BG2 | BLDCNT_EFFECT_BLEND
                              | BLDCNT_TGT2_ALL);
    slSynch(1);
    // The glow shows only in the battle view, lines 16 to 135, between the top
    // window and the party status.
    IO_WRITE16(DISPLAY_WIDTH, &REG_WIN0H);
    IO_WRITE16(WIN_RANGE(16, 136), &REG_WIN0V);
    IO_WRITE16(WININ_WIN0_ALL, &REG_WININ);
    IO_WRITE16(WINOUT_WIN01_BG0 | WINOUT_WIN01_OBJ, &REG_WINOUT);
    if (mode == GLOW_STAR_FIELD)
    {
        // The star field, the background darkening as it starts.
        slIOWriteQueueStore16((Uint32)&REG_BLDALPHA,
                              BLEND_ALPHA(14, BLEND_WEIGHT_MAX));
        btElementGlowInitStarField(element);
        for (tick = 0, pos = &starPos; tick < STAR_FIELD_TICKS; tick++)
        {
            brightness = &battle->brightness;
            ime        = &REG_IME;
            state      = (struct STAR_FIELD_STATE *)RamHeapSlots->battleEffect;
            if (tick < STAR_FIELD_DARKEN_TICKS)
                btColorBufferScale(battle->palette,
                                   BATTLE_BG_PALETTE,
                                   *brightness = toFIXED(1)
                                               - tick * BACKGROUND_LEVEL_STEP,
                                   BATTLE_BACKGROUND_COLORS);
            btMotionProjectScaledPos(unitId, (Sint32 *)pos);
            state->originX = (STAR_FIELD_CENTER - pos->x) << 8;
            state->originY = (STAR_FIELD_CENTER - pos->y) << 8;
            IO_WRITE_QUEUE_PUSH_IME(ime,
                                    (Uint32)&REG_BG2X,
                                    (Uint32)&state->originX,
                                    DMA_COPY_WORDS(2));
            state->originPending = 1;
            slSynch(1);
        }
        btElementGlowEnd(element);
    }
    else if (mode == GLOW_STREAKS)
    {
        // The streaks, their canvas centred on the unit likewise.
        btEffectStartElementStreaksStub(element);
        for (tick = 0; tick < ELEMENT_STREAK_TICKS; tick++)
        {
            btMotionProjectScaledPos(unitId, (Sint32 *)&streakPos);
            origin[0] = (STAR_FIELD_CENTER - streakPos.x) << 8;
            origin[1] = (STAR_FIELD_CENTER - streakPos.y) << 8;
            IO_WRITE_QUEUE_PUSH(
                (Uint32)&REG_BG2X, (Uint32)origin, DMA_COPY_WORDS(2));
            slSynch(1);
        }
        btEffectEndElementStreaksStub();
    }
    else if (mode == GLOW_PILLAR)
    {
        // The pillar and the burst run a battle effect with the unit as its
        // user and only target.
        pillarLaunch.prelude     = 0;
        pillarLaunch.kind        = element;
        pillarLaunch.variant     = variant;
        pillarLaunch.actor       = unitId;
        pillarLaunch.actors[0]   = unitId;
        pillarLaunch.firstTarget = unitId;
        pillarLaunch.count       = 1;
        pillarLaunch.range       = 1;
        btEffectRunElementPillarStub(&pillarLaunch);
    }
    else
    {
        burstLaunch.prelude     = 0;
        burstLaunch.kind        = element;
        burstLaunch.variant     = 0;
        burstLaunch.actor       = unitId;
        burstLaunch.firstTarget = unitId;
        burstLaunch.actors[0]   = unitId;
        burstLaunch.count       = 1;
        burstLaunch.range       = 1;
        btEffectRunElementBurstStub(&burstLaunch);
    }
}

// Copies the background's saved palette back undarkened, as the star field of
// btElementGlowPlay leaves it dark.
void btBackgroundRestorePalette(void)
{
    btBackgroundSetPaletteLevel(0, 0);
}

// Unused: removes the VCount interrupt's handler, as btTransitionRun installs
// one.
UNUSED void btIRQRemoveVCountHandler(void)
{
    slIntFunction(IRQ_VCOUNT, 0, 0);
}
