// The healing motes of Ply, Wish, Cure, Cure Poison, Tonic and Psy Crystal.

#include "../battle_effect_internal.h"

#define HEALING_SPARKS          512 // sparks in PARTICLES

// Healing sparkles come in seven modes of one runner, the wrappers naming the
// mode of each effect. Each mote keeps its place relative to its target, so the
// swirl is one turn of the whole group.

// the Djinni picture in the sprite sheet
#define HEALING_DJINNI_PICTURE  4096
// How far the Djinni sways to either side, in screen pixels.
#define HEALING_DJINNI_SWAY     20
// Each target's motes: HEALING_MOTES for the stronger variant, half that for
// the basic and twice for the strongest. A target's motes start HEALING_MOTES
// after the last target's in PARTICLES, so the strongest variant's run on into
// the next target's.
#define HEALING_MOTES           64
// The ticks each target's ring of Cure motes lags the last target's in its
// turn.
#define HEALING_CURE_RING_LAG   40
// A sparkle or mote is drawn at one of three sizes by its depth, from
// HEALING_MOTE_DEPTH_NEAR, one size smaller every HEALING_MOTE_DEPTH_STEP
// farther, its depth held below HEALING_MOTE_DEPTH_FAR.
#define HEALING_MOTE_DEPTH_NEAR 314
#define HEALING_MOTE_DEPTH_STEP 128
#define HEALING_MOTE_DEPTH_FAR  634

// The healing motes' modes (btEffectRunHealingMotes), each named for the first
// ability that plays it.
typedef enum HEALING_MOTES_MODE
{
    HEALING_MODE_PLY,         // swirling sparkles, the canvas at its own width
    HEALING_MODE_WISH,        // motes tumbling in from all around
    HEALING_MODE_CURE,        // a ring of motes below each target
    HEALING_MODE_CURE_POISON, // sparkles that go out one by one
    HEALING_MODE_RESTORE,     // the same, turning on a second axis
    HEALING_MODE_TONIC,       // played exactly as HEALING_MODE_RESTORE
    HEALING_MODE_PSY_CRYSTAL  // motes in the Mars Djinni palette
} HEALING_MOTES_MODE;

// Sparkles of light swirl around each target and close in on it, in the ice
// shard's or ice block's colours, with the canvas shown at its own width and
// centred on the first target.
//
// Abilities: Ply, Ply Well, Pure Ply, Herb, Nut, Vial, Potion, Soothing Water;
// Fizz.
void btEffectRunPly(BATTLE_EFFECT_PARM *args)
{
    btEffectRunHealingMotes(args, HEALING_MODE_PLY);
}

// Healing motes tumble in on each target from all around it.
//
// Abilities: Wish, Wish Well, Pure Wish; Regenerate; Reflect; Spritz.
void btEffectRunWish(BATTLE_EFFECT_PARM *args)
{
    btEffectRunHealingMotes(args, HEALING_MODE_WISH);
}

// A ring of healing motes below each target closes in on it, in the blast
// sprite sheet's colours.
//
// Abilities: Cure, Cure Well, Potent Cure, Corn; Worms.
void btEffectRunCure(BATTLE_EFFECT_PARM *args)
{
    btEffectRunHealingMotes(args, HEALING_MODE_CURE);
}

// Sparkles twinkle around each target, four more a tick, and go out one by one
// instead of closing in.
//
// Abilities: Cure Poison, Restore, Antidote, Elixir.
void btEffectRunCurePoison(BATTLE_EFFECT_PARM *args)
{
    if (args->variant == EFFECT_VARIANT_BASIC)
    {
        btEffectRunHealingMotes(args, HEALING_MODE_CURE_POISON);
        return;
    }
    btEffectRunHealingMotes(args, HEALING_MODE_RESTORE);
}

// Plays the healing motes as Restore shows them; no effect table entry reaches
// this one.
UNUSED void btEffectRunUnusedRestoreMotes(BATTLE_EFFECT_PARM *args)
{
    btEffectRunHealingMotes(args, HEALING_MODE_RESTORE);
}

// Sparkles twinkle around each target, turning on two axes, and go out one by
// one; the runner plays HEALING_MODE_TONIC exactly as HEALING_MODE_RESTORE.
//
// Abilities: Tonic.
void btEffectRunTonic(BATTLE_EFFECT_PARM *args)
{
    btEffectRunHealingMotes(args, HEALING_MODE_TONIC);
}

// Healing motes gather around each target in the Mars Djinni palette; with a
// prelude, a Mars Djinni appears first.
//
// Abilities: Psy Crystal, Adept Ring, Ember.
void btEffectRunPsyCrystal(BATTLE_EFFECT_PARM *args)
{
    btEffectRunHealingMotes(args, HEALING_MODE_PSY_CRYSTAL);
}

// Motes of light scattered around each target swirl in towards it, one target
// after another.
void btEffectRunHealingMotes(BATTLE_EFFECT_PARM *args, Uint32 mode)
{
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    Sint32               frameCount;
    Sint32               member;
    Uint8               *sprites;
    Sint32               motesPerTarget;
    Sint32               canvasShiftX;
    Sint32               doubleWidth;
    Sint32               frame;
    Sint32               i;
    Uint8               *resource;
    SCREEN_POINT         base;
    SCREEN_POINT         screen;
    Sint32               point[3];
    Sint32               originX;
    Sint32               originY;
    BLITTER_PAIR         blit;

    state        = HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_EFFECT);
    canvas       = HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_CANVAS);
    sprites      = HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_SHEET);
    canvasShiftX = 0;
    state->args  = args;
    btEffectStartCanvasLayer(0);

    if (state->args->prelude == 1)
    {
        Sint32 element =
            mode == HEALING_MODE_PSY_CRYSTAL ? ELEMENT_MARS : ELEMENT_MERCURY;

        if (mode == HEALING_MODE_PSY_CRYSTAL || mode == HEALING_MODE_PLY)
            btEffectRunDjinniEntrance(args,
                                      element,
                                      state->args->side,
                                      DJINNI_ANCHOR_OVER_TARGET,
                                      &originX,
                                      &originY);
        else
            btEffectRunDjinniEntrance(args,
                                      element,
                                      state->args->side,
                                      DJINNI_ANCHOR_TARGET_X,
                                      &originX,
                                      &originY);
        state->args->variant = EFFECT_VARIANT_BASIC;
    }

    if (mode == HEALING_MODE_PLY)
    {
        btProjectionScaledUnit(state->args->targets[0], &base);
        canvasShiftX = CANVAS_SIZE / 2 - base.x;
        REG_BG2X     = canvasShiftX << 8;
        REG_BG2PA    = Q_8_8(1);
        doubleWidth  = 0;
    }
    else
    {
        doubleWidth = 1;
    }

    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, sprites, 0, 0);
    btResourceLoadAndDecompress(RESOURCE_SPARKLE_DOTS, state->sheet, 0, 0);
    if (mode <= HEALING_MODE_WISH || mode == HEALING_MODE_CURE_POISON
        || mode == HEALING_MODE_RESTORE || mode == HEALING_MODE_TONIC)
    {
        if (state->args->variant == EFFECT_VARIANT_BASIC)
            resource = slResourceGetTableEntry(RESOURCE_ICE_SHARD_SHEET);
        else
            resource = slResourceGetTableEntry(RESOURCE_ICE_BLOCK_SHEET);
    }
    else if (mode == HEALING_MODE_PSY_CRYSTAL)
    {
        resource = slResourceGetTableEntry(RESOURCE_MARS_DJINN_SHEET);
    }
    else
    {
        resource = slResourceGetTableEntry(RESOURCE_BLAST_SHEET);
    }
    slWordsCopy(BG_PLTT, resource, SHEET_PALETTE_BYTES);

    if (doubleWidth == 0)
    {
        if (mode == HEALING_MODE_PSY_CRYSTAL)
            resource = slResourceGetTableEntry(RESOURCE_MARS_DJINN_SHEET);
        else
            resource = slResourceGetTableEntry(RESOURCE_MERCURY_DJINN_SHEET);
    }
    else
    {
        if (mode == HEALING_MODE_PSY_CRYSTAL)
            resource = slResourceGetTableEntry(RESOURCE_MARS_DJINN_SMALL_SHEET);
        else
            resource =
                slResourceGetTableEntry(RESOURCE_MERCURY_DJINN_SMALL_SHEET);
    }
    resource += SHEET_PALETTE_BYTES;
    slDecompressTaggedLZ(resource, state->sheet + HEALING_DJINNI_PICTURE);
    btEffectBuildCanvasBlitters(state->args->side, blit);

    // Scatter the motes around each target's centre.
    if (mode == HEALING_MODE_PLY || mode == HEALING_MODE_PSY_CRYSTAL)
    {
        for (i = 0; i != HEALING_SPARKS; i++)
        {
            PARTICLE *spark = &PARTICLES[i];

            SET_POSITION(spark,
                         ((slRandom() & 0xff) - 127) << 15,
                         ((slRandom() & 0x7f) + 64) << 15,
                         ((slRandom() & 0xff) - 127) << 15);
            spark->variant = 0;
        }
        frameCount = state->args->targetCount * 8 + 88;
    }
    else if (mode == HEALING_MODE_WISH)
    {
        for (i = 0; i != HEALING_SPARKS; i++)
        {
            PARTICLE *spark = &PARTICLES[i];

            SET_POSITION(spark,
                         ((slRandom() & 0xff) - 127) << 15,
                         ((slRandom() & 0xff) - 127) << 15,
                         ((slRandom() & 0xff) - 127) << 15);
            spark->variant = 0;
        }
        frameCount = state->args->targetCount * 8 + 88;
    }
    else if (mode == HEALING_MODE_CURE)
    {
        for (i = 0; i != HEALING_SPARKS; i++)
        {
            PARTICLE *spark   = &PARTICLES[i];
            Sint32    heading = slRandom() & TRIG_ANGLE_MASK;
            Sint32    radius  = (slRandom() & 63) + 32;

            SET_POSITION(spark,
                         slSin(heading) * radius,
                         -toFIXED(50),
                         slCos(heading) * radius);
            spark->velocityY = ((slRandom() & 31) + 32) << 13;
            spark->variant   = 0;
        }
        frameCount = state->args->targetCount * 8 + 88;
    }
    else if (mode == HEALING_MODE_CURE_POISON)
    {
        for (i = 0; i != HEALING_SPARKS; i++)
        {
            PARTICLE *spark = &PARTICLES[i];

            SET_POSITION(spark,
                         ((slRandom() & 0xff) - 127) << 15,
                         ((slRandom() & 0xff) - 127) << 14,
                         ((slRandom() & 0xff) - 127) << 15);
            spark->variant = 0;
        }
        frameCount = state->args->targetCount * 8 + 72;
    }
    else
    {
        for (i = 0; i != HEALING_SPARKS; i++)
        {
            PARTICLE *spark = &PARTICLES[i];

            SET_POSITION(spark,
                         ((slRandom() & 0xff) - 127) << 15,
                         ((slRandom() & 0xff) - 127) << 15,
                         ((slRandom() & 0xff) - 127) << 15);
            spark->variant = 0;
        }
        frameCount = state->args->targetCount * 8 + 72;
    }

    motesPerTarget = HEALING_MOTES;
    if (state->args->variant == EFFECT_VARIANT_BASIC)
        motesPerTarget = HEALING_MOTES / 2;
    else if (state->args->variant == EFFECT_VARIANT_STRONGEST)
        motesPerTarget = HEALING_MOTES * 2;
    state->transferMode  = CANVAS_COPY_AND_FADE;
    state->transferValue = CANVAS_FADE_THREE_QUARTERS;
    slSetEvent(btEffectTransferCanvas, EVENT_PASS_VBLANK);

    for (frame = 0; frame != frameCount; frame++)
    {
        BATTLE_CAMERA *camera = BattleCameraWork;

        if (frame == 40)
            EFFECT_SHOW_DAMAGE(0);

        // The Djinni sways, then rises away.
        if (state->args->prelude == 1)
        {
            if (doubleWidth == 0)
            {
                Sint32 x = FIXEDtoINT(slSin(frame * (TRIG_TURN / 32))
                                      * HEALING_DJINNI_SWAY)
                         + originX + canvasShiftX - DJINNI_WIDTH / 2;
                Sint32 y = FIXEDtoINT(slCos(frame * (TRIG_TURN / 32)) * 4)
                         + originY - 24;

                if (frame > 32)
                    y = y - frame * 2 + 64;
                blit[0](canvas,
                        state->sheet + HEALING_DJINNI_PICTURE,
                        x,
                        y,
                        DJINNI_WIDTH,
                        DJINNI_HEIGHT);
                if (frame <= 3)
                    blit[1](canvas,
                            state->sheet + HEALING_DJINNI_PICTURE,
                            x,
                            y,
                            DJINNI_WIDTH,
                            DJINNI_HEIGHT);
            }
            else
            {
                Sint32 x = FIXEDtoINT(slSin(frame * (TRIG_TURN / 32))
                                      * (HEALING_DJINNI_SWAY / 2))
                         + originX / 2 - SMALL_DJINNI_WIDTH / 2;
                Sint32 y = FIXEDtoINT(slCos(frame * (TRIG_TURN / 32)) * 4)
                         + originY - 24;

                if (frame > 32)
                    y = y - frame * 2 + 64;
                blit[0](canvas,
                        state->sheet + HEALING_DJINNI_PICTURE,
                        x,
                        y,
                        SMALL_DJINNI_WIDTH,
                        SMALL_DJINNI_HEIGHT);
                if (frame <= 3)
                    blit[1](canvas,
                            state->sheet + HEALING_DJINNI_PICTURE,
                            x,
                            y,
                            SMALL_DJINNI_WIDTH,
                            SMALL_DJINNI_HEIGHT);
            }
        }

        EFFECT_FOR_EACH_TARGET(member, state->args)
        {
            ACTOR *actor = btObjectGetStub(state->args->targets[member])->actor;
            Sint32 start = member * 8;

            EFFECT_VIEW_FROM_CAMERA(camera);
            SET_VECTOR(point, actor->x.fixed, toFIXED(40), actor->z.fixed);
            slMatrixTranslateVector(point);
            if (frame == start + 20)
                slSoundPlayStub(SE_RECOVERY);
            if (frame == start + 36)
                btEffectTintBattler(state->args->targets[member],
                                    SPRITE_COLOR_WHITE,
                                    TINT_KEEP,
                                    member,
                                    28);

            // Each target's motes swirl round it.
            if (frame > start)
            {
                if (mode == HEALING_MODE_PLY
                    || mode == HEALING_MODE_PSY_CRYSTAL)
                {
                    slRotY((frame - start) * (TRIG_TURN / 128));
                }
                else if (mode == HEALING_MODE_WISH)
                {
                    slRotX(frame * (TRIG_TURN / 128));
                    slRotZ(frame * (TRIG_TURN / 128));
                }
                else if (mode == HEALING_MODE_CURE)
                {
                    slRotY((frame - member * HEALING_CURE_RING_LAG)
                           * (TRIG_TURN / 128));
                }
                else if (mode == HEALING_MODE_CURE_POISON)
                {
                    slRotY((frame - start) * (TRIG_TURN / 128));
                }
                else
                {
                    slRotY((frame - start) * (TRIG_TURN / 128));
                    slRotX((frame - start) * (TRIG_TURN / 128));
                }

                // Four motes appear each tick.
                for (i = 0; i != motesPerTarget; i++)
                {
                    PARTICLE *spark = &PARTICLES[member * HEALING_MOTES + i];
                    Sint32    endFrame;

                    if (mode == HEALING_MODE_CURE_POISON
                        || mode == HEALING_MODE_RESTORE
                        || mode == HEALING_MODE_TONIC)
                        endFrame = start + i / 2 + 32;
                    else
                        endFrame = 65536;
                    if (frame > start + i / 4 && frame < endFrame)
                    {
                        Sint32 xx       = (spark->x >> 8) * (spark->x >> 8);
                        Sint32 yy       = (spark->y >> 8) * (spark->y >> 8);
                        Sint32 zz       = (spark->z >> 8) * (spark->z >> 8);
                        Sint32 distance = slSquartIWRAM(xx + yy + zz) >> 9;

                        if (distance != 0)
                        {
                            Sint32 size;

                            btProjectionPoint(spark, &screen);
                            if (mode == HEALING_MODE_PLY)
                                screen.x += canvasShiftX;
                            else
                                screen.x >>= 1;
                            screen.y += 16;

                            CLAMP(screen.depth,
                                  HEALING_MOTE_DEPTH_NEAR,
                                  HEALING_MOTE_DEPTH_FAR);
                            size = 3
                                 - (screen.depth - HEALING_MOTE_DEPTH_NEAR)
                                       / HEALING_MOTE_DEPTH_STEP;
                            if (mode == HEALING_MODE_PLY)
                                size = (i * 4 + frame) % 9;
                            if (mode == HEALING_MODE_PLY
                                || mode == HEALING_MODE_CURE_POISON
                                || mode == HEALING_MODE_RESTORE
                                || mode == HEALING_MODE_TONIC)
                            {
                                Uint8 *picture =
                                    state->sheet
                                    + BattleEffectSparklePictures[size];
                                Uint32 edge = BattleEffectSparkleSizes[size];
                                Uint32 half = edge >> 1;

                                blit[1](canvas,
                                        picture,
                                        screen.x - half,
                                        screen.y - half,
                                        edge,
                                        edge);
                            }
                            else
                            {
                                EFFECT_DRAW_MOTE(blit[1],
                                                 canvas,
                                                 sprites,
                                                 screen.x,
                                                 screen.y,
                                                 size);
                            }

                            // Ply, Wish, Cure and Psy Crystal draw the motes
                            // in; the others leave them where they are until
                            // they go out.
                            if (mode <= HEALING_MODE_CURE
                                || mode == HEALING_MODE_PSY_CRYSTAL)
                            {
                                spark->x -= spark->x / distance;
                                spark->y -= spark->y / distance;
                                spark->z -= spark->z / distance;
                            }
                        }
                    }
                }
            }
        }
        EFFECT_END_TICK(state);
    }

    EFFECT_FINISH_CANVAS();
}

#undef HEALING_DJINNI_PICTURE
#undef HEALING_DJINNI_SWAY
#undef HEALING_MOTES
#undef HEALING_CURE_RING_LAG
#undef HEALING_MOTE_DEPTH_NEAR
#undef HEALING_MOTE_DEPTH_STEP
#undef HEALING_MOTE_DEPTH_FAR
