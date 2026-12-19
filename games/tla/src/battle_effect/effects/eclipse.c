// The Eclipse summon.

#include "../battle_effect_internal.h"
#include "../effect_canvas.h"
#include "../effect_models.h"
#include "../effect_pictures.h"
#include "../effect_sprites.h"
#include "../effect_summons.h"
#include "battle/battle_side.h"
#include "battle/battle_state.h"
#include "field/stubs.h"

// The scale for the dragon's sprites, one to one.
extern const SCALE  EclipseDragonScale;

// Eclipse: the glints' flips, the dragon's sprites that take new tiles as it
// turns and their places, the canvas's fills, and the rings.
extern const Uint8  EclipseGlintFlips[];
extern const Uint8  EclipseTileObjects[];
extern const Uint8  EclipseFillTicks[];
extern const Uint32 EclipseFillLevels[];
extern const Uint8  EclipseObjectX[];
extern const Uint8  EclipseObjectZ[];
extern const Uint8  EclipseRingGrowth[];
extern const Sint8  EclipseRingHeights[];

// The form change's flashes, in the effect scratch, where Eclipse decodes its
// swirl texture.
#define FLASHES                    ((PARTICLE *)EffectScratch)

// Where TornadoSheet is decoded in the effect's pictures.
#define ECLIPSE_TORNADO_PICTURES   8192

// Where GlowBandTextureA is decoded in the effect's pictures.
#define ECLIPSE_GLOW_BAND_A        16384

// Where GlowBandTextureB is decoded in the effect's pictures.
#define ECLIPSE_GLOW_BAND_B        14400

// Where FlameBandTexture is decoded in the effect's pictures.
#define ECLIPSE_FLAME_BAND         1024

// A glow band texture's bytes: GlowBandTextureA and B are 32 by 4.
#define GLOW_BAND_BYTES            (32 * 4)
// The blast's glow, drawn as shaded circles after GlowBandTextureB.
#define ECLIPSE_BLAST_GLOW         (ECLIPSE_GLOW_BAND_B + GLOW_BAND_BYTES)

// The golden dragon: a sprite for each of GoldenDragonTiles' pictures and one
// for the first of GoldenDragonHeadTiles', 32x32 in 256 colours, of which each
// resource brings the first ECLIPSE_DRAGON_COLORS.
#define ECLIPSE_DRAGON_COLORS      240
#define ECLIPSE_BODY_PICTURES      31
#define ECLIPSE_DRAGON_SPRITES     32
// GoldenDragonHeadTiles' other pictures, which as many of the dragon's sprites
// take (EclipseTileObjects) as it opens its jaws and moves its wings.
#define ECLIPSE_OPEN_JAW_PICTURES  7
// The sprite that shows a wing tip until the jaws open, then the tip of the
// snout at (32, 64) about the dragon.
#define ECLIPSE_SNOUT_SPRITE       25

// The dragon's moments: it bobs from ECLIPSE_BOB_START, opens its jaws and
// gathers the orb at ECLIPSE_JAWS_OPEN, breathes at ECLIPSE_BREATH, and from
// ECLIPSE_BREATH_FADE the breath narrows to nothing by ECLIPSE_DRAGON_TICKS.
#define ECLIPSE_BOB_START          32
#define ECLIPSE_JAWS_OPEN          136
#define ECLIPSE_BREATH             172
#define ECLIPSE_BREATH_FADE        204
#define ECLIPSE_DRAGON_TICKS       220
// While it bobs it also edges right, a quarter pixel a tick, until
// ECLIPSE_EDGE_RIGHT_END; glints sparkle about the orb from
// ECLIPSE_GLINTS_START, the sky's first flicker. The breath throws it back up
// and to the right, its motion damped until ECLIPSE_RECOIL_DAMPED_END, and
// after ECLIPSE_RECOIL_PEAK it sinks back down and to the left.
#define ECLIPSE_GLINTS_START       148
#define ECLIPSE_EDGE_RIGHT_END     159
#define ECLIPSE_RECOIL_PEAK        183
#define ECLIPSE_RECOIL_DAMPED_END  205
// The canvas fills that flicker the sky while the dragon gathers its breath and
// breathes, rows of EclipseFillTicks and EclipseFillLevels.
#define ECLIPSE_FILLS              17

// The glowing orb the dragon gathers: its radius in variant, drawn as shaded
// circles into the effect's pictures. It swells to ECLIPSE_ORB_GATHERED as the
// jaws open and to ECLIPSE_ORB_BREATH as the dragon breathes.
#define ECLIPSE_ORB                (state->particles[16])
#define ECLIPSE_ORB_GATHERED       32
#define ECLIPSE_ORB_BREATH         64
// The head of the blast, as it falls from the top right, and the ticks it
// whites out the field.
#define ECLIPSE_BLAST              (state->particles[63])
#define ECLIPSE_BLAST_TICKS        48

// Rays of light that spin out from a point, each a tapered beam that widens and
// narrows over LIGHT_RAY_TICKS: Eclipse and the form change each set up
// LIGHT_RAYS, and Eclipse draws only the first ECLIPSE_LIGHT_RAYS.
#define LIGHT_RAYS                 16
#define LIGHT_RAY_TICKS            48
#define ECLIPSE_LIGHT_RAYS         8
// The tick Eclipse's rays start, each 8 ticks after the last.
#define ECLIPSE_RAYS_START         48

// The swirl's scale, which shrinks from 4 this much a tick while the dragon
// gathers its breath.
#define ECLIPSE_SWIRL_SHRINK       (toFIXED(375) / 4096)
// The brightest a band of light is shaded: a quarter of the way to
// MODEL_SHADE_INVISIBLE.
#define BAND_SHADE_BRIGHTEST       (MODEL_SHADE_INVISIBLE / 4)

// The square ramp drawn as the blast begins, brightening from left to right.
#define ECLIPSE_RAMP_SIZE          120
// The landing's buffers in the map cell buffer: the dome's vertices and its
// grid mesh, and the band's vertices and mesh; its motes are ECLIPSE_MOTE_COUNT
// of EXTRA_PARTICLES.
#define ECLIPSE_DOME_VERTICES      (RamMapMetatileBuffer + 2048)
#define ECLIPSE_DOME_MESH          (RamMapMetatileBuffer + 4096)
#define ECLIPSE_BAND_VERTICES      (RamMapMetatileBuffer + 8192)
#define ECLIPSE_BAND_MESH          (RamMapMetatileBuffer + 10240)
#define ECLIPSE_MOTE_COUNT         512
// The landing's ticks, and the motes it throws up each tick.
#define ECLIPSE_LANDING_TICKS      26
#define ECLIPSE_MOTES_A_TICK       16
// The dome the blast lands as: its rings of vertices run from its top, its
// height up, to its rim, its radius out.
#define ECLIPSE_DOME_RINGS         8
#define ECLIPSE_DOME_RING_VERTICES 16
#define ECLIPSE_DOME_HEIGHT        96
#define ECLIPSE_DOME_RADIUS        48
// The band of the four rings that spread from the dome: two rings of
// ECLIPSE_BAND_SEGMENTS vertices (btMeshBuildCylinderBand).
#define ECLIPSE_BAND_SEGMENTS      32
// A ring's life, how long it takes to fade in and when it starts to fade out,
// and how far it leans.
#define ECLIPSE_RING_TICKS         64
#define ECLIPSE_RING_FADE_IN       16
#define ECLIPSE_RING_FADE_OUT      40
#define ECLIPSE_RING_TILT          10000
// The aerial view whitens as the blast lands and fades to this tint, its red
// and green darkened and its blue brightened.
#define ECLIPSE_LANDING_RED        (-10)
#define ECLIPSE_LANDING_GREEN      (-15)
#define ECLIPSE_LANDING_BLUE       4

// Eclipse: after a flash the golden dragon looms over the horizon while rays of
// light spin out from its head; it opens its jaws, gathers an orb of light and
// breathes it as a blast that whites out the field, and the blast lands on the
// land far below as a dome that spreads in rings before a last white flash.
//
// Abilities: Eclipse.
void btEffectRunEclipse(BATTLE_EFFECT_PARM *args)
{
    Sint32                   copyBytes;
    Uint8                   *canvas;
    BATTLE_EFFECT_STATE     *state;
    // LEFTOVER(frame): blit[1], the pair's idle second blitter, which the ROM's
    // * frame reserves and never touches; as one DRAW_RECTANGLE.
    DRAW_RECTANGLE           blit[2];
    Sint32                   frame;
    Sint32                   savedScroll;
    BATTLE_BACKGROUND_STATE *background;
    Uint8                   *sprites;
    BATTLE_STATE            *battle;
    Sint32                   i;
    Sint32                   j;
    Sint32                   k;
    Sint32                   bgX;
    FIXED                    baseX;
    FIXED                    baseY;
    Sint32                   velocityX;
    Sint32                   velocityY;
    FIXED                    orbX;
    FIXED                    orbY;
    Uint32                   jawsFrame;
    Sint32                   count;
    Sint32                   ring;
    Sint32                   shade;
    Sint32                   offset;
    Uint8                   *pictures;
    Sint32                   fade;
    Sint16                   list[UNIT_MAX];
    FIXED                    place[4]; // a sprite's x, height, y and ground
    SCALE                    dragonScale;
    MODEL_TEXTURE            texture;
    MODEL_TEXTURE            breathTexture;
    MODEL_TEXTURE            landingTexture;
    RENDER_MODEL            *model;
    PARTICLE                *p;
    SPR                     *object;

    canvas      = RamHeapSlots->battleCanvas;
    state       = RamHeapSlots->battleEffect;
    savedScroll = BgScrollWork[1].x;
    background  = RamHeapSlots->battleBg;
    sprites     = RamHeapSlots->battleSheet;
    battle      = RamHeapSlots->battleState;
    btEffectStartCanvasLayer(0);
    btEffectFillWhiteBand();
    state->transferMode = CANVAS_COPY;
    slSetEvent(btEffectTransferCanvas, EVENT_PASS_VBLANK);
    // The battle flashes away; then the sky and the dragon's sprites load.
    bgX = -80;
    for (frame = 0; frame != SUMMON_OPENING_TICKS; frame++)
    {
        if (frame == SUMMON_OPENING_LOAD_TICK)
        {
            Uint8 *tiles;

            list[0] = BATTLE_UNIT_LIST_END;
            btActorSpawnObjectsForListStub(list, 0);
            slVRAMCacheFreeEntry(battle->arrowTiles);
            fdActorShadowFreeTilesStub();
            ProjectionWork.centerY = SUMMON_PROJECTION_CENTER_Y;
            btBackgroundLoadStub(
                BATTLE_BACKGROUND_FIXED, RESOURCE_EARTH_HORIZON_BACKDROP, 0);
            state->scrollTimer    = 0;
            state->scrollInterval = 1;
            state->scrollStepX    = -1;
            state->scrollStepY    = 0;
            slSetEvent(btEffectAdvanceScrollOnInterval, EVENT_PASS_TICK);
            background->busy = 1;
            LOAD_OBJ_PALETTE(pictures,
                             RESOURCE_GOLDEN_DRAGON_TILES,
                             ECLIPSE_DRAGON_COLORS * 2,
                             slWordsCopy);
            pictures += ECLIPSE_DRAGON_COLORS * 2;
            slDecompressTaggedLZ(pictures, MapGridMetatileBuffer);
            tiles = MapGridMetatileBuffer;
            for (i = 0; i != ECLIPSE_BODY_PICTURES; i++)
            {
                object = btEffectSpriteCreateWithTiles(
                    32, 32, OBJ_SIZE_32X32 | OBJ_256_COLORS, 0);
                object->image.priority = 2;
                state->sprites[i]      = object;
                slWordsCopy(
                    (void *)OBJ_TILES(object), tiles, OBJ_32X32_8BPP_BYTES);
                tiles += OBJ_32X32_8BPP_BYTES;
            }
            // The head's first picture; the rest stay decoded for its open
            // jaws.
            LOAD_OBJ_PALETTE(pictures,
                             RESOURCE_GOLDEN_DRAGON_HEAD_TILES,
                             ECLIPSE_DRAGON_COLORS * 2,
                             slWordsCopy);
            pictures += ECLIPSE_DRAGON_COLORS * 2;
            slDecompressTaggedLZ(pictures, MapGridMetatileBuffer);
            object = btEffectSpriteCreateWithTiles(
                32, 32, OBJ_SIZE_32X32 | OBJ_256_COLORS, 0);
            state->sprites[ECLIPSE_BODY_PICTURES] = object;
            object->image.priority                = 2;
            slWordsCopy((void *)OBJ_TILES(object),
                        MapGridMetatileBuffer,
                        OBJ_32X32_8BPP_BYTES);
        }
        bgX      += 4;
        REG_BG2X  = bgX << 8;
        EFFECT_PRESENT_CANVAS(state);
    }
    slWordsFill(canvas, CANVAS_VIEW_BYTES, 0);
    slWordsFill((void *)BG_CHAR_BLOCK(1), CANVAS_VIEW_BYTES, 0);
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, sprites, 0, 0);
    EFFECT_SHOW_WIDE_CANVAS(BLEND_WEIGHT_MAX);
    REG_BG2X  = 0;
    baseX     = 0;
    baseY     = 0;
    velocityX = 0;
    velocityY = 0;
    EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_MAX);
    blit[0]   = RamHeapSlots->ramCode;
    copyBytes = SHEET_PALETTE_BYTES;
    slWordsCopy((void *)BG_PLTT,
                slResourceGetTableEntry(RESOURCE_BLUE_FLAME_SHEET),
                copyBytes);
    {
        const Uint8 *texturePixels = (const Uint8 *)FLASHES;

        // The dragon looms over the horizon while rays of light spin out from
        // its head, then breathes its blast; A or B cuts it short.
        for (frame = 0; frame != ECLIPSE_DRAGON_TICKS
                        && !(PerWork.repeat & (KEY_A | KEY_B));
             frame++)
        {
            if (frame == 0)
            {
                baseX               = -toFIXED(48);
                baseY               = toFIXED(212);
                velocityX           = toFIXED(4);
                velocityY           = -toFIXED(10);
                state->fadeFrame    = 1;
                state->fadeStep     = frame;
                ECLIPSE_ORB.variant = frame;
                btResourceLoadAndDecompress(
                    RESOURCE_SWIRL_TEXTURE, FLASHES, 0, 0);
            }
            if (frame == ECLIPSE_JAWS_OPEN)
            {
                // The head's other pictures, still decoded after its first.
                Uint8 *dest = RamMapMetatileBuffer + OBJ_32X32_8BPP_BYTES;
                for (i = 0; i != ECLIPSE_OPEN_JAW_PICTURES; i++)
                {
                    void *tiles = (void *)OBJ_TILES(
                        (SPR *)state->sprites[EclipseTileObjects[i]]);

                    copyBytes = OBJ_32X32_8BPP_BYTES;
                    slWordsCopyEntry(tiles, &dest[i * copyBytes], copyBytes);
                }
            }
            if (frame == ECLIPSE_RAYS_START)
            {
                slSoundPlayStub(SE_DJINNI_SET);
            }
            if (frame == ECLIPSE_JAWS_OPEN)
            {
                slSoundPlayStub(SE_SPIN);
            }
            if (frame == ECLIPSE_BREATH)
            {
                slSoundPlayStub(SE_CLATTER);
            }
            for (i = 0; i != ECLIPSE_FILLS; i++)
            {
                if (frame == EclipseFillTicks[i])
                {
                    slWordsFill(
                        canvas, CANVAS_VIEW_BYTES, EclipseFillLevels[i]);
                }
            }
            dragonScale  = EclipseDragonScale;
            place[3]     = 0;
            place[1]     = toFIXED(255);
            baseX       += velocityX;
            baseY       += velocityY;
            if (frame >= ECLIPSE_BREATH)
            {
                if (frame > ECLIPSE_RECOIL_PEAK)
                {
                    velocityX += -toFIXED(1) / 128;
                    velocityY += toFIXED(1) / 64;
                }
                if (frame <= ECLIPSE_RECOIL_DAMPED_END)
                {
                    velocityX = velocityX * 54 / DAMPING_SCALE;
                    velocityY = velocityY * 54 / DAMPING_SCALE;
                }
            }
            else
            {
                if (velocityY < 0)
                {
                    velocityY += toFIXED(1) / 4;
                }
                if (velocityX > 0)
                {
                    velocityX += -toFIXED(1) / 8;
                }
                if (frame >= ECLIPSE_BOB_START)
                {
                    baseY += slSin((frame - ECLIPSE_BOB_START) << 9) << 2 >> 4;
                    if (frame <= ECLIPSE_EDGE_RIGHT_END)
                    {
                        baseX += toFIXED(1) / 4;
                    }
                }
            }
            for (i = 0; i != ECLIPSE_DRAGON_SPRITES; i++)
            {
                if (i == ECLIPSE_SNOUT_SPRITE && frame >= ECLIPSE_JAWS_OPEN)
                {
                    place[0] = baseX + toFIXED(32);
                    place[2] = baseY + toFIXED(64);
                }
                else
                {
                    place[0] = baseX + toFIXED(EclipseObjectX[i]);
                    place[2] = baseY + toFIXED(EclipseObjectZ[i]);
                }
                if (place[2] <= toFIXED(200) - 1)
                {
                    fdRenderApplyProjectedPlacementStub(
                        state->sprites[i], place, (Sint32 *)&dragonScale, 0);
                }
            }
            if (frame == ECLIPSE_JAWS_OPEN)
            {
                state->fadeFrame = BACKGROUND_DARKEN_TICKS;
                state->fadeStep  = 0;
            }
            // The orb's place, which shifts left and down as it swells.
            orbX = baseX / 2 - ECLIPSE_ORB.variant * (toFIXED(1) / 8)
                 + toFIXED(28);
            orbY = baseY + ECLIPSE_ORB.variant * (toFIXED(1) / 4) + toFIXED(56);
            jawsFrame = frame - ECLIPSE_JAWS_OPEN;
            if (jawsFrame <= ECLIPSE_DRAGON_TICKS - ECLIPSE_JAWS_OPEN)
            {
                if (frame == ECLIPSE_JAWS_OPEN)
                {
                    ECLIPSE_ORB.variant = 4;
                    ECLIPSE_ORB.x       = 0;
                    ECLIPSE_ORB.z       = 0;
                    btEffectDrawShadedDiscQuarter(
                        state->sheet, ECLIPSE_ORB.variant * 2, toFIXED(1));
                }
                if (frame >= ECLIPSE_BREATH)
                {
                    if (frame == ECLIPSE_BREATH)
                    {
                        ECLIPSE_ORB.variant = ECLIPSE_ORB_BREATH;
                        btEffectDrawShadedDiscQuarter(
                            state->sheet, ECLIPSE_ORB_BREATH * 2, toFIXED(1));
                        velocityX = toFIXED(3);
                        velocityY = -toFIXED(3);
                    }
                    if (frame >= ECLIPSE_BREATH_FADE && ECLIPSE_ORB.variant > 1)
                    {
                        ECLIPSE_ORB.variant -= 4;
                        if (ECLIPSE_ORB.variant <= 1)
                        {
                            ECLIPSE_ORB.variant = 2;
                        }
                        btEffectDrawShadedDiscQuarter(
                            state->sheet, ECLIPSE_ORB.variant * 2, toFIXED(1));
                    }
                }
                else if (frame >= ECLIPSE_JAWS_OPEN)
                {
                    velocityX += -toFIXED(1) / 32;
                    velocityY += toFIXED(1) / 32;
                    if (++ECLIPSE_ORB.variant <= ECLIPSE_ORB_GATHERED)
                    {
                        btEffectDrawShadedDiscQuarter(
                            state->sheet, ECLIPSE_ORB.variant * 2, toFIXED(1));
                    }
                    else
                    {
                        ECLIPSE_ORB.variant = ECLIPSE_ORB_GATHERED;
                    }
                }
                {
                    Sint32 size = ECLIPSE_ORB.variant;

                    btCanvasBlitMirroredQuarters(state->sheet,
                                                 FIXEDtoINT(orbX),
                                                 FIXEDtoINT(orbY),
                                                 size * 2);
                }
            }
            if (frame >= ECLIPSE_RAYS_START)
            {
                RENDER_MODEL *model;
                void         *verts;
                Sint32        modelShade;

                // Each ray has an angle (x), a spin (y) and an age (variant).
                if (frame == ECLIPSE_RAYS_START)
                {
                    for (i = 0; i != LIGHT_RAYS; i++)
                    {
                        state->particles[i].x = slRandom() & TRIG_ANGLE_MASK;
                        state->particles[i].y = (slRandom() & 255) + 128;
                        if (slRandom() & 1)
                        {
                            state->particles[i].y = -state->particles[i].y;
                        }
                        state->particles[i].variant = i * -8;
                    }
                    btResourceLoadAndDecompress(RESOURCE_TORNADO_SHEET,
                                                state->sheet
                                                    + ECLIPSE_TORNADO_PICTURES,
                                                1,
                                                0);
                    btResourceLoadAndDecompress(RESOURCE_GLOW_BAND_TEXTURE_A,
                                                state->sheet
                                                    + ECLIPSE_GLOW_BAND_A,
                                                0,
                                                0);
                }
                verts             = slHeapAllocateEWRAM(32);
                model             = btRenderAllocateModelList(1);
                modelShade        = 0;
                model->shade      = modelShade;
                texture.logWidth  = 5;
                texture.logHeight = 2;
                texture.pixels    = state->sheet + ECLIPSE_GLOW_BAND_A;
                model->kind       = MODEL_SHADED_MAX;
                model->mesh       = BattleEffectSmallSquareMesh;
                model->texture    = &texture;
                model->vertices   = verts;
                for (i = 0; i != ECLIPSE_LIGHT_RAYS; i++)
                {
                    state->particles[i].variant++;
                    state->particles[i].x += state->particles[i].y;
                    if (state->particles[i].variant >= 0
                        && state->particles[i].variant < LIGHT_RAY_TICKS)
                    {
                        slInitMatrix();
                        slTranslate(
                            orbX + INTtoFIXED((i & 3) * 2 + 2) - toFIXED(64),
                            orbY - INTtoFIXED((i & 3) + 2) - toFIXED(64),
                            0);
                        slScale(toFIXED(1) / 2, toFIXED(1), toFIXED(1));
                        slRotZ(state->particles[i].x);
                        slScale(slSin(state->particles[i].variant
                                      * (TRIG_TURN / 2 / LIGHT_RAY_TICKS))
                                    + toFIXED(1) / 4,
                                toFIXED(2),
                                toFIXED(1));
                        btRenderTransformVertices(
                            BattleEffectTaperedBeamCorners, verts, 4);
                        btRenderDrawModelList(model);
                    }
                }
                // As the jaws open a swirl turns in on the orb, shrinking and
                // brightening.
                if (frame >= ECLIPSE_JAWS_OPEN && frame < ECLIPSE_BREATH)
                {
                    Sint32 s   = toFIXED(4) - jawsFrame * ECLIPSE_SWIRL_SHRINK;

                    modelShade = jawsFrame * 4 + MODEL_SHADE_INVISIBLE;
                    if (modelShade > BAND_SHADE_BRIGHTEST)
                    {
                        modelShade = BAND_SHADE_BRIGHTEST;
                    }
                    texture.logWidth  = 6;
                    model->shade      = modelShade;
                    texture.logHeight = 6;
                    model->kind       = MODEL_SHADED_ADDITIVE;
                    texture.pixels    = texturePixels;
                    model->texture    = &texture;
                    model->mesh       = BattleEffectSquareMesh;
                    model->vertices   = verts;
                    slInitMatrix();
                    slTranslate(orbX - toFIXED(62), orbY - toFIXED(66), 0);
                    slScale(s >> 1, s, s);
                    slRotX(DEGtoANG(45));
                    slRotZ(TRIG_TURN * 5 / 32);
                    slRotY(-frame * (TRIG_TURN / 64));
                    btRenderTransformVertices(
                        BattleEffectGroundSquareCorners, verts, 4);
                    btRenderDrawModelList(model);
                }
                // The breath: a beam from the orb, narrowing to nothing at the
                // end.
                if (frame >= ECLIPSE_BREATH && frame <= ECLIPSE_DRAGON_TICKS)
                {
                    slInitMatrix();
                    slTranslate(orbX - toFIXED(62), orbY - toFIXED(66), 0);
                    slScale(toFIXED(1) / 2, toFIXED(1), toFIXED(1));
                    slRotZ(TRIG_TURN * 5 / 32);
                    if (frame >= ECLIPSE_BREATH_FADE)
                    {
                        Sint32 fadeFrame = frame - ECLIPSE_BREATH_FADE;

                        // Half a unit narrower a tick.
                        slScale(toFIXED(8) - fadeFrame * (toFIXED(1) / 2),
                                toFIXED(2),
                                toFIXED(1));
                    }
                    else
                    {
                        slScale(toFIXED(8), toFIXED(2), toFIXED(1));
                    }
                    btRenderTransformVertices(
                        BattleEffectBeamCorners, verts, 4);
                    btRenderDrawModelList(model);
                }
                slHeapRelease(model);
                slHeapRelease(verts);
            }
            // Glints sparkle about the orb, and then along the breath.
            if (frame >= ECLIPSE_GLINTS_START && frame < ECLIPSE_DRAGON_TICKS)
            {
                for (j = 0; j != 4; j++)
                {
                    Sint32 t = (frame + j) & 3;
                    Sint32 x = 0;
                    Sint32 y = 0;

                    if (frame < ECLIPSE_BREATH)
                    {
                        Sint32 size = ECLIPSE_ORB.variant * 2;

                        x = slRandom() % size + (FIXEDtoINT(orbX)) - (size >> 1)
                          - (BattleEffectGlintPictureWidths[t] >> 1);
                        y = slRandom() % size + (FIXEDtoINT(orbY)) - (size >> 1)
                          - (BattleEffectGlintPictureHeights[t] >> 1);
                    }
                    else
                    {
                        Uint32 along  = slRandom() & 63;
                        Sint32 radius = ECLIPSE_ORB.variant;

                        x             = (FIXEDtoINT(orbX)) - (along >> 1)
                          - (BattleEffectGlintPictureWidths[t] >> 1)
                          + slRandom() % radius - radius / 2 - 8;
                        y = along + (FIXEDtoINT(orbY))
                          - (BattleEffectGlintPictureHeights[t] >> 1);
                    }
                    EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                                        EclipseGlintFlips[slRandom() & 3]
                                            | EFFECT_CLIP_BOUNDS,
                                        BLITTER_MAX);
                    (RamHeapSlots->ramCodePaired)(
                        canvas,
                        state->sheet + ECLIPSE_TORNADO_PICTURES
                            + BattleEffectGlintPictures[t],
                        x,
                        y,
                        BattleEffectGlintPictureWidths[t],
                        BattleEffectGlintPictureHeights[t]);
                    slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
                }
            }
            slHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
            EFFECT_PRESENT_CANVAS(state);
        }
    }
    slCloseEvent(btEffectAdvanceScrollOnInterval);
    BgScrollWork[1].x = savedScroll;
    background->busy  = 0;
    for (i = 0; i != ECLIPSE_DRAGON_SPRITES; i++)
    {
        fdSpriteDestroyStub(state->sprites[i]);
    }
    fdActorShadowLoadTilesStub();
    battle->arrowTiles = slVRAMCacheAllocateEntry(ADVANCE_ARROW_PICTURE_BYTES);
    btEffectShowLivingTargets(state->args);
    for (i = 0; i != args->targetCount; i++)
    {
        btEffectTintBattler(
            args->targets[i], SPRITE_COLOR_GRB, TINT_KEEP, TINT_KEEP, 0);
        btEffectTintBattler(
            args->targets[i], SPRITE_COLOR_NORMAL, TINT_KEEP, TINT_KEEP, 0);
    }
    slPaletteLoadBasicSpriteColors();
    REG_DISPCNT       = DISPCNT_MODE_1;
    BgScrollWork[1].y = BATTLE_BACKGROUND_SCROLL_Y;
    btBackgroundLoadStub(
        BATTLE_BACKGROUND_FIXED, battle->bg, BACKGROUND_DARKENED_LEVEL);
    IWRAM_FILL_WORDS(canvas, CANVAS_BYTES, 0);
    IWRAM_FILL_WORDS((void *)BG_CHAR_BLOCK(1), CANVAS_BYTES, 0);
    slSynch(1);
    REG_BLDALPHA = EFFECT_BLEND_ADD;
    REG_BLDCNT   = BLDCNT_TGT1_BG1 | BLDCNT_TGT1_BG2 | BLDCNT_EFFECT_BLEND
               | BLDCNT_TGT2_ALL;
    REG_DISPCNT            = EFFECT_DISPCNT;
    ProjectionWork.centerY = BATTLE_PROJECTION_CENTER_Y;
    EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_DARKEN, CANVAS_FILL_WORD(2));
    slWordsFill(canvas, CANVAS_BYTES, CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
    REG_BG2CNT = BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS | BGCNT_SCREEN_BASE(7);
    args->targets[args->targetCount] = BATTLE_UNIT_LIST_END;
    btActorSpawnObjectsForListStub(args->targets, 0);
    btResourceLoadAndDecompress(
        RESOURCE_GLOW_BAND_TEXTURE_B, state->sheet + ECLIPSE_GLOW_BAND_B, 0, 0);
    REG_BLDALPHA = EFFECT_BLEND_ADD;
    for (i = 0; i != ECLIPSE_RAMP_SIZE; i++)
    {
        Sint32 level = i / 2;

        if (level > CANVAS_LEVEL_BRIGHTEST)
        {
            level = CANVAS_LEVEL_BRIGHTEST;
        }
        for (j = 0; j != ECLIPSE_RAMP_SIZE; j++)
        {
            state->sheet[j * ECLIPSE_RAMP_SIZE + i] = level;
        }
    }
    // The blast whites out the battlefield: its beam sweeps down from tick 16,
    // it strikes at tick 18 with a crash, a white flash and 90 ticks of
    // shaking, and from tick 40 the canvas brightens.
    fade = 0;
    for (frame = 0; frame != ECLIPSE_BLAST_TICKS; frame++)
    {
        if (frame > 39)
        {
            EFFECT_SET_TRANSFER(
                state, CANVAS_COPY_AND_BRIGHTEN, CANVAS_FILL_WORD(4));
        }
        if (frame == 16)
        {
            slSoundPlayStub(SE_SPIN);
        }
        if (frame == 18)
        {
            state->shakeFrame = 90;
            slSoundPlayStub(SE_CRASH);
            slWordsFill(
                canvas, CANVAS_BYTES, CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
            for (i = 0; i != args->targetCount; i++)
            {
                btEffectTintBattler(
                    args->targets[i], SPRITE_COLOR_WHITE, POSE_DAMAGE, i, 4);
            }
        }
        // DEAD: the blast ends before tick 110, so this test is always true;
        // the ROM keeps its compare.
        if (frame <= 109)
        {
            RENDER_MODEL *model     = 0;
            void         *verts     = 0;

            verts                   = slHeapAllocateEWRAM(32);
            model                   = btRenderAllocateModelList(1);
            breathTexture.logWidth  = 5;
            breathTexture.logHeight = 2;
            breathTexture.pixels    = state->sheet + ECLIPSE_GLOW_BAND_B;
            model->mesh             = BattleEffectSmallSquareMesh;
            model->shade            = fade;
            model->texture          = &breathTexture;
            model->vertices         = verts;
            model->kind             = MODEL_SHADED_MAX;
            // The blast's beam, its head sweeping down from the top right over
            // four ticks.
            if (frame > 15)
            {
                PARTICLE *q = &ECLIPSE_BLAST;

                if (frame == 16)
                {
                    q->x = toFIXED(128);
                    q->y = -toFIXED(40);
                }
                if (frame <= 19)
                {
                    q->x += -toFIXED(32);
                    q->y += toFIXED(64);
                }
                if (frame <= 27)
                {
                    pictures = state->sheet + ECLIPSE_BLAST_GLOW;
                    btEffectDrawShadedDiscQuarter(pictures, 96, toFIXED(1));
                    btCanvasBlitMirroredQuarters(
                        pictures, FIXEDtoINT(q->x), FIXEDtoINT(q->y), 96);
                }
                slInitMatrix();
                slTranslate(q->x - toFIXED(63), q->y - toFIXED(64), 0);
                slScale(toFIXED(1) / 2, toFIXED(1), toFIXED(1) / 2);
                slRotZ(TRIG_TURN * 19 / 32);
                slScale(
                    toFIXED(3525) / 256, toFIXED(2673) / 1024, toFIXED(1) / 2);
                btRenderTransformVertices(BattleEffectBeamCorners, verts, 4);
                btRenderDrawModelList(model);
            }
            slHeapRelease(model);
            slHeapRelease(verts);
        }
        {
            Sint32 shake = 8;

            // DEAD: the blast ends before tick 110, so the shake stays at 8;
            // the ROM keeps the three compares.
            if (frame > 130)
            {
                shake = 2;
            }
            else if (frame > 120)
            {
                shake = 4;
            }
            else if (frame > 110)
            {
                shake = 6;
            }
            btCameraShake(shake, shake);
        }
        EFFECT_END_TICK(state);
    }
    // The blast lands on the land far below and spreads in rings of light.
    count            = -1;
    background->busy = 1;
    btBackgroundLoadStub(
        BATTLE_BACKGROUND_FIXED, RESOURCE_AERIAL_VIEW_BACKDROP, 0);
    btPaletteBrightenSavedBattleBg(RGB_LEVEL_MAX, RGB_LEVEL_MAX, RGB_LEVEL_MAX);
    BgScrollWork[1].x      = 0;
    ProjectionWork.centerY = SUMMON_PROJECTION_CENTER_Y;
    slSynch(1);
    btResourceLoadAndDecompress(RESOURCE_DUST_BLOB_SHEET, state->sheet, 1, 0);
    btResourceLoadAndDecompress(
        RESOURCE_FLAME_BAND_TEXTURE, state->sheet + ECLIPSE_FLAME_BAND, 0, 0);
    btResourceLoadAndDecompress(
        RESOURCE_GLOW_BAND_TEXTURE_B, state->sheet + ECLIPSE_GLOW_BAND_B, 0, 0);
    // Every mote starts free.
    {
        Uint8 *life = PARTICLE_VARIANTS(EXTRA_PARTICLES);

        for (i = 0; i != ECLIPSE_MOTE_COUNT; i++, life += sizeof(PARTICLE))
            btWriteParticleVariant(life, -1);
    }
    EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
    BgScrollWork[1].y = BATTLE_BACKGROUND_SCROLL_Y;
    {
        const void *mesh     = ECLIPSE_DOME_MESH;
        void       *vertices = MapGridMetatileBuffer;
        const void *bandMesh = ECLIPSE_BAND_MESH;

        for (frame = 0; frame != ECLIPSE_LANDING_TICKS; frame++)
        {
            // A or B ends the landing eight ticks later, the view whitening.
            if ((PerWork.repeat & (KEY_A | KEY_B)) && count == -1)
            {
                count = 8;
            }
            if (frame <= 6 && count == -1)
            {
                Sint32 green = RGB_LEVEL_MAX - frame * 8;
                Sint32 red   = green;
                Sint32 blue  = green;

                if (blue < ECLIPSE_LANDING_RED)
                {
                    red = ECLIPSE_LANDING_RED;
                }
                if (blue < ECLIPSE_LANDING_GREEN)
                {
                    green = ECLIPSE_LANDING_GREEN;
                }
                if (blue < ECLIPSE_LANDING_BLUE)
                {
                    blue = ECLIPSE_LANDING_BLUE;
                }
                btPaletteBrightenSavedBattleBg(red, green, blue);
            }
            if (frame > 17 || count > 0)
            {
                btPaletteBrightenBattleBg(4, 4, 4);
                if (--count == 0)
                {
                    break;
                }
            }
            // Motes spring up about where the blast landed, farther out each
            // tick.
            for (i = 0; i != ECLIPSE_MOTES_A_TICK; i++)
            {
                PARTICLE *q = EXTRA_PARTICLES
                            + ((frame * ECLIPSE_MOTES_A_TICK + i)
                               & (ECLIPSE_MOTE_COUNT - 1));
                Sint32 angle  = 0;
                Sint32 radius = 0;

                angle         = slRandom();
                radius        = (slRandom() & 15) + frame * 2;
                q->x          = slSin(angle) * radius + toFIXED(60);
                q->y          = slCos(angle) * radius + toFIXED(60);
                q->velocityX  = 0;
                q->velocityY  = 0;
                q->variant    = (slRandom() & 15) + 16;
            }
            for (i = 0; i != ECLIPSE_MOTE_COUNT; i++)
            {
                p = EXTRA_PARTICLES + i;
                if (p->variant >= 0)
                {
                    Sint32 size = (p->variant >> 3) + 1;

                    blit[0](canvas,
                            sprites + BattleEffectMotePictures[size - 1],
                            (FIXEDtoINT(p->x)) - size / 2,
                            (FIXEDtoINT(p->y)) - size,
                            size,
                            size * 2);
                    btParticleAdvanceWithGravity2D(p, 60, -toFIXED(1) / 4);
                    p->variant--;
                }
            }
            model = btRenderAllocateModelList(1);
            shade = 0;
            // The blast's last beam, which narrows from tick 16. DEAD: the
            // landing ends before tick 32, so this test is always true; the ROM
            // keeps its compare.
            if (frame <= 31)
            {
                Sint32 s = toFIXED(1);

                if (frame > 15)
                {
                    s += toFIXED(1) - frame * (toFIXED(1) / 16);
                }
                landingTexture.logWidth  = 5;
                landingTexture.logHeight = 2;
                landingTexture.pixels    = state->sheet + ECLIPSE_GLOW_BAND_B;
                model->mesh              = BattleEffectSmallSquareMesh;
                model->shade             = shade;
                model->vertices          = (Sint16 *)MapGridMetatileBuffer;
                model->kind              = MODEL_SHADED_MAX;
                model->texture           = &landingTexture;
                slInitMatrix();
                slTranslate(-toFIXED(2), toFIXED(16), 0);
                slScale(toFIXED(1) / 2, toFIXED(1), toFIXED(1) / 2);
                slRotZ(TRIG_TURN * 19 / 32);
                slScale(s, toFIXED(2), toFIXED(1) / 2);
                btRenderTransformVertices(
                    BattleEffectBeamCorners, MapGridMetatileBuffer, 4);
                btRenderDrawModelList(model);
            }
            // The dome's rings of vertices, from its top to its rim, and the
            // rings' band.
            if (frame == 0)
            {
                slSoundPlayStub(SE_BANE_ESCAPE);
                btMeshBuildGrid(ECLIPSE_DOME_MESH,
                                ECLIPSE_DOME_RING_VERTICES,
                                ECLIPSE_DOME_RINGS,
                                8,
                                8);
                {
                    Sint32 ringAngle = 0;
                    for (ring = 0, offset = 0; ring != ECLIPSE_DOME_RINGS;
                         ringAngle += DEGtoANG(12),
                        offset +=
                         ECLIPSE_DOME_RING_VERTICES * sizeof(MODEL_VERTEX),
                        ring++)
                    {
                        Sint32 y =
                            FIXEDtoINT(-slCos(ringAngle) * ECLIPSE_DOME_HEIGHT);
                        Sint32 rr =
                            FIXEDtoINT(slSin(ringAngle) * ECLIPSE_DOME_RADIUS);
                        MODEL_VERTEX *v = (MODEL_VERTEX *)ECLIPSE_DOME_VERTICES;

                        k               = 0;
                        v               = (MODEL_VERTEX *)((Uint8 *)v + offset);
                        for (; k != ECLIPSE_DOME_RING_VERTICES; k++)
                        {
                            SET_POSITION(
                                v,
                                FIXEDtoINT(
                                    slSin(k
                                          * (TRIG_TURN
                                             / ECLIPSE_DOME_RING_VERTICES))
                                    * rr),
                                y,
                                FIXEDtoINT(
                                    slCos(k
                                          * (TRIG_TURN
                                             / ECLIPSE_DOME_RING_VERTICES))
                                    * rr));
                            v++;
                        }
                    }
                }
                btMeshBuildCylinderBand((MESH_VERTEX *)ECLIPSE_BAND_VERTICES,
                                        (MESH_TRIANGLE *)ECLIPSE_BAND_MESH,
                                        ECLIPSE_BAND_SEGMENTS);
            }
            landingTexture.logWidth  = 5;
            landingTexture.logHeight = 5;
            landingTexture.pixels    = state->sheet;
            model->kind              = MODEL_SHADED_MAX;
            model->mesh              = mesh;
            model->vertices          = vertices;
            model->texture           = &landingTexture;
            model->shade             = shade;
            model->flags             = MODEL_ONE_SIDED | MODEL_CLOCKWISE;
            // The dome swells from half its size, turning.
            {
                Sint32 s = (frame << 9) + toFIXED(1) / 2;

                if (s > toFIXED(1))
                {
                    s = toFIXED(1);
                }
                slInitMatrix();
                slTranslate(-toFIXED(2), toFIXED(12), 0);
                slRotX(DEGtoANG(45));
                slRotY(-frame * (TRIG_TURN / 64));
                slMatrixScaleUniform(s);
                btRenderTransformVertices(ECLIPSE_DOME_VERTICES,
                                          vertices,
                                          ECLIPSE_DOME_RINGS
                                              * ECLIPSE_DOME_RING_VERTICES);
                btRenderDrawModelList(model);
            }
            landingTexture.logHeight = 5;
            landingTexture.logWidth  = 7;
            landingTexture.pixels    = state->sheet + ECLIPSE_FLAME_BAND;
            model->texture           = &landingTexture;
            model->kind              = MODEL_SHADED_ADDITIVE;
            model->mesh              = bandMesh;
            model->flags             = shade;
            model->vertices          = vertices;
            model->scrollU           = shade;
            model->scrollV           = shade;
            // Four rings of flame spread from the dome one after another,
            // fading in and out.
            for (i = 0; i != 4; i++)
            {
                Sint32 age = frame + 24 - i * 6;

                if (age >= 0 && age < ECLIPSE_RING_TICKS)
                {
                    Sint32 s = EclipseRingGrowth[i] * age * (toFIXED(1) / 64)
                             + toFIXED(0.25);

                    shade = 0;
                    if (age < ECLIPSE_RING_FADE_IN)
                    {
                        shade = age * 4 + MODEL_SHADE_INVISIBLE;
                    }
                    if (age > ECLIPSE_RING_FADE_OUT)
                    {
                        shade = (ECLIPSE_RING_FADE_OUT - age) * 4;
                    }
                    model->shade = shade;
                    slInitMatrix();
                    slTranslate(-toFIXED(2), toFIXED(32), 0);
                    slScale(s / 4, s / 4, s / 4);
                    slRotX(ECLIPSE_RING_TILT);
                    slRotY((frame + i * 8) * (TRIG_TURN / 64));
                    slScale(toFIXED(1), toFIXED(6), toFIXED(1));
                    slTranslate(0, toFIXED(EclipseRingHeights[i]), 0);
                    btRenderTransformVertices(ECLIPSE_BAND_VERTICES,
                                              vertices,
                                              ECLIPSE_BAND_SEGMENTS * 2);
                    btRenderDrawModelList(model);
                }
            }
            slHeapRelease(model);
            EFFECT_PRESENT_CANVAS(state);
        }
    }
    // A last white flash over the battle, as the damage shows.
    slWordsFill((void *)BG_CHAR_BLOCK(1),
                CANVAS_VIEW_BYTES,
                CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
    BgScrollWork[1].x      = savedScroll;
    background->busy       = 0;
    ProjectionWork.centerY = BATTLE_PROJECTION_CENTER_Y;
    btBackgroundLoadStub(
        BATTLE_BACKGROUND_FIXED, battle->bg, BACKGROUND_DARKENED_LEVEL);
    slSynch(1);
    EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_DARKEN, CANVAS_FILL_WORD(2));
    btGraphicsLoadGreyRamp();
    slWordsFill(
        canvas, CANVAS_VIEW_BYTES, CANVAS_FILL_WORD(CANVAS_LEVEL_BRIGHTEST));
    EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);
    for (frame = 0; frame != 32; frame++)
    {
        EFFECT_PRESENT_CANVAS(state);
    }
    EFFECT_FINISH_CANVAS_ONE_BLITTER();
}
