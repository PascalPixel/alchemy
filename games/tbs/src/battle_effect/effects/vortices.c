// Froth's bubbles that burst into whirling vortices, and Whirlwind's tornadoes.

#include "../battle_effect_internal.h"

#define WHIRLWIND_TICKS             80

// The vortex sheet: three turns of the vortex's left half, drawn with its
// mirror beside it, then the bubble.
#define FROTH_VORTEX_HALF_WIDTH     16
#define FROTH_VORTEX_HALF_HEIGHT    64
#define FROTH_VORTEX_TURNS          3
#define FROTH_BUBBLE_PICTURE_WIDTH  12
#define FROTH_BUBBLE_PICTURE_HEIGHT 24
#define FROTH_BUBBLE_PICTURE                                                   \
    (FROTH_VORTEX_TURNS * PICTURE_BYTES(FROTH_VORTEX_HALF))
// The bubbles set out in the effect's particles, of which each variant flies
// its FROTH_BUBBLE_COUNT; the targets' places follow from FROTH_FIRST_TARGET.
#define FROTH_BUBBLE_SLOTS         30
#define FROTH_FIRST_TARGET         32
// The ticks a vortex whirls where a bubble landed.
#define FROTH_VORTEX_TICKS         16

// The glints that sparkle on the tornadoes, four on each of at most four.
#define WHIRLWIND_GLINTS_EACH      4
#define WHIRLWIND_GLINTS           (4 * WHIRLWIND_GLINTS_EACH)
// A glint shows three pictures, two ticks each, then starts again elsewhere on
// its tornado.
#define WHIRLWIND_GLINT_TICKS      6
// The sweep sways this far either way, a sway every 64 ticks, and each tornado
// turns round it every 32.
#define WHIRLWIND_SWEEP_SWAY       16

// The tornado pictures, after the six glint pictures in the sheet: a tornado is
// three strips stacked, in three turns, the sheet holding each turn's top and
// bottom strips in pairs, then the three middle strips.
#define WHIRLWIND_TORNADO_PICTURES GLINT_SET_BYTES
#define WHIRLWIND_SECTION_BYTES    PICTURE_BYTES(TORNADO_STRIP)

// Bubbles fly out of the user, hang, and home in on the targets; each that
// lands bursts into a whirling vortex, knocking back its target, while the
// camera swings round.
//
// Abilities: Froth, Froth Sphere, Froth Spiral.
void btEffectRunFroth(BATTLE_EFFECT_PARM *args)
{
    SCREEN_POINT         screenPos;
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    BLITTER_PAIR         draw;
    Uint8               *palette;
    ACTOR               *src;
    ACTOR               *actor;
    PARTICLE            *bubble;
    PARTICLE            *place;
    PARTICLE            *aim;
    BATTLE_CAMERA       *camera;
    Sint32               frame;
    FIXED                y;
    Sint32               i;
    Sint8               *struck;

    // Nonzero once a bubble has struck.
    struck      = (Sint8 *)RamMapGridMetatileBuffer;
    state       = HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_EFFECT);
    canvas      = HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_CANVAS);
    state->args = args;
    btEffectStartCanvasLayer(BGCNT_PRIORITY(1));
    palette = slResourceGetTableEntry(RESOURCE_VORTEX_SHEET);
    slWordsCopy(BG_PLTT, palette, SHEET_PALETTE_BYTES);
    palette += SHEET_PALETTE_BYTES;
    slDecompressTaggedLZ(palette, state->sheet);
    EFFECT_LOAD_BLITTER(
        HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, COMPOSITE_LIGHTEN);
    draw[0] = EFFECT_BLITTER(HEAP_SLOT_RAM_CODE);
    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                        EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP,
                        COMPOSITE_LIGHTEN);
    REG_BLDALPHA = BLEND_ALPHA(15, 15);
    draw[1]      = EFFECT_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED);
    src          = btObjectGetStub(state->args->user)->actor;
    y            = src->y.fixed + btUnitGetEffectHeightStub(state->args->user);
    for (i = 0; i != FROTH_BUBBLE_SLOTS; i++)
    {
        bubble = &state->particles[i];
        SET_POSITION(bubble, src->x.fixed, y, src->z.fixed);
        SET_VELOCITY(bubble,
                     toFIXED((Sint32)((slRandom() & 255) - 127)) >> 5,
                     toFIXED((Sint32)((slRandom() & 127) - 16)) >> 6,
                     toFIXED((Sint32)((slRandom() & 255) - 127)) >> 5);
        bubble->variant = -1;
        struck[i]       = 0;
    }
    EFFECT_FOR_EACH_TARGET(i, state->args)
    {
        place = &state->particles[FROTH_FIRST_TARGET + i];
        actor = btObjectGetStub(state->args->targets[i])->actor;
        SET_POSITION(place, actor->x.fixed, 0, actor->z.fixed);
    }
    state->cameraDelta = 0;
    state->cameraPhase = CAMERA_PHASE_IDLE;
    slSetEvent(btCameraApplyPhasedDelta, EVENT_PASS_VBLANK);
    EFFECT_START_TRANSFER(
        state, CANVAS_COPY_AND_FADE, CANVAS_FADE_THREE_QUARTERS);
    slSoundPlayStub(SE_SCATTER);

    for (frame = 0; frame != VorticesCounts[state->args->variant][FROTH_TICKS];
         frame++)
    {
        camera = HEAP_SLOT_BLOCK(HEAP_SLOT_CAMERA);
        if (frame >= 17 && frame < 64)
            state->cameraDelta = TRIG_TURN * 3 / 512;
        else
            state->cameraDelta = 0;
        if (frame == VorticesCounts[state->args->variant][FROTH_TICKS] - 16)
            EFFECT_SHOW_DAMAGE(SE_WATER);
        EFFECT_VIEW_FROM_CAMERA(camera);
        for (i = 0;
             i != VorticesCounts[state->args->variant][FROTH_BUBBLE_COUNT];
             i++)
        {
            bubble = &state->particles[i];
            // The bubbles set out one every two ticks.
            if (frame > i * 2 && struck[i] == 0)
            {
                btProjectionPoint(bubble, &screenPos);
                screenPos.x >>= 1;
                // DEAD: the clamped depth is never read; the ROM keeps the
                // clamp.
                CLAMP(screenPos.depth, MOTE_DEPTH_NEAR, MOTE_DEPTH_FAR);
                draw[0](canvas,
                        state->sheet + FROTH_BUBBLE_PICTURE,
                        screenPos.x - FROTH_BUBBLE_PICTURE_WIDTH / 2,
                        screenPos.y - FROTH_BUBBLE_PICTURE_HEIGHT / 2,
                        FROTH_BUBBLE_PICTURE_WIDTH,
                        FROTH_BUBBLE_PICTURE_HEIGHT);
                bubble->x += bubble->velocityX;
                bubble->y += bubble->velocityY;
                bubble->z += bubble->velocityZ;
            }
            // From 48 ticks out a bubble homes in on its target, held back
            // until 85 ticks out.
            if (frame > i * 2 + 48 && struck[i] == 0)
            {
                aim                = &state->particles[FROTH_FIRST_TARGET
                                        + i % state->args->targetCount];
                bubble->velocityX += (aim->x - bubble->x) >> 9;
                bubble->velocityY += (aim->y - bubble->y) >> 9;
                bubble->velocityZ += (aim->z - bubble->z) >> 9;
                if (frame < i * 2 + 85)
                {
                    SET_VELOCITY(bubble,
                                 bubble->velocityX * 60 / DAMPING_SCALE,
                                 bubble->velocityY * 60 / DAMPING_SCALE,
                                 bubble->velocityZ * 60 / DAMPING_SCALE);
                }
                // On the ground it strikes, and from then its x and y hold the
                // vortex's place on the canvas.
                if (bubble->y < 0)
                {
                    struck[i]       = 1;
                    bubble->variant = 0;
                    bubble->x       = screenPos.x;
                    bubble->y       = screenPos.y + (slRandom() & 31) - 16;
                    btEffectTintBattler(
                        state->args->targets[i % state->args->targetCount],
                        SPRITE_COLOR_WHITE,
                        POSE_DAMAGE,
                        i % state->args->targetCount,
                        4);
                    btMotionApplyKnockbackStub(
                        state->args->targets[i % state->args->targetCount],
                        KNOCKBACK_NUDGE);
                    state->shakeFrame = 4;
                    slSoundPlayStub(SE_WATER);
                }
            }
            // The vortex where a bubble landed, a turn every two ticks.
            if (bubble->variant >= 0 && bubble->variant < FROTH_VORTEX_TICKS)
            {
                draw[0](canvas,
                        state->sheet
                            + (bubble->variant / 2) % FROTH_VORTEX_TURNS
                                  * PICTURE_BYTES(FROTH_VORTEX_HALF),
                        bubble->x - FROTH_VORTEX_HALF_WIDTH,
                        bubble->y - 56,
                        FROTH_VORTEX_HALF_WIDTH,
                        FROTH_VORTEX_HALF_HEIGHT);
                draw[1](canvas,
                        state->sheet
                            + (bubble->variant / 2) % FROTH_VORTEX_TURNS
                                  * PICTURE_BYTES(FROTH_VORTEX_HALF),
                        bubble->x,
                        bubble->y - 56,
                        FROTH_VORTEX_HALF_WIDTH,
                        FROTH_VORTEX_HALF_HEIGHT);
                bubble->variant++;
            }
        }
        btCameraShake(state->args->variant * 2 + 2,
                      state->args->variant * 2 + 2);
        if (state->cameraPhase == CAMERA_PHASE_IDLE)
            state->cameraPhase = CAMERA_PHASE_TICK_DONE;
        EFFECT_END_TICK(state);
    }

    slCloseEvent(btCameraApplyPhasedDelta);
    EFFECT_FINISH_CANVAS();
}

// Tornadoes sweep across the targets, sparkling with glints, and the targets
// reel again and again.
//
// Abilities: Whirlwind, Tornado, Tempest, Gale, Typhoon, Hurricane.
void btEffectRunWhirlwind(BATTLE_EFFECT_PARM *args)
{
    BLITTER_PAIR         draw;
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    FIXED                sweep;
    Uint8               *palette;
    PARTICLE            *glint;
    Sint32               frame;
    Sint32               x;
    Sint32               y;
    Sint32               segment;
    Sint32               picture;
    Sint32               i;
    Sint32               j;

    state       = HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_EFFECT);
    canvas      = HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_CANVAS);
    state->args = args;
    btEffectStartCanvasLayer(BGCNT_PRIORITY(1));
    REG_BLDALPHA = EFFECT_BLEND_ADD;
    palette      = slResourceGetTableEntry(RESOURCE_TORNADO_SHEET);
    slWordsCopy(BG_PLTT, palette, SHEET_PALETTE_BYTES);
    palette += SHEET_PALETTE_BYTES;
    slDecompressTaggedLZ(palette, state->sheet);
    EFFECT_LOAD_BLITTER(
        HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, COMPOSITE_LIGHTEN);
    draw[0] = EFFECT_BLITTER(HEAP_SLOT_RAM_CODE);
    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                        EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X,
                        COMPOSITE_LIGHTEN);
    draw[1] = EFFECT_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED);

    for (j = 0; j != WHIRLWIND_GLINTS; j++)
    {
        glint          = &state->particles[j];
        glint->x       = slRandom() & 31;
        glint->y       = (slRandom() & 63) + 16;
        glint->variant = -(slRandom() & 15);
    }
    EFFECT_START_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
    REG_BLDALPHA = EFFECT_BLEND_CANVAS(0); // invisible to start with
    slSynch(1);
    slSoundPlayStub(SE_RUMBLE);

    for (frame = 0; frame != WHIRLWIND_TICKS; frame++)
    {
        // The sweep sways from side to side, over the targets' side of the
        // field.
        sweep = slSin(frame * (TRIG_TURN / 64)) * WHIRLWIND_SWEEP_SWAY;
        if (frame == 32)
            EFFECT_SHOW_DAMAGE(SE_IMPACT);
        // The canvas flashes seven times, every 8 ticks.
        for (i = 0; i != 7; i++)
        {
            if (frame == i * 8 + 16)
                slWordsFill(canvas, CANVAS_BYTES, CANVAS_FILL_WORD(8));
        }
        if (state->args->side == EFFECT_SIDE_PARTY)
            sweep += toFIXED(32);
        else
            sweep -= toFIXED(32);
        // The tornadoes fade in over 16 ticks, and out over the last 16.
        if (frame <= 16)
            REG_BLDALPHA = EFFECT_BLEND_CANVAS(frame);
        if (frame > 63)
            REG_BLDALPHA = EFFECT_BLEND_CANVAS(WHIRLWIND_TICKS - 1 - frame);
        for (i = 0;
             i != VorticesShapes[state->args->variant][WHIRLWIND_TORNADOES];
             i++)
        {
            x = FIXEDtoINT(
                    VorticesShapes[state->args->variant][WHIRLWIND_SWAY]
                        * slSin(frame * (TRIG_TURN / 32) + i * DEGtoANG(90))
                    + sweep)
              + 40;
            y = FIXEDtoINT(slCos(frame * (TRIG_TURN / 32) + i * DEGtoANG(90))
                           * 2);
            // Its top, middle and bottom strips, a turn every two ticks.
            segment = (frame / 2) % 3;
            draw[0](canvas,
                    state->sheet + segment * (2 * WHIRLWIND_SECTION_BYTES)
                        + WHIRLWIND_TORNADO_PICTURES,
                    x,
                    y + 16,
                    TORNADO_STRIP_WIDTH,
                    TORNADO_STRIP_HEIGHT);
            draw[0](canvas,
                    state->sheet + segment * WHIRLWIND_SECTION_BYTES
                        + (WHIRLWIND_TORNADO_PICTURES
                           + 6 * WHIRLWIND_SECTION_BYTES),
                    x,
                    y + 48,
                    TORNADO_STRIP_WIDTH,
                    TORNADO_STRIP_HEIGHT);
            draw[0](
                canvas,
                state->sheet + segment * (2 * WHIRLWIND_SECTION_BYTES)
                    + (WHIRLWIND_TORNADO_PICTURES + WHIRLWIND_SECTION_BYTES),
                x,
                y + 80,
                TORNADO_STRIP_WIDTH,
                TORNADO_STRIP_HEIGHT);
            // Its glints, of the sheet's two kinds, every other one mirrored.
            for (j = 0; j != WHIRLWIND_GLINTS_EACH; j++)
            {
                glint = &state->particles[i * WHIRLWIND_GLINTS_EACH + j];
                if (glint->variant >= 0)
                {
                    picture = glint->variant / 2 + (j / 2) * 3;
                    draw[j & 1](canvas,
                                state->sheet
                                    + BattleEffectGlintPictures[picture],
                                glint->x + x,
                                glint->y + y,
                                BattleEffectGlintPictureWidths[picture],
                                BattleEffectGlintPictureHeights[picture]);
                }
                glint->variant++;
                if (glint->variant == WHIRLWIND_GLINT_TICKS)
                {
                    glint->x       = slRandom() & 31;
                    glint->y       = (slRandom() & 63) + 16;
                    glint->variant = 0;
                }
            }
        }
        // Each target reels at every flash, a few ticks after the one before.
        EFFECT_FOR_EACH_TARGET(j, state->args)
        {
            for (i = 0; i != 7; i++)
            {
                if (frame == i * 8 + j * 3 + 16)
                {
                    btEffectTintBattler(state->args->targets[j],
                                        SPRITE_COLOR_WHITE,
                                        POSE_DAMAGE,
                                        j,
                                        4);
                    btMotionApplyKnockbackStub(state->args->targets[j],
                                               KNOCKBACK_BOUNCE);
                }
            }
        }
        state->shakeFrame = 1;
        btCameraShake(VorticesShapes[state->args->variant][WHIRLWIND_SHAKE],
                      VorticesShapes[state->args->variant][WHIRLWIND_SHAKE]
                          * 2);
        EFFECT_END_TICK(state);
    }

    EFFECT_RELEASE_BLITTERS();
    slCloseEvent(btEffectTransferCanvas);
    btEffectEndCanvasLayer();
}

#undef WHIRLWIND_TICKS
#undef FROTH_VORTEX_HALF_WIDTH
#undef FROTH_VORTEX_HALF_HEIGHT
#undef FROTH_VORTEX_TURNS
#undef FROTH_BUBBLE_PICTURE_WIDTH
#undef FROTH_BUBBLE_PICTURE_HEIGHT
#undef FROTH_BUBBLE_PICTURE
#undef FROTH_BUBBLE_SLOTS
#undef FROTH_FIRST_TARGET
#undef FROTH_VORTEX_TICKS
#undef WHIRLWIND_GLINTS_EACH
#undef WHIRLWIND_GLINTS
#undef WHIRLWIND_GLINT_TICKS
#undef WHIRLWIND_SWEEP_SWAY
#undef WHIRLWIND_TORNADO_PICTURES
#undef WHIRLWIND_SECTION_BYTES
