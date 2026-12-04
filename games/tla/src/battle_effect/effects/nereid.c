// The Nereid summon. Part of battle_effect.c.

#define NEREID_TICKS            124
// The columns of water rise among the targets, from the crash to the clatter.
#define NEREID_COLUMNS_TICK     32
#define NEREID_COLUMNS_END_TICK 80

// The sprites that draw Nereid on her turtle.
#define NEREID_OBJECTS          12
// Wrapping columns of water.
#define NEREID_COLUMNS          3
// Drops of spray in PARTICLES.
#define NEREID_DROPS            PARTICLE_POOL_COUNT
// The column of water in the sprite sheet.
#define NEREID_COLUMN_PICTURE   1764
// The canvas line below which a falling drop has sunk into the waves.
#define NEREID_WAVES_Y          104
// Particles given a place and a delay that nothing reads.
#define NEREID_UNREAD_FIRST     24
#define NEREID_UNREAD_COUNT     16

// Nereid rides in on her turtle over rising waves, columns of water and spray
// rise over the targets, and she bursts away. A or B skips ahead to her
// leaving.
//
// Abilities: Nereid.
void btEffectRunNereid(BATTLE_EFFECT_PARM *args)
{
    DRAW_RECTANGLE       draw[2];
    void                *canvas;
    BATTLE_EFFECT_STATE *state;
    Uint8               *graphics;

    canvas   = RamHeapSlots->battleCanvas;
    state    = RamHeapSlots->battleEffect;
    graphics = RamHeapSlots->battleSheet;

    btEffectStartCanvasLayer(0);
    REG_BLDALPHA = EFFECT_BLEND_ADD;
    btEffectBuildCanvasBlitters(0, draw);
    btResourceLoadAndDecompress(RESOURCE_WATER_SPRAY_SHEET, state->sheet, 1, 1);
    btResourceLoadAndDecompress(RESOURCE_FIRE_PILLAR_SHEET_A,
                                state->sheet + NEREID_COLUMN_PICTURE,
                                1,
                                0);
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, graphics, 0, 0);
    EFFECT_START_TRANSFER(
        state, CANVAS_COPY_AND_FADE, CANVAS_FADE_THREE_QUARTERS);
    {
        VECTOR2   focus;
        VECTOR2   velocity;
        Sint32    rise;
        Sint32    frame;
        Sint32    k;
        PARTICLE *point;
        PARTICLE *drop;
        PARTICLE *drops;

        // Nereid rides in from the right.
        rise       = 0;
        focus.x    = toFIXED(256);
        focus.y    = toFIXED(88);
        velocity.x = -toFIXED(16);
        velocity.y = -toFIXED(4);
        EFFECT_FREE_PARTICLES(k, state->particles, 64);
        // DEAD: particles NEREID_UNREAD_FIRST on get a place and delay nothing
        // reads; the ROM keeps the stores.
        for (k = 0; k != NEREID_UNREAD_COUNT; k++)
        {
            point          = &state->particles[NEREID_UNREAD_FIRST + k];
            point->x       = slRandom() & 127;
            point->y       = (slRandom() & 7) + 56;
            point->variant = -(slRandom() & 15);
        }

        EFFECT_FREE_PARTICLES(k, PARTICLES, NEREID_DROPS);
        drops = PARTICLES;
        btEffectShowLivingTargets(state->args);
        slSynch(1);
        btEffectCreateSprites(NEREID_OBJECTS, SPRITE_NEREID, 2);

        for (frame = 0; frame != NEREID_TICKS; frame++)
        {
            if ((PerWork.repeat & (KEY_A | KEY_B))
                && frame > NEREID_COLUMNS_TICK && frame <= 97)
                frame = 98;
            if (frame == 120)
                EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);
            // The waves rise.
            if (frame <= 15)
                rise += 2;

            // She slows, and is pushed back right once she passes x = 120.
            if (frame <= 99)
            {
                focus.x    += velocity.x;
                focus.y    += velocity.y;
                velocity.x  = velocity.x * 58 / DAMPING_SCALE;
                velocity.y  = velocity.y * 56 / DAMPING_SCALE;
                if (focus.x < toFIXED(120))
                    velocity.x += toFIXED(1) / 2;
            }
            btEffectPlaceFormationSprites(
                SUMMON_FORMATION_NEREID, focus.x, focus.y);

            // Drops burst up among the targets.
            if (frame == 28)
            {
                for (k = 0; k != NEREID_BURST_DROPS; k++)
                {
                    drop = &drops[k];
                    if (drop->variant == -1)
                    {
                        Sint32 radius = slRandom() & 63;
                        Sint32 angle  = slRandom() & TRIG_ANGLE_MASK;

                        drop->x = ((slSin(angle) * radius) >> 3) + toFIXED(32);
                        drop->y = ((slCos(angle) * radius) >> 2) + toFIXED(96);
                        drop->velocityX = ((slRandom() & 63) - 32) << 14;
                        drop->velocityY = (-(slRandom() & 63) - 8) << 13;
                        drop->variant   = 0;
                    }
                }
            }
            if (frame >= NEREID_COLUMNS_TICK && frame < NEREID_COLUMNS_END_TICK)
            {
                Sint32 spawned = 0;

                for (k = 0; k != NEREID_DROPS; k++)
                {
                    drop = &drops[k];
                    if (drop->variant == -1)
                    {
                        Sint32 radius = slRandom() & 63;
                        Sint32 angle  = slRandom() & TRIG_ANGLE_MASK;

                        drop->x = ((slSin(angle) * radius) >> 3) + toFIXED(32);
                        drop->y = ((slCos(angle) * radius) >> 2) + toFIXED(96);
                        drop->velocityX = ((slRandom() & 63) - 32) << 14;
                        drop->velocityY = (-(slRandom() & 63) - 8) << 13;
                        drop->variant   = 0;
                        spawned++;
                        if (spawned == NEREID_DROPS_A_TICK)
                            break;
                    }
                }
            }
            if (frame == 0)
                slSoundPlayStub(SE_SCATTER);
            if (frame == NEREID_COLUMNS_TICK)
                slSoundPlayStub(SE_CRASH);
            if (frame == NEREID_COLUMNS_END_TICK)
                slSoundPlayStub(SE_CLATTER);

            // The columns of water scroll up.
            if (frame >= NEREID_COLUMNS_TICK && frame < NEREID_COLUMNS_END_TICK)
            {
                for (k = 0; k != NEREID_COLUMNS; k++)
                {
                    Sint32 span =
                        (frame * 16 - 256 + k * 25) % FIRE_PILLAR_HEIGHT;

                    draw[0](canvas,
                            state->sheet + NEREID_COLUMN_PICTURE,
                            NereidColumns[k * 2] - FIRE_PILLAR_WIDTH / 2,
                            NereidColumns[k * 2 + 1] - span
                                - FIRE_PILLAR_HEIGHT,
                            FIRE_PILLAR_WIDTH,
                            FIRE_PILLAR_HEIGHT);
                    draw[0](canvas,
                            state->sheet + NEREID_COLUMN_PICTURE,
                            NereidColumns[k * 2] - FIRE_PILLAR_WIDTH / 2,
                            NereidColumns[k * 2 + 1] - span,
                            FIRE_PILLAR_WIDTH,
                            span);
                }
            }

            // The waves along the bottom.
            if (frame <= 95)
            {
                for (k = 0; k != 5; k++)
                    draw[0](canvas,
                            state->sheet,
                            k * WATER_WAVE_WIDTH + ((frame / 4) & 31)
                                - WATER_WAVE_WIDTH,
                            120 - rise,
                            WATER_WAVE_WIDTH,
                            WATER_WAVE_HEIGHT);
            }

            // Drops swell as they clear: they fall under gravity until
            // NEREID_COLUMNS_END_TICK, then rise away, and a falling drop that
            // sinks into the waves is freed.
            for (k = 0; k != NEREID_DROPS; k++)
            {
                drop = &drops[k];
                if (drop->variant >= 0)
                {
                    Sint32 size = k % 3 + 2;

                    if (drop->velocityY > 0)
                        size += 2;
                    if (frame > 68 && size <= 5)
                        size = 6;
                    if (frame > 70 && size <= 6)
                        size = 7;
                    if (frame > 72 && size <= 7)
                        size = 8;
                    if (frame > 74 && size <= 8)
                        size = 9;
                    if (frame > 76)
                        size = MOTE_PICTURES;
                    EFFECT_DRAW_MOTE(draw[drop->velocityY > 0],
                                     canvas,
                                     graphics,
                                     FIXED_INTEGER_PART(drop->x),
                                     FIXED_INTEGER_PART(drop->y),
                                     size);
                    drop->x += drop->velocityX;
                    drop->y += drop->velocityY;
                    if (frame > NEREID_COLUMNS_END_TICK)
                        drop->velocityY += -toFIXED(1) / 2;
                    else
                        drop->velocityY += NereidGravity[k & 3];
                    drop->velocityX = drop->velocityX * 62 / DAMPING_SCALE;
                    drop->velocityY = drop->velocityY * 62 / DAMPING_SCALE;
                    drop->variant++;
                    if (drop->velocityY > 0
                        && FIXED_INTEGER_PART(drop->y) > NEREID_WAVES_Y)
                        drop->variant = -1;
                }
            }

            // The targets bounce and flash white.
            if (frame < NEREID_COLUMNS_END_TICK)
            {
                for (k = 0; k != args->targetCount; k++)
                {
                    if (frame > 29)
                    {
                        Sint32 phase = frame % 12;

                        if (phase == 0)
                        {
                            MOTION_OBJECT *target =
                                btObjectGetStub(args->targets[k])->object;

                            btEffectTintBattler(args->targets[k],
                                                SPRITE_COLOR_WHITE,
                                                POSE_DAMAGE,
                                                TINT_KEEP,
                                                0);
                            target->velocityY = toFIXED(9) / 2;
                            target->verticalMotionStrength =
                                BATTLE_UNIT_GRAVITY;
                        }
                        if (phase == 6)
                            btEffectTintBattler(args->targets[k],
                                                SPRITE_COLOR_NORMAL,
                                                POSE_DAMAGE,
                                                TINT_KEEP,
                                                0);
                    }
                }
            }
            EFFECT_PRESENT_CANVAS(state);
        }

        // She bursts away.
        slCloseEvent(btEffectTransferCanvas);
        EFFECT_RELEASE_BLITTERS();
        btEffectRunImpactBurst(SUMMON_FORMATION_NEREID, focus.x, focus.y);
        for (k = 0; k != NEREID_OBJECTS; k++)
            fdSpriteDestroyStub(state->sprites[k]);
    }
    btEffectEndCanvasLayer();
}

// NEREID_TICKS, NEREID_COLUMNS_TICK, NEREID_COLUMNS_END_TICK, NEREID_OBJECTS,
// NEREID_COLUMNS, NEREID_DROPS, NEREID_COLUMN_PICTURE, NEREID_WAVES_Y,
// NEREID_UNREAD_FIRST and NEREID_UNREAD_COUNT stay defined:
// battle_effect_starfield_fall.c's copy of Nereid runs by them.
