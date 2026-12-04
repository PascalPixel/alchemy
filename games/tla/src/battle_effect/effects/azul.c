// The summon Azul: a sea serpent that shatters the battlefield, closes the foes
// in a sphere of water and bursts it over them.

#include "../battle_effect_internal.h"

struct MESH_TRIANGLE;
struct STRIP_QUAD;

// One face of a shard of the shattered battlefield: its three corners and their
// texture coordinates in the battlefield's picture.
typedef struct AZUL_FACE
{
    Uint8 corner[3];
    Uint8 pad;
    Uint8 uv[3][2];
    Uint8 endPad[2];
} AZUL_FACE;

// Clamps a sprite's projected y to the screen's band.
#define CLAMP_Y(place)                                                         \
    ((place)[2] < -toFIXED(1) ? (void)((place)[2] = -toFIXED(1)) : (void)0,    \
     (place)[2] > toFIXED(DISPLAY_HEIGHT) - 1                                  \
         ? (void)((place)[2] = toFIXED(DISPLAY_HEIGHT))                        \
         : (void)0)

// Azul's timeline, in ticks. The serpent plunges down from tick 0 and the
// battlefield shatters behind it; bubbles rise round the foes; the serpent
// swims in from the right and circles them while the water sphere closes; it
// darts off, the sphere swirls, the serpent rises from below, and the sphere
// bursts. A or B from AZUL_BUBBLES_TICK on skips to the burst.
#define AZUL_TICKS                228
#define AZUL_SHATTER_TICK         10
#define AZUL_BUBBLES_TICK         16
#define AZUL_SWIM_TICK            54
// The sphere is built; it shows two ticks on.
#define AZUL_SPHERE_TICK          78
#define AZUL_DART_TICK            138
#define AZUL_SWIRL_TICK           152
// The water deepens again.
#define AZUL_DEEPEN_TICK          160
#define AZUL_RISE_TICK            168
#define AZUL_BURST_TICK           186
#define AZUL_DAMAGE_TICK          214

// Azul's objects: the serpent's twelve, then sixteen copies of its body
// segments 5 to 8 that trail behind them; and the 31 shards the battlefield
// breaks into as it plunges down.
#define AZUL_SERPENT_OBJECTS      12
#define AZUL_BODY_SEGMENT         5
#define AZUL_BODY_COPIES          16
#define AZUL_OBJECTS              (AZUL_SERPENT_OBJECTS + AZUL_BODY_COPIES)
// The serpent's first sprites, which alone show as it swims in and circles the
// foes.
#define AZUL_SWIMMING_OBJECTS     8
// Its last three, pictures 9 to 11 of the serpent's sheet, a last coil and two
// fins of its tail, which Azul never shows: upright they are moved a screen's
// height off the battle view, and the swim leaves them out.
#define AZUL_TAIL_OBJECT          9
#define AZUL_PARTS                31
// A shard's points in AzulPartPoints: its middle, then its four corners.
#define AZUL_PART_POINTS          5
// The point of the canvas the shards fly out from.
#define AZUL_SHATTER_CENTER       60
// The bubbles that rise from tick 16, in the particles after the shards.
#define AZUL_BUBBLE_COUNT         27

// Azul's pictures and models in the effect's pictures: the shards' faces after
// their corners, the sphere, the grid, BlueBeamSheet, and its first picture, a
// blue bubble, with every other pixel kept as the canvas's halved width draws
// it.
#define AZUL_FACES                496
#define AZUL_SPHERE               2048
#define AZUL_GRID                 3072
#define AZUL_BLUE_BEAM            11192
#define AZUL_BUBBLE               11768
#define AZUL_BUBBLE_WIDTH         12
#define AZUL_BUBBLE_HEIGHT        24
// WispSheet's six 64x32 pictures, turned a quarter and every other row kept:
// six 16x64 wisps of foam.
#define AZUL_WISPS                12056
#define AZUL_WISP_WIDTH           16
#define AZUL_WISP_HEIGHT          64
#define AZUL_WISP_PICTURES        6
// The water sphere: 16 rings of 16 vertices from pole to pole, 48 pixels round.
#define AZUL_SPHERE_RINGS         16
#define AZUL_SPHERE_RING_VERTICES 16
#define AZUL_SPHERE_RADIUS        48
// The phase of a bubble's sway, a bubble after the one before.
#define AZUL_BUBBLE_PHASE_STEP    6678
// The bubbles show one after another: bubble i waits AZUL_BUBBLE_DELAY times 1
// - cos(i / 128 of a turn) ticks, each a little longer than the last.
#define AZUL_BUBBLE_DELAY         32
// The water behind the foes: the backdrop's colour on each line of the battle
// view, its top line these levels of blue, green and red (cyan, the brighter
// levels held at the brightest), each channel a level darker every so many
// lines down. The water deepens a level every 8 ticks for AZUL_WATER_DEPTH
// ticks of 8, and from tick 160 a level every 4 ticks from AZUL_WATER_DEPTH to
// AZUL_WATER_DEEPEST.
#define AZUL_WATER_BLUE           40
#define AZUL_WATER_GREEN          32
#define AZUL_WATER_RED            16
#define AZUL_WATER_DEPTH          12
#define AZUL_WATER_DEEPEST        20
// The drops the sphere bursts into, kept in the map grid's cell buffer.
#define AZUL_DROPS                256
// How far FireRingTexture's square is turned about the upright.
#define AZUL_RING_TURN            13384
// Where Azul decodes, one after another, WispSheet, CornerRuneASheet,
// FireRingTexture and SwirlTexture in the map cell buffer.
#define AZUL_TEXTURES             16384

// Azul: the serpent plunges down and the battlefield shatters behind it,
// bubbles rise round the foes, the serpent swims in from the right and closes
// them in a great sphere of water, and the sphere bursts over the field in foam
// and falling drops.
//
// Abilities: Azul.
void btEffectRunAzul(BATTLE_EFFECT_PARM *args)
{
    Uint8               *canvas;
    BATTLE_EFFECT_STATE *state;
    Uint8               *sprites;
    DRAW_RECTANGLE       alternateBlit;
    DRAW_RECTANGLE       blit;
    Sint32               tick;
    BATTLE_STATE        *battle;
#if FIX_UNINITIALIZED_READ
    VECTOR2 base     = {0, 0};
    VECTOR2 pos      = {0, 0};
    VECTOR2 velocity = {0, 0};
#else
    VECTOR2              base;
    VECTOR2              pos;
    VECTOR2              velocity;
#endif
    MODEL_VERTEX        *meshVertices;
    AZUL_FACE           *faces;
    Uint8               *sphere;
    Uint8               *grid;
    Sint32               i;
    Sint32               j;
    Sint32               k;
    Sint32               n;        // a byte along a line of the background,
                                   // then a shard
    Uint32               shatterTick;
    Uint32               sphereTick;
    FIXED                place[4]; // a sprite's x, height, y and ground
    MODEL_TEXTURE        texture;
    MODEL_TEXTURE        scratchTexture;
    PARTICLE            *particle;
    RENDER_MODEL        *model;
    void                *vertices;
    SPR                 *sprite;
    const Uint8         *objectX;
    Uint8               *mapCells;
    Uint8               *planes;
    Sint32               wispBottom;

    canvas  = RamHeapSlots->battleCanvas;
    state   = RamHeapSlots->battleEffect;
    sprites = RamHeapSlots->battleSheet;
    btEffectConfigureEffectDisplay();
    btEffectStartCanvasLayer(BGCNT_PRIORITY(3));
    REG_BLDCNT = BLDCNT_TGT1_BG2 | BLDCNT_EFFECT_BLEND | BLDCNT_TGT2_ALL;
    EFFECT_LOAD_BLITTER(
        HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_ADDITIVE);
    blit = RamHeapSlots->ramCode;
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, sprites, 0, 0);
    btEffectShowLivingTargets(state->args);
    EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_CLEAR, 0);
    // The water's colour for each line streams in by DMA, armed early in each
    // VBlank ahead of the canvas transfer: in a pass the higher rank runs
    // first.
    slSetEvent(btEffectArmPaletteHBlankDMA, EVENT_PASS_VBLANK + 126);
    slSetEvent(btEffectTransferCanvas, EVENT_PASS_VBLANK);
    battle       = RamHeapSlots->battleState;
    meshVertices = (MODEL_VERTEX *)state->sheet;
    faces        = (AZUL_FACE *)(state->sheet + AZUL_FACES);
    sphere       = state->sheet + AZUL_SPHERE;
    grid         = state->sheet + AZUL_GRID;
    {
        Uint8 *cells = MapGridMetatileBuffer;

        // The battle background's 256-colour tiles laid out as one picture, a
        // line at a time.
        for (i = 0; i < BATTLE_BACKGROUND_HEIGHT; i++)
        {
            for (n = 0; n < BATTLE_BACKGROUND_WIDTH * 8; n += 8 * 8)
            {
                slWordsCopyEntry(
                    cells,
                    (void *)(BG_CHAR_BLOCK(2)
                             + ((i / 8 * BATTLE_BACKGROUND_WIDTH + (i & 7)) * 8
                                + n)),
                    8);
                cells += 8;
            }
        }
    }
    {
        Uint8 *cells = state->sheet + AZUL_BLUE_BEAM;
        Uint8 *dest;
        Sint32 count;

        btResourceLoadAndDecompress(RESOURCE_BLUE_BEAM_SHEET, cells, 1, 1);
        i     = 0;
        count = PICTURE_BYTES(AZUL_BUBBLE);
        dest  = state->sheet + AZUL_BUBBLE;
        for (; i != count; i++)
        {
            *dest++  = *cells;
            cells   += 2;
        }
    }
    slSynch(1);
    btEffectCreateSprites(AZUL_SERPENT_OBJECTS, SPRITE_AZUL, 1);
    for (i = 0; i != AZUL_BODY_COPIES; i++)
    {
        sprite =
            btEffectSpriteAcquire(32, 32, OBJ_SIZE_32X32 | OBJ_256_COLORS, 0);
        state->sprites[i + AZUL_SERPENT_OBJECTS] = sprite;
        slWordsCopyEntry(sprite,
                         state->sprites[AZUL_BODY_SEGMENT + (i & 3)],
                         offsetof(SPR, lastNo));
        ((SPR *)state->sprites[i])->image.priority = 1;
    }
    mapCells   = MapGridMetatileBuffer;
    planes     = RamMapMetatileBuffer + AZUL_TEXTURES;
    // The wisps are turned a quarter as they are copied: each row of a picture
    // in WispSheet becomes a column of its wisp, from the bottom up.
    wispBottom = AZUL_WISPS + (AZUL_WISP_HEIGHT - 1) * AZUL_WISP_WIDTH;
    for (tick = 0; tick != AZUL_TICKS; tick++)
    {
        // A or B skips to the burst in a white flash.
        if ((PerWork.repeat & (KEY_A | KEY_B)) && tick >= AZUL_BUBBLES_TICK
            && tick < AZUL_BURST_TICK)
        {
            slWordsFillEntry(
                canvas, CANVAS_BYTES, CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
            EFFECT_PRESENT_CANVAS(state);
            tick         = AZUL_BURST_TICK;
            REG_BLDALPHA = EFFECT_BLEND_ADD;
            for (i = 0; i != AZUL_OBJECTS; i++)
            {
                ((SPR *)state->sprites[i])->rotation = DEGtoANG(90);
            }
        }
        // The battlefield's colours come up from dark over the first ticks.
        if (tick <= 8)
        {
            Sint32 fade = 24 - tick * 3;

            btColorBufferScaleStub(battle->palette,
                                   (void *)&BG_PLTT_COLOR(6, 0),
                                   toFIXED(1) - fade * BACKGROUND_LEVEL_STEP,
                                   BATTLE_BACKGROUND_COLORS);
        }
        if (tick == AZUL_BURST_TICK)
        {
            base.x     = toFIXED(48);
            // Where the rise has brought the serpent by now, 60 once this
            // tick's step is taken, so that a skip to the burst finds it there
            // too; the 3/65536 of a pixel more is a fraction its whole-pixel
            // steps never carry into the pixel it is drawn at.
            base.y     = toFIXED(66) + 3;
            velocity.x = 0;
            velocity.y = -toFIXED(6);
        }
        if (tick == 0)
        {
            REG_BLDALPHA = BLEND_ALPHA(16, 0);
            EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_CLEAR, tick);
            for (i = 0; i != AZUL_OBJECTS; i++)
            {
                ((SPR *)state->sprites[i])->rotation = TRIG_TURN * 3 / 4;
            }
            base.x     = toFIXED(120);
            base.y     = -toFIXED(120);
            velocity.x = 0;
            velocity.y = toFIXED(12);
            IO_WRITE_QUEUE_PUSH(
                (Uint32)&REG_DISPCNT, EFFECT_DISPCNT, IO_WRITE_HALFWORD);
            for (n = 0; n != AZUL_PARTS; n++)
            {
                for (i = 0; i != 4; i++)
                {
                    meshVertices[n * 4 + i].x =
                        AzulPartPoints[n * AZUL_PART_POINTS + i + 1][0]
                        - AzulPartPoints[n * AZUL_PART_POINTS][0];
                    meshVertices[n * 4 + i].y =
                        AzulPartPoints[n * AZUL_PART_POINTS + i + 1][1]
                        - AzulPartPoints[n * AZUL_PART_POINTS][1];
                    meshVertices[n * 4 + i].z = 0;
                }
                faces[n * 3].corner[1]     = 1;
                faces[n * 3].corner[2]     = 2;
                faces[n * 3].corner[0]     = 0;
                faces[n * 3 + 1].corner[1] = 2;
                faces[n * 3 + 1].corner[2] = 3;
                faces[n * 3 + 1].corner[0] = 0;
                faces[n * 3 + 2].corner[0] = 0;
                faces[n * 3 + 2].corner[1] = 0;
                faces[n * 3 + 2].corner[2] = 0;
                for (i = 0; i != 3; i++)
                {
                    faces[n * 3].uv[i][0] =
                        AzulPartPoints[n * AZUL_PART_POINTS
                                       + faces[n * 3].corner[i] + 1][0];
                    faces[n * 3].uv[i][1] =
                        AzulPartPoints[n * AZUL_PART_POINTS
                                       + faces[n * 3].corner[i] + 1][1];
                    faces[n * 3 + 1].uv[i][0] =
                        AzulPartPoints[n * AZUL_PART_POINTS
                                       + faces[n * 3 + 1].corner[i] + 1][0];
                    faces[n * 3 + 1].uv[i][1] =
                        AzulPartPoints[n * AZUL_PART_POINTS
                                       + faces[n * 3 + 1].corner[i] + 1][1];
                }
            }
            for (i = 0; i != args->targetCount; i++)
            {
                btObjectGetStub(args->targets[i])->object->y = 0;
            }
            REG_BG2CNT = BGCNT_PRIORITY(3) | BGCNT_CHAR_BASE(1)
                       | BGCNT_256_COLORS | BGCNT_SCREEN_BASE(7);
        }
        // The canvas fades in over the shattering.
        shatterTick = tick - AZUL_SHATTER_TICK;
        if (shatterTick <= BLEND_WEIGHT_MAX)
        {
            REG_BLDALPHA = BLEND_ALPHA(BLEND_WEIGHT_MAX, shatterTick);
        }
        // Bubbles rise round the foes for 64 ticks.
        if ((Uint32)(tick - AZUL_BUBBLES_TICK) <= 63)
        {
            if (tick == AZUL_BUBBLES_TICK)
            {
                Sint32 mask;

                i        = 0;
                mask     = 31;
                particle = &state->particles[AZUL_PARTS];
                for (; i != AZUL_BUBBLE_COUNT; i++, particle++)
                {
                    particle->x         = INTtoFIXED((slRandom() & 63) + 32);
                    particle->y         = INTtoFIXED((slRandom() & 15) + 120);
                    particle->velocityX = ((slRandom() & mask) - 16) << 13;
                    particle->velocityY = ((slRandom() & mask) - 63) << 12;
                    particle->variant = FIXEDtoINT(slCos(i * (TRIG_TURN / 128))
                                                   * AZUL_BUBBLE_DELAY)
                                      - AZUL_BUBBLE_DELAY;
                }
            }
            i        = 0;
            particle = &state->particles[AZUL_PARTS];
            for (; i != AZUL_BUBBLE_COUNT; i++, particle++)
            {
                if (particle->variant >= 0)
                {
                    FIXED sway = slSin(tick * (TRIG_TURN / 64)
                                       + i * AZUL_BUBBLE_PHASE_STEP);

                    blit(canvas,
                         state->sheet + AZUL_BUBBLE,
                         (FIXEDtoINT(particle->x + (sway << 4)))
                             - AZUL_BUBBLE_WIDTH / 2,
                         FIXED_INTEGER_PART(particle->y)
                             - AZUL_BUBBLE_HEIGHT / 2,
                         AZUL_BUBBLE_WIDTH,
                         AZUL_BUBBLE_HEIGHT);
                    btParticleAdvanceWithGravity2D(
                        particle, 63, -toFIXED(1) / 4);
                }
                particle->variant++;
            }
        }
        // The water behind the foes deepens.
        if (tick < AZUL_WATER_DEPTH * 8
            || (Uint32)(tick - AZUL_DEEPEN_TICK) <= 31)
        {
            Uint16 *c     = state->backdropLines;
            Sint32  level = tick / 8;

            if (tick >= AZUL_DEEPEN_TICK)
            {
                level = (tick - AZUL_DEEPEN_TICK) / 4 + AZUL_WATER_DEPTH;
                if (level > AZUL_WATER_DEEPEST)
                {
                    level = AZUL_WATER_DEEPEST;
                }
            }
            else if (level > AZUL_WATER_DEPTH)
            {
                level = AZUL_WATER_DEPTH;
            }
            for (i = 0; i != BATTLE_VIEW_TOP - 1; i++)
            {
                *c++ = 0;
            }
            for (; i != BATTLE_VIEW_BOTTOM - 1; i++)
            {
                Sint32 depth = i - (BATTLE_VIEW_TOP - 1);
                Sint32 b =
                    -(depth / GRADIENT_BLUE_LINES) - level + AZUL_WATER_BLUE;
                Sint32 g =
                    -(depth / GRADIENT_GREEN_LINES) - level + AZUL_WATER_GREEN;
                Sint32 r =
                    -(depth / GRADIENT_RED_LINES) - level + AZUL_WATER_RED;

                if (b < 0)
                {
                    b = 0;
                }
                if (b > RGB_LEVEL_MAX)
                {
                    b = RGB_LEVEL_MAX;
                }
                if (g < 0)
                {
                    g = 0;
                }
                if (g > RGB_LEVEL_MAX)
                {
                    g = RGB_LEVEL_MAX;
                }
                if (r < 0)
                {
                    r = 0;
                }
                if (r > RGB_LEVEL_MAX)
                {
                    r = RGB_LEVEL_MAX;
                }
                *c++ = RGB(r, g, b);
            }
            for (; i != DISPLAY_HEIGHT; i++)
            {
                *c++ = 0;
            }
        }
        // DEAD: tick never falls below 0; the ROM keeps the compare and branch.
        if (tick >= 0)
        {
            base.x += velocity.x;
            base.y += velocity.y;
        }
        // The serpent rises from below and lifts the foes.
        if (tick == AZUL_RISE_TICK)
        {
            base.x     = toFIXED(48);
            base.y     = toFIXED(168);
            velocity.x = 0;
            velocity.y = -toFIXED(6);
            for (i = 0; i != AZUL_OBJECTS; i++)
            {
                ((SPR *)state->sprites[i])->rotation = DEGtoANG(90);
            }
            for (i = 0; i != args->targetCount; i++)
            {
                MOTION_OBJECT *actor =
                    btObjectGetStub(args->targets[i])->object;

                btEffectStartActorMotion(
                    args->targets[i], 1, 0, 0, toFIXED(4), 100);
                actor->verticalMotionStrength = 0;
            }
        }
        if (tick == AZUL_BURST_TICK)
        {
            velocity.y = -toFIXED(16);
        }
        // The serpent upright, plunging and then rising.
        if ((tick < AZUL_SWIM_TICK || tick >= AZUL_RISE_TICK)
            && tick < AZUL_DAMAGE_TICK)
        {
            place[3] = 0;
            place[1] = toFIXED(255);
            if (tick >= AZUL_RISE_TICK)
            {
                pos.y -= toFIXED(6);
            }
            if (tick < AZUL_SWIM_TICK)
            {
                for (i = 0; i != AZUL_SERPENT_OBJECTS; i++)
                {
                    place[0] = toFIXED(40 - AzulObjectX[i]) + base.x;
                    place[2] = toFIXED(128 - AzulObjectZ[i] * 31 / 32) + base.y;
                    if (i >= AZUL_TAIL_OBJECT)
                    {
                        place[2] += -toFIXED(240);
                    }
                    CLAMP_Y(place);
                    fdRenderApplyProjectedPlacementStub(
                        state->sprites[i], place, (Sint32 *)&AzulUnitScale, 0);
                }
                for (i = 0; i != AZUL_BODY_COPIES; i++)
                {
                    place[0] =
                        toFIXED(39 - AzulObjectX[(i & 3) + AZUL_BODY_SEGMENT])
                        + base.x;
                    place[2] =
                        toFIXED(-(AzulObjectZ[(i & 3) + AZUL_BODY_SEGMENT] * 30
                                  / 32)
                                - i / 4 * 60)
                        + base.y + toFIXED(66);
                    CLAMP_Y(place);
                    sprite = state->sprites[i + AZUL_SERPENT_OBJECTS];
                    sprite->image.tile =
                        ((SPR *)state->sprites[(i & 3) + AZUL_BODY_SEGMENT])
                            ->image.tile;
                    fdRenderApplyProjectedPlacementStub(
                        sprite, place, (Sint32 *)&AzulUnitScale, 0);
                }
            }
            else
            {
                for (i = 0; i != AZUL_SERPENT_OBJECTS; i++)
                {
                    place[0] = toFIXED(AzulObjectX[i]) + base.x;
                    place[2] = toFIXED(AzulObjectZ[i]) + base.y;
                    if (i >= AZUL_TAIL_OBJECT)
                    {
                        place[2] += toFIXED(256);
                    }
                    CLAMP_Y(place);
                    fdRenderApplyProjectedPlacementStub(
                        state->sprites[i], place, (Sint32 *)&AzulUnitScale, 0);
                }
                i       = 0;
                objectX = AzulObjectX;
                for (; i != AZUL_BODY_COPIES; i++)
                {
                    Sint32 segment = i & 3;
                    Sint32 row     = segment + AZUL_BODY_SEGMENT;

                    place[0] = toFIXED(objectX[row]) + base.x - toFIXED(1);
                    place[2] = toFIXED(AzulObjectZ[row] + i / 4 * 64) + base.y
                             + toFIXED(64);
                    CLAMP_Y(place);
                    sprite = state->sprites[i + AZUL_SERPENT_OBJECTS];
                    sprite->image.tile =
                        ((SPR *)state->sprites[segment + AZUL_BODY_SEGMENT])
                            ->image.tile;
                    fdRenderApplyProjectedPlacementStub(
                        sprite, place, (Sint32 *)&AzulUnitScale, 0);
                }
            }
        }
        else if (tick >= AZUL_SWIM_TICK && tick < AZUL_RISE_TICK)
        {
            // The serpent swims in from the right and circles, then darts off.
            Sint32 x;
            Sint32 y;

            if (tick == AZUL_SWIM_TICK)
            {
                for (i = 0; i != AZUL_OBJECTS; i++)
                {
                    ((SPR *)state->sprites[i])->rotation = 0;
                }
                base.x     = toFIXED(256);
                base.y     = toFIXED(72);
                velocity.x = -toFIXED(6);
                velocity.y = 0;
            }
            if (tick == AZUL_DART_TICK)
            {
                velocity.x = toFIXED(8);
            }
            place[3]   = 0;
            place[1]   = toFIXED(255);
            velocity.x = velocity.x * 56 / DAMPING_SCALE;
            velocity.y = velocity.y * 56 / DAMPING_SCALE;
            if (tick < AZUL_DART_TICK)
            {
                pos.x = (slSin(tick << 9) << 4) + base.x;
                x     = pos.x;
                pos.y = (slCos(tick << 9) << 3) + base.y;
                y     = pos.y;
            }
            else
            {
                x = base.x + (slSin(tick << 9) << 4);
                y = (slCos(tick << 9) << 3) + base.y;
            }
            for (i = 0; i != AZUL_SWIMMING_OBJECTS; i++)
            {
                place[0] = toFIXED(AzulLateObjectX[i]) + x;
                place[2] = toFIXED(AzulLateObjectZ[i]) + y;
                fdRenderApplyProjectedPlacementStub(
                    state->sprites[i], place, (Sint32 *)&AzulLateUnitScale, 0);
            }
        }
        // The sphere drifts left as the serpent darts off, then back.
        if ((Uint32)(tick - AZUL_DART_TICK) < AZUL_RISE_TICK - AZUL_DART_TICK)
        {
            Sint32 drift = -toFIXED(2);

            if (tick >= AZUL_SWIRL_TICK)
            {
                drift = tick * (toFIXED(1) / 8) - toFIXED(21);
            }
            pos.x = pos.x + drift;
        }
        if (tick == AZUL_SPHERE_TICK)
        {
            slSoundPlayStub(SE_SPIN);
        }
        if (tick == AZUL_DART_TICK)
        {
            slSoundPlayStub(SE_LAUNCH);
        }
        if (tick == AZUL_SWIRL_TICK)
        {
            slSoundPlayStub(SE_WAVE_HIGH);
        }
        if (tick == 7)
        {
            slSoundPlayStub(SE_POWER_UP);
        }
        // The battlefield shatters into shards.
        if (tick == AZUL_SHATTER_TICK)
        {
            const Uint8 *piece;

            slSoundPlayStub(SE_CLATTER);
            i        = 0;
            particle = state->particles;
            piece    = AzulPartPoints[0];
            for (; i != AZUL_PARTS;
                 i++, piece += AZUL_PART_POINTS * 2, particle++)
            {
                Sint32 cx = piece[0] >> 1;
                Sint32 cy = piece[1];
                Sint32 dx;
                Sint32 dy;

                SET_POSITION(particle, toFIXED(cx), toFIXED(cy), 0);
                // A shard flies out a 16th of a pixel a tick across, and a 64th
                // down, for each pixel it lies from the centre.
                dx                  = cx - AZUL_SHATTER_CENTER;
                dy                  = cy - AZUL_SHATTER_CENTER;
                particle->velocityX = dx * (toFIXED(1) / 16);
                particle->velocityY = dy * (toFIXED(1) / 64);
                particle->velocityZ = ((slRandom() & 127) << 2) + 512;
                if (slRandom() & 1)
                {
                    particle->velocityZ = -particle->velocityZ;
                }
            }
            IO_WRITE_QUEUE_PUSH((Uint32)&REG_DISPCNT,
                                DISPCNT_MODE_1 | DISPCNT_OBJ_1D_MAP
                                    | DISPCNT_BG0_ON | DISPCNT_BG2_ON
                                    | DISPCNT_OBJ_ON | DISPCNT_WIN0_ON
                                    | DISPCNT_WIN1_ON,
                                IO_WRITE_HALFWORD);
        }
        // The foes are tinted blue and float up at the shattering, and stand
        // again at the burst.
        if (tick == AZUL_SHATTER_TICK || tick == AZUL_BURST_TICK)
        {
            for (i = 0; i != args->targetCount; i++)
            {
                BATTLE_OBJECT *slot  = btObjectGetStub(args->targets[i]);
                MOTION_OBJECT *actor = slot->object;
                void          *record;

                if (tick == AZUL_BURST_TICK)
                {
                    btObjectDestroySpritesStub(args->targets[i]);
                }
                if (tick == AZUL_SHATTER_TICK)
                {
                    for (j = 0;
                         (record = btActorGetSpriteStub(slot->object, j)) != 0;
                         j++)
                    {
                        fdSpriteRemoveAnimationStub(record,
                                                    (Sint32)slot->shadowEntry);
                    }
                    btEffectTintBattler(args->targets[i],
                                        SPRITE_COLOR_BLUE_TINT,
                                        POSE_DAMAGE,
                                        i,
                                        8);
                    btEffectStartActorMotion(args->targets[i],
                                             1,
                                             0,
                                             0,
                                             (slRandom() << 1) + toFIXED(1),
                                             100);
                    actor->verticalMotionStrength = 0;
                }
            }
            if (tick == AZUL_BURST_TICK)
            {
                args->targets[args->targetCount] = BATTLE_UNIT_LIST_END;
                btObjectSpawnObjectsForListStub(args->targets, 0, 0);
            }
        }
        if (tick >= AZUL_SHATTER_TICK)
        {
            for (i = 0; i != args->targetCount; i++)
            {
                MOTION_OBJECT *actor =
                    btObjectGetStub(args->targets[i])->object;

                actor->velocityY = actor->velocityY * 60 / DAMPING_SCALE;
            }
        }
        // The shards tumble away until the serpent swims in.
        if (shatterTick < AZUL_SWIM_TICK - AZUL_SHATTER_TICK)
        {
            vertices          = slHeapAllocateEWRAM(32);
            model             = btRenderAllocateModelList(1);
            texture.logWidth  = 8;
            texture.logHeight = 7;
            texture.pixels    = mapCells;
            model->texture    = &texture;
            model->kind       = MODEL_TEXTURED;
            model->vertices   = vertices;
            model->scrollU    = BgScrollWork[1].x;
            for (i = 0; i != AZUL_PARTS; i++)
            {
                particle    = &state->particles[i];
                model->mesh = (const Uint16 *)&faces[i * 3];
                slInitMatrix();
                slTranslate(
                    particle->x - toFIXED(64), particle->y - toFIXED(64), 0);
                slScale(toFIXED(1) / 2, toFIXED(1), toFIXED(1) / 2);
                switch (i & 3)
                {
                    case 0:
                        slRotX(particle->z);
                        slRotZ(particle->z);
                        break;
                    case 1:
                        slRotX(particle->z);
                        slRotZ(-particle->z);
                        break;
                    case 2:
                        slRotX(particle->z);
                        slRotY(particle->z);
                        break;
                    case 3:
                        slRotZ(particle->z);
                        slRotY(-particle->z);
                        break;
                }
                btRenderTransformVertices(&meshVertices[i * 4], vertices, 4);
                btParticleAdvanceWithGravity3D(particle, 62, 0);
                if (tick >= (8 - i) * 2 + 16)
                {
                    particle->velocityY += -toFIXED(1) / 2;
                }
                btRenderDrawModelList(model);
            }
            slHeapRelease(model);
            slHeapRelease(vertices);
        }
        // The sphere's rings, and the foam, rune and ring textures.
        if (tick == AZUL_SPHERE_TICK)
        {
            Sint32 angle;
            Sint32 offset;

            btMeshBuildGrid(
                grid, AZUL_SPHERE_RING_VERTICES, AZUL_SPHERE_RINGS, 8, 8);
            k      = 0;
            angle  = 0;
            offset = 0;
            for (; k != AZUL_SPHERE_RINGS;
                 angle  += DEGtoANG(12),
                 offset += AZUL_SPHERE_RING_VERTICES * sizeof(MODEL_VERTEX),
                 k++)
            {
                Sint32 y      = FIXEDtoINT(-slCos(angle) * AZUL_SPHERE_RADIUS);
                Sint32 radius = FIXEDtoINT(slSin(angle) * AZUL_SPHERE_RADIUS);
                MODEL_VERTEX *v;

                j = 0;
                v = (MODEL_VERTEX *)(sphere + offset);
                for (; j != AZUL_SPHERE_RING_VERTICES; j++)
                {
                    SET_POSITION(
                        v,
                        FIXEDtoINT(
                            slSin(j * (TRIG_TURN / AZUL_SPHERE_RING_VERTICES))
                            * radius),
                        y,
                        FIXEDtoINT(
                            slCos(j * (TRIG_TURN / AZUL_SPHERE_RING_VERTICES))
                            * radius));
                    v++;
                }
            }
            btResourceLoadAndDecompress(RESOURCE_WISP_SHEET,
                                        RamMapMetatileBuffer + AZUL_TEXTURES,
                                        1,
                                        0);
            for (i = 0; i != AZUL_WISP_PICTURES; i++)
            {
                for (k = 0; k != AZUL_WISP_WIDTH; k++)
                {
                    for (j = 0; j != AZUL_WISP_HEIGHT; j++)
                    {
                        state->sheet[wispBottom
                                     + (i * AZUL_WISP_HEIGHT - j)
                                           * AZUL_WISP_WIDTH
                                     + k] = (planes + i * PICTURE_BYTES(WISP)
                                             + k * (WISP_WIDTH * 2))[j];
                    }
                }
            }
            btResourceLoadAndDecompress(RESOURCE_CORNER_RUNE_A_SHEET,
                                        (RamMapMetatileBuffer + AZUL_TEXTURES),
                                        1,
                                        0);
            btPictureMirrorIntoQuadrants(RamMapMetatileBuffer + AZUL_TEXTURES,
                                         MapGridMetatileBuffer,
                                         64,
                                         64);
            btResourceLoadAndDecompress(RESOURCE_FIRE_RING_TEXTURE,
                                        RamMapMetatileBuffer + AZUL_TEXTURES,
                                        0,
                                        0);
            EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
        }
        if (tick == AZUL_SWIRL_TICK)
        {
            btResourceLoadAndDecompress(RESOURCE_SWIRL_TEXTURE,
                                        RamMapMetatileBuffer + AZUL_TEXTURES,
                                        0,
                                        0);
        }
        // The water sphere grows round the foes.
        sphereTick = tick - (AZUL_SPHERE_TICK + 2);
        if (sphereTick <= AZUL_BURST_TICK - AZUL_SPHERE_TICK - 1)
        {
            Sint32 scale;
            Sint32 shade;
            Sint32 size;

            REG_BG2CNT =
                BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS | BGCNT_SCREEN_BASE(7);
            // Foam streams up beside the rising serpent.
            if ((Uint32)(tick - AZUL_RISE_TICK)
                < AZUL_BURST_TICK - AZUL_RISE_TICK)
            {
                Sint32 y;
                Sint32 wisp;
                Sint32 width;
                Sint32 height;

                EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                                    EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X,
                                    BLITTER_ADDITIVE);
                alternateBlit = RamHeapSlots->ramCodePaired;
                i             = 0;
                y             = (FIXEDtoINT(base.y)) - 32;
                width         = AZUL_WISP_WIDTH;
                height        = AZUL_WISP_HEIGHT;
                wisp          = tick;
                for (; i != 2; i++, wisp += 3)
                {
                    Uint8 *cells =
                        state->sheet + AZUL_WISPS
                        + wisp % AZUL_WISP_PICTURES * PICTURE_BYTES(AZUL_WISP);

                    blit(canvas, cells, 30, y, width, height);
                    alternateBlit(canvas, cells, 46, y, width, height);
                }
                slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
            }
            if (tick < AZUL_BURST_TICK)
            {
                model = btRenderAllocateModelList(1);
                scale = sphereTick * 3 << 8;
                shade = 0;
                if (scale > toFIXED(1))
                {
                    scale = toFIXED(1);
                }
                scratchTexture.logWidth  = 7;
                scratchTexture.logHeight = 7;
                scratchTexture.pixels    = mapCells;
                model->kind              = MODEL_SHADED_ADDITIVE;
                model->texture           = &scratchTexture;
                model->mesh              = (const Uint16 *)grid;
                model->vertices          = (Sint16 *)meshVertices;
                model->shade             = shade;
                model->scrollU           = shade;
                model->scrollV           = shade;
                slInitMatrix();
                slTranslate(pos.x / 2 - toFIXED(68), pos.y - toFIXED(80), 0);
                slScale(scale, scale * 2, scale);
                slTranslate(-toFIXED(40), 0, 0);
                slRotX(tick * (TRIG_TURN / 64));
                slRotY(tick * (TRIG_TURN / 64));
                btRenderTransformVertices(sphere, meshVertices, 256);
                btRenderDrawModelList(model);
                // As the serpent darts off, a blue ring (FireRingTexture, seen
                // edge on) widens beside the sphere: at full colour for six
                // ticks, then fading 10 levels a tick until it is gone.
                if (tick >= AZUL_DART_TICK)
                {
                    shade =
                        AZUL_DART_TICK * 10 - MODEL_SHADE_INVISIBLE - tick * 10;
                    size = tick * (toFIXED(1) / 8) + -toFIXED(17);

                    if (shade > 0)
                    {
                        shade = 0;
                    }
                    if (shade > MODEL_SHADE_INVISIBLE)
                    {
                        scratchTexture.pixels =
                            RamMapMetatileBuffer + AZUL_TEXTURES;
                        scratchTexture.logWidth  = 7;
                        model->mesh              = BattleEffectLargeSquareMesh;
                        scratchTexture.logHeight = 7;
                        model->shade             = shade;
                        slInitMatrix();
                        slTranslate(toFIXED(44), 0, 0);
                        slRotY(AZUL_RING_TURN);
                        slMatrixScaleUniform(size);
                        btRenderTransformVertices(
                            BattleEffectSquareCorners, meshVertices, 4);
                        btRenderDrawModelList(model);
                    }
                }
                if (tick >= AZUL_SWIRL_TICK)
                {
                    state->shakeFrame = 2;
                    shade             = 0;
                    size              = tick * (toFIXED(1) / 8) + -toFIXED(19);
                    scratchTexture.logWidth  = 6;
                    scratchTexture.logHeight = 6;
                    scratchTexture.pixels =
                        RamMapMetatileBuffer + AZUL_TEXTURES;
                    model->shade = shade;
                    model->mesh  = BattleEffectSquareMesh;
                    slInitMatrix();
                    slTranslate(-toFIXED(16), pos.y - toFIXED(80), 0);
                    slScale(size >> 1, size, size >> 1);
                    slRotZ(tick * (TRIG_TURN / 32));
                    btRenderTransformVertices(
                        BattleEffectSquareCorners, meshVertices, 4);
                    btRenderDrawModelList(model);
                }
                slHeapRelease(model);
            }
        }
        // The sphere bursts into drops that fall and bounce.
        if (tick >= AZUL_BURST_TICK)
        {
            if (tick == AZUL_BURST_TICK)
            {
                PARTICLE *drop = (PARTICLE *)MapGridMetatileBuffer;

                for (i = 0; i != AZUL_DROPS; i++, drop++)
                {
                    Sint32 angle = i * (TRIG_TURN / AZUL_DROPS);
                    Sint32 r     = slRandom() & 127;
                    Sint32 vy;

                    drop->velocityX = slSin(angle) * r >> 5;
                    vy              = slCos(angle) * r >> 4;
                    drop->x         = drop->velocityX * 6 + toFIXED(48);
                    drop->y         = vy * 5;
                    drop->velocityY = vy;
                    drop->variant   = (slRandom() & 31) + 32;
                }
            }
            particle = (PARTICLE *)MapGridMetatileBuffer;
            for (i = 0; i != AZUL_DROPS; i++, particle++)
            {
                if (particle->variant >= 0)
                {
                    blit(canvas,
                         state->sheet + AZUL_BUBBLE,
                         FIXED_INTEGER_PART(particle->x)
                             - AZUL_BUBBLE_WIDTH / 2,
                         FIXED_INTEGER_PART(particle->y)
                             - AZUL_BUBBLE_HEIGHT / 2,
                         AZUL_BUBBLE_WIDTH,
                         AZUL_BUBBLE_HEIGHT);
                    btParticleAdvanceWithGravity2D(particle, 63, toFIXED(1));
                    if (particle->y > toFIXED(96))
                    {
                        particle->velocityY   = -particle->velocityY / 2;
                        particle->velocityX <<= 2;
                        particle->variant    -= 8;
                    }
                }
                particle->variant--;
            }
        }
        if (tick == AZUL_BURST_TICK)
        {
            btBackgroundLoadStub(
                BATTLE_BACKGROUND_FIXED, battle->bg, BACKGROUND_DARKEN_TICKS);
            slWordsFillEntry(
                canvas, CANVAS_BYTES, CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
            IO_WRITE_QUEUE_PUSH(
                (Uint32)&REG_DISPCNT, EFFECT_DISPCNT, IO_WRITE_HALFWORD);
            for (i = 0; i != args->targetCount; i++)
            {
                EFFECT_STRIKE_TARGET(args, i, 16, KNOCKBACK_HURL);
            }
            slSoundPlayStub(SE_CRASH);
            state->shakeFrame = 16;
        }
        if (tick == AZUL_DAMAGE_TICK)
        {
            EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);
        }
        if (tick >= AZUL_BURST_TICK)
        {
            btCameraShake(8, 8);
        }
        else
        {
            btCameraShake(2, 2);
        }
        if (tick >= AZUL_BURST_TICK)
        {
            btEffectCountDownBattlerTints();
        }
        EFFECT_PRESENT_CANVAS(state);
    }
    slCloseEvent(btEffectTransferCanvas);
    slCloseEvent(btEffectArmPaletteHBlankDMA);
    slHeapSlotRelease(HEAP_SLOT_RAM_CODE);
    for (i = 0; i != AZUL_OBJECTS; i++)
    {
        fdSpriteDestroyStub(state->sprites[i]);
    }
    btEffectEndCanvasLayer();
}

#undef CLAMP_Y
#undef AZUL_TICKS
#undef AZUL_SHATTER_TICK
#undef AZUL_BUBBLES_TICK
#undef AZUL_SWIM_TICK
#undef AZUL_SPHERE_TICK
#undef AZUL_DART_TICK
#undef AZUL_SWIRL_TICK
#undef AZUL_DEEPEN_TICK
#undef AZUL_RISE_TICK
#undef AZUL_BURST_TICK
#undef AZUL_DAMAGE_TICK
#undef AZUL_SERPENT_OBJECTS
#undef AZUL_BODY_SEGMENT
#undef AZUL_BODY_COPIES
#undef AZUL_OBJECTS
#undef AZUL_SWIMMING_OBJECTS
#undef AZUL_TAIL_OBJECT
#undef AZUL_PARTS
#undef AZUL_PART_POINTS
#undef AZUL_SHATTER_CENTER
#undef AZUL_BUBBLE_COUNT
#undef AZUL_FACES
#undef AZUL_SPHERE
#undef AZUL_GRID
#undef AZUL_BLUE_BEAM
#undef AZUL_BUBBLE
#undef AZUL_BUBBLE_WIDTH
#undef AZUL_BUBBLE_HEIGHT
#undef AZUL_WISPS
#undef AZUL_WISP_WIDTH
#undef AZUL_WISP_HEIGHT
#undef AZUL_WISP_PICTURES
#undef AZUL_SPHERE_RINGS
#undef AZUL_SPHERE_RING_VERTICES
#undef AZUL_SPHERE_RADIUS
#undef AZUL_BUBBLE_PHASE_STEP
#undef AZUL_BUBBLE_DELAY
#undef AZUL_WATER_BLUE
#undef AZUL_WATER_GREEN
#undef AZUL_WATER_RED
#undef AZUL_WATER_DEPTH
#undef AZUL_WATER_DEEPEST
#undef AZUL_DROPS
#undef AZUL_RING_TURN
#undef AZUL_TEXTURES
