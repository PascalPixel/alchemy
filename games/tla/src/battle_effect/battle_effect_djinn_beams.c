// Canvas blitter setup and Djinn beams (Revive, Dew, Spark). Part of
// battle_effect.c.

// Builds the two usual canvas blitters, clipped and mirrored when flip is
// nonzero: out[0] keeps the brighter level, out[1] adds the levels.
void btEffectBuildCanvasBlitters(Sint32 flip, DRAW_RECTANGLE *out)
{
    if (flip == 0)
    {
        EFFECT_LOAD_BLITTER(
            HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_MAX);
        out[0] = RamHeapSlots->ramCode;
        EFFECT_LOAD_BLITTER(
            HEAP_SLOT_RAM_CODE_PAIRED, EFFECT_CLIP_BOUNDS, BLITTER_ADDITIVE);
        out[1] = RamHeapSlots->ramCodePaired;
    }
    else
    {
        EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE,
                            EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X,
                            BLITTER_MAX);
        out[0] = RamHeapSlots->ramCode;
        EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                            EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X,
                            BLITTER_ADDITIVE);
        out[1] = RamHeapSlots->ramCodePaired;
    }
}

// Motes drift down over each target and a column of light falls on it, in the
// Venus Djinni's colours; with a prelude, a Venus Djinni appears first.
//
// Abilities: Revive, Water of Life, Lich; Quartz.
void btEffectRunRevive(BATTLE_EFFECT_PARM *args)
{
    btEffectRunDjinnBeams(args, ELEMENT_VENUS);
}

// Dew plays Revive's beams of light in the Mercury Djinni's colours, and with a
// prelude a Mercury Djinni appears first.
//
// Abilities: Dew.
void btEffectRunDew(BATTLE_EFFECT_PARM *args)
{
    btEffectRunDjinnBeams(args, ELEMENT_MERCURY);
}

// Spark plays Revive's beams of light in the Mars Djinni's colours, and with a
// prelude a Mars Djinni appears first.
//
// Abilities: Spark.
void btEffectRunSpark(BATTLE_EFFECT_PARM *args)
{
    btEffectRunDjinnBeams(args, ELEMENT_MARS);
}

#define DJINN_BEAMS_MOTES              512 // motes in PARTICLES
// Each target's own run of the motes, of which the first eight are drawn.
#define DJINN_BEAMS_TARGET_MOTES       64
#define DJINN_BEAMS_MOTES_DRAWN        8
// Each target's motes and column start this many ticks after the last's.
#define DJINN_BEAMS_TARGET_TICKS       16
// How far a mote sways either side, and the Djinni across and up and down, in
// pixels.
#define DJINN_BEAMS_MOTE_SWAY          16
#define DJINN_BEAMS_DJINNI_SWAY_X      20
#define DJINN_BEAMS_DJINNI_SWAY_Y      4

// The motes (CrescentMoonSheet), then the Djinni, after the column's pictures
// (EarthWallSheet).
#define DJINN_BEAMS_MOTE_PICTURES      10000
#define DJINN_BEAMS_MOTE_WIDTH         24
#define DJINN_BEAMS_MOTE_HEIGHT        24
#define DJINN_BEAMS_DJINNI_PICTURE     26048
// The column of light is one row of EarthWallSheet's 6x1 strip, bright in the
// middle and dimming to orange at its edge, after the 5x1 strip at the sprite
// sheet's start; each half of the column draws it, the second mirrored.
#define DJINN_BEAMS_COLUMN_STRIP       5
#define DJINN_BEAMS_COLUMN_STRIP_WIDTH 6

// When there is a prelude the Djinni of the element appears, sways and rises
// away; then over each target in turn, sixteen ticks apart, motes drift down
// swaying, and from tick 72 a column of light falls on it, flashing it, and
// narrows from tick 88.
void btEffectRunDjinnBeams(BATTLE_EFFECT_PARM *args, Sint32 element)
{
    Sint32               djinn[3];
    Sint32               djinnSize[3];
    SCREEN_POINT         one;
    SCREEN_POINT         screenPos;
    Sint32               ground[3];
    Sint32               point[3];
    DRAW_RECTANGLE       draw[2];
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    Sint32               frame;
    Sint32               offsetX;
    Sint32               i;
    Sint32               k;
    HEAP_SLOTS          *heap = RamHeapSlots;

    state                     = RamHeapSlots->battleEffect;
    canvas                    = RamHeapSlots->battleCanvas;

    btEffectStartCanvasLayer(0);
    if (args->prelude == 1)
        btEffectRunDjinniEntrance(args,
                                  DJINNI_ENTRANCE(element,
                                                  args->side ^ args->prelude,
                                                  DJINNI_ANCHOR_OVER_TARGET),
                                  djinn,
                                  djinnSize);
    btResourceLoadAndDecompress(RESOURCE_EARTH_WALL_SHEET, state->sheet, 1, 1);
    btResourceLoadAndDecompress(RESOURCE_CRESCENT_MOON_SHEET,
                                state->sheet + DJINN_BEAMS_MOTE_PICTURES,
                                1,
                                1);
    if (element == ELEMENT_VENUS)
        btResourceLoadAndDecompress(RESOURCE_VENUS_DJINN_SHEET,
                                    state->sheet + DJINN_BEAMS_DJINNI_PICTURE,
                                    1,
                                    1);
    else if (element == ELEMENT_MERCURY)
        btResourceLoadAndDecompress(RESOURCE_MERCURY_DJINN_SHEET,
                                    state->sheet + DJINN_BEAMS_DJINNI_PICTURE,
                                    1,
                                    1);
    else
        btResourceLoadAndDecompress(RESOURCE_MARS_DJINN_SHEET,
                                    state->sheet + DJINN_BEAMS_DJINNI_PICTURE,
                                    1,
                                    1);

    // The motes start 80 pixels up, each at its own phase of the sway.
    for (i = 0; i != DJINN_BEAMS_MOTES; i++)
    {
        SET_POSITION(&PARTICLES[i], 0, toFIXED(80), (syRandom() | -32) << 14);
        PARTICLES[i].variant = syRandom() & 255;
    }

    // With one target, BG2 is shifted so that it stands in the canvas's middle.
    REG_BG2PA = Q_8_8(1);
    if (args->targetCount == 1)
    {
        btEffectPosProjectScaledBattler(args->targets[0], &one);
        offsetX = CANVAS_SIZE / 2 - one.x;
    }
    else
    {
        if (args->side == EFFECT_SIDE_PARTY)
            offsetX = -NARROW_CANVAS_PARTY_X;
        else
            offsetX = 0;
    }
    REG_BG2X = offsetX << 8;
    EFFECT_START_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);

    for (frame = 0; frame != args->targetCount * DJINN_BEAMS_TARGET_TICKS + 116;
         frame++)
    {
        BATTLE_CAMERA *camera = RamHeapSlots->cameraState;

        if (frame == 64)
            sySoundPlayStub(SE_POWER_UP);
        if (frame == 80)
            EFFECT_SHOW_DAMAGE(0);

        // The Djinni sways, then rises away from tick 32.
        if (args->prelude == 1)
        {
            Sint32 angle = frame * (TRIG_TURN / 32);
            Sint32 x     = FIXEDtoINT(-sySin(angle) * DJINN_BEAMS_DJINNI_SWAY_X)
                         + djinn[0] + offsetX - DJINNI_WIDTH / 2;
            Sint32 y     = FIXEDtoINT(syCos(angle) * DJINN_BEAMS_DJINNI_SWAY_Y)
                         + djinn[1] - 24;

            btEffectBuildCanvasBlitters(args->side ^ 1, draw);
            if (frame > 32)
                y = y - frame * 2 + 64;
            draw[1](canvas,
                    state->sheet + DJINN_BEAMS_DJINNI_PICTURE,
                    x,
                    y,
                    DJINNI_WIDTH,
                    DJINNI_HEIGHT);
            // Added twice in the first ticks, it flashes as it appears.
            if (frame <= 3)
                draw[1](canvas,
                        state->sheet + DJINN_BEAMS_DJINNI_PICTURE,
                        x,
                        y,
                        DJINNI_WIDTH,
                        DJINNI_HEIGHT);
            EFFECT_RELEASE_BLITTERS();
        }
        EFFECT_LOAD_BLITTER(
            HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_MAX);
        draw[0] = RamHeapSlots->ramCode;
        EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                            EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X,
                            BLITTER_MAX);
        draw[1] = heap->ramCodePaired;

        // A mote every eight ticks drifts down a pixel a tick, swaying, until
        // it is 8 pixels from the ground.
        EFFECT_FOR_EACH_TARGET(k, args)
        {
            MOTION_OBJECT *target = btObjectGetStub(args->targets[k])->object;
            Sint32         start  = k * DJINN_BEAMS_TARGET_TICKS;

            EFFECT_VIEW_FROM_CAMERA(camera);
            SET_VECTOR(point, target->x, 0, target->z);
            syMatrixTranslateVector(point);
            if (frame > start)
            {
                for (i = 0; i != DJINN_BEAMS_MOTES_DRAWN; i++)
                {
                    PARTICLE *mote =
                        &PARTICLES[k * DJINN_BEAMS_TARGET_MOTES + i];

                    if (frame > i * 8 + start && mote->y > toFIXED(8))
                    {
                        Sint32 sway;

                        btEffectPosProjectPoint(mote, &screenPos);
                        screenPos.x += offsetX;
                        sway =
                            FIXEDtoINT(sySin(mote->variant * (TRIG_TURN / 64))
                                       * DJINN_BEAMS_MOTE_SWAY);
                        if (i & 1)
                            screenPos.x -= sway;
                        else
                            screenPos.x += sway;
                        draw[i & 1](
                            canvas,
                            state->sheet
                                + DjinnBeamsMotePictures[mote->variant / 8 & 7]
                                      * PICTURE_BYTES(DJINN_BEAMS_MOTE)
                                + DJINN_BEAMS_MOTE_PICTURES,
                            screenPos.x - DJINN_BEAMS_MOTE_WIDTH / 2,
                            screenPos.y - DJINN_BEAMS_MOTE_HEIGHT / 2,
                            DJINN_BEAMS_MOTE_WIDTH,
                            DJINN_BEAMS_MOTE_HEIGHT);
                        mote->y -= toFIXED(1);
                        mote->variant++;
                    }
                }
            }
        }

        // The column of light: from the top of the screen to the target's feet,
        // drawn in two mirrored halves, six pixels wide until tick 88, then
        // narrowing a pixel every three ticks; its glow flickers at the feet.
        EFFECT_FOR_EACH_TARGET(i, args)
        {
            Sint32 start = i * DJINN_BEAMS_TARGET_TICKS;

            if (frame >= start + 72)
            {
                MOTION_OBJECT *target =
                    btObjectGetStub(args->targets[i])->object;

                EFFECT_VIEW_FROM_CAMERA(camera);
                if (frame == start + 72)
                    btEffectTintBattler(args->targets[i],
                                        SPRITE_COLOR_GRB,
                                        TINT_KEEP,
                                        TINT_KEEP,
                                        0);
                if (frame == start + 88)
                    btEffectTintBattler(args->targets[i],
                                        SPRITE_COLOR_NORMAL,
                                        TINT_KEEP,
                                        TINT_KEEP,
                                        0);
                SET_VECTOR(ground, target->x, 0, target->z);
                btEffectPosProjectPoint(ground, &screenPos);
                screenPos.x += offsetX;
                if (frame < start + 104)
                {
                    Sint32 picture = frame / 4;
                    Sint32 width   = DJINN_BEAMS_COLUMN_STRIP_WIDTH;

                    if (frame > start + 88)
                        width = DJINN_BEAMS_COLUMN_STRIP_WIDTH
                              - (frame - start - 88) / 3;
                    if (picture > 2)
                        picture = (picture & 1) + 1;
                    if (frame < start + 100)
                    {
                        draw[0](canvas,
                                state->sheet + DjinnBeamsHeadPictures[picture],
                                screenPos.x - DjinnBeamsHeadWidths[picture],
                                screenPos.y - DjinnBeamsHeadHeights[picture]
                                    + 8,
                                DjinnBeamsHeadWidths[picture],
                                DjinnBeamsHeadHeights[picture]);
                        draw[1](canvas,
                                state->sheet + DjinnBeamsHeadPictures[picture],
                                screenPos.x,
                                screenPos.y - DjinnBeamsHeadHeights[picture]
                                    + 8,
                                DjinnBeamsHeadWidths[picture],
                                DjinnBeamsHeadHeights[picture]);
                    }
                    // Every row of the column, from the top down to the feet,
                    // is the same strip.
                    for (k = 0; k != screenPos.y; k++)
                    {
                        draw[0](canvas,
                                state->sheet + DJINN_BEAMS_COLUMN_STRIP,
                                screenPos.x - width,
                                k,
                                width,
                                1);
                        draw[1](canvas,
                                state->sheet + DJINN_BEAMS_COLUMN_STRIP,
                                screenPos.x,
                                k,
                                width,
                                1);
                    }
                }
            }
        }
        EFFECT_RELEASE_BLITTERS();
        EFFECT_PRESENT_CANVAS(state);
    }

    syCloseEvent(btEffectTransferCanvas);
    btEffectEndCanvasLayer();
}

#undef DJINN_BEAMS_MOTES
#undef DJINN_BEAMS_TARGET_MOTES
#undef DJINN_BEAMS_MOTES_DRAWN
#undef DJINN_BEAMS_TARGET_TICKS
#undef DJINN_BEAMS_MOTE_SWAY
#undef DJINN_BEAMS_DJINNI_SWAY_X
#undef DJINN_BEAMS_DJINNI_SWAY_Y
#undef DJINN_BEAMS_MOTE_PICTURES
#undef DJINN_BEAMS_MOTE_WIDTH
#undef DJINN_BEAMS_MOTE_HEIGHT
#undef DJINN_BEAMS_DJINNI_PICTURE
#undef DJINN_BEAMS_COLUMN_STRIP
#undef DJINN_BEAMS_COLUMN_STRIP_WIDTH
