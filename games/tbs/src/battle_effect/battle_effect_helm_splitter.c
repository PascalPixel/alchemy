// Helm Splitter, formations and the impact burst. Part of battle_effect.c.

#define HELM_SPLITTER_TICKS         70
#define HELM_SPLITTER_STRIKE_TICK   18 // the swirl strikes the target
// Where PinkStarSheet's six stars, each 16 pixels square, begin in the sheet, in bytes, after the
// swirl.
#define HELM_SPLITTER_STAR_PICTURES 16000
#define HELM_SPLITTER_STAR_SIZE     16
// The strike scatters HELM_SPLITTER_SPARKS sparks; the first HELM_SPLITTER_SPARK_SLOTS of PARTICLES
// are moved and drawn, all of them cleared first.
#define HELM_SPLITTER_CLEARED_SLOTS PARTICLE_POOL_COUNT
#define HELM_SPLITTER_SPARKS        16
#define HELM_SPLITTER_SPARK_SLOTS   128

// The user leaps at the first target and strikes through a fire swirl; the target reels and sparks
// scatter, bouncing off the ground.
//
// Abilities: Helm Splitter.
void btEffectRunHelmSplitter(BATTLE_EFFECT_PARM *args)
{
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    Uint8               *graphics;
    DRAW_RECTANGLE       draw[2];
    SCREEN_POINT         pos;

    PARTICLE            *sparks;
    PARTICLE            *spark;
    Sint32               tick;
    Sint32               i;

    state       = HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_EFFECT);
    canvas      = HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_CANVAS);
    graphics    = HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_SHEET);
    state->args = args;
    EFFECT_START_NARROW_CANVAS(0);
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, graphics, 0, 0);
    btResourceLoadAndDecompress(RESOURCE_FIRE_SWIRL_SHEET, state->sheet, 1, 1);
    btResourceLoadAndDecompress(
        RESOURCE_PINK_STAR_SHEET, state->sheet + HELM_SPLITTER_STAR_PICTURES, 1, 0);
    btEffectBuildCanvasBlitters(state->args->side, draw);
    EFFECT_START_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);

    for (i = 0; i != HELM_SPLITTER_CLEARED_SLOTS; i++)
        PARTICLES[i].variant = 0;
    sparks = PARTICLES;

    {
        ACTOR *actor       = btObjectGetStub(state->args->user)->actor;
        ACTOR *target      = btObjectGetStub(state->args->targets[0])->actor;
        FIXED  differenceX = target->x.fixed - actor->x.fixed;
        FIXED  startX      = actor->x.fixed;
        FIXED  deltaX      = differenceX * 80 / 100;
        FIXED  differenceZ = target->z.fixed - actor->z.fixed;
        FIXED  startZ      = actor->z.fixed;
        FIXED  deltaZ      = differenceZ * 80 / 100;
        FIXED  x           = startX + deltaX;
        FIXED  z           = startZ + deltaZ;
        // The run in 8.8 pixels, so that its squares fit.
        Sint32 shortX      = deltaX >> 8;
        Sint32 shortZ      = deltaZ >> 8;
        Sint32 distance;

        distance             = sySquartIWRAM(shortX * shortX + shortZ * shortZ);
        distance             = (distance << 8) / 20;
        actor->acceleration  = distance;
        actor->speedLimit    = distance;
        actor->snapToTarget  = 1;
        actor->velocityY     = toFIXED(7);
        actor->gravity       = toFIXED(87) / 100;
        actor->bounce        = 0;
        actor->steeringFlags = 1;
        fdActorStartIdleStub(actor);
        fdActorSetMoveTargetStub(actor, x, 0, z);
        fdActorSelectAnimationStub(actor, POSE_LEAP);
    }

    // Play the swirl and impact, then let the sparks bounce and fade.
    for (tick = 0; tick != HELM_SPLITTER_TICKS; tick++)
    {
        btProjectionUnit(state->args->user, &pos);
        REG_BG2X = (80 - pos.x) << 8;
        if (tick >= 8 && tick <= 23)
        {
            Sint32 picture = (tick - 8) / 2;

            if (picture > 6)
                picture = 6;
            if (state->args->side == EFFECT_SIDE_ENEMIES)
            {
                draw[0](canvas,
                        state->sheet + HelmSplitterPictures[picture],
                        HelmSplitterPictureBiasX[picture] + 30,
                        HelmSplitterPictureBiasY[picture] + pos.y - 60,
                        HelmSplitterPictureWidths[picture],
                        HelmSplitterPictureHeights[picture]);
            }
            else
            {
                draw[0](canvas,
                        state->sheet + HelmSplitterPictures[picture],
                        -HelmSplitterPictureBiasX[picture] - HelmSplitterPictureWidths[picture]
                            + 108,
                        HelmSplitterPictureBiasY[picture] + pos.y - 60,
                        HelmSplitterPictureWidths[picture],
                        HelmSplitterPictureHeights[picture]);
            }
        }
        // The strike.
        if (tick == HELM_SPLITTER_STRIKE_TICK)
        {
            EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);
            btEffectTintBattler(state->args->targets[0], SPRITE_COLOR_WHITE, POSE_DAMAGE, 0, 8);
            btMotionApplyKnockbackStub(state->args->targets[0], KNOCKBACK_BOUNCE);
            state->shakeFrame = 4;
            for (i = 0; i != HELM_SPLITTER_SPARKS; i++)
            {
                Sint32 force     = (syRandom() & 63) + 256;
                Sint32 angle     = syRandom() & TRIG_ANGLE_MASK;

                spark            = &sparks[i];
                spark->x         = toFIXED(64);
                spark->y         = toFIXED(80);
                spark->velocityX = (sySin(angle) * force) >> 7;
                spark->velocityY = -(syCos(angle) * force) >> 6;
                spark->variant   = (syRandom() & 15) + 16;
            }
        }
        for (i = 0; i != HELM_SPLITTER_SPARK_SLOTS; i++)
        {
            spark = &sparks[i];
            if (spark->variant > 0)
            {
                spark->variant--;
                btParticleAdvanceWithGravity2D(spark, 60, 0);
                if (spark->y > toFIXED(104))
                {
                    spark->velocityY = -spark->velocityY / 2;
                }
                else if ((spark->x >= 0 && spark->x <= toFIXED(127) - 1) && spark->y >= 0)
                {
                    Sint32 starX = FIXEDtoINT(spark->x);
                    Sint32 starY = FIXEDtoINT(spark->y);

                    draw[0](canvas,
                            state->sheet + HELM_SPLITTER_STAR_PICTURES
                                + (tick + i) / 4 % 6
                                      * (HELM_SPLITTER_STAR_SIZE * HELM_SPLITTER_STAR_SIZE),
                            starX - HELM_SPLITTER_STAR_SIZE / 2,
                            starY - HELM_SPLITTER_STAR_SIZE / 2,
                            HELM_SPLITTER_STAR_SIZE,
                            HELM_SPLITTER_STAR_SIZE);
                }
            }
        }
        btCameraShake(8, 8);
        EFFECT_END_TICK(state);
    }

    EFFECT_FINISH_CANVAS();
}

// The formations' sizes: Thor's 3 by 3 grid and its spacing in pixels, Nereid's twelve, and
// Cybele's and Tiamat's eight.
#define FORMATION_GRID_COLUMNS   3
#define FORMATION_GRID_SPACING   32
#define FORMATION_NEREID_SPRITES 12
#define FORMATION_CYBELE_SPRITES 8
#define FORMATION_TIAMAT_SPRITES 8

// Places a summon's figure, the sprites in state->sprites, in its formation; x and z are its origin
// in 16.16 pixels.
void btEffectPlaceFormationSprites(Sint32 formation, FIXED x, FIXED z)
{
    static SPR_SCALE     normalScale = {{{toFIXED(1), toFIXED(1)}}};
    static SPR_SCALE     largeScale  = {{{toFIXED(5) / 4, toFIXED(5) / 4}}};
    BATTLE_EFFECT_STATE *state       = HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_EFFECT);
    SPR_SCALE            normal      = normalScale;
    SPR_SCALE            big         = largeScale;
    SPR_PLACEMENT        pos;
    Sint32               i;

    pos.groundHeight = 0;
    // fdRenderApplyProjectedPlacement draws each sprite 255 pixels above its y, while its draw slot
    // and shadow follow y itself.
    pos.height       = toFIXED(255);
    switch (formation)
    {
        case SUMMON_FORMATION_THOR:
            for (i = 0; i != FORMATION_GRID_COLUMNS * FORMATION_GRID_COLUMNS; i++)
            {
                pos.x = toFIXED(i % FORMATION_GRID_COLUMNS * FORMATION_GRID_SPACING) + x;
                pos.y = toFIXED(i / FORMATION_GRID_COLUMNS * FORMATION_GRID_SPACING) + z;
                fdRenderApplyProjectedPlacementStub(state->sprites[i], &pos, &normal, 0);
            }
            break;
        case SUMMON_FORMATION_NEREID:
            for (i = 0; i != FORMATION_NEREID_SPRITES; i++)
            {
                pos.x = toFIXED(SummonFormationNereidX[i]) + x - toFIXED(16);
                pos.y = toFIXED(SummonFormationNereidZ[i]) + z - toFIXED(32);
                fdRenderApplyProjectedPlacementStub(state->sprites[i], &pos, &normal, 0);
            }
            break;
        case SUMMON_FORMATION_CYBELE:
            for (i = 0; i != FORMATION_CYBELE_SPRITES; i++)
            {
                pos.x = toFIXED(SummonFormationCybeleX[i]) + x + toFIXED(16);
                pos.y = toFIXED(SummonFormationCybeleZ[i]) + z;
                fdRenderApplyProjectedPlacementStub(state->sprites[i], &pos, &normal, 0);
            }
            break;
        case SUMMON_FORMATION_TIAMAT:
            for (i = 0; i != FORMATION_TIAMAT_SPRITES; i++)
            {
                pos.x = toFIXED(SummonFormationTiamatX[i]) + x;
                pos.y = toFIXED(SummonFormationTiamatZ[i]) + z;
                fdRenderApplyProjectedPlacementStub(state->sprites[i], &pos, &big, 0);
            }
            break;
    }
}

// Where the fragment pictures, four of 12x24, begin in the sheet, in bytes, after the flash.
#define IMPACT_BURST_FRAGMENT_PICTURES 23000
#define IMPACT_BURST_FRAGMENT_WIDTH    12 // each fragment picture's width
#define IMPACT_BURST_FRAGMENT_HEIGHT   24

#define IMPACT_BURST_TICKS             72
#define IMPACT_BURST_FRAGMENTS         3  // fragments, state->particles 61 to 63
#define IMPACT_BURST_DRAWN_LARGE       30 // large sparks drawn
#define IMPACT_BURST_DRAWN_SMALL       60 // small sparks drawn
#define IMPACT_BURST_LARGE_SPARKS      64 // large sparks thrown
#define IMPACT_BURST_SMALL_SPARKS      64 // small sparks thrown
// the first fragment in state->particles
#define IMPACT_BURST_FIRST_FRAGMENT    61
// The fragments' speed apart.
#define IMPACT_BURST_FRAGMENT_SPEED    32
// A spark's life left per size of its mote: a spark shrinks one size every
// IMPACT_BURST_LIFE_PER_SIZE ticks.
#define IMPACT_BURST_LIFE_PER_SIZE     16

// Ends a summon: a flash opens where its figure stands and scatters sparks and three fragments, the
// figure holding its formation for the first 36 ticks.
void btEffectRunImpactBurst(Sint32 formation, Sint32 x, FIXED y)
{
    void               **slots;
    void               **cursor;
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    DRAW_RECTANGLE       additive;
    DRAW_RECTANGLE       lighten;
    Uint8               *sheet;
    FIXED                originX;
    PARTICLE            *particle;
    Sint32               tick;
    Sint32               i;

    slots       = &HeapSlots[HEAP_SLOT_BATTLE_EFFECT];
    cursor      = slots;
    state       = *cursor++;
    canvas      = *cursor;
    sheet       = HEAP_SLOT_FROM(slots, HEAP_SLOT_BATTLE_EFFECT, HEAP_SLOT_BATTLE_SHEET);
    originX     = x;
    x          += toFIXED(40);
    x          /= 2;
    REG_BG2PA   = Q_8_8(0.5);
    REG_BG2X    = 0;
    REG_BLDCNT  = BLDCNT_TGT1_BG1 | BLDCNT_TGT1_BG2 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL;
    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, COMPOSITE_LIGHTEN);
    lighten = slots[HEAP_SLOT_RAM_CODE - HEAP_SLOT_BATTLE_EFFECT];
    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED, EFFECT_CLIP_BOUNDS, COMPOSITE_ADDITIVE);
    additive = slots[HEAP_SLOT_RAM_CODE_PAIRED - HEAP_SLOT_BATTLE_EFFECT];
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, sheet, 0, 0);
    btResourceLoadAndDecompress(RESOURCE_FLARE_SHEET, state->sheet, 1, 0);
    btResourceLoadAndDecompress(
        RESOURCE_FLARE_IMAGE, state->sheet + IMPACT_BURST_FRAGMENT_PICTURES, 0, 0);
    EFFECT_START_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);

    // Large sparks fly.
    for (i = 0; i != IMPACT_BURST_LARGE_SPARKS; i++)
    {
        Sint32 speed                  = (syRandom() & 255) + 256;
        Sint32 angle                  = syRandom() & TRIG_ANGLE_MASK;

        state->particles[i].x         = x;
        state->particles[i].y         = y;
        state->particles[i].velocityX = (sySin(angle) * speed) >> 7;
        state->particles[i].velocityY = -((syCos(angle) * speed) >> 6);
        state->particles[i].variant   = (syRandom() & 15) + 16;
    }

    // Three fragments fly apart.
    for (i = 0; i != IMPACT_BURST_FRAGMENTS; i++)
    {
        state->particles[IMPACT_BURST_FIRST_FRAGMENT + i].x = x;
        state->particles[IMPACT_BURST_FIRST_FRAGMENT + i].y = y;
        state->particles[IMPACT_BURST_FIRST_FRAGMENT + i].velocityX =
            (sySin(i * (DEGtoANG(120))) * IMPACT_BURST_FRAGMENT_SPEED) >> 6;
        state->particles[IMPACT_BURST_FIRST_FRAGMENT + i].velocityY =
            -((syCos(i * (DEGtoANG(120))) * IMPACT_BURST_FRAGMENT_SPEED) >> 5);
    }

    // Small sparks fly.
    for (i = 0; i != IMPACT_BURST_SMALL_SPARKS; i++)
    {
        Sint32 speed           = (syRandom() & 255) + 32;
        Sint32 angle           = syRandom() & TRIG_ANGLE_MASK;

        PARTICLES[i].x         = x;
        PARTICLES[i].y         = y;
        PARTICLES[i].velocityX = (sySin(angle) * speed) >> 6;
        PARTICLES[i].velocityY = -((syCos(angle) * speed) >> 5);
        PARTICLES[i].variant   = (syRandom() & 15) + 20;
    }

    for (tick = 0; tick != IMPACT_BURST_TICKS; tick++)
    {
        if (tick == 4)
            sySoundPlayStub(SE_CAST);
        if (tick == 32)
            sySoundPlayStub(SE_POWER_UP);

        if (tick <= 47)
        {
            Sint32 picture = (tick - 8) / 5;
            Uint32 width;
            Uint32 height;

            if (picture < 0)
                picture = 0;
            // UB: width is assigned in one argument and read in another.
#if FIX_UNSEQUENCED_SIDE_EFFECT
            width  = ImpactBurstPictureWidths[picture];
            height = ImpactBurstPictureHeights[picture];
            lighten(canvas,
                    state->sheet + ImpactBurstPictures[picture],
                    FIXEDtoINT(x) - (width >> 1),
                    FIXEDtoINT(y) - (height >> 1),
                    width,
                    height);
#else
            lighten(canvas,
                    state->sheet + ImpactBurstPictures[picture],
                    FIXEDtoINT(x) - ((width = ImpactBurstPictureWidths[picture]) >> 1),
                    FIXEDtoINT(y) - ((height = ImpactBurstPictureHeights[picture]) >> 1),
                    width,
                    height);
#endif
        }

        for (i = 0; i != IMPACT_BURST_DRAWN_LARGE; i++)
        {
            particle = &state->particles[i];
            if (tick > i / 2 && particle->variant > 0)
            {
                Sint32 size;
                Sint32 drawX;
                Sint32 drawY;

                particle->variant--;
                btParticleAdvanceWithGravity2D(particle, 60, 0);
                size  = particle->variant / IMPACT_BURST_LIFE_PER_SIZE + 3;
                drawX = FIXED_INTEGER_PART(particle->x);
                drawY = FIXED_INTEGER_PART(particle->y);
                EFFECT_DRAW_MOTE(additive, canvas, sheet, drawX, drawY, size);
            }
        }

        for (i = 0, particle = PARTICLES; i != IMPACT_BURST_DRAWN_SMALL; i++, particle++)
        {
            if (tick > 35 && particle->variant > 0)
            {
                Sint32 size;
                Sint32 drawX;
                Sint32 drawY;

                particle->variant--;
                btParticleAdvanceWithGravity2D(particle, 60, 0);
                size  = particle->variant / IMPACT_BURST_LIFE_PER_SIZE + 1;
                drawX = FIXED_INTEGER_PART(particle->x);
                drawY = FIXED_INTEGER_PART(particle->y);
                EFFECT_DRAW_MOTE(additive, canvas, sheet, drawX, drawY, size);
            }
        }

        for (i = 0; i != IMPACT_BURST_FRAGMENTS; i++)
        {
            PARTICLE *fragment = &state->particles[IMPACT_BURST_FIRST_FRAGMENT + i];

            if (tick >= 36 && tick <= 63)
            {
                Sint32 picture;
                Sint32 drawX;
                Sint32 drawY;

                btParticleAdvanceWithGravity2D(fragment, PARTICLE_DAMPING_NONE, 0);
                picture = (tick - 36) / 7;
                drawX   = FIXED_INTEGER_PART(fragment->x);
                drawY   = FIXED_INTEGER_PART(fragment->y);
                lighten(canvas,
                        state->sheet + picture * PICTURE_BYTES(IMPACT_BURST_FRAGMENT)
                            + IMPACT_BURST_FRAGMENT_PICTURES,
                        drawX - IMPACT_BURST_FRAGMENT_WIDTH / 2,
                        drawY - IMPACT_BURST_FRAGMENT_HEIGHT / 2,
                        IMPACT_BURST_FRAGMENT_WIDTH,
                        IMPACT_BURST_FRAGMENT_HEIGHT);
            }
        }

        if (tick <= 35)
            btEffectPlaceFormationSprites(formation, originX, y);
        EFFECT_PRESENT_CANVAS(state);
    }

    syCloseEvent(btEffectTransferCanvas);
    syWordsClear(BG_CHAR_BLOCK(1), CANVAS_BYTES);
    EFFECT_RELEASE_BLITTERS();
}

#undef HELM_SPLITTER_TICKS
#undef HELM_SPLITTER_STRIKE_TICK
#undef HELM_SPLITTER_STAR_PICTURES
#undef HELM_SPLITTER_STAR_SIZE
#undef HELM_SPLITTER_CLEARED_SLOTS
#undef HELM_SPLITTER_SPARKS
#undef HELM_SPLITTER_SPARK_SLOTS
#undef IMPACT_BURST_FRAGMENT_PICTURES
#undef IMPACT_BURST_FRAGMENT_WIDTH
#undef IMPACT_BURST_FRAGMENT_HEIGHT
#undef IMPACT_BURST_TICKS
#undef IMPACT_BURST_FRAGMENTS
#undef IMPACT_BURST_DRAWN_LARGE
#undef IMPACT_BURST_DRAWN_SMALL
#undef IMPACT_BURST_LARGE_SPARKS
#undef IMPACT_BURST_SMALL_SPARKS
#undef IMPACT_BURST_FIRST_FRAGMENT
#undef IMPACT_BURST_FRAGMENT_SPEED
#undef IMPACT_BURST_LIFE_PER_SIZE
#undef FORMATION_GRID_COLUMNS
#undef FORMATION_GRID_SPACING
#undef FORMATION_NEREID_SPRITES
#undef FORMATION_CYBELE_SPRITES
#undef FORMATION_TIAMAT_SPRITES
