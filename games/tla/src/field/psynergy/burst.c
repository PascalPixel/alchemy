// Burst: its glow and sparks, and its explosions on the target.

#include "../field_psynergy_internal.h"
#include "macros.h"
#include "battle/battle.h"
#include "field/canvas_sprite.h"
#include "field/field_engine_script.h"
#include "field/script.h"

// The sparks that fly into Burst's glow, and its explosions round the target.
#define BURST_SPARK_COUNT             32
#define BURST_EXPLOSION_COUNT         32
// The tiles of one of an explosion's eight pictures, which follow each other
// from BURST_STATE.burstTile.
#define BURST_EXPLOSION_PICTURE_TILES 4
// The OBJ palette the explosions are drawn in.
#define BURST_EXPLOSION_PALETTE       15
// How much of a screen shake is kept each tick.
#define BURST_SHAKE_DECAY             (toFIXED(9) / 10)
// The explosions the last and largest blast starts, on its first tick and again
// on its fifth.
#define BURST_FINAL_EXPLOSIONS        10
// The sparks drawn when Burst is cast at nothing.
#define BURST_SPARKS_AT_NOTHING       12

// Burst's state (heap slot HEAP_SLOT_BATTLE_EFFECT): the explosion's eight
// pictures unpacked into tiles before they are loaded, the glow disc that
// swells in front of the caster on the canvas sprite, the 32 sparks that fly
// into it, the 32 explosions round the target, and the stage of the cast.
typedef struct BURST_STATE
{
    Uint8 tiles[8 * BURST_EXPLOSION_PICTURE_TILES * TILE_SIZE_4BPP];
    FIELD_PSYNERGY_PARTICLE sparks[BURST_SPARK_COUNT];
    EFFECT_SPR              sparkSprites[BURST_SPARK_COUNT];
    EFFECT_SPR              burstSprites[BURST_EXPLOSION_COUNT];
    FIELD_PSYNERGY_PARTICLE bursts[BURST_EXPLOSION_COUNT];
    Sint16                  phase;       // cast stage; FIELD_PSYNERGY_FINISHED
                                         // once it ends
    Sint16                  timer;       // ticks into the stage
    Sint16                  shake;       // passed to the target's script each
                                         // tick (BURST_STAGE)
    Uint16                  burstTile;   // the explosion's first tile
    Sint16                  nextBurst;   // the explosion slot used next
    Sint16                  newBursts;   // explosions to start this tick
    Sint8                   paletteMode; // an BURST_PALETTE_MODE
} BURST_STATE;

// BURST_STATE.paletteMode: what fdPsynergyUpdateBurst does to the palettes.
typedef enum BURST_PALETTE_MODE
{
    BURST_PALETTE_KEPT,      // nothing
    BURST_PALETTE_SHINE,     // cycles the glow's greens each tick
    BURST_PALETTE_EXPLOSIONS // loads the explosions' palette, once
} BURST_PALETTE_MODE;

// BURST_STATE.phase: the stages of the cast, each lasting the ticks its case
// counts.
typedef enum BURST_PHASE
{
    BURST_PHASE_START,        // SE_SPIN
    BURST_PHASE_SWELL,        // the glow grows
    BURST_PHASE_GATHER,       // the sparks fly into it
    BURST_PHASE_FIRST_BLASTS, // explosions start, the screen darkens
    BURST_PHASE_BLASTS,       // an explosion every 8 ticks
    BURST_PHASE_HUSH,         // a pause
    BURST_PHASE_GREAT_BLAST   // ten explosions, ten more 4 ticks on
} BURST_PHASE;

// The palette of Burst's explosions, loaded into BURST_EXPLOSION_PALETTE.
extern const Uint16 BurstExplosionPalette[];

// Moves the state on to its next phase, its timer restarted.
#define BURST_NEXT_PHASE(state) ((state)->phase++, (state)->timer = -1)

// Burst each tick: shines the glow, draws the sparks and the explosions, and
// moves the cast on through its stages, shaking the screen at each blast.
void fdPsynergyUpdateBurst(void)
{
    BURST_STATE             *state  = (BURST_STATE *)RamHeapSlots->battleEffect;
    FIELD_EFFECT_STATE      *scene  = RamHeapSlots->fieldEffectState;
    CANVAS_SPR_STATE        *canvas = RamHeapSlots->canvasSprite;
    FIELD_PSYNERGY_PARTICLE *particle;
    EFFECT_SPR              *sprite;
    volatile Uint16         *palette;
    Sint32                   pos[3];
    Sint32                   i;

    state->shake = BURST_STAGE_QUIET;
    if (state->paletteMode == BURST_PALETTE_SHINE)
    {
        palette = (volatile Uint16 *)&OBJ_PLTT_COLOR(CANVAS_PALETTE, 0);
        // The glow's 32 colours: red and blue full, green on a sine wave a 32nd
        // of a turn on from colour to colour, which moves on a colour every two
        // ticks.
        for (i = 0; i < PALETTE_COLORS * 2; i++)
        {
            Sint32 red   = RGB_LEVEL_MAX;
            Sint32 blue  = RGB(0, 0, RGB_LEVEL_MAX);
            Uint32 angle = ((((Uint32)canvas->drawnFrame >> 1) + i) * TRIG_TURN
                            + TRIG_TURN * 9)
                         / 32;
            Sint32 green = RGB(0,
                               FIXEDtoINT(slSin(angle) * CANVAS_SHINE_SWING)
                                   + CANVAS_SHINE_MIDDLE,
                               0);

            IO_WRITE16(green | blue | red, palette++);
        }
    }
    else if (state->paletteMode == BURST_PALETTE_EXPLOSIONS)
    {
        slDMAXCopy(BurstExplosionPalette,
                   (void *)&OBJ_PLTT_COLOR(BURST_EXPLOSION_PALETTE, 0),
                   DMA_COPY_HALFWORDS(16),
                   REG_DMA3);
        state->paletteMode = BURST_PALETTE_KEPT;
    }
    pos[0] = scene->x;
    pos[1] = scene->y;
    pos[2] = scene->z;
    fdCameraWorldToScreen(pos);
    canvas->x = (Sint16)FIXEDtoINT(pos[0]);
    canvas->y = (Sint16)FIXEDtoINT(pos[2]);

    if (scene->aimAhead == 0)
    {
        particle = state->sparks;
        for (i = 0; i < BURST_SPARK_COUNT; i++)
        {
            if ((Uint32)particle->timer <= 29)
            {
                sprite    = &state->sparkSprites[i];
                sprite->x = particle->x + toFIXED(canvas->x);
                sprite->y = particle->y + toFIXED(canvas->y);
                fdEffectSpriteDraw(sprite);
                fdAdvanceWithGravity2D(&particle->x, 60, 0);
            }
            particle->timer++;
            particle++;
        }
        for (i = 0; i < state->newBursts; i++)
        {
            particle        = &state->bursts[state->nextBurst];
            particle->timer = 0;
            SET_POSITION(particle, scene->x, scene->y, scene->z);
            slVectorAddPolarOffset(
                slRandom() * 12 + toFIXED(4), slRandom(), &particle->x);
            // UB: nextBurst is incremented and assigned, unsequenced.
#if FIX_UNSEQUENCED_SIDE_EFFECT
            state->nextBurst = (state->nextBurst + 1) % BURST_EXPLOSION_COUNT;
#else
            state->nextBurst = ++state->nextBurst % BURST_EXPLOSION_COUNT;
#endif
        }
        state->newBursts = 0;
        i                = 0;
        particle         = state->bursts;
        for (; i < BURST_EXPLOSION_COUNT; i++, particle++)
        {
            if ((Uint32)particle->timer > 71)
                continue;
            sprite = &state->burstSprites[i];
            switch (particle->timer)
            {
                case 6:
                    sprite->oam.index =
                        state->burstTile + BURST_EXPLOSION_PICTURE_TILES;
                    break;
                case 12:
                    sprite->oam.index =
                        state->burstTile + BURST_EXPLOSION_PICTURE_TILES * 2;
                    break;
                case 22:
                    sprite->oam.index =
                        state->burstTile + BURST_EXPLOSION_PICTURE_TILES * 3;
                    break;
                case 32:
                    sprite->oam.index =
                        state->burstTile + BURST_EXPLOSION_PICTURE_TILES * 4;
                    break;
                case 42:
                    sprite->oam.index =
                        state->burstTile + BURST_EXPLOSION_PICTURE_TILES * 5;
                    break;
                case 52:
                    sprite->oam.index =
                        state->burstTile + BURST_EXPLOSION_PICTURE_TILES * 6;
                    break;
                case 62:
                    sprite->oam.index =
                        state->burstTile + BURST_EXPLOSION_PICTURE_TILES * 7;
                    break;
            }
            fdEffectSpriteDrawAtWorldPos(sprite, particle);
            particle->timer++;
        }
        switch (state->phase)
        {
            case BURST_PHASE_START:
                if (state->timer == 0)
                    slSoundPlayStub(SE_SPIN);
                if (state->timer == 10)
                    BURST_NEXT_PHASE(state);
                break;
            case BURST_PHASE_SWELL:
                canvas->scaleX += toFIXED(3) / 256;
                canvas->scaleY  = canvas->scaleX;
                if (canvas->scaleX >= toFIXED(1) / 2)
                {
                    state->phase++;
                    state->timer = 0;
                }
                break;
            case BURST_PHASE_GATHER:
                if (state->timer == 40)
                    BURST_NEXT_PHASE(state);
                break;
            case BURST_PHASE_FIRST_BLASTS:
                if (state->timer == 0)
                    state->paletteMode = BURST_PALETTE_EXPLOSIONS;
                if (state->timer == 0)
                    slSoundPlayStub(SE_CLATTER);
                if ((state->timer & 7) == 0)
                {
                    fdMapGridSetScreenShakeStub(
                        toFIXED(3), toFIXED(3), BURST_SHAKE_DECAY);
                    state->newBursts = 1;
                    state->shake     = BURST_STAGE_SMALL_BLAST;
                }
                canvas->command = CANVAS_UPLOAD_AND_DARKEN_FOUR_LEVELS;
                if (state->timer == 16)
                    BURST_NEXT_PHASE(state);
                break;
            case BURST_PHASE_BLASTS:
                if ((state->timer & 15) == 0)
                    slSoundPlayStub(SE_CLATTER);
                if ((state->timer & 7) == 0)
                {
                    fdMapGridSetScreenShakeStub(
                        toFIXED(3), toFIXED(3), BURST_SHAKE_DECAY);
                    state->newBursts = 1;
                    state->shake     = BURST_STAGE_SMALL_BLAST;
                }
                if (state->timer == 128)
                    BURST_NEXT_PHASE(state);
                break;
            case BURST_PHASE_HUSH:
                if (state->timer == 35)
                    BURST_NEXT_PHASE(state);
                break;
            case BURST_PHASE_GREAT_BLAST:
                if (state->timer == 0)
                    state->newBursts = BURST_FINAL_EXPLOSIONS;
                if (state->timer == 4)
                    state->newBursts = BURST_FINAL_EXPLOSIONS;
                if (state->timer == 0)
                {
                    fdMapGridSetScreenShakeStub(
                        toFIXED(12), toFIXED(12), BURST_SHAKE_DECAY);
                    slSoundPlayStub(SE_CRASH);
                    if (state->timer == 0)
                        state->shake = BURST_STAGE_GREAT_BLAST;
                }
                if (state->timer == 20)
                    state->shake = BURST_STAGE_DYING_DOWN;
                if (state->timer == 72)
                {
                    state->phase = FIELD_PSYNERGY_FINISHED;
                    state->timer = -1;
                }
                break;
        }
    }
    else
    {
        particle = state->sparks;
        for (i = 0; i < BURST_SPARKS_AT_NOTHING; i++)
        {
            if ((Uint32)particle->timer <= 29)
            {
                sprite    = &state->sparkSprites[i];
                sprite->x = particle->x + toFIXED(canvas->x);
                sprite->y = particle->y + toFIXED(canvas->y);
                fdEffectSpriteDraw(sprite);
                fdAdvanceWithGravity2D(&particle->x, 60, 0);
            }
            particle->timer++;
            particle++;
        }
        for (i = 0; i < state->newBursts; i++)
        {
            particle        = &state->bursts[state->nextBurst];
            particle->timer = 0;
            SET_POSITION(particle, scene->x, scene->y, scene->z);
            // UB: nextBurst is incremented and assigned, unsequenced.
#if FIX_UNSEQUENCED_SIDE_EFFECT
            state->nextBurst = (state->nextBurst + 1) % BURST_EXPLOSION_COUNT;
#else
            state->nextBurst = ++state->nextBurst % BURST_EXPLOSION_COUNT;
#endif
        }
        state->newBursts = 0;
        i                = 0;
        particle         = state->bursts;
        for (; i < BURST_EXPLOSION_COUNT; i++, particle++)
        {
            if ((Uint32)particle->timer > 47)
                continue;
            sprite = &state->burstSprites[i];
            switch (particle->timer)
            {
                case 4:
                    sprite->oam.index =
                        state->burstTile + BURST_EXPLOSION_PICTURE_TILES;
                    break;
                case 8:
                    sprite->oam.index =
                        state->burstTile + BURST_EXPLOSION_PICTURE_TILES * 2;
                    break;
                case 14:
                    sprite->oam.index =
                        state->burstTile + BURST_EXPLOSION_PICTURE_TILES * 3;
                    break;
                case 22:
                    sprite->oam.index =
                        state->burstTile + BURST_EXPLOSION_PICTURE_TILES * 4;
                    break;
                case 28:
                    sprite->oam.index =
                        state->burstTile + BURST_EXPLOSION_PICTURE_TILES * 5;
                    break;
                case 35:
                    sprite->oam.index =
                        state->burstTile + BURST_EXPLOSION_PICTURE_TILES * 6;
                    break;
                case 41:
                    sprite->oam.index =
                        state->burstTile + BURST_EXPLOSION_PICTURE_TILES * 7;
                    break;
            }
            fdEffectSpriteDrawAtWorldPos(sprite, particle);
            particle->timer++;
        }
        switch (state->phase)
        {
            case BURST_PHASE_START:
                if (state->timer == 0)
                    slSoundPlayStub(SE_SPIN);
                if (state->timer == 10)
                    BURST_NEXT_PHASE(state);
                break;
            case BURST_PHASE_SWELL:
                canvas->scaleX += toFIXED(5) / 256;
                canvas->scaleY  = canvas->scaleX;
                if (canvas->scaleX > toFIXED(0.3) - 1)
                {
                    state->phase++;
                    state->timer = 0;
                }
                break;
            case BURST_PHASE_GATHER:
                if (state->timer == 16)
                    BURST_NEXT_PHASE(state);
                break;
            case BURST_PHASE_FIRST_BLASTS:
                if (state->timer == 0)
                {
                    state->paletteMode = BURST_PALETTE_EXPLOSIONS;
                    if (state->timer == 0)
                    {
                        fdMapGridSetScreenShakeStub(
                            toFIXED(3), toFIXED(3), BURST_SHAKE_DECAY);
                        state->newBursts = 1;
                        slSoundPlayStub(SE_CLATTER);
                    }
                }
                canvas->command = CANVAS_UPLOAD_AND_DARKEN_FOUR_LEVELS;
                if (state->timer == 16)
                    BURST_NEXT_PHASE(state);
                break;
            case BURST_PHASE_BLASTS:
                // Cast at nothing, the one blast is all: the caster lets go,
                // and it ends.
                if (state->timer == 5)
                    fdBattleEffectSetObjectUpdateMode(scene->caster,
                                                      CASTER_LOOK_NORMAL);
                if (state->timer == 20)
                {
                    state->phase = FIELD_PSYNERGY_FINISHED;
                    state->timer = -1;
                }
                break;
        }
    }
    state->timer++;
}

// Burst cast on a target: runs fdPsynergyBurst.
void fdPsynergyBurstOnTarget(void)
{
    fdPsynergyBurst();
}

#undef BURST_NEXT_PHASE

// The tile of the sparks that fly into Burst's glow, one 8x8 tile of 256
// colours.
extern const Uint8 BurstGlowTiles[];

Sint32             fdPsynergyGetCanvasPriority(ACTOR *actor, Sint32 facing);

// Burst: a glow disc swells in front of the caster as sparks fly into it, then
// explosions burst round the target, shaking the screen, the last and largest
// at 12 pixels; the target's script runs each tick with the stage (shake). Cast
// at nothing (FIELD_EFFECT_STATE.aimAhead still set), it is shorter: 12 sparks
// and one small explosion.
void               fdPsynergyBurst(void)
{
    BURST_STATE *state =
        slHeapSlotAllocate(HEAP_SLOT_BATTLE_EFFECT, sizeof(BURST_STATE));
    FIELD_EFFECT_STATE      *scene = RamHeapSlots->fieldEffectState;
    CANVAS_SPR_STATE        *canvas;
    EFFECT_SPR              *sprite;
    FIELD_PSYNERGY_PARTICLE *particle;
    void                    *pending;
    Sint32                   pos[3];
    Sint32                   sparkEntry;
    Sint32                   sparkTile;
    Sint32                   burstEntry;
    Sint32                   tile;
    Sint32                   radius;
    Sint32                   angle;
    Sint32                   kind;
    Sint32                   frame;
    Sint32                   (*mul)(Sint32, Sint32);
    EFFECT_SPR              *burstSprite;
    Sint32                   i;

    scene->y += toFIXED(10);
    fdPsynergyFadeToCastColor();
    fdBattleEffectStartCanvasSprite();
    canvas = RamHeapSlots->canvasSprite;
    pos[0] = scene->x;
    pos[1] = scene->y;
    pos[2] = scene->z;
    fdCameraWorldToScreen(pos);
    canvas->x        = (Sint16)FIXEDtoINT(pos[0]);
    canvas->y        = (Sint16)FIXEDtoINT(pos[2]);
    canvas->priority = fdPsynergyGetCanvasPriority(scene->caster, scene->angle);
    canvas->depth    = fdActorGetSpriteDepth(scene->caster) + 2;
    canvas->mode     = CANVAS_SPRITE_256_COLORS;
    canvas->scaleX   = 0;
    canvas->scaleY   = 0;
    if (scene->angle == TRIG_TURN * 3 / 4)
        canvas->depth -= 4;

    sparkEntry = slVRAMCacheFindFreeEntry();
    sparkTile  = slVRAMCacheLoad(sparkEntry, TILE_SIZE_8BPP, BurstGlowTiles);
    for (i       = 0,
        particle = state->sparks,
        mul      = slMulFX,
        sprite   = state->sparkSprites;
         i < BURST_SPARK_COUNT;)
    {
        fdEffectSpriteInit(sprite, 4, 4, OBJ_SIZE_8X8, sparkTile);
        sprite->oam.fullColor = 1;
        sprite->oam.palette   = 0;
        sprite->oam.priority  = canvas->priority;
        sprite->depth         = canvas->depth + 1;
        sprite->scaleY = sprite->scaleX  = toFIXED(1);
        radius                           = slRandom() * 20 + toFIXED(20);
        angle                            = slRandom();
        particle->x                      = mul(slCos(angle), radius);
        particle->y                      = mul(slSin(angle), radius);
        radius                          /= 12;
        angle                           += DEGtoANG(180);
        particle->velocityX              = mul(slCos(angle), radius);
        particle->velocityY              = mul(slSin(angle), radius);
        particle->timer                  = -i * 2;
        i++;
        sprite++;
        particle++;
    }

    slDecompressTaggedLZ(
        slResourceGetTableEntry(RESOURCE_FIELD_EFFECT_EXPLOSION), state);
    burstEntry       = slVRAMCacheFindFreeEntry();
    tile             = slVRAMCacheLoad(burstEntry, sizeof(state->tiles), state);
    state->burstTile = tile;
    particle         = state->bursts;
    burstSprite      = state->burstSprites;
    for (i = 0; i < BURST_EXPLOSION_COUNT; i++)
    {
        fdEffectSpriteInit(burstSprite, 8, 8, OBJ_SIZE_16X16, tile);
        burstSprite->depth         = canvas->depth + 1;
        burstSprite->oam.priority  = canvas->priority;
        burstSprite->oam.fullColor = 0;
        burstSprite->oam.palette   = BURST_EXPLOSION_PALETTE;
        particle->timer            = -1;
        burstSprite++;
        particle++;
    }
    slDecompressTaggedLZ(slResourceGetTableEntry(RESOURCE_GLOW_DISC),
                         RamHeapSlots->battleCanvas);
    canvas->command = CANVAS_UPLOAD;
    slSoundPlayStub(SE_PSYNERGY_START);
    slSynch(1);
    state->phase       = BURST_PHASE_START;
    state->timer       = 0;
    state->paletteMode = BURST_PALETTE_SHINE;
    state->nextBurst   = 0;
    state->newBursts   = 0;
    slSetEvent(fdPsynergyUpdateBurst, EVENT_PASS_TICK);
    kind    = scene->fieldPsynergy;
    pending = fdFindPsynergyCue(
        PSYNERGY_CUE(PSYNERGY_PHASE_ACTS), kind, fdSelectPsynergyTarget(kind));
    frame = 0;
    while (state->phase != FIELD_PSYNERGY_FINISHED)
    {
        slSynch(1);
        if (state->phase == FIELD_PSYNERGY_FINISHED)
            frame = FIELD_PSYNERGY_FINISHED;
        fdRunPsynergyScript(pending, state->shake, frame);
        frame++;
    }
    slCloseEvent(fdPsynergyUpdateBurst);
    slVRAMCacheFreeEntry(sparkEntry);
    slVRAMCacheFreeEntry(burstEntry);
    fdPsynergyFadeFromCastColor();
    fdBattleEffectEndCanvasSprite();
    slHeapSlotRelease(HEAP_SLOT_BATTLE_EFFECT);
}
