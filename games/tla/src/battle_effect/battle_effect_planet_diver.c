// Planet Diver, Planetary and leaping strikes. Part of battle_effect.c.

// The leaping strike's modes (btEffectRunLeapingStrike).
typedef enum LEAPING_STRIKE_MODE
{
    LEAPING_STRIKE_PLANET_DIVER,
    LEAPING_STRIKE_PLANETARY
} LEAPING_STRIKE_MODE;

// A ring of BattleEffectCylinderMesh starts at about a quarter of its size and
// grows by its row's growth times CYLINDER_RING_GROWTH a tick.
#define CYLINDER_RING_START_SCALE (toFIXED(131) / 512)
#define CYLINDER_RING_GROWTH      1500

// Abilities: Planet Diver.
void btEffectRunPlanetDiver(BATTLE_EFFECT_PARM *args)
{
    btEffectRunLeapingStrike(args, LEAPING_STRIKE_PLANET_DIVER);
}

// Abilities: Planetary.
void btEffectRunPlanetary(BATTLE_EFFECT_PARM *args)
{
    btEffectRunLeapingStrike(args, LEAPING_STRIKE_PLANETARY);
}

#define LEAPING_STRIKE_TICKS       88

// The caster leaps at tick 4 and comes down at 16, sliding to the target over
// the next 16 ticks.
#define LEAPING_STRIKE_LEAP_TICK   4
#define LEAPING_STRIKE_LAND_TICK   16
#define LEAPING_STRIKE_SLIDE_TICKS 16

// The flames that ring the caster as it leaps.
#define LEAPING_STRIKE_FLAMES      16

// The sparks that burst from the caster as it lands, in the map cell buffer.
#define LEAPING_STRIKE_SPARKS      ((PARTICLE *)(RamMapMetatileBuffer + 24576))
#define LEAPING_STRIKE_SPARK_COUNT 256
#define LEAPING_STRIKE_SPARK_MIN_SPEED 32

// Planetary's claw: tilted, and drawn about two and a half times its size.
#define LEAPING_STRIKE_CLAW_TILT       13192
#define LEAPING_STRIKE_CLAW_SCALE      (toFIXED(5173) / 2048)

// Planetary's rings of billows spread from tick 40, each from its own tick
// after, and its pillars of flame from tick 34; both lean back.
#define LEAPING_STRIKE_WAVE_TICK       40
#define LEAPING_STRIKE_WAVE_GROWTH     2000
#define LEAPING_STRIKE_WAVE_TILT       1000
#define LEAPING_STRIKE_PILLAR_TICK     34
#define LEAPING_STRIKE_PILLAR_TILT     2000

// Where FlameballSheet (Planet Diver) or ClawSlashSheet (Planetary) is decoded
// in the effect's pictures.
#define LEAPING_STRIKE_PICTURES        12288

// Where BillowTexture and FlameBandTexture are decoded in the effect's
// pictures.
#define LEAPING_STRIKE_BILLOW          16384
#define LEAPING_STRIKE_FLAME_BAND      20480

// The caster flashes and sixteen flames ring it (ticks 2-15), leaps up at tick
// 4 and comes down on the target at tick 16, sliding to it over the ticks
// after; on landing 256 sparks burst from it. For Planet Diver the caster then
// shows a fireball and one target is struck; for Planetary a claw slashes in
// 3D, three rings and two pillars spread, every target is struck and at tick 50
// all are thrown back.
void btEffectRunLeapingStrike(BATTLE_EFFECT_PARM *args, Sint32 mode)
{
    SCREEN_POINT         pos;
    MODEL_TEXTURE        texture;
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    // LEFTOVER(frame): draw[1], the pair's idle second blitter, which the ROM's
    // tick reserves and never touches; as one DRAW_RECTANGLE.
    DRAW_RECTANGLE       draw[2];
    Uint8               *graphics;
    MOTION_OBJECT       *caster;
    MOTION_OBJECT       *target;
    Sint32               stepX;
    Sint32               stepY;
    Sint32               homeX;
    Sint32               homeZ;
    Sint32               landed;
    PARTICLE            *spark;
    Sint32               frame;
    Sint32               i;

    state    = RamHeapSlots->battleEffect;
    canvas   = RamHeapSlots->battleCanvas;
    graphics = RamHeapSlots->battleSheet;
    btEffectConfigureEffectDisplay();
    btEffectStartCanvasLayer(0);
    REG_BLDALPHA = EFFECT_BLEND_ADD;
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, graphics, 0, 0);
    btResourceLoadAndDecompress(RESOURCE_FLASH_BURST_SHEET, state->sheet, 1, 0);
    if (mode == LEAPING_STRIKE_PLANET_DIVER)
    {
        btResourceLoadAndDecompress(RESOURCE_FLAMEBALL_SHEET,
                                    state->sheet + LEAPING_STRIKE_PICTURES,
                                    1,
                                    0);
    }
    else
    {
        btResourceLoadAndDecompress(RESOURCE_CLAW_SLASH_SHEET,
                                    state->sheet + LEAPING_STRIKE_PICTURES,
                                    1,
                                    0);
        btResourceLoadAndDecompress(RESOURCE_BILLOW_TEXTURE,
                                    state->sheet + LEAPING_STRIKE_BILLOW,
                                    0,
                                    0);
        btResourceLoadAndDecompress(RESOURCE_FLAME_BAND_TEXTURE,
                                    state->sheet + LEAPING_STRIKE_FLAME_BAND,
                                    0,
                                    0);
    }
    syWordsCopyEntry((void *)BG_PLTT,
                     syResourceGetTableEntry(RESOURCE_ORANGE_PALETTE_B),
                     SHEET_PALETTE_BYTES);
    // The blitter faces the caster's side.
    if (args->side == EFFECT_SIDE_ENEMIES)
        EFFECT_LOAD_BLITTER(
            HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_MAX);
    else
        EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE,
                            EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X,
                            BLITTER_MAX);
    draw[0]             = RamHeapSlots->ramCode;
    state->transferMode = CANVAS_COPY_AND_FADE;
    if (mode == LEAPING_STRIKE_PLANET_DIVER)
        state->transferValue = CANVAS_FADE_THREE_QUARTERS;
    else
        state->transferValue = CANVAS_FADE_HALF;
    sySetEvent(btEffectTransferCanvas, EVENT_PASS_VBLANK);
    for (i = 0; i != LEAPING_STRIKE_SPARK_COUNT; i++)
        LEAPING_STRIKE_SPARKS[i].variant = 0;

    caster = btObjectGetStub(args->user)->object;

    target = btObjectGetStub(args->targets[0])->object;
    stepX  = 0;
    stepY  = 0;
    homeX  = caster->x;
    homeZ  = caster->z;
    landed = 0;

    for (frame = 0; frame != LEAPING_STRIKE_TICKS; frame++)
    {
        if (frame == 0)
        {
            SET_POSITION(caster, homeX, 0, homeZ);
            landed = 0;
        }
        if (frame > 17 || frame == 0)
        {
            btEffectPosProjectBattler(args->user, &pos);
            pos.x /= 2;
        }

        // Ticks 2-15: a flash, then a ring of flames spreading round the
        // caster.
        if ((Uint32)(frame - 2) <= 1)
            draw[0](canvas,
                    state->sheet,
                    pos.x - FLASH_BURST_WIDTH / 2,
                    pos.y - FLASH_BURST_HEIGHT,
                    FLASH_BURST_WIDTH,
                    FLASH_BURST_HEIGHT);

        if ((Uint32)(frame - 4) <= 11)
        {
            for (i = 0; i != LEAPING_STRIKE_FLAMES; i++)
            {
                Sint32 x = pos.x
                         + (FIXEDtoINT(
                             frame
                             * sySin(i * (TRIG_TURN / LEAPING_STRIKE_FLAMES))));
                Sint32 y =
                    pos.y
                    + (FIXEDtoINT(
                        frame * syCos(i * (TRIG_TURN / LEAPING_STRIKE_FLAMES))))
                    - frame;
                draw[0](canvas,
                        state->sheet
                            + (frame - 4) / 2 * PICTURE_BYTES(FLASH_BURST),
                        x - FLASH_BURST_WIDTH / 2,
                        y - FLASH_BURST_HEIGHT,
                        FLASH_BURST_WIDTH,
                        FLASH_BURST_HEIGHT);
            }
        }

        // Tick 4: the leap, away from the caster's own side.
        if (frame == LEAPING_STRIKE_LEAP_TICK)
        {
            caster->autoFaceMotion         = 0;
            caster->verticalMotionStrength = toFIXED(3) / 5;
            caster->velocityY              = toFIXED(15);
            if (caster->x < 0)
                caster->velocityX = -toFIXED(8);
            else
                caster->velocityX = toFIXED(8);
            if (mode == LEAPING_STRIKE_PLANETARY)
                caster->velocityX = -caster->velocityX;
            fdActorSelectAnimationStub(caster, POSE_LEAP);
            state->shakeFrame = 4;
            sySoundPlayStub(SE_WHOOSH);
        }
        // Down at the target's depth, then sliding to it.
        if (frame == LEAPING_STRIKE_LAND_TICK)
        {
            Sint32 slide                   = LEAPING_STRIKE_SLIDE_TICKS;

            caster->verticalMotionStrength = 0;
            // Planetary's depth of 0 is overwritten at once: both come down at
            // the target's depth.
            if (mode == LEAPING_STRIKE_PLANET_DIVER)
                caster->z = target->z;
            else
                caster->z = 0;
            caster->z         = target->z;
            caster->velocityX = 0;
            caster->velocityY = 0;
            caster->velocityZ = 0;
            stepX             = (target->x * 60 / 100 - caster->x) / slide;
            stepY             = (target->y - caster->y) / slide;
            fdActorStartIdleStub(caster);
        }

        if (frame > 17)
        {
            // Sliding to the target while in the air.
            if (caster->y > 0)
            {
                caster->x += stepX;
                caster->y += stepY;
            }
            if (caster->y <= 0)
            {
                if (!landed)
                {
                    // The landing: sparks burst from the caster.
                    landed    = 1;
                    caster->y = 0;
                    spark     = LEAPING_STRIKE_SPARKS;
                    for (i = 0; i != LEAPING_STRIKE_SPARK_COUNT; i++)
                    {
                        Sint32 speed = 1023;
                        Sint32 angle;

                        speed            &= syRandom();
                        angle             = syRandom() & TRIG_ANGLE_MASK;

                        speed            += LEAPING_STRIKE_SPARK_MIN_SPEED;
                        spark->x          = toFIXED(pos.x);
                        spark->y          = INTtoFIXED(pos.y - 24);
                        spark->velocityX  = (sySin(angle) * speed) >> 6;
                        spark->velocityY  = -((syCos(angle) * speed) << 1) >> 6;
                        spark->variant    = (syRandom() & 7) + 32;
                        spark++;
                    }
                    state->shakeFrame = 4;
                    if (mode == LEAPING_STRIKE_PLANET_DIVER)
                    {
                        EFFECT_SHOW_DAMAGE(SE_CRASH);
                        btMotionApplyKnockbackStub(args->targets[0],
                                                   KNOCKBACK_HURL);
                        btEffectTintBattler(args->targets[0],
                                            SPRITE_COLOR_WHITE,
                                            POSE_DAMAGE,
                                            0,
                                            8);
                    }
                    else
                    {
                        sySoundPlayStub(SE_CRASH);
                        for (i = 0; i != args->targetCount; i++)
                        {
                            btMotionApplyKnockbackStub(args->targets[i],
                                                       KNOCKBACK_LAUNCH);
                            btEffectTintBattler(args->targets[i],
                                                SPRITE_COLOR_WHITE,
                                                POSE_DAMAGE,
                                                i,
                                                16);
                        }
                    }
                }
            }

            if (mode == LEAPING_STRIKE_PLANET_DIVER)
            {
                // The fireball over the caster while it is in the air.
                if (caster->y > 0)
                    draw[0](canvas,
                            state->sheet + LEAPING_STRIKE_PICTURES,
                            pos.x - 20,
                            pos.y - 52,
                            FLAMEBALL_WIDTH,
                            FLAMEBALL_HEIGHT);
            }
            else
            {
                RENDER_MODEL *model;
                void         *projected;
                Sint32        shade;

                projected = syHeapAllocateEWRAM(1024);
                model     = btRenderAllocateModelList(1);
                shade     = 0;
                if (frame == LEAPING_STRIKE_WAVE_TICK)
                    state->shakeFrame = 14;

                // The claw, slashing until tick 45.
                texture.logWidth  = 6;
                texture.logHeight = 6;
                texture.pixels    = state->sheet + LEAPING_STRIKE_PICTURES;
                model->mesh       = BattleEffectSquareMesh;
                model->kind       = MODEL_SHADED_MAX;
                model->texture    = &texture;
                model->vertices   = projected;
                model->shade      = shade;
                if (frame <= 45)
                {
                    syInitMatrix();
                    syTranslate(
                        INTtoFIXED(pos.x - 60), INTtoFIXED(pos.y - 80), 0);
                    syScale(toFIXED(1) / 2, toFIXED(1), toFIXED(1) / 2);
                    if (args->side == EFFECT_SIDE_ENEMIES)
                    {
                        syRotZ(-LEAPING_STRIKE_CLAW_TILT);
                    }
                    else
                    {
                        syRotY(DEGtoANG(180));
                        syRotZ(-LEAPING_STRIKE_CLAW_TILT);
                    }
                    syMatrixScaleUniform(LEAPING_STRIKE_CLAW_SCALE);
                    btRenderTransformVertices(
                        BattleEffectSquareCorners, projected, 4);
                    btRenderDrawModelList(model);
                }

                // Three rings, each from its own tick, spinning as they spread.
                texture.logWidth  = 6;
                texture.logHeight = 6;
                texture.pixels    = state->sheet + LEAPING_STRIKE_BILLOW;
                model->kind       = MODEL_SHADED_ADDITIVE;
                model->mesh       = BattleEffectRingMesh;
                for (i = 0; i != 3; i++)
                {
                    Sint32 start =
                        LeapingStrikeWaveStarts[i] + LEAPING_STRIKE_WAVE_TICK;

                    if (frame > start)
                    {
                        shade = (start - frame) * 8 + 56;

                        if (shade > 0)
                            shade = 0;
                        if (shade > MODEL_SHADE_INVISIBLE)
                        {
                            Sint32 scale;

                            start        = frame - start;
                            scale        = start * LeapingStrikeWaveGrowth[i]
                                             * LEAPING_STRIKE_WAVE_GROWTH
                                         + toFIXED(1) / 2;

                            model->shade = shade;
                            syInitMatrix();
                            model->scrollV = (frame * 8 + i * 16) & 63;
                            syTranslate(INTtoFIXED(pos.x - 60),
                                        toFIXED(LeapingStrikeWaveHeights[i]),
                                        0);
                            syScale(scale >> 1, scale << 2, scale / 4);
                            syRotX(LEAPING_STRIKE_WAVE_TILT);
                            if (i & 1)
                                syRotY((i * 4 + frame) * (TRIG_TURN / 32));
                            else
                                syRotY((i * 4 - frame) * (TRIG_TURN / 32));
                            btRenderTransformVertices(
                                BattleEffectRingCorners, projected, 32);
                            btRenderDrawModelList(model);
                        }
                    }
                }

                // Two pillars where the caster landed, from their own ticks.
                model->scrollV    = 0;
                model->mesh       = BattleEffectCylinderMesh;
                texture.pixels    = state->sheet + LEAPING_STRIKE_FLAME_BAND;
                texture.logWidth  = 7;
                texture.logHeight = 7;
                for (i = 0; i != 2; i++)
                {
                    Sint32 start =
                        LeapingStrikeRingStarts[i] + LEAPING_STRIKE_PILLAR_TICK;
                    PARTICLE *base = &state->particles[i];

                    if (frame == start)
                    {
                        base->x = pos.x;
                        base->y = pos.y;
                    }
                    if (frame > start)
                    {
                        shade = (start - frame) * 8 + 40;

                        if (shade > 0)
                            shade = 0;
                        if (shade > MODEL_SHADE_INVISIBLE)
                        {
                            Sint32 scale;
                            Sint32 scroll;

                            start           = frame - start;
                            scale           = start * LeapingStrikeRingGrowth[i]
                                                * CYLINDER_RING_GROWTH
                                            + CYLINDER_RING_START_SCALE;

                            model->shade    = shade;
                            // Masked in place, the mask assigned first.
                            scroll          = 7;
                            scroll         &= frame + i * 5;
                            model->scrollU  = scroll << 4;
                            syInitMatrix();
                            syTranslate(INTtoFIXED(base->x - 60),
                                        toFIXED(LeapingStrikeRingHeights[i]),
                                        0);
                            syScale(scale, scale * 2, scale);
                            syRotX(LEAPING_STRIKE_PILLAR_TILT);
                            btRenderTransformVertices(
                                BattleEffectCylinderCorners, projected, 32);
                            btRenderDrawModelList(model);
                        }
                    }
                }
                syHeapRelease(model);
                syHeapRelease(projected);
            }
        }

        if (mode == LEAPING_STRIKE_PLANETARY && frame == 50)
        {
            EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);
            for (i = 0; i != args->targetCount; i++)
                btEffectStartActorMotion(args->targets[i],
                                         1,
                                         toFIXED(4),
                                         toFIXED(16),
                                         toFIXED(1),
                                         250);
        }

        // The sparks fall, bounce off the ground at 112 and shrink.
        spark = LEAPING_STRIKE_SPARKS;
        for (i = 0; i != LEAPING_STRIKE_SPARK_COUNT; i++)
        {
            if (spark->variant > 0)
            {
                spark->variant--;
                btParticleAdvanceWithGravity2D(spark, 56, toFIXED(1) / 8);
                if (spark->y > toFIXED(112))
                {
                    spark->velocityY = -spark->velocityY / 2;
                }
                else if ((Uint32)spark->x < toFIXED(127) && spark->y >= 0)
                {
                    Sint32 size = spark->variant / 8 + 1;

                    draw[0](canvas,
                            graphics + BattleEffectMotePictures[size - 1],
                            (FIXEDtoINT(spark->x)) - size / 2,
                            (FIXEDtoINT(spark->y)) - size,
                            size,
                            size * 2);
                }
            }
            spark++;
        }

        btCameraShake(12, 12);
        EFFECT_END_TICK(state);
    }

    EFFECT_FINISH_CANVAS_ONE_BLITTER();
}

#undef CYLINDER_RING_START_SCALE
#undef CYLINDER_RING_GROWTH
#undef LEAPING_STRIKE_TICKS
#undef LEAPING_STRIKE_LEAP_TICK
#undef LEAPING_STRIKE_LAND_TICK
#undef LEAPING_STRIKE_SLIDE_TICKS
#undef LEAPING_STRIKE_FLAMES
#undef LEAPING_STRIKE_SPARKS
#undef LEAPING_STRIKE_SPARK_COUNT
#undef LEAPING_STRIKE_SPARK_MIN_SPEED
#undef LEAPING_STRIKE_CLAW_TILT
#undef LEAPING_STRIKE_CLAW_SCALE
#undef LEAPING_STRIKE_WAVE_TICK
#undef LEAPING_STRIKE_WAVE_GROWTH
#undef LEAPING_STRIKE_WAVE_TILT
#undef LEAPING_STRIKE_PILLAR_TICK
#undef LEAPING_STRIKE_PILLAR_TILT
#undef LEAPING_STRIKE_PICTURES
#undef LEAPING_STRIKE_BILLOW
#undef LEAPING_STRIKE_FLAME_BAND
