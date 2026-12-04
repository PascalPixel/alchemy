// Trident.

#include "../battle_effect_internal.h"

extern const SCALE TridentUnitScale;

#define TRIDENT_TICKS             104
// The Trident drops into place over its first 10 ticks, and its strike lands at
// TRIDENT_STRIKE_TICK.
#define TRIDENT_STRIKE_TICK       64
// The Trident is four sprites of SPRITE_TRIDENT, stacked a sprite's height
// apart, shown in window 0.
#define TRIDENT_SPRITES           4
#define TRIDENT_SPRITE_HEIGHT     32
#define TRIDENT_HEIGHT            (TRIDENT_SPRITES * TRIDENT_SPRITE_HEIGHT)
#define TRIDENT_WINDOW_TOP        16
#define TRIDENT_WINDOW_BOTTOM     124
#define TRIDENT_WINDOW_HEIGHT     (TRIDENT_WINDOW_BOTTOM - TRIDENT_WINDOW_TOP)

// The sparks the strike throws, in the map cell buffer.
#define TRIDENT_SPARKS            ((PARTICLE *)(RamMapMetatileBuffer + 10596))
#define TRIDENT_SPARK_COUNT       128
// The state's particles: the discs thrown up, the first one growing on the
// ground, then the strike's flashes, which live six pictures of four ticks.
#define TRIDENT_PARTICLES         32
#define TRIDENT_DISCS             14
#define TRIDENT_DISC_TICKS        32
#define TRIDENT_FLASH_TICKS       24

// Twelve shaded discs, 2 to 24 wide, drawn into the map cell buffer from
// TRIDENT_DISC_PICTURES; where each starts is kept in the effect's pictures at
// TRIDENT_DISC_TABLE, and the growing disc is drawn at TRIDENT_GROUND_DISC.
#define TRIDENT_DISC_SIZES        12
#define TRIDENT_DISC_PICTURES     9216
#define TRIDENT_DISC_TABLE        19542
#define TRIDENT_GROUND_DISC       19590

// Where JaggedStreakSheet is decoded in the effect's pictures, after the
// tornado sprite sheet's glints: three pictures of a jagged bolt,
// JAGGED_STREAK_WIDTH by JAGGED_STREAK_HEIGHT.
#define TRIDENT_JAGGED_STREAKS    GLINT_SET_BYTES
// Seven bolts spin in, one every 4 ticks from TRIDENT_FIRST_BOLT_TICK, each
// turning for 24 ticks, dimmed by TRIDENT_BOLT_SHADE.
#define TRIDENT_BOLTS             7
#define TRIDENT_BOLT_SPINS        8 // rows of TridentSpins
#define TRIDENT_FIRST_BOLT_TICK   18
#define TRIDENT_BOLT_SHADE        (-16)

// A ring of BattleEffectCylinderMesh starts at about a quarter of its size and
// grows by its row's growth times CYLINDER_RING_GROWTH a tick.
#define CYLINDER_RING_START_SCALE (toFIXED(131) / 512)
#define CYLINDER_RING_GROWTH      1500
// The rings spreading from the targets lean back by this angle.
#define TRIDENT_RING_TILT         3000
#define TRIDENT_RINGS             8

// Where FlameZigzagTexture, BillowTexture and FlashBurstSheet are decoded in
// the map cell buffer.
#define TRIDENT_FLAME_ZIGZAG      4096
#define TRIDENT_BILLOW            5120
#define TRIDENT_FLASH_BURST       20480

// The Trident drops into place over the targets as rings spread out from them;
// seven jagged bolts spin in, shaded discs are thrown up from a disc growing on
// the ground, and then the strike lands on every target with flashes and a
// burst of sparks, and more rings spread.
//
// Abilities: Trident.
void btEffectRunTrident(BATTLE_EFFECT_PARM *args)
{
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    // LEFTOVER(frame): blit[1], the pair's idle second blitter, which the ROM's
    // * tick reserves and never touches; as one DRAW_RECTANGLE.
    DRAW_RECTANGLE       blit[2];
    Uint8               *sprites;
    Sint32               centerX;
    Sint16              *circles;
    SCREEN_POINT         middle;
    FIXED                placement[4];
    SCALE                src;
    MODEL_TEXTURE        texture;
    RENDER_MODEL        *model;
    void                *vertices;
    PARTICLE            *p;
    Sint32               frame;
    Sint32               i;
    Sint32               size;
    Sint32               offset;
    Sint32               x;
    Sint32               grow; // also each bolt's first tick
#if FIX_UNINITIALIZED_READ
    Sint32 palette = RESOURCE_VIOLET_PALETTE_F;
#else
    Sint32               palette;
#endif
    Uint8               *cells;
    Sint32               orange;
    Sint32               orangeBase;
    DRAW_RECTANGLE       draw;

    state   = RamHeapSlots->battleEffect;
    canvas  = RamHeapSlots->battleCanvas;
    sprites = RamHeapSlots->battleSheet;
    btEffectStartCanvasLayer(0);
    REG_BLDALPHA = EFFECT_BLEND_ADD;
    btEffectShowLivingTargets(state->args);
    btEffectCreateSprites(TRIDENT_SPRITES, SPRITE_TRIDENT, 1);
    REG_WININ = EFFECT_WIN0_LAYERS | WININ_WIN1_BG0 | WININ_WIN1_BG1
              | WININ_WIN1_BG2 | WININ_WIN1_CLR;
    REG_WINOUT = EFFECT_WINOUT;
    REG_WIN0V  = WIN_RANGE(TRIDENT_WINDOW_TOP, TRIDENT_WINDOW_BOTTOM);
    REG_WIN1V  = WIN_RANGE(BATTLE_VIEW_TOP, BATTLE_VIEW_BOTTOM);
    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_MAX);
    draw = RamHeapSlots->ramCode;
    EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
    blit[0]    = draw;
    // FAKEMATCH(temporary): the orange palette's id in a local.
    orangeBase = RESOURCE_ORANGE_PALETTE_B - 4;
    slSetEvent(btEffectTransferCanvas, EVENT_PASS_VBLANK);
    circles = (Sint16 *)(state->sheet + TRIDENT_DISC_TABLE);
    btResourceLoadAndDecompress(RESOURCE_TORNADO_SHEET, state->sheet, 1, 0);
    // FAKEMATCH(dead): offset set to the cell buffer's address, which the disc
    // * loop below sets again before any read.
    offset = (Sint32)MapGridMetatileBuffer;
    btResourceLoadAndDecompress(RESOURCE_JAGGED_STREAK_SHEET,
                                state->sheet + TRIDENT_JAGGED_STREAKS,
                                0,
                                0);
    orange = orangeBase + 4;
    size   = 2;
    // FAKEMATCH(dead): a test on the blitter.
    if (draw)
    {
        // FAKEMATCH(dead): i set to four below the effect palette's id, which
        // * the loop below sets to 0 before any read.
        i       = RESOURCE_VIOLET_PALETTE_F - 4;
        cells   = MapGridMetatileBuffer;
        palette = RESOURCE_VIOLET_PALETTE_F;
    }
    btResourceLoadAndDecompress(RESOURCE_FLASH_BURST_SHEET,
                                MapGridMetatileBuffer + TRIDENT_FLASH_BURST,
                                1,
                                0);
    offset = TRIDENT_DISC_PICTURES;
    for (i = 0; i != TRIDENT_DISC_SIZES; i++)
    {
        // As an integer sum, the offset first.
        btEffectDrawShadedDiscQuarter(
            (Uint8 *)(offset + (Sint32)cells), size, toFIXED(1));
        circles[i]  = offset;
        offset     += (i * 2 + 3) * size / 2;
        size       += 2;
    }
    btResourceLoadAndDecompress(RESOURCE_FLAME_BAND_TEXTURE, cells, 0, 0);
    btResourceLoadAndDecompress(RESOURCE_FLAME_ZIGZAG_TEXTURE,
                                RamMapMetatileBuffer + TRIDENT_FLAME_ZIGZAG,
                                0,
                                0);
    btResourceLoadAndDecompress(
        RESOURCE_BILLOW_TEXTURE, RamMapMetatileBuffer + TRIDENT_BILLOW, 0, 0);
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, sprites, 0, 0);
    slWordsCopyEntry((void *)BG_PLTT,
                     slResourceGetTableEntry(RESOURCE_VIOLET_PALETTE_F),
                     SHEET_PALETTE_BYTES);
    for (i = 0, p = state->particles; i != TRIDENT_PARTICLES; i++, p++)
    {
        Sint32 radius = i * 2;
        Sint32 angle  = slRandom() & TRIG_ANGLE_MASK;

        // DEAD: each place and life is set again, at tick 12 and as its disc is
        // thrown or its flash starts, before anything reads it; the ROM keeps
        // the stores, and the random draws move the random sequence.
        p->x          = slSin(angle) * radius;
        p->y          = -(slCos(angle) * radius);
        p->variant    = i / 2 + 25;
    }
    btEffectGetTargetsMidpoint(&middle);
    centerX = middle.x / 2;

    for (frame = 0; frame != TRIDENT_TICKS; frame++)
    {
        if (frame == 0)
        {
            slWordsCopyEntry((void *)BG_PLTT,
                             slResourceGetTableEntry(palette),
                             SHEET_PALETTE_BYTES);
        }
        if (frame > 76)
        {
            btEffectStepPaletteToResource(palette);
        }
        else if (frame > 64)
        {
            btEffectStepPaletteToResource(orange);
        }
        else if (frame > 23)
        {
            btEffectStepPaletteToResource(palette);
        }
        else if (frame > 8)
        {
            btEffectStepPaletteToResource(orange);
        }
        if (frame == 8)
        {
            state->shakeFrame = frame;
            for (i = 0; i != args->targetCount; i++)
            {
                btEffectTintBattler(
                    args->targets[i], SPRITE_COLOR_WHITE, POSE_DAMAGE, i, 16);
            }
        }
        if (frame == 48)
        {
            state->shakeFrame = 8;
        }
        if (frame == TRIDENT_STRIKE_TICK)
        {
            state->shakeFrame = 16;
            EFFECT_SHOW_DAMAGE(SE_CLATTER);
            for (i = 0; i != args->targetCount; i++)
            {
                btEffectStartActorMotion(args->targets[i],
                                         1,
                                         toFIXED(2),
                                         toFIXED(8),
                                         toFIXED(8),
                                         120);
            }
        }
        if (frame == 0)
        {
            slSoundPlayStub(SE_POWER_UP);
        }
        if (frame == 4)
        {
            slSoundPlayStub(SE_CLATTER);
        }
        if (frame == 16)
        {
            slSoundPlayStub(SE_SCATTER);
        }
        if (frame == TRIDENT_STRIKE_TICK)
        {
            slSoundPlayStub(SE_CRASH);
        }

        // The Trident drops into place, 16 pixels a tick, and stays until the
        // strike.
        if (frame < TRIDENT_STRIKE_TICK)
        {
            Sint32 left    = centerX - 8;
            Sint32 visible = TRIDENT_HEIGHT;
            Sint32 rise;

            if (frame <= 9)
            {
                rise = frame * 16 - 144;
            }
            else
            {
                rise = 0;
            }
            if (rise + TRIDENT_HEIGHT > TRIDENT_WINDOW_HEIGHT)
            {
                visible =
                    visible - rise - (TRIDENT_HEIGHT - TRIDENT_WINDOW_HEIGHT);
            }
            // DEAD: always true, as rise is at most 0; the ROM keeps the test.
            if (visible > 0)
            {
                src          = TridentUnitScale;
                placement[3] = 0;
                placement[1] = toFIXED(255);
                for (i = 0; i != TRIDENT_SPRITES; i++)
                {
                    placement[0] = toFIXED(left * 2) + toFIXED(16);
                    placement[2] =
                        INTtoFIXED(rise + 40 + i * TRIDENT_SPRITE_HEIGHT);
                    fdRenderApplyProjectedPlacementStub(
                        state->sprites[i], placement, (Sint32 *)&src, 0);
                }
            }
        }

        // A disc grows on the ground from tick 40, and discs are thrown up, one
        // every other tick from tick 12.
        if ((Uint32)(frame - 12) <= 52)
        {
            if (frame == 12)
            {
                for (i = 0; i != TRIDENT_PARTICLES; i++)
                {
                    state->particles[i].variant = -2 * i;
                }
            }
            for (i = 0, p = state->particles, grow = frame * 4 - 156;
                 i != TRIDENT_DISCS;
                 i++, p++)
            {
                p->variant++;
                if (i == 0)
                {
                    if (frame > 39)
                    {
                        Uint8 *disc = state->sheet + TRIDENT_GROUND_DISC;

                        btEffectDrawShadedDiscQuarter(disc, grow, toFIXED(1));
                        btCanvasBlitMirroredQuarters(disc, centerX, 100, grow);
                    }
                    continue;
                }
                if (p->variant == 0)
                {
                    Sint32 angle   = slRandom() & 0x7fff;
                    Sint32 heading = angle + DEGtoANG(90);
                    Sint32 speed   = (slRandom() & 511) + 512;
                    FIXED  sine;

                    sine   = slSin(heading) * speed;
                    x      = toFIXED(centerX);
                    p->x   = (sine >> 4) + x;
                    p->y   = ((slCos(heading) * speed) >> 3) + toFIXED(104);
                    angle += TRIG_TURN * 3 / 4;
                    p->velocityX = (slSin(angle) * speed) >> 9;
                    p->velocityY = (slCos(angle) * speed) >> 8;
                    p->velocityZ = (slRandom() & 7) + 4;
                }
                // A disc swells and shrinks over its life, half a turn of a
                // sine.
                if ((Uint32)p->variant < TRIDENT_DISC_TICKS)
                {
                    Sint32 diameter =
                        (FIXEDtoINT(slSin(p->variant * (TRIG_TURN / 64))
                                    * p->velocityZ))
                        * 2;
                    Sint32 index = diameter - 2;

                    if ((Uint32)index <= 61)
                    {
                        Sint32 discX = FIXED_INTEGER_PART(p->x);
                        Sint32 discY = FIXED_INTEGER_PART(p->y);
                        Sint32 tier  = index >> 1;

                        btParticleAdvanceWithGravity2D(
                            p, PARTICLE_DAMPING_NONE, 0);
                        // As an integer sum, the offset first.
                        btCanvasBlitMirroredQuarters(
                            (Uint8 *)(circles[tier] + (Sint32)cells),
                            discX,
                            discY,
                            diameter);
                    }
                }
            }
        }

        if (frame > 7)
        {
            Sint32 scale;

            vertices          = slHeapAllocateEWRAM(1024);
            model             = btRenderAllocateModelList(1);
            texture.logWidth  = 7;
            texture.logHeight = 7;
            texture.pixels    = cells;
            model->kind       = MODEL_SHADED_ADDITIVE;
            model->texture    = &texture;
            model->flags      = 0;
            model->mesh       = BattleEffectCylinderMesh;
            model->vertices   = vertices;
            model->scrollU    = 0;
            model->scrollV    = 0;

            // Eight rings spread from the targets, four as the Trident drops
            // and four at the strike.
            for (i = 0; i != TRIDENT_RINGS; i++)
            {
                Sint32 start = TridentRingStarts[i];
                Sint32 shade;

                if (frame <= start)
                {
                    continue;
                }
                scale = (frame - start) * TridentRingGrowth[i]
                          * CYLINDER_RING_GROWTH
                      + CYLINDER_RING_START_SCALE;
                shade = (start - frame) * 8 + 56;
                if (shade > 0)
                {
                    shade = 0;
                }
                if (shade <= MODEL_SHADE_INVISIBLE)
                {
                    continue;
                }
                model->shade = shade;
                slInitMatrix();
                slTranslate(INTtoFIXED(centerX - 64),
                            toFIXED(TridentRingHeights[i]),
                            0);
                slScale(scale, scale * 2, scale);
                model->scrollU = ((frame + i * 5) & 7) << 4;
                slRotX(TRIDENT_RING_TILT);
                btRenderTransformVertices(
                    BattleEffectCylinderCorners, vertices, 32);
                btRenderDrawModelList(model);
            }

            if (frame <= 71)
            {
                const Sint32 *spin;
                PARTICLE     *t;
                PARTICLE     *spinner;

                texture.logWidth  = 5;
                texture.logHeight = 7;
                model->texture    = &texture;
                model->kind       = MODEL_SHADED_ADDITIVE;
                model->mesh       = BattleEffectColumnMesh;
                model->vertices   = vertices;
                model->scrollU    = 0;
                model->scrollV    = 0;
                if (frame == 8)
                {
                    for (i   = 0,
                        t    = &state->particles[TRIDENT_PARTICLES],
                        spin = TridentSpins;
                         i != TRIDENT_BOLT_SPINS;
                         i++, t++, spin += 2)
                    {
                        t->z         = spin[0];
                        t->velocityZ = spin[1];
                        t->variant   = (i % 6) * 4;
                    }
                }
                for (i      = 0,
                    grow    = TRIDENT_FIRST_BOLT_TICK,
                    spinner = &state->particles[TRIDENT_PARTICLES];
                     i != TRIDENT_BOLTS;
                     grow += 4, i++, spinner++)
                {

                    scale = i * 4;
                    if (frame < grow || frame >= scale + 42)
                    {
                        continue;
                    }
                    x = (spinner->variant / 8) % 3;
                    // FAKEMATCH(dead): a test on x with both arms alike.
                    if (x)
                    {
                        model->shade = TRIDENT_BOLT_SHADE;
                    }
                    else
                    {
                        model->shade = TRIDENT_BOLT_SHADE;
                    }
                    texture.pixels = state->sheet
                                   + x * PICTURE_BYTES(JAGGED_STREAK)
                                   + TRIDENT_JAGGED_STREAKS;
                    slInitMatrix();
                    slTranslate(INTtoFIXED(centerX - 64), toFIXED(32), 0);
                    slRotZ(spinner->z);
                    if (i & 1)
                    {
                        slRotY(DEGtoANG(180));
                    }
                    spinner->z += spinner->velocityZ;
                    slScale(toFIXED(2), toFIXED(1) + 10000, toFIXED(1));
                    btRenderTransformVertices(
                        TridentProngCorners + x * 4, vertices, 4);
                    btRenderDrawModelList(model);
                }
            }
            slHeapRelease(model);
            slHeapRelease(vertices);
        }

        // The strike: flashes, half along the Trident's length and half thrown
        // out from its foot, and a burst of sparks.
        if (frame >= TRIDENT_STRIKE_TICK)
        {
            PARTICLE    *drawn;
            const Uint8 *cellTable;

            if (frame == TRIDENT_STRIKE_TICK)
            {
                for (i = 0, p = state->particles, x = toFIXED(centerX);
                     i != TRIDENT_PARTICLES;
                     i++, p++)
                {
                    Sint32 angle = slRandom();
                    Sint32 speed = (slRandom() & 511) + 512;
                    Sint32 velocityY;

                    p->velocityX = (slSin(angle) * speed) >> 8;
                    velocityY    = (slCos(angle) * speed) >> 7;
                    p->velocityY = velocityY;
                    if (i >= TRIDENT_PARTICLES / 2)
                    {
                        p->x       = (p->velocityX << 2) + x;
                        p->y       = (velocityY << 2) + toFIXED(100);
                        p->variant = (TRIDENT_PARTICLES / 2 - i) / 4;
                    }
                    else
                    {
                        p->x       = x;
                        p->y       = toFIXED(slRandom() % 104);
                        p->variant = -i / 4;
                    }
                }
                for (i = 0, p = TRIDENT_SPARKS; i != TRIDENT_SPARK_COUNT;
                     i++, p++)
                {
                    Sint32 angle = (slRandom() & 0x7fff) + DEGtoANG(90);
                    Sint32 speed = (slRandom() & 511) + 512;

                    p->x         = x;
                    p->y         = toFIXED(100);
                    p->velocityX = (slSin(angle) * speed) >> 6;
                    p->velocityY = (slCos(angle) * speed) >> 5;
                    p->variant   = (slRandom() & 15) + 16;
                }
            }
            for (i = 0, drawn = state->particles; i != TRIDENT_PARTICLES;
                 i++, drawn++)
            {
                if ((Uint32)drawn->variant < TRIDENT_FLASH_TICKS)
                {
                    blit[0](
                        canvas,
                        RamMapMetatileBuffer + TRIDENT_FLASH_BURST
                            + (drawn->variant / 4) * PICTURE_BYTES(FLASH_BURST),
                        FIXED_INTEGER_PART(drawn->x) - FLASH_BURST_WIDTH / 2,
                        FIXED_INTEGER_PART(drawn->y) - FLASH_BURST_HEIGHT / 2,
                        FLASH_BURST_WIDTH,
                        FLASH_BURST_HEIGHT);
                    btParticleAdvanceWithGravity2D(drawn, 62, -toFIXED(1) / 4);
                }
                drawn->variant++;
            }
            for (i        = 0,
                cellTable = (const Uint8 *)BattleEffectMotePictures,
                drawn     = TRIDENT_SPARKS;
                 i != TRIDENT_SPARK_COUNT;
                 i++, drawn++)
            {
                Sint32 moteSize;
                Sint32 at;

                if (drawn->variant < 0)
                {
                    continue;
                }
                moteSize = (drawn->variant >> 3) + 1;
                at       = (moteSize - 1) * 2;
                blit[0](canvas,
                        sprites + *(const Uint16 *)(cellTable + at),
                        FIXED_INTEGER_PART(drawn->x) - moteSize / 2,
                        FIXED_INTEGER_PART(drawn->y) - moteSize,
                        moteSize,
                        moteSize * 2);
                drawn->variant--;
                btParticleAdvanceWithGravity2D(drawn, 56, toFIXED(1) / 8);
            }
        }

        // Glints flash up and down the Trident.
        if ((Uint32)(frame - 24) <= 39)
        {
            for (i = 0; i != 4; i++)
            {
                Sint32 k     = i & 3;
                Sint32 angle = slRandom();
                Sint32 x     = centerX + (FIXEDtoINT(slSin(angle) << 3))
                         - (BattleEffectGlintPictureWidths[k] >> 1);
                Sint32 y = (i << 5) + (FIXEDtoINT(slCos(angle) << 4))
                         - (BattleEffectGlintPictureHeights[k] >> 1);
                Uint32 flip = slRandom();

                EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                                    TridentGlintFlips[flip & 3]
                                        | EFFECT_CLIP_BOUNDS,
                                    BLITTER_MAX);
                (RamHeapSlots->ramCodePaired)(
                    canvas,
                    state->sheet + BattleEffectGlintPictures[k],
                    x,
                    y,
                    BattleEffectGlintPictureWidths[k],
                    BattleEffectGlintPictureHeights[k]);
                slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
            }
        }
        btCameraShake(16, 16);
        EFFECT_END_TICK(state);
    }
    slCloseEvent(btEffectTransferCanvas);
    slHeapSlotRelease(HEAP_SLOT_RAM_CODE);
    for (i = 0; i != TRIDENT_SPRITES; i++)
    {
        fdSpriteDestroyStub(state->sprites[i]);
    }
    btEffectEndCanvasLayer();
}

#undef TRIDENT_TICKS
#undef TRIDENT_STRIKE_TICK
#undef TRIDENT_SPRITES
#undef TRIDENT_SPRITE_HEIGHT
#undef TRIDENT_HEIGHT
#undef TRIDENT_WINDOW_TOP
#undef TRIDENT_WINDOW_BOTTOM
#undef TRIDENT_WINDOW_HEIGHT
#undef TRIDENT_SPARKS
#undef TRIDENT_SPARK_COUNT
#undef TRIDENT_PARTICLES
#undef TRIDENT_DISCS
#undef TRIDENT_DISC_TICKS
#undef TRIDENT_FLASH_TICKS
#undef TRIDENT_DISC_SIZES
#undef TRIDENT_DISC_PICTURES
#undef TRIDENT_DISC_TABLE
#undef TRIDENT_GROUND_DISC
#undef TRIDENT_JAGGED_STREAKS
#undef TRIDENT_BOLTS
#undef TRIDENT_BOLT_SPINS
#undef TRIDENT_FIRST_BOLT_TICK
#undef TRIDENT_BOLT_SHADE
#undef TRIDENT_RING_TILT
#undef TRIDENT_RINGS
#undef TRIDENT_FLAME_ZIGZAG
#undef TRIDENT_BILLOW
#undef TRIDENT_FLASH_BURST
#undef CYLINDER_RING_START_SCALE
#undef CYLINDER_RING_GROWTH
