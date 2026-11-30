// Cruel Ruin. Part of battle_effect.c.

// Where Cruel Ruin's pictures are built or decoded in the effect's pictures: SwirlTexture;
// GlowBandTextureA (GlowBandTextureB in the second act) and GlowBandTextureB; PinkBarSheet; the ten
// shaded circles, 2 to 20 wide, at CruelRuinCirclePictures; and, in the last act, GlowBandTextureB
// with the shaded circle drawn after it.
#define CRUEL_RUIN_SWIRL                 9800
#define CRUEL_RUIN_BAND_A                13896
#define CRUEL_RUIN_BAND_B                13960
#define CRUEL_RUIN_PINK_BAR              14024
#define CRUEL_RUIN_CIRCLES               14920
#define CRUEL_RUIN_BURST_BAND            14400
#define CRUEL_RUIN_BURST_CIRCLE          14528
// CornerRuneASheet's 64x64 rune mirrored into a 128x128 one, in the map cell buffer.
#define CRUEL_RUIN_RUNE_CIRCLE           16384
// The ribbons' strip mesh, in the map cell buffer.
#define CRUEL_RUIN_STRIP_MESH            (RamMapMetatileBuffer + 8192)
// The sky act lasts CRUEL_RUIN_SKY_TICKS. At CRUEL_RUIN_BURST_TICK the rays burst from the orb
// and the canvas flashes white; the motes swell from CRUEL_RUIN_MOTE_TICK, the ball of light
// appears at CRUEL_RUIN_BALL_TICK and lands at CRUEL_RUIN_BALL_LANDING_TICK, where A or B skips to.
#define CRUEL_RUIN_SKY_TICKS             180
#define CRUEL_RUIN_BURST_TICK            124
#define CRUEL_RUIN_MOTE_TICK             128
#define CRUEL_RUIN_BALL_TICK             160
#define CRUEL_RUIN_BALL_LANDING_TICK     169
// The sky's colour through the act, each a level added to the sunbeam clouds' red, green and
// blue: from CRUEL_RUIN_SKY_CRIMSON_TICK it deepens to crimson; at the burst it flashes orange,
// then fades to a greyish green from CRUEL_RUIN_BURST_TICK + 4, turns a bright green from
// CRUEL_RUIN_SKY_GREEN_TICK and goes back to orange from CRUEL_RUIN_SKY_GOLD_TICK.
#define CRUEL_RUIN_SKY_CRIMSON_TICK      32
#define CRUEL_RUIN_SKY_GREEN_TICK        144
#define CRUEL_RUIN_SKY_GOLD_TICK         156
// The particles of the first act: rays of light from the orb, the motes that swell below it, and
// the ball of light that falls, once in the sky and again on the foes.
#define CRUEL_RUIN_RAYS                  24
#define CRUEL_RUIN_FIRST_MOTE            32
#define CRUEL_RUIN_MOTES                 31
#define CRUEL_RUIN_BALL_PARTICLE         63
// The glow that swells at the caster's feet as Cruel Ruin starts grows to this size.
#define CRUEL_RUIN_GLOW_SIZE             96
// The shaded circles built for the motes and blasts: CRUEL_RUIN_CIRCLE_SIZES of them, 2 to 20 wide.
#define CRUEL_RUIN_CIRCLE_SIZES          10
// The glow in the sky starts this large and shrinks into the orb. Its foot starts at y
// CRUEL_RUIN_SKY_GLOW_Y, and from tick 20 it rises along a quarter of a cosine towards
// CRUEL_RUIN_SKY_GLOW_RISE pixels higher, to hold at y 20 from tick 36.
#define CRUEL_RUIN_SKY_GLOW_SIZE         140
#define CRUEL_RUIN_SKY_GLOW_Y            58
#define CRUEL_RUIN_SKY_GLOW_RISE         44
// Each mote swells in place over CRUEL_RUIN_MOTE_TICKS, then is gone.
#define CRUEL_RUIN_MOTE_TICKS            16
// The rings of fire (FireRingTexture): four fly out from the orb, one every
// CRUEL_RUIN_RING_INTERVAL ticks, each for CRUEL_RUIN_RING_TICKS, and a fifth swells as the rays
// burst, shining for CRUEL_RUIN_RING_SHINE_TICKS before it fades 8 levels a tick.
#define CRUEL_RUIN_RINGS                 4
#define CRUEL_RUIN_FIRST_RING_TICK       64
#define CRUEL_RUIN_RING_INTERVAL         10
#define CRUEL_RUIN_RING_TICKS            16
#define CRUEL_RUIN_RING_SHINE_TICKS      8
// The circle of runes turns round the orb from CRUEL_RUIN_RUNE_TICK for CRUEL_RUIN_RUNE_TICKS,
// until the flash.
#define CRUEL_RUIN_RUNE_TICK             24
#define CRUEL_RUIN_RUNE_TICKS            100
// The rays' length grows to CRUEL_RUIN_RAY_LENGTH_MAX; each is CRUEL_RUIN_RAY_WIDTH across, a
// little under half of the beam it is drawn from, after the beam is already halved.
#define CRUEL_RUIN_RAY_LENGTH_MAX        (toFIXED(625) / 512)
#define CRUEL_RUIN_RAY_WIDTH             30384
// The ball of light that falls grows to this size; its streak's width scales by
// CRUEL_RUIN_STREAK_SCALE for each pixel of the ball's size, as the falling streaks' do.
#define CRUEL_RUIN_BALL_SIZE             64
#define CRUEL_RUIN_STREAK_SCALE          9400
// The two ribbons of light (PinkBarSheet): a strip of CRUEL_RUIN_RIBBON_POINTS points each, two
// corners a point, swaying CRUEL_RUIN_RIBBON_SWAY_STEP further round a sine at each point, each
// standing for CRUEL_RUIN_RIBBON_TICKS. The first leans by CRUEL_RUIN_FIRST_RIBBON_ROLL (about 17
// degrees), the second by TRIG_TURN / 64.
#define CRUEL_RUIN_RIBBON_POINTS         33
#define CRUEL_RUIN_RIBBON_QUADS          (CRUEL_RUIN_RIBBON_POINTS - 1)
#define CRUEL_RUIN_RIBBON_POINT_BYTES    8
#define CRUEL_RUIN_STRIP_QUAD_BYTES      (2 * sizeof(MESH_TRIANGLE))
#define CRUEL_RUIN_RIBBON_SWAY_STEP      2348
#define CRUEL_RUIN_RIBBON_TICKS          46
#define CRUEL_RUIN_FIRST_RIBBON_ROLL     3048
// The ribbons are drawn at about 70 percent of their strip's length.
#define CRUEL_RUIN_RIBBON_STRETCH        45536
// The ribbons' texture scrolls back from ~CRUEL_RUIN_RIBBON_SCROLL, 2 texels a tick on the first
// and 4 on the second.
#define CRUEL_RUIN_RIBBON_SCROLL         63
// The forest rushing by below (ForestCanopyTiles, in its own sprite palette): two rows of
// CRUEL_RUIN_CANOPY_COLUMNS sprites, the last of each row sharing the first's tiles, their pictures
// cycling through CRUEL_RUIN_CANOPY_PICTURE_COUNT.
#define CRUEL_RUIN_CANOPY_PALETTE        15
#define CRUEL_RUIN_CANOPY_COLUMNS        9
#define CRUEL_RUIN_CANOPY_SPRITES        (2 * CRUEL_RUIN_CANOPY_COLUMNS)
#define CRUEL_RUIN_CANOPY_SIZE           32
#define CRUEL_RUIN_CANOPY_PICTURE_COUNT  8
// Whole cycles of the pictures added to a sprite's picture number before it is taken modulo
// CRUEL_RUIN_CANOPY_PICTURE_COUNT.
#define CRUEL_RUIN_CANOPY_CYCLE_BIAS     (8 * CRUEL_RUIN_CANOPY_PICTURE_COUNT)
// The falling streaks' particles, after the canopy's pictures.
#define CRUEL_RUIN_FIRST_STREAK          CRUEL_RUIN_CANOPY_SPRITES
#define CRUEL_RUIN_STREAKS               4
// The forest act lasts CRUEL_RUIN_FOREST_TICKS, its canvas brightening to white over the last
// CRUEL_RUIN_FOREST_BRIGHTEN_TICKS; A or B before then starts the brightening at once.
#define CRUEL_RUIN_FOREST_TICKS          102
#define CRUEL_RUIN_FOREST_BRIGHTEN_TICKS 17
// The six blasts, each swelling and shrinking over CRUEL_RUIN_BLAST_TICKS.
#define CRUEL_RUIN_BLASTS                6
#define CRUEL_RUIN_BLAST_TICKS           16
// The wall of light that sweeps over the foes at the end: a gradient this many pixels square, built
// in the effect's pictures.
#define CRUEL_RUIN_SWEEP_SIZE            120
// The battle sprites' colours, OBJ palettes 0 to 13, which the foes' silhouettes take.
#define CRUEL_RUIN_SPRITE_COLORS         (14 * PALETTE_COLORS)

// A colour's three levels held at RGB_LEVEL_MAX at most; CLAMP also holds them at 0 at least.
// Charon and Catastrophe, later in battle_effect.c, use them too.
#define COLOR_LEVELS_CAP(red, green, blue)                                                         \
    {                                                                                              \
        if ((red) > RGB_LEVEL_MAX)                                                                 \
        {                                                                                          \
            (red) = RGB_LEVEL_MAX;                                                                 \
        }                                                                                          \
        if ((green) > RGB_LEVEL_MAX)                                                               \
        {                                                                                          \
            (green) = RGB_LEVEL_MAX;                                                               \
        }                                                                                          \
        if ((blue) > RGB_LEVEL_MAX)                                                                \
        {                                                                                          \
            (blue) = RGB_LEVEL_MAX;                                                                \
        }                                                                                          \
    }
#define COLOR_LEVELS_CLAMP(red, green, blue)                                                       \
    {                                                                                              \
        COLOR_LEVELS_CAP(red, green, blue);                                                        \
        if ((red) < 0)                                                                             \
        {                                                                                          \
            (red) = 0;                                                                             \
        }                                                                                          \
        if ((green) < 0)                                                                           \
        {                                                                                          \
            (green) = 0;                                                                           \
        }                                                                                          \
        if ((blue) < 0)                                                                            \
        {                                                                                          \
            (blue) = 0;                                                                            \
        }                                                                                          \
    }

// Cruel Ruin: light swells at the caster's feet as the caster rises out of sight; under a sky of
// sunbeams a glow gathers into an orb amid a turning circle of runes, rings of fire fly out from
// it, rays burst and a ball of light falls; then in a sky clearing to gold over a forest rushing
// by, six blasts go off, streaks rain and two ribbons of light sway past; last the ball falls on
// the foes, who darken to silhouettes, and a wall of light sweeps over them.
void btEffectRunCruelRuin(BATTLE_EFFECT_PARM *args)
{
    SCREEN_POINT             pos;
    FIXED                    place[4];
    MODEL_TEXTURE            texture;
    MODEL_TEXTURE            streakTexture;
    SCALE                    canopyScale;
    MODEL_TEXTURE            burstTexture;
    Uint8                   *canvas;
    BATTLE_EFFECT_STATE     *state;
    // LEFTOVER(frame): draw[1], the pair's idle second blitter, which the ROM's
    // * tick reserves and never touches; as one DRAW_RECTANGLE.
    DRAW_RECTANGLE           draw[2];
    Sint32                   frame;
    Uint8                   *motePictures;
    BATTLE_BACKGROUND_STATE *backdrop;
    Sint32                   savedScroll;
    FIXED                    scrollX;
    Sint32                   phase;
    MOTION_OBJECT           *actor;
    Sint32                   i;
    Sint32                   j;
    Sint32                   k;
    FIXED                    fadeRed;
    FIXED                    fadeGreen;
    FIXED                    fadeBlue;
    FIXED                    redStep;
    FIXED                    greenStep;
    FIXED                    blueStep;
    Sint32                   fadeTicks;
    Sint32                   step;
    RUIN_OBJECT             *object;

    state        = RamHeapSlots->battleEffect;
    canvas       = RamHeapSlots->battleCanvas;
    motePictures = RamHeapSlots->battleSheet;
    backdrop     = RamHeapSlots->battleBg;
    btEffectConfigureEffectDisplay();
    btEffectStartCanvasLayer(0);
    REG_BLDALPHA = EFFECT_BLEND_ADD;
    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_ADDITIVE);
    EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
    draw[0] = RamHeapSlots->ramCode;
    sySetEvent(btEffectTransferCanvas, EVENT_PASS_VBLANK);
    savedScroll                   = BgScrollWork[1].x;
    scrollX                       = 0;
    phase                         = 0;
    actor                         = btObjectGetStub(args->user)->object;
    actor->verticalMotionStrength = phase;
    btGraphicsLoadGreyRamp();
    sySoundPlayStub(SE_SPIN);
    // The glow swells at the caster's feet, and from tick 16 the caster rises out of sight.
    for (frame = 0; frame != 36; frame++)
    {
        Sint32 size;

        if (frame == 24)
        {
            EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_BRIGHTEN, CANVAS_FILL_WORD(6));
        }
        btEffectPosProjectBattler(args->user, &pos);
        size = frame * 6 + 2;
        if (size > CRUEL_RUIN_GLOW_SIZE)
        {
            size = CRUEL_RUIN_GLOW_SIZE;
        }
        btEffectDrawShadedCircles(state->sheet, size, toFIXED(1));
        btCanvasBlitMirroredQuarters(state->sheet, pos.x / 2, pos.y - 16, size);
        if (frame > 15)
        {
            actor->y += toFIXED(16);
        }
        EFFECT_PRESENT_CANVAS(state);
    }
    actor->verticalMotionStrength = toFIXED(67) / 100;
    actor->y                      = 0;
    syWordsFill((void *)BG_CHAR_BLOCK(1), CANVAS_BYTES, CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
    ProjectionWork.centerY = SUMMON_PROJECTION_CENTER_Y;
    btEffectShowLivingTargets(state->args);
    btBackgroundLoadStub(BATTLE_BACKGROUND_FIXED, RESOURCE_SUNBEAM_CLOUDS_BACKDROP, 0);
    backdrop->busy    = 1;
    BgScrollWork[1].x = 0;
    REG_BG2PA         = Q_8_8(0.5);
    REG_BG2X          = 0;
    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_ADDITIVE);
    draw[0] = RamHeapSlots->ramCode;
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, motePictures, 0, 0);
    btResourceLoadAndDecompress(RESOURCE_FIRE_RING_TEXTURE, MapGridMetatileBuffer, 0, 0);
    btResourceLoadAndDecompress(RESOURCE_CORNER_RUNE_A_SHEET, state->sheet, 1, 0);
    btPictureMirrorIntoQuadrants(
        state->sheet, RamMapMetatileBuffer + CRUEL_RUIN_RUNE_CIRCLE, 64, 64);
    btResourceLoadAndDecompress(RESOURCE_SWIRL_TEXTURE, state->sheet + CRUEL_RUIN_SWIRL, 0, 0);
    btResourceLoadAndDecompress(
        RESOURCE_GLOW_BAND_TEXTURE_A, state->sheet + CRUEL_RUIN_BAND_A, 0, 0);
    btResourceLoadAndDecompress(
        RESOURCE_GLOW_BAND_TEXTURE_B, state->sheet + CRUEL_RUIN_BAND_B, 0, 0);
    for (i = 0; i != CRUEL_RUIN_CIRCLE_SIZES; i++)
    {
        Sint32 size = i * 2 + 2;

        btEffectDrawShadedCirclesMirrored(
            state->sheet + CRUEL_RUIN_CIRCLES + CruelRuinCirclePictures[i], size, toFIXED(1));
    }
    btGraphicsLoadGreyRamp();
    EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
    REG_BLDALPHA = EFFECT_BLEND_ADD;
    fadeRed      = 0;
    fadeGreen    = 0;
    fadeBlue     = 0;
    redStep      = 0;
    greenStep    = 0;
    blueStep     = 0;
    fadeTicks    = 0;
    for (i = 0; i != CRUEL_RUIN_RAYS; i++)
    {
        PARTICLE *p = &state->particles[i];
        p->z        = i * 2730 + (syRandom() & 0xfff);
        p->variant  = -(syRandom() & 15);
    }
    for (i = 0; i != CRUEL_RUIN_MOTES; i++)
    {
        PARTICLE *p = &state->particles[CRUEL_RUIN_FIRST_MOTE + i];
        SET_POSITION(p, syRandom() & 127, (syRandom() & 31) + 88, (syRandom() & 3) + 5);
        p->variant = i * -2;
    }
    {
        Uint8 *pixels = MapGridMetatileBuffer;

        // The sky: the glow gathers into the orb and rises, the circle of runes turns round it,
        // rings of fire fly out, rays burst and the ball falls; A or B skips to its landing.
        for (frame = 0; frame != CRUEL_RUIN_SKY_TICKS; frame++)
        {
            RENDER_MODEL *model;
            void         *verts;
            Sint32        shade;

            if ((PerWork.repeat & (KEY_A | KEY_B)) && frame < CRUEL_RUIN_BALL_LANDING_TICK)
            {
                frame = CRUEL_RUIN_BALL_LANDING_TICK;
            }
            if (frame == 4)
            {
                sySoundPlayStub(SE_SHIMMER);
            }
            if (frame == 40)
            {
                sySoundPlayStub(SE_CAST);
            }
            // A chime as each ring of fire flies out.
            if (frame == CRUEL_RUIN_FIRST_RING_TICK)
            {
                sySoundPlayStub(SE_DJINNI_SET);
            }
            if (frame == CRUEL_RUIN_FIRST_RING_TICK + CRUEL_RUIN_RING_INTERVAL)
            {
                sySoundPlayStub(SE_DJINNI_SET);
            }
            if (frame == CRUEL_RUIN_FIRST_RING_TICK + 2 * CRUEL_RUIN_RING_INTERVAL)
            {
                sySoundPlayStub(SE_DJINNI_SET);
            }
            if (frame == CRUEL_RUIN_FIRST_RING_TICK + 3 * CRUEL_RUIN_RING_INTERVAL)
            {
                sySoundPlayStub(SE_DJINNI_SET);
            }
            if (frame == CRUEL_RUIN_BURST_TICK)
            {
                sySoundPlayStub(SE_CLATTER);
            }
            // Six whooshes four ticks apart, the last as the ball of light appears.
            for (i = 0; i != 6; i++)
            {
                if (frame == CRUEL_RUIN_BALL_TICK - 20 + i * 4)
                {
                    sySoundPlayStub(SE_LAUNCH);
                }
            }
            if (frame == CRUEL_RUIN_BALL_LANDING_TICK)
            {
                sySoundPlayStub(SE_CRASH);
                state->shakeFrame = 16;
            }
            if (frame == 0)
            {
                btPaletteBrightenSavedBattleBg(0, 0, 0);
            }
            // Crimson: green down 12 levels over 28 ticks, red and blue down 4.
            if (frame == CRUEL_RUIN_SKY_CRIMSON_TICK)
            {
                fadeRed   = 0;
                fadeGreen = 0;
                fadeBlue  = 0;
                redStep   = -toFIXED(4) / 28;
                greenStep = -toFIXED(12) / 28;
                blueStep  = -toFIXED(4) / 28;
                fadeTicks = 28;
            }
            // The orange flash: red at its fullest, green up 8 and blue down 4, at once.
            if (frame == CRUEL_RUIN_BURST_TICK)
            {
                fadeRed   = toFIXED(RGB_LEVEL_MAX);
                fadeGreen = toFIXED(8);
                fadeBlue  = -toFIXED(4);
                redStep   = 0;
                greenStep = 0;
                blueStep  = 0;
                fadeTicks = 1;
            }
            // Greyish green, reached over 16 ticks.
            if (frame == CRUEL_RUIN_BURST_TICK + 4)
            {
                redStep   = (-toFIXED(1) - fadeRed) / 16;
                greenStep = (toFIXED(6) - fadeGreen) / 16;
                blueStep  = -fadeBlue / 16;
                fadeTicks = 16;
            }
            // Bright green over 8: red down 9, green up 13, blue down 5.
            if (frame == CRUEL_RUIN_SKY_GREEN_TICK)
            {
                redStep   = (-toFIXED(9) - fadeRed) / 8;
                greenStep = (toFIXED(13) - fadeGreen) / 8;
                blueStep  = (-toFIXED(5) - fadeBlue) / 8;
                fadeTicks = 8;
            }
            // Back to the orange of the flash over 16.
            if (frame == CRUEL_RUIN_SKY_GOLD_TICK)
            {
                redStep   = (toFIXED(RGB_LEVEL_MAX) - fadeRed) / 16;
                greenStep = (toFIXED(8) - fadeGreen) / 16;
                blueStep  = (-toFIXED(4) - fadeBlue) / 16;
                fadeTicks = 16;
            }
            if (fadeTicks > 0)
            {
                fadeTicks--;
                fadeRed   += redStep;
                fadeGreen += greenStep;
                fadeBlue  += blueStep;
                btPaletteBrightenSavedBattleBg(
                    FIXEDtoINT(fadeRed), FIXEDtoINT(fadeGreen), FIXEDtoINT(fadeBlue));
            }
            if (frame == CRUEL_RUIN_BURST_TICK)
            {
                syWordsFill(canvas, CANVAS_BYTES, CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
            }
            if (frame < CRUEL_RUIN_BURST_TICK)
            {
                Sint32 size  = CRUEL_RUIN_SKY_GLOW_SIZE;
                Sint32 y     = CRUEL_RUIN_SKY_GLOW_Y;
                Sint32 scale = toFIXED(2);

                if (frame <= 29)
                {
                    size -= frame * 4;
                }
                else
                {
                    size = 114 - frame * 3;
                }
                if (frame > 7)
                {
                    scale = toFIXED(9) / 4 - frame * (toFIXED(1) / 32);
                }
                if (scale < toFIXED(1) / 2)
                {
                    scale = toFIXED(1) / 2;
                }
                if (frame > 35)
                {
                    y = 20;
                }
                else if (frame > 19)
                {
                    y = (FIXEDtoINT(syCos(frame * (TRIG_TURN / 64) - TRIG_TURN * 5 / 16)
                                    * CRUEL_RUIN_SKY_GLOW_RISE))
                      + (CRUEL_RUIN_SKY_GLOW_Y - CRUEL_RUIN_SKY_GLOW_RISE);
                }
                if (size <= 7)
                {
                    size = 8;
                }
                if (frame > 67)
                {
                    size += (frame - 68) / 6;
                }
                btEffectDrawShadedCircles(state->sheet, size, scale);
                btCanvasBlitMirroredQuarters(state->sheet, 60, y, size);
            }
            if (frame >= CRUEL_RUIN_MOTE_TICK)
            {
                for (i = 0; i != CRUEL_RUIN_MOTES; i++)
                {
                    PARTICLE *p = &state->particles[CRUEL_RUIN_FIRST_MOTE + i];

                    if ((Uint32)p->variant < CRUEL_RUIN_MOTE_TICKS)
                    {
                        Sint32 radius = FIXEDtoINT(sySin(p->variant * (TRIG_TURN / 64)) * p->z);

                        draw[0](canvas,
                                state->sheet + CRUEL_RUIN_CIRCLES
                                    + CruelRuinCirclePictures[radius - 1],
                                p->x - radius,
                                p->y - radius * 2,
                                radius * 2,
                                radius * 4);
                    }
                    p->variant++;
                }
            }
            verts = syHeapAllocateEWRAM(32);
            model = btRenderAllocateModelList(1);
            {
                // Each ring shrinks into the distance as it flies, ringTick counting its ticks.
                Sint32 distance;
                Sint32 ringTick;
                texture.logWidth  = 7;
                texture.logHeight = 7;
                model->kind       = MODEL_SHADED_MAX;
                model->texture    = &texture;
                model->mesh       = BattleEffectLargeSquareMesh;
                model->vertices   = verts;
                texture.pixels    = pixels;
                shade             = 0;
                model->shade      = shade;
                i                 = shade;

                for (distance = frame * (toFIXED(1) / 2) - toFIXED(32),
                    ringTick  = frame - CRUEL_RUIN_FIRST_RING_TICK;
                     i != CRUEL_RUIN_RINGS;
                     distance -= toFIXED(5), i++, ringTick -= CRUEL_RUIN_RING_INTERVAL)
                {
                    if ((Uint32)ringTick < CRUEL_RUIN_RING_TICKS)
                    {
                        Sint32 ringScale = toFIXED(8) - distance;

                        syInitMatrix();
                        syTranslate(-toFIXED(4), -toFIXED(44), 0);
                        syScale(ringScale / 2, ringScale, ringScale);
                        syRotY(CruelRuinDiscYaws[i]);
                        syRotX(CruelRuinDiscPitches[i]);
                        btRenderTransformVertices(BattleEffectSquareCorners, verts, 4);
                        btRenderDrawModelList(model);
                    }
                }
            }
            // The fifth ring swells from the burst.
            step = frame - CRUEL_RUIN_BURST_TICK;
            if ((Uint32)step < CRUEL_RUIN_RING_TICKS)
            {
                Sint32 ringScale = step * (toFIXED(1) / 2);

                shade            = CRUEL_RUIN_RING_SHINE_TICKS * 8 - step * 8;
                if (shade > 0)
                {
                    shade = 0;
                }
                model->shade = shade;
                syInitMatrix();
                syTranslate(-toFIXED(4), -toFIXED(44), 0);
                syScale(ringScale >> 1, ringScale, ringScale);
                btRenderTransformVertices(BattleEffectSquareCorners, verts, 4);
                btRenderDrawModelList(model);
            }
            {
                Sint32 runeTick = frame - CRUEL_RUIN_RUNE_TICK;

                if ((Uint32)runeTick < CRUEL_RUIN_RUNE_TICKS)
                {
                    Sint32 runeScale = toFIXED(3) - runeTick * (toFIXED(1) / 32);

                    if (runeScale < toFIXED(1))
                    {
                        runeScale = toFIXED(1);
                    }
                    shade = -32;
                    if (runeTick <= 7)
                    {
                        shade = runeTick * 4 + MODEL_SHADE_INVISIBLE;
                    }
                    if (frame > 63)
                    {
                        shade = 224 - frame * 4;
                    }
                    model->shade     = shade;
                    texture.pixels   = RamMapMetatileBuffer + CRUEL_RUIN_RUNE_CIRCLE;
                    runeTick       <<= 9;
                    syInitMatrix();
                    syTranslate(-toFIXED(4), -toFIXED(44), 0);
                    syScale(runeScale, runeScale / 3, runeScale >> 1);
                    syRotZ(runeTick);
                    if (shade > MODEL_SHADE_INVISIBLE)
                    {
                        btRenderTransformVertices(BattleEffectSquareCorners, verts, 4);
                        btRenderDrawModelList(model);
                    }
                    texture.pixels    = state->sheet + CRUEL_RUIN_SWIRL;
                    texture.logWidth  = 6;
                    texture.logHeight = 6;
                    model->mesh       = BattleEffectSquareMesh;
                    if (frame > 63)
                    {
                        shade = frame * 4 + -320;
                        if (shade > 0)
                        {
                            shade = 0;
                        }
                        model->shade = shade;
                        syInitMatrix();
                        syTranslate(-toFIXED(4), -toFIXED(44), 0);
                        syScale(runeScale, runeScale >> 1, runeScale >> 1);
                        syRotZ(runeTick);
                        btRenderTransformVertices(BattleEffectSquareCorners, verts, 4);
                        btRenderDrawModelList(model);
                    }
                }
            }
            if (frame >= CRUEL_RUIN_BURST_TICK)
            {
                texture.logWidth  = 5;
                texture.logHeight = 2;
                texture.pixels    = state->sheet + CRUEL_RUIN_BAND_A;
                model->mesh       = BattleEffectSmallSquareMesh;
                model->kind       = MODEL_SHADED_MAX;
                shade             = -16;
                model->shade      = shade;
                for (i = 0; i != CRUEL_RUIN_RAYS; i++)
                {
                    PARTICLE *p = &state->particles[i];

                    if (p->variant >= 0)
                    {
                        Sint32 length = p->variant * (toFIXED(1) / 8);

                        if (length > CRUEL_RUIN_RAY_LENGTH_MAX)
                        {
                            length = CRUEL_RUIN_RAY_LENGTH_MAX;
                        }
                        syInitMatrix();
                        syTranslate(-toFIXED(4), -toFIXED(44), 0);
                        syScale(toFIXED(1) / 2, toFIXED(1), toFIXED(1) / 2);
                        syRotZ(p->z);
                        syScale(CRUEL_RUIN_RAY_WIDTH, length, toFIXED(1) / 2);
                        btRenderTransformVertices(BattleEffectBeamCorners, verts, 4);
                        btRenderDrawModelList(model);
                    }
                    p->variant++;
                }
                if (frame > CRUEL_RUIN_BALL_TICK + 3)
                {
                    EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_CLEAR, CANVAS_FILL_WORD(1));
                    btPaletteBrightenBgEntries(2, 2, 2);
                }
                if (frame >= CRUEL_RUIN_BALL_TICK)
                {
                    PARTICLE *ball     = &state->particles[CRUEL_RUIN_BALL_PARTICLE];
                    Sint32    ballSize = frame * 2 + -288;

                    if (ballSize > CRUEL_RUIN_BALL_SIZE)
                    {
                        ballSize = CRUEL_RUIN_BALL_SIZE;
                    }
                    if (frame == CRUEL_RUIN_BALL_TICK)
                    {
                        ball->x = toFIXED(128);
                        ball->y = -toFIXED(32);
                    }
                    if (frame <= CRUEL_RUIN_BALL_LANDING_TICK + 2)
                    {
                        ball->x += -toFIXED(8);
                        ball->y += toFIXED(16);
                        btEffectDrawShadedCircles(state->sheet, ballSize, toFIXED(1));
                        btCanvasBlitMirroredQuarters(state->sheet,
                                                     FIXED_INTEGER_PART(ball->x),
                                                     FIXED_INTEGER_PART(ball->y),
                                                     ballSize);
                    }
                    model->kind    = MODEL_SHADED_MAX;
                    shade          = 0;
                    model->shade   = shade;
                    texture.pixels = state->sheet + CRUEL_RUIN_BAND_B;
                    syInitMatrix();
                    syTranslate(ball->x - toFIXED(63), ball->y - toFIXED(64), 0);
                    syScale(toFIXED(1) / 2, toFIXED(1), toFIXED(1) / 2);
                    syRotZ(TRIG_TURN * 5 / 8);
                    syScale(ballSize * CRUEL_RUIN_STREAK_SCALE, toFIXED(2), toFIXED(1) / 2);
                    btRenderTransformVertices(CruelRuinStreakCorners, verts, 4);
                    btRenderDrawModelList(model);
                }
            }
            syHeapRelease(model);
            syHeapRelease(verts);
            if (state->shakeFrame > 0)
            {
                {
                    Sint32 shakeY     = syRandom() % 8 + 28;
                    BgScrollWork[1].y = shakeY;
                }
                state->shakeFrame--;
            }
            else
            {
                BgScrollWork[1].y = state->savedBg1Y;
            }
            btEffectCountDownBattlerTints();
            WAIT_TRANSFER(state);
            EFFECT_PRESENT_CANVAS(state);
        }
    }
    {
        Sint32 skipTicks = -1;
        Sint32 fadeStep  = 2;
        Uint8 *strip     = CRUEL_RUIN_STRIP_MESH;
        void  *verts;
        btRenderBuildQuadStrip(strip, 8, 16, CRUEL_RUIN_RIBBON_QUADS);
        for (k = 0; k != 2; k++)
        {
            Sint32 point;

            // Each point's two corners, the ribbon widening by 2 pixels a point along its second
            // half.
            for (point = 0; point != CRUEL_RUIN_RIBBON_POINTS; point++)
            {
                Sint32 width = CruelRuinPillarWidths[k];
                Sint8 *corner;
                Sint32 across;
                Sint32 height;
                Sint32 half;

                if (point > CRUEL_RUIN_RIBBON_QUADS / 2 - 1)
                {
                    width = width + (point - CRUEL_RUIN_RIBBON_QUADS / 2) * 2;
                }
                across = 0;
                {
                    Sint8 *cells = (Sint8 *)MapGridMetatileBuffer;
                    Sint32 cell  = k * CRUEL_RUIN_RIBBON_QUADS + k + point;

                    corner       = cells + cell * CRUEL_RUIN_RIBBON_POINT_BYTES;
                }
                height = 126 - point * 7;
                half   = width / 2;
                for (i = 0; i != 2; i++, across += width, corner += 4)
                {
                    corner[0] = height;
                    corner[1] = (FIXEDtoINT(sySin(point * CRUEL_RUIN_RIBBON_SWAY_STEP)
                                            * CruelRuinPillarSways[k]))
                              + across - half;
                    corner[2] = 0;
                }
            }
        }
        EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
        syWordsFill(canvas, CANVAS_BYTES, CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
        EFFECT_PRESENT_CANVAS(state);
        syWordsFill(canvas, CANVAS_BYTES, 0);
        REG_BG2CNT =
            BGCNT_PRIORITY(2) | BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS | BGCNT_SCREEN_BASE(7);
        btBackgroundLoadStub(BATTLE_BACKGROUND_FIXED, RESOURCE_VIOLET_SKY_BACKDROP, 0);
        btPaletteBrightenBattleBg(RGB_LEVEL_MAX, RGB_LEVEL_MAX, RGB_LEVEL_MAX);
        btResourceLoadAndDecompress(
            RESOURCE_GLOW_BAND_TEXTURE_B, state->sheet + CRUEL_RUIN_BAND_A, 0, 0);
        btResourceLoadAndDecompress(
            RESOURCE_PINK_BAR_SHEET, state->sheet + CRUEL_RUIN_PINK_BAR, 0, 0);
        btGraphicsLoadGreyRamp();
        {
            Uint8 *canopy = syResourceGetTableEntry(RESOURCE_FOREST_CANOPY_TILES);

            syWordsFill((void *)&OBJ_PLTT_COLOR(CRUEL_RUIN_CANOPY_PALETTE, 0),
                        PALETTE_BANK_BYTES,
                        COLOR_PAIR(RGB_WHITE));
            syDecompressTaggedLZ(canopy + PALETTE_BANK_BYTES, state->sheet);
        }
        {
            Sint32 row;
            for (row = 0; row != 2; row++)
            {
                Uint8       *src;
                RUIN_OBJECT *object;

                i   = 0;
                src = state->sheet + row * 8 * OBJ_32X32_4BPP_BYTES;
                for (; i != 8; i++)
                {
                    object = btEffectSpriteCreateWithTiles(CRUEL_RUIN_CANOPY_SIZE,
                                                           CRUEL_RUIN_CANOPY_SIZE,
                                                           OBJ_SIZE_32X32,
                                                           OBJ_PALETTE(CRUEL_RUIN_CANOPY_PALETTE));
                    state->sprites[row * CRUEL_RUIN_CANOPY_COLUMNS + i] = object;
                    // The sprite takes priority 1, in bits 2 and 3 of the high byte of its OAM
                    // attribute 2.
                    {
                        Sint32 high                 = object->attribute.bytes[1];
                        Uint8  priority             = high & ~(OBJ_PRIORITY(3) >> 8);
                        priority                   |= OBJ_PRIORITY(1) >> 8;
                        object->attribute.bytes[1]  = priority;
                    }
                    syWordsCopy((void *)OBJ_TILES(object), src, OBJ_32X32_4BPP_BYTES);
                    src += OBJ_32X32_4BPP_BYTES;
                }
                object = btEffectSpriteAcquire(CRUEL_RUIN_CANOPY_SIZE,
                                               CRUEL_RUIN_CANOPY_SIZE,
                                               OBJ_SIZE_32X32,
                                               OBJ_PALETTE(CRUEL_RUIN_CANOPY_PALETTE));
                state->sprites[row * CRUEL_RUIN_CANOPY_COLUMNS + 8] = object;
                syWordsCopy(
                    object, state->sprites[row * CRUEL_RUIN_CANOPY_COLUMNS], offsetof(SPR, lastNo));
                for (i = 0; i != 8; i++)
                {
                    state->particles[row * CRUEL_RUIN_CANOPY_COLUMNS + i].variant =
                        ((RUIN_OBJECT *)state->sprites[row * CRUEL_RUIN_CANOPY_COLUMNS + i])
                            ->attribute.bits.tile;
                }
            }
        }
        sySynch(1);
        // The sky, clearing from white through violet to gold, over the forest: the blasts, the
        // falling streaks and the two ribbons; A or B ends it early.
        frame = 0;
        while (1)
        {
            RENDER_MODEL *model;

            if ((PerWork.repeat & (KEY_A | KEY_B))
                && frame < CRUEL_RUIN_FOREST_TICKS - CRUEL_RUIN_FOREST_BRIGHTEN_TICKS
                && skipTicks == -1)
            {
                EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_BRIGHTEN, CANVAS_FILL_WORD(4));
                skipTicks  = CRUEL_RUIN_FOREST_BRIGHTEN_TICKS;
                REG_BG2CNT = BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS | BGCNT_SCREEN_BASE(7);
            }
            if (frame <= 17)
            {
                Sint32 green = RGB_LEVEL_MAX - frame * fadeStep;
                Sint32 red   = green;
                Sint32 blue  = RGB_LEVEL_MAX - (frame * fadeStep + frame);

                if (green < 0)
                {
                    red = 0;
                }
                if (green <= 5)
                {
                    green = 6;
                }
                if (blue < -18)
                {
                    blue = -18;
                }
                btPaletteBrightenSavedBattleBg(red, green, blue);
                if (frame <= 16)
                {
                    Uint16 *canopy = syResourceGetTableEntry(RESOURCE_FOREST_CANOPY_TILES);
                    Uint16 *dest   = (Uint16 *)&OBJ_PLTT_COLOR(CRUEL_RUIN_CANOPY_PALETTE, 0);
                    Sint32  add;

                    i   = 0;
                    add = 32 - frame * fadeStep;
                    for (; i != PALETTE_COLORS; i++, canopy++, dest++)
                    {
                        Sint32 cr = RGB_RED(*canopy) + add;
                        Sint32 cg = (Uint16)RGB_GREEN(*canopy) + add;
                        Sint32 cb = (Uint16)RGB_BLUE(*canopy) + add;

                        COLOR_LEVELS_CAP(cr, cg, cb);
                        *dest = RGB(cr, cg, cb);
                    }
                }
            }
            if (frame == 0)
            {
                REG_BG2CNT = BGCNT_PRIORITY(2) | BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS
                           | BGCNT_SCREEN_BASE(7);
            }
            if (frame == 75)
            {
                REG_BG2CNT = BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS | BGCNT_SCREEN_BASE(7);
            }
            if (frame == CRUEL_RUIN_FOREST_TICKS - CRUEL_RUIN_FOREST_BRIGHTEN_TICKS)
            {
                EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_BRIGHTEN, CANVAS_FILL_WORD(4));
            }
            verts = syHeapAllocateEWRAM(528);
            model = btRenderAllocateModelList(1);
            {
                Sint32 shade            = 0;
                streakTexture.logWidth  = 5;
                streakTexture.logHeight = 2;
                streakTexture.pixels    = state->sheet + CRUEL_RUIN_BAND_A;
                model->shade            = shade;
                model->mesh             = BattleEffectSmallSquareMesh;
                model->texture          = &streakTexture;
                model->vertices         = verts;
                model->kind             = MODEL_SHADED_MAX;
                for (i = 0; i != CRUEL_RUIN_BLASTS; i++)
                {
                    Sint32 blastTick = frame - CruelRuinBlastTicks[i];

                    if (blastTick == 0)
                    {
                        if (i == CRUEL_RUIN_BLASTS - 1)
                        {
                            sySoundPlayStub(SE_CRASH);
                        }
                        else
                        {
                            sySoundPlayStub(SE_CLATTER);
                        }
                        state->shakeFrame = 8;
                        syWordsFill(canvas, CANVAS_BYTES, CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
                    }
                    if ((Uint32)blastTick < CRUEL_RUIN_BLAST_TICKS)
                    {
                        Sint32 size = (FIXEDtoINT(sySin(blastTick * (TRIG_TURN / 32))
                                                  * CruelRuinBlastSizes[i]))
                                    + 2;

                        if (size > 1)
                        {
                            Sint32 x = CruelRuinBlastX[i] + blastTick * 8;
                            Sint32 y = CruelRuinBlastY[i];
                            Sint32 half;
                            Sint32 flags = EFFECT_CLIP_BOUNDS;

                            btEffectDrawShadedCircles(state->sheet, size, toFIXED(1));
                            EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED, flags, BLITTER_MAX);
                            half  = size / 2;
                            y    -= size;
                            ALT_BLITTER(canvas, state->sheet, x - half, y + 8, half, size);
                            syHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
                            flags = EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X;
                            EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED, flags, BLITTER_MAX);
                            ALT_BLITTER(canvas, state->sheet, x, y + 8, half, size);
                            syHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
                        }
                    }
                }
            }
            for (i = 0; i != CRUEL_RUIN_STREAKS; i++)
            {
                PARTICLE *p     = &state->particles[i + CRUEL_RUIN_FIRST_STREAK];
                Sint32    start = CruelRuinStreakStarts[i] >> 1;

                if (frame == 0)
                {
                    p->y       = frame;
                    p->variant = frame;
                    p->x       = toFIXED(CruelRuinStreakX[i]);
                }
                if (frame >= start && frame < start + 32)
                {
                    Sint32 size  = 0;
                    FIXED  px    = 0;
                    FIXED  py    = 0;
                    Sint32 angle = 0;
                    Sint32 scale = 0;
                    size         = CruelRuinStreakSizes[i];

                    if (p->y < toFIXED(CruelRuinStreakEndY[i]))
                    {
                        p->x -= toFIXED(CruelRuinStreakStepX[i]);
                        p->y += toFIXED(CruelRuinStreakStepY[i]);
                    }
                    else
                    {
                        p->variant++;
                    }
                    p->x += toFIXED(8);
                    syInitMatrix();
                    px = p->x - toFIXED(64);
                    py = p->y - toFIXED(64);
                    syTranslate(px, py, 0);
                    syScale(toFIXED(1) / 2, toFIXED(1), toFIXED(1) / 2);
                    angle = CruelRuinStreakRolls[i];
                    syRotZ(angle);
                    scale = size * CRUEL_RUIN_STREAK_SCALE;
                    syScale(scale, toFIXED(2), toFIXED(1) / 2);
                    btRenderTransformVertices(CruelRuinStreakCorners, verts, 4);
                    btEffectDrawShadedCircles(state->sheet, size, toFIXED(1));
                    btCanvasBlitMirroredQuarters(
                        state->sheet, FIXED_INTEGER_PART(p->x) - 1, FIXED_INTEGER_PART(p->y), size);
                    btRenderDrawModelList(model);
                }
            }
            streakTexture.logWidth  = 6;
            streakTexture.logHeight = 5;
            streakTexture.pixels    = state->sheet + CRUEL_RUIN_PINK_BAR;
            btRenderBuildQuadStrip(strip, 2, 32, CRUEL_RUIN_RIBBON_QUADS);
            model->mesh    = strip;
            model->kind    = MODEL_SHADED_MAX;
            model->scrollU = ~CRUEL_RUIN_RIBBON_SCROLL & TEXTURE_SCROLL_MASK;
            {
                Uint8 *cells = MapGridMetatileBuffer;
                Sint32 mask;

                for (i = 0, mask = TEXTURE_SCROLL_MASK; i != 2;
                     cells += CRUEL_RUIN_RIBBON_POINTS * CRUEL_RUIN_RIBBON_POINT_BYTES, i++)
                {
                    Sint32 ribbonTick = frame - i * CRUEL_RUIN_RIBBON_TICKS - 12;

                    if ((Uint32)ribbonTick < CRUEL_RUIN_RIBBON_TICKS)
                    {
                        Sint32 x;
                        Sint32 scroll;

                        // Each tick folds one more of the strip's quads to a point, from its
                        // first: every quad of the first ribbon, every other one of the second.
                        if (i == 0)
                        {
                            scroll         = ribbonTick * 2 + CRUEL_RUIN_RIBBON_SCROLL;
                            scroll         = mask & ~scroll;
                            model->scrollU = scroll;
                            if (ribbonTick <= CRUEL_RUIN_RIBBON_QUADS)
                            {
                                Uint8 *quad = strip + ribbonTick * CRUEL_RUIN_STRIP_QUAD_BYTES;
                                quad[0]     = i;
                                quad[1]     = i;
                                quad[2]     = i;
                            }
                        }
                        else
                        {
                            scroll         = ribbonTick * 4 + CRUEL_RUIN_RIBBON_SCROLL;
                            scroll         = mask & ~scroll;
                            model->scrollU = scroll;
                            {
                                Sint32 blank = 0;
                                if (ribbonTick < CRUEL_RUIN_RIBBON_QUADS / 2)
                                {
                                    Uint8 *quad =
                                        strip + ribbonTick * 2 * CRUEL_RUIN_STRIP_QUAD_BYTES;
                                    quad[0] = blank;
                                    quad[1] = blank;
                                    quad[2] = blank;
                                }
                            }
                        }
                        syInitMatrix();
                        x = -toFIXED(24);
                        if (ribbonTick >= 0)
                        {
                            x = toFIXED(ribbonTick) - toFIXED(24);
                        }
                        if (i == 0)
                        {
                            if (ribbonTick > CRUEL_RUIN_RIBBON_QUADS - 1)
                            {
                                x += INTtoFIXED((ribbonTick - CRUEL_RUIN_RIBBON_QUADS) * 7);
                            }
                        }
                        else if (ribbonTick > CRUEL_RUIN_RIBBON_QUADS / 2 - 1)
                        {
                            x += INTtoFIXED((ribbonTick - CRUEL_RUIN_RIBBON_QUADS / 2) * 7);
                        }
                        syTranslate(x, -toFIXED(16), 0);
                        syScale(CRUEL_RUIN_RIBBON_STRETCH, toFIXED(1), toFIXED(1) / 2);
                        if (i == 0)
                        {
                            syRotZ(-CRUEL_RUIN_FIRST_RIBBON_ROLL);
                        }
                        else
                        {
                            syRotZ(-(TRIG_TURN / 64));
                        }
                        btRenderTransformVertices(cells, verts, CRUEL_RUIN_RIBBON_POINTS * 2);
                        btRenderDrawModelList(model);
                    }
                }
            }
            syHeapRelease(model);
            syHeapRelease(verts);
            canopyScale  = CruelRuinUnitScale;
            place[3]     = 0;
            place[1]     = toFIXED(255);
            // The forest rushes by, a sprite's width every so often, when each sprite takes the
            // picture of the one before it.
            scrollX     += toFIXED(24);
            if (scrollX > toFIXED(CRUEL_RUIN_CANOPY_SIZE) - 1)
            {
                phase =
                    (phase + CRUEL_RUIN_CANOPY_PICTURE_COUNT - 1) % CRUEL_RUIN_CANOPY_PICTURE_COUNT;
                scrollX -= toFIXED(CRUEL_RUIN_CANOPY_SIZE);
            }
            BgScrollWork[1].x -= 8;
            for (j = 0; j != 2; j++)
            {
                Sint32 row  = j * CRUEL_RUIN_CANOPY_COLUMNS;
                void **last = &state->sprites[row + CRUEL_RUIN_CANOPY_COLUMNS - 1];

                for (i = 0; i != CRUEL_RUIN_CANOPY_COLUMNS; i++)
                {
                    Sint32 mask   = ~OBJ_TILE_MASK;
                    Sint32 offset = CRUEL_RUIN_CANOPY_CYCLE_BIAS;
                    Sint32 tile   = i + offset + phase;
                    Sint32 v;
                    Sint32 x;

                    place[0] = toFIXED(i * CRUEL_RUIN_CANOPY_SIZE) + scrollX;
                    place[2] = toFIXED(121) + toFIXED(j * CRUEL_RUIN_CANOPY_SIZE);
                    // FAKEMATCH(dead): a store both arms below overwrite.
                    if (i == 300 && row == j && last == 0)
                        step = 0;
                    // The sprite's picture: tile % CRUEL_RUIN_CANOPY_PICTURE_COUNT, the last sprite
                    // taking the one before the first's.
                    if (i == CRUEL_RUIN_CANOPY_COLUMNS - 1)
                    {
                        object = *last;
                        // FAKEMATCH(temporary): cycle and cycleStart, the
                        // * modulo by CRUEL_RUIN_CANOPY_PICTURE_COUNT written
                        // * out.
                        {
                            Sint32 cycle = phase
                                         + (CRUEL_RUIN_CANOPY_CYCLE_BIAS
                                            + CRUEL_RUIN_CANOPY_PICTURE_COUNT - 1);
                            Sint32 cycleStart = cycle;
                            if (cycle < 0)
                                cycleStart = cycle + (CRUEL_RUIN_CANOPY_PICTURE_COUNT - 1);
                            cycleStart >>= 3;
                            cycleStart <<= 3;
                            step         = cycle - cycleStart;
                        }
                    }
                    else
                    {
                        // FAKEMATCH(temporary): j * CRUEL_RUIN_CANOPY_COLUMNS
                        // * written again for the row.
                        {
                            Sint32 m  = j * CRUEL_RUIN_CANOPY_COLUMNS;
                            m        += i;
                            object    = state->sprites[m];
                        }
                        // FAKEMATCH(temporary): phase + i, held for the
                        // * negative case.
                        {
                            Sint32 next       = phase + i;
                            Sint32 cycleStart = tile;
                            if (tile < 0)
                                cycleStart = next
                                           + (CRUEL_RUIN_CANOPY_CYCLE_BIAS
                                              + CRUEL_RUIN_CANOPY_PICTURE_COUNT - 1);
                            cycleStart >>= 3;
                            cycleStart <<= 3;
                            step         = tile - cycleStart;
                        }
                    }
                    v                     = state->particles[row + step].variant & OBJ_TILE_MASK;
                    x                     = object->attribute.all & mask;
                    object->attribute.all = x | v;
                    if (place[0] > toFIXED(256) - 1)
                    {
                        place[0] -= toFIXED(288);
                    }
                    fdRenderApplyProjectedPlacementStub(
                        state->sprites[j * CRUEL_RUIN_CANOPY_COLUMNS + i],
                        place,
                        (Sint32 *)&canopyScale,
                        0);
                }
            }
            btEffectCountDownBattlerTints();
            WAIT_TRANSFER(state);
            if (state->shakeFrame > 0)
            {
                {
                    Sint32 shakeY     = syRandom() % 8 + 28;
                    BgScrollWork[1].y = shakeY;
                }
                state->shakeFrame--;
            }
            else
            {
                BgScrollWork[1].y = state->savedBg1Y;
            }
            EFFECT_PRESENT_CANVAS(state);
            frame++;
            if (frame == CRUEL_RUIN_FOREST_TICKS)
            {
                break;
            }
            if (skipTicks > 0 && --skipTicks == 0)
            {
                break;
            }
        }
    }
    BgScrollWork[1].x = savedScroll;
    backdrop->busy    = 0;
    {
        BATTLE_STATE *battle = RamHeapSlots->battleState;

        BgScrollWork[1].y    = BATTLE_BACKGROUND_SCROLL_Y;
        btBackgroundLoadStub(BATTLE_BACKGROUND_FIXED, battle->bg, BACKGROUND_DARKENED_LEVEL);
    }
    sySynch(1);
    ProjectionWork.centerY = BATTLE_PROJECTION_CENTER_Y;
    sySoundPlayStub(SOUND_FADE_OUT_ACTION_SE);
    for (i = 0; i != CRUEL_RUIN_CANOPY_SPRITES; i++)
    {
        fdSpriteDestroyStub(state->sprites[i]);
    }
    syPaletteLoadBasicSpriteColors();
    syDMAXCopy((const void *)OBJ_PLTT,
               (void *)&BG_PLTT_COLOR(BASIC_COLORS_PALETTE, 0),
               DMA_COPY_HALFWORDS(16),
               REG_DMA3);
    BG_PLTT_COLOR(BASIC_COLORS_PALETTE, TEXT_BACKGROUND_COLOR) =
        BG_PLTT_COLOR(WINDOW_PALETTE, WINDOW_BACKGROUND_COLOR);
    EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_DARKEN, CANVAS_FILL_WORD(2));
    syWordsFill(canvas, CANVAS_BYTES, CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
    REG_BG2CNT                       = BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS | BGCNT_SCREEN_BASE(7);
    args->targets[args->targetCount] = BATTLE_UNIT_LIST_END;
    btActorSpawnObjectsForListStub(args->targets, 0);
    btResourceLoadAndDecompress(
        RESOURCE_GLOW_BAND_TEXTURE_B, state->sheet + CRUEL_RUIN_BURST_BAND, 0, 0);
    REG_BLDALPHA = EFFECT_BLEND_ADD;
    for (i = 0; i != CRUEL_RUIN_SWEEP_SIZE; i++)
    {
        Sint32 level = i / 2;

        if (level > CANVAS_LEVEL_BRIGHTEST)
        {
            level = CANVAS_LEVEL_BRIGHTEST;
        }
        for (j = 0; j != CRUEL_RUIN_SWEEP_SIZE; j++)
        {
            state->sheet[i + j * CRUEL_RUIN_SWEEP_SIZE] = level;
        }
    }
    // The ball falls on the foes, who darken to silhouettes as the wall of light sweeps over them.
    for (frame = 0; frame != 140; frame++)
    {
        Sint32 grey  = frame - 80;
        Sint32 blue  = RGB(0, 0, grey);
        Sint32 green = RGB(0, grey, 0);

        if (frame == 0)
        {
            for (i = 0; i != args->targetCount; i++)
            {
                btEffectTintBattler(args->targets[i], SPRITE_COLOR_NORMAL, TINT_KEEP, i, 16);
            }
        }
        if (frame == 127)
        {
            EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);
        }
        if (frame == 107)
        {
            syWordsFill(canvas, CANVAS_BYTES, CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
        }
        if (frame > 107)
        {
            EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_DARKEN, CANVAS_FILL_WORD(2));
            btPaletteBrightenSavedBattleBg(0, 0, 0);
        }
        if (frame == 32)
        {
            sySoundPlayStub(SE_SPIN);
        }
        if (frame == 48)
        {
            state->shakeFrame = 90;
            sySoundPlayStub(SE_CRASH);
        }
        if (frame == 72)
        {
            sySoundPlayStub(SE_BANE_ESCAPE);
        }
        if (frame <= 109)
        {
            RENDER_MODEL *model;
            void         *verts;

            // The battle background warms, then whitens.
            if (frame > 31)
            {
                Sint32 warmth    = (frame - 32) / 4;
                Sint32 blueLevel = 0;

                if (frame > 47)
                {
                    blueLevel = (frame - 48) / 2;
                }
                btPaletteBrightenBattleBg(warmth, warmth / 2, blueLevel);
            }
            if ((Uint32)(frame - 80) <= 31)
            {
                Uint32  color;
                Uint16 *dest = (Uint16 *)&OBJ_PLTT_COLOR(0, 1);

                i            = 0;
                color        = blue | green | (frame - 80);
                for (; i != CRUEL_RUIN_SPRITE_COLORS - 1; i++)
                {
                    *dest++ = color;
                }
            }
            else if (frame > 47)
            {
                btColorBufferScaleStub(
                    (void *)OBJ_PLTT, (void *)OBJ_PLTT, toFIXED(15) / 16, CRUEL_RUIN_SPRITE_COLORS);
            }
            if (frame > 47)
            {
                draw[0](canvas,
                        state->sheet,
                        216 - frame * 2,
                        0,
                        CRUEL_RUIN_SWEEP_SIZE,
                        CRUEL_RUIN_SWEEP_SIZE);
            }
            verts = syHeapAllocateEWRAM(32);
            model = btRenderAllocateModelList(1);
            {
                Sint32 shade           = 0;
                burstTexture.logWidth  = 5;
                burstTexture.logHeight = 2;
                burstTexture.pixels    = state->sheet + CRUEL_RUIN_BURST_BAND;
                model->shade           = shade;
                model->mesh            = BattleEffectSmallSquareMesh;
                model->texture         = &burstTexture;
                model->vertices        = verts;
                model->kind            = MODEL_SHADED_MAX;
            }
            if (frame > 31)
            {
                PARTICLE *ball     = &state->particles[CRUEL_RUIN_BALL_PARTICLE];
                Sint32    ballSize = frame * 2 - 32;

                if (ballSize > CRUEL_RUIN_BALL_SIZE)
                {
                    ballSize = CRUEL_RUIN_BALL_SIZE;
                }
                if (frame == 32)
                {
                    ball->x = toFIXED(128);
                    ball->y = -toFIXED(32);
                }
                if (frame <= 43)
                {
                    ball->x += -toFIXED(8);
                    ball->y += toFIXED(16);
                    btEffectDrawShadedCircles(
                        state->sheet + CRUEL_RUIN_BURST_CIRCLE, ballSize, toFIXED(1));
                    btCanvasBlitMirroredQuarters(state->sheet + CRUEL_RUIN_BURST_CIRCLE,
                                                 FIXED_INTEGER_PART(ball->x),
                                                 FIXED_INTEGER_PART(ball->y),
                                                 ballSize);
                }
                syInitMatrix();
                syTranslate(ball->x - toFIXED(63), ball->y - toFIXED(64), 0);
                syScale(toFIXED(1) / 2, toFIXED(1), toFIXED(1) / 2);
                syRotZ(TRIG_TURN * 5 / 8);
                syScale(ballSize * CRUEL_RUIN_STREAK_SCALE, toFIXED(2), toFIXED(1) / 2);
                btRenderTransformVertices(CruelRuinStreakCorners, verts, 4);
                btRenderDrawModelList(model);
            }
            syHeapRelease(model);
            syHeapRelease(verts);
        }
        // The camera shakes, less every ten ticks from tick 111.
        {
            Sint32 shake = 8;

            if (frame > 130)
            {
                shake = 2;
            }
            else if (frame > 120)
            {
                shake = 4;
            }
            else if (frame > 110)
            {
                shake = 6;
            }
            btCameraShake(shake, shake);
        }
        EFFECT_PRESENT_CANVAS(state);
    }
    syPaletteLoadBasicSpriteColors();
    EFFECT_FINISH_CANVAS_ONE_BLITTER();
}
