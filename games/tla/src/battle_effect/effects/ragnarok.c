// Ragnarok.

#include "../battle_effect_internal.h"

// A flash waits out its life, the ring's inner ones least, and in its last
// FLASH_BURN_TICKS burns down from FlashBurstSheet's fireball to embers, a
// picture every three ticks.
#define FLASH_LIFE              25
#define FLASH_BURN_TICKS        18
// The canvas line the sparks bounce on, and where the falling sword, its pillar
// of fire and its dust stop.
#define SWORD_GROUND_Y          108

// FlameBladeSheet's blade, then FlashBurstSheet's pictures.
#define RAGNAROK_BLADE_WIDTH    64
#define RAGNAROK_BLADE_HEIGHT   128
#define RAGNAROK_FLASH_PICTURES PICTURE_BYTES(RAGNAROK_BLADE)
// The blade comes down to RAGNAROK_BLADE_HOLD_TOP, and is not drawn below
// RAGNAROK_BLADE_FLOOR.
#define RAGNAROK_BLADE_HOLD_TOP 16
#define RAGNAROK_BLADE_FLOOR    104

// Columns, particles, and ticks.
#define RAGNAROK_COLUMNS        2 // columns that strike
// columns given particles; the third is unused
#define RAGNAROK_SEEDED         3
#define RAGNAROK_FLASHES        16  // flashes kept per column
#define RAGNAROK_RING           12  // of which drawn as the ring
#define RAGNAROK_SPARKS         340 // sparks kept per column
#define RAGNAROK_DRAWN_SPARKS   256 // of which flown

#define RAGNAROK_TICKS          80
#define BLADE_SWING_TICKS       10  // the blade comes down
#define BLADE_HOLD_TICK         20  // then holds, then creeps on
#define BLADE_LAST_TICK         39  // the last tick the blade shows
#define FIRST_STRIKE_TICK                                                      \
    16                              // the first column strikes; each after it 8
                                    // ticks later
#define RESULT_TICK 40              // the damage shows

// A huge flaming blade swings down over the targets, holds and creeps on, while
// two columns of light burst over them eight ticks apart, each in a ring of
// flashes and a spray of sparks that bounce on the ground; the targets flash as
// each column strikes and are struck six ticks later.
//
// Abilities: Ragnarok.
void btEffectRunRagnarok(BATTLE_EFFECT_PARM *args)
{
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    Sint32               column;
    Uint8               *cells;
    MOTION_OBJECT       *user;
    DRAW_RECTANGLE       draw[2];
    SCREEN_POINT         target;
    Sint32               baseX;
    Sint32               frame;
    Sint32               i;

    state  = RamHeapSlots->battleEffect;
    canvas = RamHeapSlots->battleCanvas;
    cells  = RamHeapSlots->battleSheet;

    // Open the canvas, pose the user and place the columns.
    user   = btObjectGetStub(args->user)->object;
    btEffectStartCanvasLayer(BGCNT_PRIORITY(1));
    REG_BLDALPHA = EFFECT_BLEND_ADD;
    btEffectBuildCanvasBlitters(args->side, draw);
    fdActorSelectAnimationStub(user, POSE_LEAP);
    fdActorSetAnimationSpeedStub(user, ANIM_STEP_NORMAL * 3);
    btEffectPosProjectBattler(args->targets[0], &target);
    if (args->side == EFFECT_SIDE_ENEMIES)
        baseX = target.x / 2 - 24;
    else
        baseX = target.x / 2 - 92;

    btResourceLoadAndDecompress(RESOURCE_FLAME_BLADE_SHEET, state->sheet, 1, 1);
    btResourceLoadAndDecompress(RESOURCE_FLASH_BURST_SHEET,
                                state->sheet + RAGNAROK_FLASH_PICTURES,
                                1,
                                0);
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, cells, 0, 0);

    // Each column's flashes (a ring, 2 pixels apart, living 25 to 32 ticks) and
    // sparks (from y = 88, at random speeds and angles, living 32 to 39).
    for (column = 0; column != RAGNAROK_SEEDED; column++)
    {
        for (i = 0; i != RAGNAROK_FLASHES; i++)
        {
            PARTICLE *flash  = &state->particles[column * RAGNAROK_FLASHES + i];
            Sint32    radius = i * 2;
            Sint32    angle  = slRandom() & TRIG_ANGLE_MASK;

            flash->x         = slSin(angle) * radius;
            flash->y         = -(slCos(angle) * radius);
            flash->variant   = i / 2 + FLASH_LIFE;
        }

        for (i = 0; i != RAGNAROK_SPARKS; i++)
        {
            PARTICLE *spark = &PARTICLES[column * RAGNAROK_SPARKS + i];
            Sint32    speed;
            Sint32    angle;

            speed = (slRandom() & 0x1ff) + 32;
            angle = slRandom() & TRIG_ANGLE_MASK;
            spark->x =
                toFIXED(RagnarokStrikeColumns[column + args->side * 3] + baseX);
            spark->y         = toFIXED(88);
            spark->velocityX = (slSin(angle) * speed) >> 6;
            spark->velocityY = -(slCos(angle) * speed * 2) >> 6;
            spark->variant   = (slRandom() & 7) + 32;
        }
    }

    EFFECT_START_TRANSFER(
        state, CANVAS_COPY_AND_FADE, CANVAS_FADE_THREE_QUARTERS);

    for (frame = 0; frame != RAGNAROK_TICKS; frame++)
    {
        if (frame == 4)
            slSoundPlayStub(SE_POWER_UP);
        if (frame == 8)
            state->shakeFrame = frame;
        if (frame == 18)
            slSoundPlayStub(SE_CRASH);
        if (frame == RESULT_TICK)
            EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);

        // The blade: down 16 pixels a tick from above the canvas, held, then
        // creeping on.
        if (frame <= BLADE_LAST_TICK)
        {
            Sint32 height;
            Sint32 x;
            Sint32 top;

            height = RAGNAROK_BLADE_HEIGHT;
            if (args->side == EFFECT_SIDE_PARTY)
            {
                if (frame < BLADE_SWING_TICKS)
                {
                    x   = frame * 10 - 8;
                    top = frame * 16 - RAGNAROK_BLADE_HEIGHT;
                }
                else if (frame > BLADE_HOLD_TICK)
                {
                    x   = frame + 62;
                    top = frame * 2 - 24;
                }
                else
                {
                    x   = 82;
                    top = RAGNAROK_BLADE_HOLD_TOP;
                }
            }
            else
            {
                if (frame < BLADE_SWING_TICKS)
                {
                    x   = 128 - frame * 10;
                    top = frame * 16 - RAGNAROK_BLADE_HEIGHT;
                }
                else if (frame > BLADE_HOLD_TICK)
                {
                    x   = 58 - frame;
                    top = frame * 2 - 24;
                }
                else
                {
                    x   = 38;
                    top = RAGNAROK_BLADE_HOLD_TOP;
                }
            }
            if (top + RAGNAROK_BLADE_HEIGHT > RAGNAROK_BLADE_FLOOR)
                height = height - top
                       - (RAGNAROK_BLADE_HEIGHT - RAGNAROK_BLADE_FLOOR);
            if (height > 0)
                draw[0](canvas,
                        state->sheet,
                        x + baseX - RAGNAROK_BLADE_WIDTH / 2,
                        top,
                        RAGNAROK_BLADE_WIDTH,
                        height);
        }

        if (frame > FIRST_STRIKE_TICK)
            btEffectStepPaletteToResource(RESOURCE_BLAST_SHEET);

        for (column = 0; column != RAGNAROK_COLUMNS; column++)
        {
            Sint32 start = column * 8 + FIRST_STRIKE_TICK;

            // The strike: a shake, two ticks of the big flash, then the ring.
            if (frame == start)
                state->shakeFrame = 12;
            if (frame >= start)
            {
                if (frame < start + 2)
                    draw[0](canvas,
                            state->sheet + RAGNAROK_FLASH_PICTURES,
                            RagnarokStrikeColumns[column + args->side * 3]
                                + baseX - FLASH_BURST_WIDTH / 2,
                            56,
                            FLASH_BURST_WIDTH,
                            FLASH_BURST_HEIGHT);
                for (i = 0; i != RAGNAROK_RING; i++)
                {
                    PARTICLE *flash =
                        &state->particles[column * RAGNAROK_FLASHES + i];
                    Sint32 x;
                    Sint32 life;
                    Sint32 y;

                    y = FIXED_INTEGER_PART(flash->y);
                    x = FIXED_INTEGER_PART(flash->x)
                      + RagnarokStrikeColumns[column + args->side * 3] + baseX;
                    life = flash->variant;
                    if (life >= 0 && life < FLASH_BURN_TICKS)
                        draw[0](canvas,
                                state->sheet
                                    + RagnarokFlashPictures[life / 3]
                                          * PICTURE_BYTES(FLASH_BURST)
                                    + RAGNAROK_FLASH_PICTURES,
                                x - FLASH_BURST_WIDTH / 2,
                                y + 56,
                                FLASH_BURST_WIDTH,
                                FLASH_BURST_HEIGHT);
                    life           = flash->variant;
                    flash->variant = life > 0 ? life - 1 : -1;
                }
            }

            // The sparks, from six ticks after the strike, bouncing on the
            // ground.
            if (frame > start + 5)
            {
                for (i = 0; i != RAGNAROK_DRAWN_SPARKS; i++)
                {
                    PARTICLE *spark = &PARTICLES[column * RAGNAROK_SPARKS + i];

                    if (spark->variant > 0)
                    {
                        Sint32 x;
                        Sint32 y;
                        Sint32 size;

                        btParticleAdvanceWithGravity2D(
                            spark, PARTICLE_DAMPING_NONE, toFIXED(1) / 16);
                        spark->variant--;
                        y = spark->y;
                        if (y > toFIXED(SWORD_GROUND_Y))
                        {
                            spark->velocityY = -spark->velocityY / 2;
                        }
                        else
                        {
                            x = spark->x;
                            if ((x >= 0 && x <= toFIXED(127) - 1) && y >= 0)
                            {
                                Uint8 *picture;
                                Sint32 lane;
                                Sint32 py = FIXEDtoINT(y);
                                Sint32 px = FIXEDtoINT(x);

                                size      = spark->variant / 5 + 1;
                                lane      = i & 1;
                                picture =
                                    cells + BattleEffectMotePictures[size - 1];
                                px -= size / 2;
                                py -= size;
                                draw[lane](
                                    canvas, picture, px, py, size, size * 2);
                            }
                        }
                    }
                }
            }

            // The column's targets flash at the strike and are struck by its
            // sparks.
            for (i = 0; i != args->targetCount; i++)
            {
                if (frame == start)
                    btEffectTintBattler(args->targets[i],
                                        SPRITE_COLOR_WHITE,
                                        POSE_DAMAGE,
                                        i,
                                        10);
                if (frame == start + 6)
                {
                    EFFECT_STRIKE_TARGET(args, i, 10, KNOCKBACK_HURL);
                }
            }
        }

        btCameraShake(16, 16);
        EFFECT_END_TICK(state);
    }

    fdActorSetAnimationSpeedStub(user, ANIM_STEP_NORMAL);
    EFFECT_FINISH_CANVAS();
}

#undef RAGNAROK_BLADE_WIDTH
#undef RAGNAROK_BLADE_HEIGHT
#undef RAGNAROK_FLASH_PICTURES
#undef RAGNAROK_BLADE_HOLD_TOP
#undef RAGNAROK_BLADE_FLOOR
#undef RAGNAROK_COLUMNS
#undef RAGNAROK_SEEDED
#undef RAGNAROK_FLASHES
#undef RAGNAROK_RING
#undef RAGNAROK_SPARKS
#undef RAGNAROK_DRAWN_SPARKS
#undef RAGNAROK_TICKS
#undef BLADE_SWING_TICKS
#undef BLADE_HOLD_TICK
#undef BLADE_LAST_TICK
#undef FIRST_STRIKE_TICK
#undef RESULT_TICK
#undef FLASH_LIFE
#undef FLASH_BURN_TICKS
#undef SWORD_GROUND_Y
