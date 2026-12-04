// The body of Thunder Mine and Earth Force, then Megaera and Void Beam.

#include "../battle_effect_internal.h"

// Thunder Mine's sparks, in EXTRA_PARTICLES: those cleared, and of them those
// that burst out as the ball arrives.
#define BALL_LIGHTNING_SPARKS_CLEARED   512
#define BALL_LIGHTNING_SPARK_COUNT      128
// The canvas row Thunder Mine's sparks bounce at.
#define BALL_LIGHTNING_SPARK_FLOOR      111

// Where TornadoSheet is decoded in the effect's pictures, for its glints.
#define BALL_LIGHTNING_TORNADO_PICTURES 2048
// The bolts' four pictures (LightningBoltSheet), each copied into the middle of
// a 32x128 picture, after the glints: a bolt is drawn as a column textured with
// a picture.
#define BALL_LIGHTNING_BOLT_PICTURES                                           \
    (BALL_LIGHTNING_TORNADO_PICTURES + GLINT_SET_BYTES)
#define BALL_LIGHTNING_BOLT_PICTURE_COUNT  4
#define BALL_LIGHTNING_BOLT_PICTURE_WIDTH  32
#define BALL_LIGHTNING_BOLT_PICTURE_HEIGHT 128
#define BALL_LIGHTNING_BOLT_PICTURE_INSET                                      \
    ((BALL_LIGHTNING_BOLT_PICTURE_WIDTH - LIGHTNING_BOLT_WIDTH) / 2)
// The bolts of lightning set up, and of them those drawn, each for eight ticks
// from the tick of its number.
#define BALL_LIGHTNING_BOLTS_SET_UP 63
#define BALL_LIGHTNING_BOLTS        40

#define BALL_LIGHTNING_TICKS        50
// The ball's size, which grows two pixels a tick from 16 to this.
#define BALL_LIGHTNING_SIZE         48
#define EARTH_FORCE_BALL_SIZE       64

// The body of Thunder Mine and Earth Force: ball lightning. Thunder Mine's ball
// of light grows at the caster as bolts of lightning crackle out of it all
// round, and crosses to the target; Earth Force's dark ball, rimmed in magenta,
// with bolts of lightning inside it, grows as it falls from above the caster
// onto the target. As it arrives the screen flashes white and the target is
// hurled away, and Thunder Mine's ball bursts into sparks that bounce.
void btEffectRunBallLightning(BATTLE_EFFECT_PARM *args, Sint32 mode)
{
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    Sint32               tick;
    // LEFTOVER(frame): draw[1], the idle half of the pair; as one
    // DRAW_RECTANGLE.
    DRAW_RECTANGLE       draw[2];
    Uint8               *sprites;
    Sint32               ballSize;
    Sint32               flightTicks;
    Sint32               sparkFloor;
    Sint32               x;
    Sint32               y;
    SCREEN_POINT         target;
    SCREEN_POINT         src;
    MODEL_TEXTURE        texture;
    RENDER_MODEL        *model;
    PARTICLE            *ball;
    PARTICLE            *bolt;
    // The sparks as the ball bursts into them, and as they bounce.
    PARTICLE            *spark;
    PARTICLE            *bouncingSpark;
    void                *vertices;
    Sint32               i;
    Sint32               row;
    Uint8               *buf;

    state   = RamHeapSlots->battleEffect;
    canvas  = RamHeapSlots->battleCanvas;
    sprites = RamHeapSlots->battleSheet;
    buf     = RamMapMetatileBuffer;
    btEffectStartCanvasLayer(BGCNT_PRIORITY(1));
    if (mode == BALL_LIGHTNING_THUNDER_MINE)
    {
        REG_BLDALPHA = EFFECT_BLEND_ADD;
    }
    else
    {
        REG_BLDALPHA = BLEND_ALPHA(BLEND_WEIGHT_MAX, BLEND_WEIGHT_MAX / 2);
    }
    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_MAX);
    draw[0]  = RamHeapSlots->ramCode;
    ballSize = 0;
    btResourceLoadAndDecompress(RESOURCE_TORNADO_SHEET,
                                state->sheet + BALL_LIGHTNING_TORNADO_PICTURES,
                                1,
                                0);
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, sprites, 0, 0);
    btResourceLoadAndDecompress(RESOURCE_LIGHTNING_BOLT_SHEET, buf, 1, 1);
    if (mode == BALL_LIGHTNING_EARTH_FORCE)
    {
        slWordsCopy((void *)BG_PLTT,
                    slResourceGetTableEntry(RESOURCE_VIOLET_PALETTE_C),
                    SHEET_PALETTE_BYTES);
    }

    slWordsClearEntry(state->sheet + BALL_LIGHTNING_BOLT_PICTURES,
                      BALL_LIGHTNING_BOLT_PICTURE_COUNT
                          * PICTURE_BYTES(BALL_LIGHTNING_BOLT_PICTURE));
    for (i = 0; i != BALL_LIGHTNING_BOLT_PICTURE_COUNT; i++)
    {
        for (row = 0; row != LIGHTNING_BOLT_HEIGHT; row++)
        {
            Sint32 column;

            for (column = 0; column != LIGHTNING_BOLT_WIDTH; column++)
            {
                state->sheet[BALL_LIGHTNING_BOLT_PICTURES
                             + BALL_LIGHTNING_BOLT_PICTURE_INSET
                             + i * PICTURE_BYTES(BALL_LIGHTNING_BOLT_PICTURE)
                             + row * BALL_LIGHTNING_BOLT_PICTURE_WIDTH
                             + column] =
                    buf[i * LIGHTNING_BOLT_PICTURE_BYTES
                        + row * LIGHTNING_BOLT_WIDTH + column];
            }
        }
    }
    if (mode == BALL_LIGHTNING_THUNDER_MINE)
    {
        EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
    }
    else
    {
        EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_CLEAR, 0);
    }
    slSetEvent(btEffectTransferCanvas, EVENT_PASS_VBLANK);
    // The ticks the ball takes to reach the target.
    if (mode == BALL_LIGHTNING_THUNDER_MINE)
    {
        flightTicks = 24;
        // Only Thunder Mine's sparks bounce; Earth Force's ball bursts into
        // none, and leaves the floor unset.
        sparkFloor  = BALL_LIGHTNING_SPARK_FLOOR;
    }
    else
    {
        flightTicks = 40;
    }

    for (tick = 0; tick != BALL_LIGHTNING_TICKS; tick++)
    {
        ball = state->particles;
        if (tick == 0)
        {
            btEffectPosProjectBattler(args->user, &src);
            btEffectPosProjectBattler(args->targets[0], &target);
            if (mode == BALL_LIGHTNING_THUNDER_MINE)
            {
                ball->x         = toFIXED(src.x);
                ball->y         = INTtoFIXED(src.y - 32);
                ball->velocityX = (toFIXED(target.x) - ball->x) / flightTicks;
            }
            else
            {
                if (args->side == EFFECT_SIDE_ENEMIES)
                {
                    ball->x = INTtoFIXED(src.x - 32);
                }
                else
                {
                    ball->x = INTtoFIXED(src.x + 32);
                }
                ball->y = INTtoFIXED(src.y - 80);
                ball->velocityX =
                    (INTtoFIXED(target.x - 32) - ball->x) / flightTicks;
            }
            ball->velocityY =
                (INTtoFIXED(target.y - 32) - ball->y) / flightTicks;
            slSoundPlayStub(SE_RISE_WITH_SPARKS);
            // Each bolt turns its own way at its own speed, on a picture of its
            // own.
            for (i = 0, bolt = &state->particles[1];
                 i != BALL_LIGHTNING_BOLTS_SET_UP;
                 i++, bolt++)
            {
                bolt->z         = slRandom();
                bolt->velocityZ = (slRandom() & 255) + 128;
                if (slRandom() & 1)
                {
                    bolt->velocityZ = -bolt->velocityZ;
                }
                bolt->variant = slRandom() & 3;
            }
            // UB: the variants are cleared through one Sint32 pointer stepped a
            // whole step at a time, past the step's scalar members.
#if FIX_POINTER_OUTSIDE_OBJECT
            for (i = 0; i != BALL_LIGHTNING_SPARKS_CLEARED; i++)
                EXTRA_PARTICLES[i].variant = -1;
#else
            {
                Sint32 *variant = &EXTRA_PARTICLES[0].variant;

                for (i = 0; i != BALL_LIGHTNING_SPARKS_CLEARED; i++)
                {
                    *variant  = -1;
                    variant  += sizeof(PARTICLE) / sizeof(Sint32);
                }
            }
#endif
        }

        if (tick == flightTicks)
        {
            Sint32 n;

            for (n = 0, spark = EXTRA_PARTICLES;
                 n != BALL_LIGHTNING_SPARK_COUNT;
                 n++, spark++)
            {
                Sint32 angle;
                Sint32 speed;

                spark->x         = ball->x / 2;
                spark->y         = ball->y;
                angle            = slRandom();
                speed            = slRandom() % 400 + 32;
                spark->velocityX = (slSin(angle) * speed) >> 7;
                spark->velocityY = (slCos(angle) * speed) >> 6;
                spark->variant   = (slRandom() & 7) + 16;
            }
            slWordsFillEntry(canvas,
                             CANVAS_VIEW_BYTES,
                             CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
            state->shakeFrame = 16;
            btMotionApplyKnockbackStub(args->targets[0], KNOCKBACK_HURL);
            btEffectTintBattler(
                args->targets[0], SPRITE_COLOR_WHITE, POSE_DAMAGE, 0, 8);
            if (mode == BALL_LIGHTNING_THUNDER_MINE)
            {
                EFFECT_SHOW_DAMAGE(SE_CRASH);
            }
            else
            {
                EFFECT_SHOW_DAMAGE(HIT_SOUND_NONE);
                slSoundPlayStub(SE_CRASH);
            }
        }

        // The ball, growing, with four glints about it; Earth Force's ball is a
        // shaded disc turned over, dark inside a bright rim.
        if (tick <= flightTicks)
        {
            Sint32 largest;

            ball->variant++;
            x = FIXEDtoINT(ball->x) >> 1;
            y = FIXEDtoINT(ball->y);
            if (mode == BALL_LIGHTNING_THUNDER_MINE)
            {
                ballSize = tick * 2 + 16;
                largest  = BALL_LIGHTNING_SIZE;
            }
            else
            {
                ballSize = tick * 2 + 16;
                largest  = EARTH_FORCE_BALL_SIZE;
            }
            if (ballSize > largest)
            {
                ballSize = largest;
            }
            else
            {
                btEffectDrawShadedDiscQuarter(
                    buf, ballSize, toFIXED(2673) / 2048);
                if (mode == BALL_LIGHTNING_EARTH_FORCE)
                {
                    for (i = 0; i != ballSize * ballSize / 2; i++)
                    {
                        if (buf[i] != 0)
                        {
                            buf[i] = CANVAS_LEVEL_BRIGHTEST + 1 - buf[i];
                        }
                    }
                }
            }
            btCanvasBlitMirroredQuarters(buf, x, y, ballSize);
            for (i = 0; i != 4; i++)
            {
                // DEAD: i runs 0 to 3, so the mask changes nothing; the ROM
                // keeps the and.
                Sint32 picture = i & 3;
                Sint32 half    = ballSize / 2;
                Sint32 angle   = slRandom();
                Sint32 glintX  = x + (FIXEDtoINT(slSin(angle) * half))
                              - (BattleEffectGlintPictureWidths[picture] >> 1);
                Sint32 glintY = y + (FIXEDtoINT(slCos(angle) * half))
                              - (BattleEffectGlintPictureHeights[picture] >> 1);
                Sint32 flags =
                    EFFECT_CLIP_BOUNDS | BoltTrailGlintFlips[slRandom() & 3];
                EFFECT_LOAD_BLITTER(
                    HEAP_SLOT_RAM_CODE_PAIRED, flags, BLITTER_MAX);
                (RamHeapSlots->ramCodePaired)(
                    canvas,
                    state->sheet + BALL_LIGHTNING_TORNADO_PICTURES
                        + BattleEffectGlintPictures[picture],
                    glintX,
                    glintY,
                    BattleEffectGlintPictureWidths[picture],
                    BattleEffectGlintPictureHeights[picture]);
                slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
            }
            btParticleAdvanceWithGravity2D(ball, PARTICLE_DAMPING_NONE, 0);
        }

        // Thunder Mine's sparks bounce, each drawn at eight steps of its flight
        // a tick, so that it streaks.
        if (mode == BALL_LIGHTNING_THUNDER_MINE && tick >= flightTicks)
        {
            for (i = 0, bouncingSpark = EXTRA_PARTICLES;
                 i != BALL_LIGHTNING_SPARKS_CLEARED;
                 i++, bouncingSpark++)
            {
                if (bouncingSpark->variant >= 0)
                {
                    Sint32 size = (bouncingSpark->variant >> 3) + 2;
                    Sint32 step;

                    for (step = 0; step != 8; step++)
                    {
                        draw[0](canvas,
                                sprites + BattleEffectMotePictures[size - 1],
                                (FIXEDtoINT(bouncingSpark->x)) - size / 2,
                                (FIXEDtoINT(bouncingSpark->y)) - size,
                                size,
                                size * 2);
                        btParticleAdvanceWithGravity2D(
                            bouncingSpark, 62, toFIXED(1) / 128);
                    }
                    if ((FIXEDtoINT(bouncingSpark->y)) > sparkFloor)
                    {
                        bouncingSpark->velocityY =
                            -bouncingSpark->velocityY * 48 / DAMPING_SCALE;
                    }
                    bouncingSpark->variant--;
                }
            }
        }

        // The bolts of lightning about the ball, each shown for eight ticks:
        // dimmed a quarter on its first, whole for three, then fading.
        if (tick <= flightTicks)
        {
            vertices          = slHeapAllocateEWRAM(32);
            model             = btRenderAllocateModelList(1);
            texture.logWidth  = 5;
            texture.logHeight = 7;
            // DEAD: both kinds are overwritten by the MODEL_SHADED_MAX below;
            // the ROM keeps the test and both stores.
            if (mode == BALL_LIGHTNING_THUNDER_MINE)
            {
                model->kind = MODEL_SHADED_MAX;
            }
            else
            {
                model->kind = MODEL_SHADED;
            }
            model->kind     = MODEL_SHADED_MAX;
            model->texture  = &texture;
            model->mesh     = BattleEffectColumnMesh;
            model->vertices = vertices;
            for (i = 0, bolt = &state->particles[1]; i != BALL_LIGHTNING_BOLTS;
                 i++, bolt++)
            {
                Sint32 shade;

                if (tick < i || tick >= i + 8)
                {
                    continue;
                }
                shade = 0;
                if (tick == i)
                {
                    shade = MODEL_SHADE_INVISIBLE / 4;
                }
                else if (tick >= i + 4)
                {
                    Sint32 fade = (tick - i) * 16 - 64;

                    shade       = -fade;
                }
                texture.pixels =
                    state->sheet + BALL_LIGHTNING_BOLT_PICTURES
                    + bolt->variant
                          * PICTURE_BYTES(BALL_LIGHTNING_BOLT_PICTURE);
                model->shade = shade;
                slInitMatrix();
                slTranslate(
                    ball->x / 2 - toFIXED(64), ball->y - toFIXED(64), 0);
                slRotZ(bolt->z);
                bolt->z += bolt->velocityZ;
                if (mode == BALL_LIGHTNING_THUNDER_MINE)
                {
                    slScale(toFIXED(4), toFIXED(1), toFIXED(1));
                    btRenderTransformVertices(
                        BattleEffectTaperedBeamCorners, vertices, 4);
                }
                else
                {
                    slScale(ballSize * (toFIXED(1) / 32),
                            ballSize * 312,
                            toFIXED(1));
                    btRenderTransformVertices(
                        BattleEffectBeamCorners, vertices, 4);
                }
                btRenderDrawModelList(model);
            }
            slHeapRelease(model);
            slHeapRelease(vertices);
        }
        btCameraShake(4, 4);
        EFFECT_END_TICK(state);
    }
    EFFECT_FINISH_CANVAS_ONE_BLITTER();
}

// Megaera's sparks and sparkles, in PARTICLES.
#define MEGAERA_SPARK_COUNT 512
// Megaera's glints, bolts of lightning and sparkles, in the map cell buffer
// from its second 16 KB on.
#define MEGAERA_PICTURES    (RamMapMetatileBuffer + 16384)
extern const SCALE MegaeraUnitScale;

// Where FlashBurstSheet, LightningBoltSheet and SparkleDots are decoded in the
// effect's pictures.
#define MEGAERA_FLASH_BURST_PICTURES    14336
#define MEGAERA_LIGHTNING_BOLT_PICTURES GLINT_SET_BYTES
#define MEGAERA_SPARKLE_DOTS_PICTURES   11798

#define MEGAERA_TICKS                   170
// Two swords fall point down among the foes, the second 16 ticks after the
// first, each landing at MEGAERA_SWORD_GROUND_Y with a flash, a bolt of
// lightning and a burst of sparks that fall back and go out below
// MEGAERA_SPARK_FLOOR. A sword's picture is 64x64 in 256 colours: as it lands,
// its bottom row of tiles, the point, is cleared, so it stands buried.
#define MEGAERA_SWORDS                  2
#define MEGAERA_SWORD_GROUND_Y          132
#define MEGAERA_SWORD_POINT_BYTES       (64 * 8)
#define MEGAERA_SPARK_FLOOR             104
// Each sword's bolt of lightning reaches down the canvas to this row, where its
// sparks burst.
#define MEGAERA_BOLT_HEIGHT             112
// From MEGAERA_FIRE_TICK the field bursts into flame: two columns of fiery
// streaks (WhirlBeamSheet's three 96x64 pictures) sway over it while billows of
// fire rise, the burst's pictures from its third, four ticks each.
#define MEGAERA_FIRE_TICK               64
#define WHIRL_BEAM_WIDTH                96
#define WHIRL_BEAM_HEIGHT               64
#define MEGAERA_BILLOWS_SET_UP          32
#define MEGAERA_BILLOWS                 24
#define MEGAERA_BILLOW_TICKS            16
#define MEGAERA_BILLOW_PICTURES                                                \
    (MEGAERA_FLASH_BURST_PICTURES + 2 * PICTURE_BYTES(FLASH_BURST))
// Particles given a place and a delay that nothing reads, as Nereid's are.
#define MEGAERA_UNREAD_FIRST      24
#define MEGAERA_UNREAD_COUNT      16
// Megaera swoops in across the foes at MEGAERA_SWOOP_TICK, trailing sparkles
// for MEGAERA_TRAIL_TICKS; each sparkle twinkles for MEGAERA_SPARKLE_TICKS.
#define MEGAERA_SWOOP_TICK        108
#define MEGAERA_TRAIL_TICKS       24
#define MEGAERA_SPARKLE_TICKS     36
// The fire's columns sway on into the swoop's first four ticks.
#define MEGAERA_COLUMNS_LAST_TICK (MEGAERA_SWOOP_TICK + 3)
// The fire crackles (SE_HEAVY_IMPACT) MEGAERA_CRACKLES times,
// MEGAERA_CRACKLE_GAP ticks apart, the last a tick before the fire cools: from
// MEGAERA_COOL_TICK its colours (RESOURCE_ORANGE_PALETTE_B) step toward
// RESOURCE_TAN_PALETTE and the flames pale away as Megaera swoops in.
#define MEGAERA_CRACKLE_TICK      75
#define MEGAERA_CRACKLES          8
#define MEGAERA_CRACKLE_GAP       4
#define MEGAERA_COOL_TICK         104
// The foes take their damage as Megaera's swoop slows over them, 22 ticks
// before she bursts.
#define MEGAERA_DAMAGE_TICK       148

// Megaera: two swords fall point down among the foes, each with a flash, a bolt
// of lightning and a burst of sparks; then the field bursts into flame, and
// Megaera swoops in across the foes in a trail of sparkles, and bursts on them.
// Holding A or B after tick 10 skips to the swoop.
void btEffectRunMegaera(BATTLE_EFFECT_PARM *args)
{
    void                *canvas;
    BATTLE_EFFECT_STATE *state;
    Sint32               tick;
    Uint8               *sprites;
    DRAW_RECTANGLE      *rects;
#if FIX_UNINITIALIZED_READ
    VECTOR2 pos      = {0, 0};
    VECTOR2 velocity = {0, 0};
#else
    VECTOR2              pos;
    VECTOR2              velocity;
#endif
    DRAW_RECTANGLE       blitters[2];
    SCALE                scale;
    Sint32               placement[4];
    PARTICLE            *particle;
    Uint8               *pictures;
    Sint32               i;
    Sint32               j;

    canvas   = RamHeapSlots->battleCanvas;
    state    = RamHeapSlots->battleEffect;
    sprites  = RamHeapSlots->battleSheet;
    pictures = MEGAERA_PICTURES;
    btEffectConfigureEffectDisplay();
    btEffectStartCanvasLayer(0);
    REG_BLDALPHA = EFFECT_BLEND_ADD;
    rects        = blitters;
    btEffectBuildCanvasBlitters(0, rects);
    btResourceLoadAndDecompress(RESOURCE_FLASH_BURST_SHEET,
                                state->sheet + MEGAERA_FLASH_BURST_PICTURES,
                                1,
                                0);
    btResourceLoadAndDecompress(RESOURCE_WHIRL_BEAM_SHEET, state->sheet, 1, 1);
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, sprites, 0, 0);
    btResourceLoadAndDecompress(RESOURCE_TORNADO_SHEET, pictures, 1, 0);
    btResourceLoadAndDecompress(RESOURCE_LIGHTNING_BOLT_SHEET,
                                pictures + MEGAERA_LIGHTNING_BOLT_PICTURES,
                                1,
                                0);
    btResourceLoadAndDecompress(
        RESOURCE_SPARKLE_DOTS, pictures + MEGAERA_SPARKLE_DOTS_PICTURES, 0, 0);
    EFFECT_START_TRANSFER(
        state, CANVAS_COPY_AND_FADE, CANVAS_FADE_THREE_QUARTERS);
    for (i = 0; i != ARRAY_COUNT(state->particles); i++)
    {
        state->particles[i].variant = -1;
    }
    // DEAD: particles laid along canvas rows 56 to 63, which nothing in Megaera
    // reads; the ROM keeps the loop.
    for (i = 0, particle = &state->particles[MEGAERA_UNREAD_FIRST];
         i != MEGAERA_UNREAD_COUNT;
         i++, particle++)
    {
        particle->x       = slRandom() & 127;
        particle->y       = (slRandom() & 7) + 56;
        particle->variant = -(slRandom() & 15);
    }
    for (i = 0, particle = state->particles; i != MEGAERA_BILLOWS_SET_UP;
         i++, particle++)
    {
        particle->x         = INTtoFIXED((slRandom() & 31) + 28);
        particle->y         = INTtoFIXED((slRandom() % 48) + 56);
        particle->velocityX = ((slRandom() & 255) - 128) << 12;
        particle->velocityY = (16 - (slRandom() & 127)) << 10;
        particle->variant   = ~i;
    }
    for (i = 0; i != MEGAERA_SPARK_COUNT; i++)
    {
        PARTICLES[i].variant = -1;
    }
    slWordsCopyEntry((void *)BG_PLTT,
                     slResourceGetTableEntry(RESOURCE_MARS_DJINN_SHEET),
                     SHEET_PALETTE_BYTES);
    btEffectShowLivingTargets(state->args);
    slSynch(1);

    for (tick = 0; tick != MEGAERA_TICKS; tick++)
    {
        if ((PerWork.repeat & (KEY_A | KEY_B)) && tick > 10)
        {
            if (tick < MEGAERA_SWOOP_TICK)
            {
                tick = MEGAERA_SWOOP_TICK - 1;
            }
        }
        if (tick == MEGAERA_SWOOP_TICK - 1)
        {
            slSoundPlayStub(SE_POWER_UP);
        }
        if (tick == MEGAERA_DAMAGE_TICK)
        {
            EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);
        }
        if (tick == 0)
        {
            pos.x      = toFIXED(32);
            pos.y      = toFIXED(72);
            velocity.x = toFIXED(9);
            velocity.y = -toFIXED(2);
            btEffectCreateSprites(MEGAERA_SWORDS, SPRITE_MEGAERA_SWORD, 2);
        }
        if (tick == MEGAERA_SWOOP_TICK)
        {
            fdSpriteDestroyStub(state->sprites[0]);
            fdSpriteDestroyStub(state->sprites[1]);
            btEffectCreateSprites(MEGAERA_OBJECTS, SPRITE_MEGAERA, 2);
        }

        // Megaera swoops, trailing sparkles.
        if (tick >= MEGAERA_SWOOP_TICK)
        {
            pos.x      += velocity.x;
            pos.y      += velocity.y;
            velocity.x  = velocity.x * 59 / DAMPING_SCALE;
            velocity.y  = velocity.y * 59 / DAMPING_SCALE;
            btEffectPlaceFormationSprites(
                SUMMON_FORMATION_MEGAERA, pos.x, pos.y);
            if (tick == MEGAERA_SWOOP_TICK)
            {
                for (i = 0; i != MEGAERA_SPARK_COUNT; i++)
                {
                    PARTICLES[i].variant = -1;
                }
            }
            {
                Sint32 trailTick = tick - MEGAERA_SWOOP_TICK;
                if ((Uint32)trailTick < MEGAERA_TRAIL_TICKS)
                {
                    Sint32 count = 10 - trailTick / 2;

                    if (count > 0)
                    {
                        Sint32 half;

                        for (i = 0, half = pos.x / 2; i != count / 5; i++)
                        {
                            PARTICLE *sparkle;
                            Sint32    angle;
                            Sint32    radius;

                            sparkle = &PARTICLES[((trailTick << 5) + i)
                                                 & (MEGAERA_SPARK_COUNT - 1)];
                            angle   = slRandom();
                            radius  = (slRandom() & 31) + 16;
                            sparkle->x =
                                slSin(angle) * radius + half + toFIXED(16);
                            sparkle->y =
                                slCos(angle) * radius + pos.y - toFIXED(8);
                            sparkle->velocityX = 0;
                            sparkle->velocityY = 0;
                            sparkle->variant   = slRandom() & 15;
                        }
                    }
                }
            }
        }
        if ((Uint32)(tick - MEGAERA_FIRE_TICK) <= 3)
        {
            slWordsFillEntry(
                canvas, CANVAS_BYTES, CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
        }
        if (tick >= MEGAERA_COOL_TICK)
        {
            btEffectStepPaletteToResource(RESOURCE_TAN_PALETTE);
        }
        if (tick == MEGAERA_FIRE_TICK)
        {
            slWordsCopyEntry((void *)BG_PLTT,
                             slResourceGetTableEntry(RESOURCE_ORANGE_PALETTE_B),
                             SHEET_PALETTE_BYTES);
        }

        // The field in flames: two columns of fiery streaks, each drawn again
        // below itself, sway until Megaera comes, and billows of fire rise.
        if (tick >= MEGAERA_FIRE_TICK)
        {
            if (tick <= MEGAERA_COLUMNS_LAST_TICK)
            {
                Sint32 picture = (tick / 4) % 3;
                Sint32 swayX =
                    (FIXEDtoINT(slSin(tick * (TRIG_TURN / 32)) << 3)) - 16;
                Sint32          which = tick == MEGAERA_SWOOP_TICK;
                DRAW_RECTANGLE *draw  = &blitters[which];
                Uint8          *cells =
                    state->sheet + picture * PICTURE_BYTES(WHIRL_BEAM);

                (*draw)(canvas,
                        cells,
                        swayX,
                        0,
                        WHIRL_BEAM_WIDTH,
                        WHIRL_BEAM_HEIGHT);
                (*draw)(canvas,
                        cells,
                        swayX,
                        WHIRL_BEAM_HEIGHT,
                        WHIRL_BEAM_WIDTH,
                        52);
                {
                    Sint32 flickerPicture = (tick / 2) % 3;
                    Uint8 *flickerPixels;

                    swayX = FIXEDtoINT(
                        slSin(tick * (TRIG_TURN / 16) + DEGtoANG(180)) << 3);
                    flickerPixels = state->sheet
                                  + flickerPicture * PICTURE_BYTES(WHIRL_BEAM);
                    (*draw)(canvas,
                            flickerPixels,
                            swayX,
                            0,
                            WHIRL_BEAM_WIDTH,
                            WHIRL_BEAM_HEIGHT);
                    (*draw)(canvas,
                            flickerPixels,
                            swayX,
                            WHIRL_BEAM_HEIGHT,
                            WHIRL_BEAM_WIDTH,
                            52);
                }
            }
            for (i = 0, particle = state->particles; i != MEGAERA_BILLOWS;
                 i++, particle++)
            {
                if ((Uint32)particle->variant < MEGAERA_BILLOW_TICKS)
                {
                    Sint32 row   = particle->variant / 4;
                    Sint32 which = i & 1;
                    Uint8 *smoke = state->sheet + MEGAERA_BILLOW_PICTURES
                                 + row * PICTURE_BYTES(FLASH_BURST);

                    rects[which](canvas,
                                 smoke,
                                 FIXED_INTEGER_PART(particle->x)
                                     - FLASH_BURST_WIDTH / 2,
                                 FIXED_INTEGER_PART(particle->y)
                                     - FLASH_BURST_HEIGHT / 2,
                                 FLASH_BURST_WIDTH,
                                 FLASH_BURST_HEIGHT);
                    btParticleAdvanceWithGravity2D(
                        particle, 62, -toFIXED(1) / 4);
                }
                particle->variant++;
                // Megaera's coming blows the fire aside; until then each billow
                // rises again from the field when it has burnt out.
                if (tick == MEGAERA_SWOOP_TICK)
                {
                    particle->velocityX += toFIXED(2);
                    particle->velocityY /= 4;
                }
                if (tick < MEGAERA_SWOOP_TICK)
                {
                    Sint32 age = particle->variant;

                    if (age == MEGAERA_BILLOW_TICKS)
                    {
                        particle->variant = age = 0;
                    }
                    if (age == 0)
                    {
                        particle->x = INTtoFIXED((slRandom() & 31) + 28);
                        particle->y = INTtoFIXED((slRandom() % 48) + 56);
                        particle->velocityX = ((slRandom() & 255) - 128) << 12;
                        particle->velocityY = (16 - (slRandom() & 127)) << 10;
                    }
                }
            }
        }
        if (tick == MEGAERA_FIRE_TICK)
        {
            slSoundPlayStub(SE_WAVE_HIGH);
        }
        // The fire crackles.
        {
            Sint32 crackleTick;

            for (i = 0, crackleTick = MEGAERA_CRACKLE_TICK;
                 i != MEGAERA_CRACKLES;
                 i++, crackleTick += MEGAERA_CRACKLE_GAP)
            {
                if (tick == crackleTick)
                {
                    slSoundPlayStub(SE_HEAVY_IMPACT);
                }
            }
        }
        // As the first sword lands the foes flash white.
        if (tick == 10)
        {
            state->shakeFrame = 8;
            for (i = 0; i != args->targetCount; i++)
            {
                btEffectTintBattler(
                    args->targets[i], SPRITE_COLOR_WHITE, POSE_DAMAGE, i, 16);
            }
        }
        // The sparkles twinkle through SparkleDots' nine pictures, drifting
        // down and to the left.
        if (tick >= MEGAERA_SWOOP_TICK)
        {
            for (i = 0, particle = PARTICLES; i != MEGAERA_SPARK_COUNT;
                 i++, particle++)
            {
                Sint32 picture;

                if ((Uint32)particle->variant >= MEGAERA_SPARKLE_TICKS)
                {
                    continue;
                }
                picture = (particle->variant / 2) % 9;
                blitters[0](canvas,
                            (MEGAERA_PICTURES + MEGAERA_SPARKLE_DOTS_PICTURES)
                                + BattleEffectSparklePictures[picture],
                            FIXED_INTEGER_PART(particle->x)
                                - BattleEffectSparkleSizes[picture] / 2,
                            FIXED_INTEGER_PART(particle->y)
                                - BattleEffectSparkleSizes[picture] / 2,
                            BattleEffectSparkleSizes[picture],
                            BattleEffectSparkleSizes[picture]);
                btParticleAdvanceWithGravity2D(particle, 58, 0);
                if (i & 1)
                {
                    particle->velocityX += -toFIXED(1) / 32;
                    particle->velocityY += toFIXED(1) / 16;
                }
                else
                {
                    particle->velocityX += -toFIXED(1) / 16;
                    particle->velocityY += toFIXED(1) / 32;
                }
                particle->variant++;
            }
        }

        // The two swords: each falls 16 pixels a tick, and lands with a flash,
        // a bolt of lightning, a burst of sparks and glints.
        if (tick < MEGAERA_FIRE_TICK)
        {
            slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
            for (i = 0; i != MEGAERA_SWORDS; i++)
            {
                Sint32 fallStart = i * 16;
                Sint32 column    = i * 32 + 24;

                if (tick == fallStart + 5)
                {
                    slSoundPlayStub(SE_POWER_UP);
                }
                if (tick == fallStart + 9)
                {
                    state->shakeFrame = 8;
                    slWordsFillEntry(canvas,
                                     CANVAS_VIEW_BYTES,
                                     CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
                    slSoundPlayStub(SE_CLATTER);
                }
                if (tick >= fallStart)
                {
                    Sint32 fallTicks = tick - fallStart;
                    Sint32 fallY     = fallTicks * 16 - 16;

                    scale            = MegaeraUnitScale;
                    if (fallY > MEGAERA_SWORD_GROUND_Y - 1)
                    {
                        fallY = MEGAERA_SWORD_GROUND_Y;
                    }
                    placement[3] = 0;
                    placement[1] = 0;
                    placement[0] = toFIXED(column * 2);
                    placement[2] = toFIXED(fallY);
                    fdRenderApplyProjectedPlacementStub(
                        state->sprites[i], placement, &scale.x, 0);
                    // The sword's bottom row of tiles; a sprite's tile number
                    // counts tiles of 16 colours, even in 256.
                    if (fallTicks == 9)
                    {
                        slWordsClearEntry(
                            (Uint8 *)OBJ_VRAM0
                                + (OBJ_64X64_8BPP_BYTES
                                   - MEGAERA_SWORD_POINT_BYTES)
                                + ((SPR *)state->sprites[i])->image.tile
                                      * TILE_SIZE_4BPP,
                            MEGAERA_SWORD_POINT_BYTES);
                    }
                    if (tick == fallStart + 10)
                    {
                        for (j = 0; j != MEGAERA_SPARK_COUNT / MEGAERA_SWORDS;
                             j++)
                        {
                            PARTICLE *spark =
                                &PARTICLES[i
                                               * (MEGAERA_SPARK_COUNT
                                                  / MEGAERA_SWORDS)
                                           + j];
                            Sint32 angle     = slRandom() & 0x7fff;
                            Sint32 speed     = slRandom() & 255;

                            spark->x         = toFIXED(column);
                            spark->y         = toFIXED(MEGAERA_BOLT_HEIGHT);
                            spark->velocityY = (-slSin(angle) * speed) >> 5;
                            spark->velocityX = (slCos(angle) * speed) >> 5;
                            spark->variant   = 0;
                        }
                    }
                    if (tick >= fallStart + 10 && tick < fallStart + 18)
                    {
                        blitters[0](
                            canvas,
                            (MEGAERA_PICTURES + MEGAERA_LIGHTNING_BOLT_PICTURES)
                                + (((tick + i) / 4) & 3)
                                      * LIGHTNING_BOLT_PICTURE_BYTES,
                            column - LIGHTNING_BOLT_WIDTH / 2,
                            0,
                            LIGHTNING_BOLT_WIDTH,
                            MEGAERA_BOLT_HEIGHT);
                    }
                    if (tick >= fallStart + 10)
                    {
                        for (j = 0; j != 2; j++)
                        {
                            Sint32 glint = j & 3;
                            Sint32 glintX =
                                column + (slRandom() & 7)
                                - (BattleEffectGlintPictureWidths[glint] >> 1);
                            Sint32 glintY =
                                (slRandom() & 63)
                                - (BattleEffectGlintPictureHeights[glint] >> 1);
                            Uint32 flip = slRandom();
                            EFFECT_LOAD_BLITTER(
                                HEAP_SLOT_RAM_CODE_PAIRED,
                                EFFECT_CLIP_BOUNDS
                                    | MegaeraGlintFlips[flip & 3],
                                MegaeraGlintModes[args->variant]);
                            (RamHeapSlots->ramCodePaired)(
                                canvas,
                                MEGAERA_PICTURES
                                    + BattleEffectGlintPictures[glint],
                                glintX - 4,
                                glintY + 40,
                                BattleEffectGlintPictureWidths[glint],
                                BattleEffectGlintPictureHeights[glint]);
                            slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
                        }
                    }
                }
            }
            EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                                EFFECT_CLIP_BOUNDS,
                                BLITTER_ADDITIVE);
            rects[1] = RamHeapSlots->ramCodePaired;
            if (tick <= 69)
            {
                for (i = 0, particle = PARTICLES; i != MEGAERA_SPARK_COUNT;
                     i++, particle++)
                {
                    Sint32 size;

                    if (particle->variant < 0)
                    {
                        continue;
                    }
                    size = i % 3 + 1;
                    blitters[particle->velocityY > 0](
                        canvas,
                        sprites + BattleEffectMotePictures[size - 1],
                        FIXED_INTEGER_PART(particle->x) - size / 2,
                        FIXED_INTEGER_PART(particle->y) - size,
                        size,
                        size * 2);
                    btParticleAdvanceWithGravity2D(
                        particle, 62, toFIXED(1) / 4);
                    particle->variant++;
                    if (particle->velocityY > 0
                        && FIXED_INTEGER_PART(particle->y)
                               > MEGAERA_SPARK_FLOOR)
                    {
                        particle->variant = -1;
                    }
                }
            }
        }
        btCameraShake(8, 8);
        EFFECT_END_TICK(state);
    }
    slCloseEvent(btEffectTransferCanvas);
    EFFECT_RELEASE_BLITTERS();
    btEffectRunImpactBurst(SUMMON_FORMATION_MEGAERA, pos.x, pos.y);
    for (i = 0; i != MEGAERA_OBJECTS; i++)
    {
        fdSpriteDestroyStub(state->sprites[i]);
    }
    btEffectEndCanvasLayer();
}

#define VOID_BEAM_TICKS            88
#define VOID_BEAM_SEGMENTS         10
// The hexagon of motes is traced eight motes a tick from tick 42,
// VOID_BEAM_SIDE_MOTES to a side; the ring behind the caster gains three motes
// every two ticks up to VOID_BEAM_RING_MOTES, 40 pixels out.
#define VOID_BEAM_SIDE_MOTES       36
#define VOID_BEAM_RING_MOTES       64
#define VOID_BEAM_RING_RADIUS      40
// The beam fires at VOID_BEAM_FIRE_TICK, and fades from VOID_BEAM_FADE_TICK.
#define VOID_BEAM_FIRE_TICK        72
#define VOID_BEAM_FADE_TICK        80

// Where CometSheetB and RuneSheet are decoded in the effect's pictures.
#define VOID_BEAM_COMET_B_PICTURES 4096
#define VOID_BEAM_RUNE_PICTURES    4096
// The beam's body, a 32x32 gradient built after EmberStreakSheet, and
// CometSheetB's comet, its head.
#define VOID_BEAM_BODY             6688
#define VOID_BEAM_BODY_SIZE        32
#define VOID_BEAM_COMET_WIDTH      32
#define VOID_BEAM_COMET_HEIGHT     36

// A hexagon of motes is traced, side by side, around the caster while a ring of
// motes gathers behind; at VOID_BEAM_FIRE_TICK a beam, the comet's head and a
// 32-line gradient repeated nine times, shoots from the caster toward the
// targets' side, fading out from VOID_BEAM_FADE_TICK.
//
// Abilities: Void Beam.
void btEffectRunVoidBeam(BATTLE_EFFECT_PARM *args)
{
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    Sint32               tick;
    DRAW_RECTANGLE       draw[2];
    BATTLE_CAMERA       *camera;
    Uint8               *sprites;
    Sint32               point[3];
    SCREEN_POINT         corners[11];
    SCREEN_POINT         ring;
    SCREEN_POINT         segment;
    Sint32               flip;
    Sint32               count;
    Uint8               *row;
    Sint32               i;
    Sint32               k;
    Uint8               *buf;
    Sint32               size;

    state   = RamHeapSlots->battleEffect;
    canvas  = RamHeapSlots->battleCanvas;
    camera  = RamHeapSlots->cameraState;
    sprites = RamHeapSlots->battleSheet;
    buf     = RamMapMetatileBuffer;
    btEffectStartCanvasLayer(BGCNT_PRIORITY(1));
    btResourceLoadAndDecompress(
        RESOURCE_EMBER_STREAK_SHEET, state->sheet, 1, 1);
    btResourceLoadAndDecompress(RESOURCE_COMET_SHEET_B,
                                state->sheet + VOID_BEAM_COMET_B_PICTURES,
                                1,
                                0);
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, sprites, 0, 0);

    // The motes, one shade dimmer.
    for (i = 0; i != MOTE_SET_BYTES; i++)
    {
        Sint32 pixel = sprites[i];

        if (pixel != 0)
        {
            pixel -= 8;
            if (pixel <= 0)
            {
                pixel = 1;
            }
            sprites[i] = pixel;
        }
    }
    btResourceLoadAndDecompress(
        RESOURCE_RUNE_SHEET, buf + VOID_BEAM_RUNE_PICTURES, 1, 0);
    slWordsClearEntry(buf, RUNE_TEXTURE_SIZE * RUNE_TEXTURE_SIZE);

    // A rune is mirrored into a whole one, 48 columns wide, in the map cell
    // buffer, though nothing below draws it: the beam's head is CometSheetB's
    // comet.
    for (i = 0; i != RUNE_HALF_HEIGHT; i++)
    {
        Sint32 j;

        for (j = 0; j != RUNE_HALF_WIDTH; j++)
        {
            buf[RUNE_TEXTURE_RUNE + i * RUNE_TEXTURE_SIZE + j] =
                buf[VOID_BEAM_RUNE_PICTURES + i * RUNE_HALF_WIDTH + j];
            buf[RUNE_TEXTURE_RUNE + 2 * RUNE_HALF_WIDTH - 1
                + i * RUNE_TEXTURE_SIZE - j] =
                buf[VOID_BEAM_RUNE_PICTURES + i * RUNE_HALF_WIDTH + j];
        }
    }
    slWordsCopy((void *)BG_PLTT,
                slResourceGetTableEntry(RESOURCE_LIGHTNING_BOLT_SHEET),
                SHEET_PALETTE_BYTES);

    // The beam's body: a 32-line gradient, rising over a quarter turn of a
    // sine.
    row = state->sheet + VOID_BEAM_BODY;
    for (i = 0; i != VOID_BEAM_BODY_SIZE; i++)
    {
        Sint32 shade =
            FIXEDtoINT(slSin(i * (DEGtoANG(90) / VOID_BEAM_BODY_SIZE))
                       * CANVAS_LEVEL_BRIGHTEST);
        Sint32 j;

        for (j = 0; j != VOID_BEAM_BODY_SIZE; j++)
        {
            *row++ = shade;
        }
    }
    REG_BLDALPHA = EFFECT_BLEND_ADD;
    // Each picture of the beam is drawn above its line and again upside down
    // below it, turned to face the targets.
    flip         = COMPOSITE_FLIP_X;
    if (args->side != EFFECT_SIDE_ENEMIES)
    {
        flip = 0;
    }
    EFFECT_LOAD_BLITTER(
        HEAP_SLOT_RAM_CODE, flip | EFFECT_CLIP_BOUNDS, BLITTER_MAX);
    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                        flip | EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_Y,
                        BLITTER_MAX);
    draw[0]            = RamHeapSlots->ramCode;
    draw[1]            = RamHeapSlots->ramCodePaired;
    state->cameraDelta = 0;
    state->cameraPhase = 0;
    slSetEvent(btCameraApplyPhasedDelta, EVENT_PASS_TICK);
    EFFECT_START_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
    slSoundPlayStub(SE_SPIN);
    size = 4;

    for (tick = 0; tick != VOID_BEAM_TICKS; tick++)
    {
        // The camera turns a 256th of a turn a tick from tick 9, and eases to a
        // stop from 64 to 79; the other way round over the party.
        if ((Uint32)(tick - 9) <= 54)
        {
            state->cameraDelta = -(TRIG_TURN / 256);
        }
        else if ((Uint32)(tick - 64) <= 15)
        {
            state->cameraDelta = tick * 16 - 1280;
        }
        else
        {
            state->cameraDelta = 0;
        }
        if (args->side == EFFECT_SIDE_PARTY)
        {
            state->cameraDelta = -state->cameraDelta;
        }
        if (tick > 79)
        {
            Sint32 fade  = tick * 2 - 160;

            REG_BLDALPHA = BLEND_ALPHA(16 - fade, BLEND_WEIGHT_MAX);
        }
        btCameraSetViewStub(0, 0, 0, BATTLE_ZOOM_NORMAL);
        slInitMatrix();
        slLookAtLoad(camera->eye, camera->focus);
        {
            MOTION_OBJECT *caster;
            Sint32         traced;

            caster = btObjectGetStub(args->user)->object;
            if (caster->x > 0)
            {
                point[0] = caster->x - toFIXED(8);
            }
            else
            {
                point[0] = caster->x + toFIXED(8);
            }

            traced = tick * 8 - 336;
            if (traced >= 0)
            {
                for (i = 0; i != 6; i++)
                {
                    Sint32 corner = (i + 4) % 6;

                    point[1] =
                        toFIXED(VoidBeamCorners[corner][1]) + toFIXED(30);
                    point[2] = toFIXED(VoidBeamCorners[corner][0]) + caster->z;
                    btEffectPosProjectPoint(point, &corners[i]);
                    corners[i].x >>= 1;
                }
                for (i = 0; i != 6; i++)
                {
                    Sint32 motes = traced - i * VOID_BEAM_SIDE_MOTES;

                    if (motes > VOID_BEAM_SIDE_MOTES)
                    {
                        motes = VOID_BEAM_SIDE_MOTES;
                    }
                    if (motes < 0)
                    {
                        continue;
                    }
                    for (k = 0; k != motes; k++)
                    {
                        Sint32 x =
                            corners[i].x
                            + slMulFX(
                                k * (corners[(i + 1) % 6].x - corners[i].x),
                                toFIXED(1) / VOID_BEAM_SIDE_MOTES);
                        Sint32 y =
                            corners[i].y
                            + slMulFX(
                                k * (corners[(i + 1) % 6].y - corners[i].y),
                                toFIXED(1) / VOID_BEAM_SIDE_MOTES);

                        draw[0](canvas,
                                sprites + BattleEffectMotePictures[size - 1],
                                x - size / 2,
                                y - size,
                                size,
                                size * 2);
                    }
                }
            }

            // The ring behind the caster.
            count = tick * 3 / 2;
            if (count > VOID_BEAM_RING_MOTES)
            {
                count = VOID_BEAM_RING_MOTES;
            }
            for (i = 0; i != count; i++)
            {
                Sint32 angle = i * (TRIG_TURN / VOID_BEAM_RING_MOTES);

                point[1]     = caster->y - slCos(angle) * VOID_BEAM_RING_RADIUS
                         + toFIXED(32);
                point[2] = caster->z + slSin(angle) * VOID_BEAM_RING_RADIUS;
                btEffectPosProjectPoint(point, &ring);
                ring.x >>= 1;
                // DEAD: the depth clamped to the range other effects size motes
                // by; nothing reads it, and the ROM keeps the tests and stores.
                CLAMP(ring.depth, 160, 799);
                draw[1](canvas,
                        sprites + BattleEffectMotePictures[size - 1],
                        ring.x - size / 2,
                        ring.y - size,
                        size,
                        size * 2);
            }

            if (tick >= VOID_BEAM_FIRE_TICK)
            {
                Sint32 fade;

                if (tick == VOID_BEAM_FIRE_TICK)
                {
                    state->particles[0].x = point[0];
                    if (state->particles[0].x > 0)
                    {
                        state->particles[0].velocityX = -toFIXED(32);
                    }
                    else
                    {
                        state->particles[0].velocityX = toFIXED(32);
                    }
                    REG_BG2CNT = BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS
                               | BGCNT_SCREEN_BASE(7);
                }
                if (tick == VOID_BEAM_FIRE_TICK)
                {
                    state->shakeFrame = 8;
                    EFFECT_SHOW_DAMAGE(SE_CRASH);
                    btMotionApplyKnockbackStub(args->targets[0],
                                               KNOCKBACK_HURL);
                    btEffectTintBattler(args->targets[0],
                                        SPRITE_COLOR_WHITE,
                                        POSE_DAMAGE,
                                        0,
                                        8);
                }
                for (i = 0; i != VOID_BEAM_SEGMENTS; i++)
                {
                    point[0] = state->particles[0].x
                             + state->particles[0].velocityX * i;
                    point[1] = toFIXED(30);
                    point[2] = caster->z;
                    btEffectPosProjectPoint(point, &segment);
                    segment.x >>= 1;
                    if (args->side == EFFECT_SIDE_ENEMIES)
                    {
                        segment.x -= 32;
                    }
                    if (i > 0)
                    {
                        draw[0](canvas,
                                state->sheet + VOID_BEAM_BODY,
                                segment.x,
                                segment.y - VOID_BEAM_BODY_SIZE,
                                VOID_BEAM_BODY_SIZE,
                                VOID_BEAM_BODY_SIZE);
                        draw[1](canvas,
                                state->sheet + VOID_BEAM_BODY,
                                segment.x,
                                segment.y,
                                VOID_BEAM_BODY_SIZE,
                                VOID_BEAM_BODY_SIZE);
                    }
                    else if (tick <= 81)
                    {
                        draw[0](canvas,
                                state->sheet + VOID_BEAM_COMET_B_PICTURES,
                                segment.x,
                                segment.y - VOID_BEAM_COMET_HEIGHT,
                                VOID_BEAM_COMET_WIDTH,
                                VOID_BEAM_COMET_HEIGHT);
                        draw[1](canvas,
                                state->sheet + VOID_BEAM_COMET_B_PICTURES,
                                segment.x,
                                segment.y,
                                VOID_BEAM_COMET_WIDTH,
                                VOID_BEAM_COMET_HEIGHT);
                    }
                }
                // The body fades from VOID_BEAM_FADE_TICK.
                row  = state->sheet + VOID_BEAM_BODY;
                fade = 0;
                if (tick >= VOID_BEAM_FADE_TICK)
                {
                    fade = tick * 8 - 640;
                }
                for (i = 0; i != VOID_BEAM_BODY_SIZE; i++)
                {
                    Sint32 shade =
                        (FIXEDtoINT(
                            slSin(i * (DEGtoANG(90) / VOID_BEAM_BODY_SIZE))
                            * CANVAS_LEVEL_BRIGHTEST))
                        - fade;
                    Sint32 j;

                    if (shade < 0)
                    {
                        shade = 0;
                    }
                    for (j = 0; j != VOID_BEAM_BODY_SIZE; j++)
                    {
                        *row++ = shade;
                    }
                }
            }
        }
        if (state->cameraPhase == 0)
        {
            state->cameraPhase = 1;
        }
        btCameraShake(8, 8);
        EFFECT_END_TICK(state);
    }
    EFFECT_RELEASE_BLITTERS();
    slCloseEvent(btEffectTransferCanvas);
    slCloseEvent(btCameraApplyPhasedDelta);
    btEffectEndCanvasLayer();
}

#undef MEGAERA_PICTURES
#undef VOID_BEAM_TICKS
#undef VOID_BEAM_SEGMENTS
#undef VOID_BEAM_SIDE_MOTES
#undef VOID_BEAM_RING_MOTES
#undef VOID_BEAM_RING_RADIUS
#undef VOID_BEAM_FIRE_TICK
#undef VOID_BEAM_FADE_TICK
#undef BALL_LIGHTNING_SPARKS_CLEARED
#undef BALL_LIGHTNING_SPARK_COUNT
#undef BALL_LIGHTNING_SPARK_FLOOR
#undef BALL_LIGHTNING_TORNADO_PICTURES
#undef BALL_LIGHTNING_BOLT_PICTURES
#undef BALL_LIGHTNING_BOLT_PICTURE_COUNT
#undef BALL_LIGHTNING_BOLT_PICTURE_WIDTH
#undef BALL_LIGHTNING_BOLT_PICTURE_HEIGHT
#undef BALL_LIGHTNING_BOLT_PICTURE_INSET
#undef BALL_LIGHTNING_BOLTS_SET_UP
#undef BALL_LIGHTNING_BOLTS
#undef BALL_LIGHTNING_TICKS
#undef BALL_LIGHTNING_SIZE
#undef EARTH_FORCE_BALL_SIZE
#undef MEGAERA_SPARK_COUNT
#undef MEGAERA_FLASH_BURST_PICTURES
#undef MEGAERA_LIGHTNING_BOLT_PICTURES
#undef MEGAERA_SPARKLE_DOTS_PICTURES
#undef MEGAERA_TICKS
#undef MEGAERA_SWORDS
#undef MEGAERA_SWORD_GROUND_Y
#undef MEGAERA_SWORD_POINT_BYTES
#undef MEGAERA_SPARK_FLOOR
#undef MEGAERA_BOLT_HEIGHT
#undef MEGAERA_FIRE_TICK
#undef WHIRL_BEAM_WIDTH
#undef WHIRL_BEAM_HEIGHT
#undef MEGAERA_BILLOWS_SET_UP
#undef MEGAERA_BILLOWS
#undef MEGAERA_BILLOW_TICKS
#undef MEGAERA_BILLOW_PICTURES
#undef MEGAERA_UNREAD_FIRST
#undef MEGAERA_UNREAD_COUNT
#undef MEGAERA_SWOOP_TICK
#undef MEGAERA_TRAIL_TICKS
#undef MEGAERA_SPARKLE_TICKS
#undef MEGAERA_COLUMNS_LAST_TICK
#undef MEGAERA_CRACKLE_TICK
#undef MEGAERA_CRACKLES
#undef MEGAERA_CRACKLE_GAP
#undef MEGAERA_COOL_TICK
#undef MEGAERA_DAMAGE_TICK
#undef VOID_BEAM_COMET_B_PICTURES
#undef VOID_BEAM_RUNE_PICTURES
#undef VOID_BEAM_BODY
#undef VOID_BEAM_BODY_SIZE
#undef VOID_BEAM_COMET_WIDTH
#undef VOID_BEAM_COMET_HEIGHT
