// Haunt and the orbiting spirals. Part of battle_effect.c.

// The particles Haunt scatters at random about its centre as it starts, up to
// 64 pixels out along each axis.
#define HAUNT_SCATTERED 512
#define HAUNT_SKULLS    8  // skulls drawn around each target
#define HAUNT_SLOTS     64 // particles reserved for each target

// The view ripples as skulls close in on each target in turn.
//
// Abilities: Haunt.
void btEffectRunHaunt(BATTLE_EFFECT_PARM *args)
{
    SCREEN_POINT         screenPos;
    Sint32               point[3];
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    Sint32               frame;
    BLITTER_PAIR         draw;
    Uint8               *resource;
    Sint32               i;
    Sint32               k;

    state       = HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_EFFECT);
    canvas      = HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_CANVAS);
    state->args = args;
    btEffectStartCanvasLayer(0);
    resource = syResourceGetTableEntry(RESOURCE_SKULL_SHEET);
    syWordsCopy(BG_PLTT, resource, SHEET_PALETTE_BYTES);
    resource += SHEET_PALETTE_BYTES;
    syDecompressTaggedLZ(resource, state->sheet);
    resource = syResourceGetTableEntry(RESOURCE_PINK_BURST_SHEET);
    syWordsCopy(BG_PLTT, resource, SHEET_PALETTE_BYTES);
    EFFECT_LOAD_BLITTER(
        HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, COMPOSITE_LIGHTEN);
    draw[0] = EFFECT_BLITTER(HEAP_SLOT_RAM_CODE);
    EFFECT_LOAD_BLITTER(
        HEAP_SLOT_RAM_CODE_PAIRED, EFFECT_CLIP_BOUNDS, COMPOSITE_ADDITIVE);
    draw[1] = EFFECT_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED);
    sySetEvent(btEffectArmBg2AffineHBlankDMA, EVENT_PASS_VBLANK);
    EFFECT_START_TRANSFER(state, CANVAS_COPY_AND_DARKEN, CANVAS_FILL_WORD(4));

    for (i = 0; i != HAUNT_SCATTERED; i++)
    {
        PARTICLES[i].x = ((syRandom() & 255) - 127) << 15;
        PARTICLES[i].y = ((syRandom() & 255) - 127) << 15;
        PARTICLES[i].z = ((syRandom() & 255) - 127) << 15;
    }
    sySoundPlayStub(SE_SWIRL);

    for (frame = 0; frame != state->args->targetCount * 32 + 96; frame++)
    {
        Sint32        *row;
        BATTLE_CAMERA *camera = BattleCameraWork;

        if (frame == 96)
            EFFECT_SHOW_DAMAGE(0);

        row = state->bg2xLines;
        if (state->args->side == EFFECT_SIDE_ENEMIES)
        {
            for (i = 0; i != DISPLAY_HEIGHT; i++)
                *row++ = CANVAS_WAVE_BG2X(
                    toFIXED(6) - sySin((frame + i) * (TRIG_TURN / 32)) * 6);
        }
        else
        {
            for (i = 0; i != DISPLAY_HEIGHT; i++)
                *row++ =
                    CANVAS_WAVE_BG2X(sySin((frame + i) * (TRIG_TURN / 32)) * 6);
        }

        EFFECT_FOR_EACH_TARGET(k, state->args)
        {
            ACTOR *target = btObjectGetStub(state->args->targets[k])->actor;

            // Spin the skulls about a point above the target.
            EFFECT_VIEW_FROM_CAMERA(camera);
            SET_VECTOR(point, target->x.fixed, toFIXED(20), target->z.fixed);
            syMatrixTranslateVector(point);
            if (frame > k * 32)
            {
                syRotX(frame << 9);
                if (frame == k * 32 + 32)
                    btEffectTintBattler(state->args->targets[k],
                                        SPRITE_COLOR_WHITE,
                                        POSE_DAMAGE,
                                        k,
                                        32);

                // Each skull steps nearer the centre.
                for (i = 0; i != HAUNT_SKULLS; i++)
                {
                    PARTICLE *skull = &PARTICLES[k * HAUNT_SLOTS + i];

                    if (frame > (k * 8 + i) * 4)
                    {
                        Sint32 x        = (skull->x >> 8) * (skull->x >> 8);
                        Sint32 y        = (skull->y >> 8) * (skull->y >> 8);
                        Sint32 z        = (skull->z >> 8) * (skull->z >> 8);
                        Sint32 distance = sySquartIWRAM(x + y + z) >> 8;

                        if (distance != 0)
                        {
                            btProjectionPoint(skull, &screenPos);
                            screenPos.x >>= 1;
                            draw[0](canvas,
                                    state->sheet + i % 3 * PICTURE_BYTES(SKULL),
                                    screenPos.x - SKULL_WIDTH / 2,
                                    screenPos.y - SKULL_HEIGHT / 2,
                                    SKULL_WIDTH,
                                    SKULL_HEIGHT);
                            skull->x -= skull->x / distance;
                            skull->y -= skull->y / distance;
                            skull->z -= skull->z / distance;
                            skull->variant++;
                        }
                    }
                }
            }
        }
        EFFECT_END_TICK(state);
    }

    syCloseEvent(btEffectTransferCanvas);
    syCloseEvent(btEffectArmBg2AffineHBlankDMA);
    EFFECT_RELEASE_BLITTERS();
    btEffectEndCanvasLayer();
}

// The spirals: ORBITING_SPIRALS a quarter turn apart, circling
// ORBITING_SPIRALS_RADIUS pixels out, each target's ORBITING_SPIRALS_INTERVAL
// ticks after the one before and for ORBITING_SPIRALS_LIFE ticks less one.
#define ORBITING_SPIRALS               4
#define ORBITING_SPIRALS_RADIUS        16
#define ORBITING_SPIRALS_INTERVAL      16
#define ORBITING_SPIRALS_LIFE          60
// The canvas's scroll on the party side until the first tick's wave rows
// replace it, 8 pixels short of NARROW_CANVAS_PARTY_X.
#define ORBITING_SPIRALS_PARTY_START_X (NARROW_CANVAS_PARTY_X - 8)

// Unused: no row of AbilityBattleEffects in either game names its kind, and the
// handler table is reached with no other kind (btEffectRunFromTable), so the
// player never sees it. Staged by hand (Quake's row of AbilityBattleEffects
// given its kind, cast by Isaac at Garet, Ivan and Mia), four spirals circle
// the point 40 pixels above Garet, then Ivan, then Mia, turning a 128th of a
// turn a tick; each target takes its damage pose 32 ticks into its turn.
void btEffectRunUnusedOrbitingSpirals(BATTLE_EFFECT_PARM *args)
{
    BATTLE_EFFECT_STATE *state;
    void                *canvas;
    void                *resource;
    BLITTER_PAIR         draw;
    Sint32               point[3];
    SCREEN_POINT         screen;
    Sint32               member;
    Sint32               offsetX;
    Sint32               frame;

    state       = HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_EFFECT);
    canvas      = HEAP_SLOT_BLOCK(HEAP_SLOT_BATTLE_CANVAS);
    state->args = args;
    EFFECT_START_NARROW_CANVAS(0);
    resource = syResourceGetTableEntry(RESOURCE_SPIRAL_SHEET);
    syWordsCopy(BG_PLTT, resource, SHEET_PALETTE_BYTES);
    syDecompressTaggedLZ((Uint8 *)resource + SHEET_PALETTE_BYTES, state->sheet);
    EFFECT_LOAD_BLITTER(
        HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, COMPOSITE_LIGHTEN);
    draw[0] = EFFECT_BLITTER(HEAP_SLOT_RAM_CODE);
    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                        EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP,
                        COMPOSITE_LIGHTEN);
    draw[1] = EFFECT_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED);
    sySetEvent(btEffectArmBg2AffineHBlankDMA, EVENT_PASS_VBLANK);
    EFFECT_START_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
    if (state->args->side == EFFECT_SIDE_PARTY)
    {
        REG_BG2X = -(ORBITING_SPIRALS_PARTY_START_X << 8);
        offsetX  = -NARROW_CANVAS_PARTY_X;
    }
    else
    {
        offsetX = 0;
    }
    for (frame = 0;
         frame != (state->args->targetCount * ORBITING_SPIRALS_INTERVAL) + 48;
         frame++)
    {
        BATTLE_CAMERA *camera = BattleCameraWork;
        Sint32        *row;
        Sint32         i;

        row = state->bg2xLines;
        if (state->args->side == EFFECT_SIDE_ENEMIES)
        {
            for (i = 0; i != DISPLAY_HEIGHT; i++)
                *row++ = CANVAS_WAVE_BG2X(
                    toFIXED(8) - sySin((frame + i) * (TRIG_TURN / 64)) * 8);
        }
        else
        {
            for (i = 0; i != DISPLAY_HEIGHT; i++)
                *row++ =
                    CANVAS_WAVE_BG2X(sySin((frame + i) * (TRIG_TURN / 64)) * 8)
                    - (NARROW_CANVAS_PARTY_X << 8);
        }
        EFFECT_VIEW_FROM_CAMERA(camera);
        EFFECT_FOR_EACH_TARGET(member, state->args)
        {
            ACTOR *actor;

            actor = btObjectGetStub(state->args->targets[member])->actor;
            if (frame > member * ORBITING_SPIRALS_INTERVAL
                && frame < (member * ORBITING_SPIRALS_INTERVAL)
                               + ORBITING_SPIRALS_LIFE)
            {
                Sint32 spin;

                if (frame == (member * ORBITING_SPIRALS_INTERVAL) + 32)
                {
                    btEffectTintBattler(state->args->targets[member],
                                        SPRITE_COLOR_NORMAL,
                                        POSE_DAMAGE,
                                        TINT_KEEP,
                                        0);
                }
                SET_VECTOR(point, actor->x.fixed, toFIXED(40), actor->z.fixed);
                btProjectionPoint(point, &screen);

                for (i = 0; i != ORBITING_SPIRALS; i++)
                {
                    Sint32 x;
                    Sint32 y;
                    Sint32 phase;

                    spin = frame * (TRIG_TURN / 128)
                         + i * (TRIG_TURN / ORBITING_SPIRALS);
                    x    = (screen.x
                            + FIXEDtoINT(sySin(spin) * ORBITING_SPIRALS_RADIUS))
                         + offsetX;
                    y    = screen.y
                         + FIXEDtoINT(syCos(spin) * ORBITING_SPIRALS_RADIUS);
                    // Each spiral turns through its four pictures, mirrored
                    // every other 16 ticks.
                    phase = frame / 16;
                    draw[phase & 1](canvas,
                                    state->sheet
                                        + (frame / 4 - phase * 4)
                                              * PICTURE_BYTES(SPIRAL),
                                    x - SPIRAL_WIDTH / 2,
                                    y - SPIRAL_HEIGHT / 2,
                                    SPIRAL_WIDTH,
                                    SPIRAL_HEIGHT);
                }
            }
        }
        EFFECT_PRESENT_CANVAS(state);
    }
    syCloseEvent(btEffectTransferCanvas);
    syCloseEvent(btEffectArmBg2AffineHBlankDMA);
    EFFECT_RELEASE_BLITTERS();
    btEffectEndCanvasLayer();
}

#undef HAUNT_SCATTERED
#undef HAUNT_SKULLS
#undef HAUNT_SLOTS
#undef ORBITING_SPIRALS
#undef ORBITING_SPIRALS_RADIUS
#undef ORBITING_SPIRALS_INTERVAL
#undef ORBITING_SPIRALS_LIFE
#undef ORBITING_SPIRALS_PARTY_START_X
