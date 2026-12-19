// Parch, then two drawing helpers of the Ring's: a canvas pixel on a circle,
// and its 16 by 16-tile picture copied to BG0 clipped to the screen.

#include "metatile.h"
#include "../field_psynergy_internal.h"
#include "macros.h"
#include "battle/battle.h"
#include "field/field_engine_script.h"
#include "field/map_grid.h"
#include "field/script.h"
#include "window/window.h"

// Parch cast on a target: runs fdPsynergyParch.
void fdPsynergyParchOnTarget(void)
{
    fdPsynergyParch();
}

// A puff of Parch's steam: its place, its sway and rise, and its age.
typedef struct PARCH_PUFF
{
    Sint32 x;
    Sint32 y;
    Sint32 z;
    Sint32 sway;
    Sint32 rise;
    Sint32 swayRate;
    Sint32 timer;
} PARCH_PUFF;

// The puffs of steam Parch keeps, a power of two: the next wraps by a mask.
#define PARCH_PUFF_COUNT       64
// The disc's tiles, this many tiles after the window sprites' glyph tiles.
#define PARCH_DISC_TILE_OFFSET 128
// The disc's colours, the last 32 of the sprite palette, which glow as the
// Ring's do (GLOW_RED and the rest); the white flash of drying water raises
// them all.
#define PARCH_GLOW_COLORS      32

// What Parch finds before the caster.
typedef enum PARCH_RESULT
{
    PARCH_NOTHING = 0, // no water: the disc swells and shrinks
    PARCH_WATER   = 1, // water with no Parch script: steam rises from it
    PARCH_DRIES   = 2  // a puddle, or water with a Parch script: it dries up in
                       // a white flash
} PARCH_RESULT;

// The stages of Parch's disc, which differ by what it finds (PARCH_RESULT).
// Every result starts with PARCH_SWELLS.
typedef enum PARCH_PHASE
{
    PARCH_SWELLS        = 0, // The disc grows, to three quarters (a quarter on
                             // nothing).
    PARCH_HOLDS         = 1, // On nothing: the disc holds for 30 ticks, then
                             // shrinks away.
    PARCH_EMPTY_SHRINKS = 2,
    // On water: steam rises two puffs a tick, then one, and the disc shrinks
    // away. Water that dries flashes white 40 ticks into the steam, and the
    // cast ends with the thinner steam.
    PARCH_STEAMS        = 1,
    PARCH_STEAM_THINS   = 2,
    PARCH_STEAM_SHRINKS = 3
} PARCH_PHASE;

// Parch's state (heap slot HEAP_SLOT_BATTLE_EFFECT): the glow disc over the
// target and the 64 puffs of steam that rise as it dries.
typedef struct PARCH_STATE
{
    Uint8      tiles[4096];
    EFFECT_SPR disc;
    Uint8      unusedAfterDisc[40]; // no code names it
    Sint32     discX;
    Sint32     discY;
    Sint32     discScaleX;
    Sint32     discScaleY;
    EFFECT_SPR sprites[PARCH_PUFF_COUNT];
    PARCH_PUFF particles[PARCH_PUFF_COUNT];
} PARCH_STATE;

void fdBattleEffectFadeToSavedPalettes(Sint32 ticks);

// Parch ("Evaporate standing water."): a glowing disc spreads 32 pixels before
// the caster and white puffs rise from it. On a puddle (SPRITE_PUDDLE), or on
// water with a Parch script, the water there dries up and the script runs.
void fdPsynergyParch(void)
{
    PARCH_STATE *state =
        slHeapSlotAllocate(HEAP_SLOT_BATTLE_EFFECT, sizeof(PARCH_STATE));
    HEAP_SLOTS         *heap;
    FIELD_EFFECT_STATE *scene       = RamHeapSlots->fieldEffectState;
    WIN_STATE          *windowState = (WIN_STATE *)RamHeapSlots->windowState;
    Sint32              offset; // into the field state's actor list
    ACTOR              *caster;
    ACTOR              *actor;
    SPR                *actorSprite;
    EFFECT_SPR         *sprite;
    EFFECT_SPR         *fresh;
    PARCH_PUFF         *particle;
    FIXED               screen[3];
    FIXED               pos[3];
    Sint32              phase;
    Sint32              timer;
    Sint32              elapsed;
    Sint32              entry;
    Sint32              tile;
    Sint32              next;
    Sint32              spawn;
    Sint32              flashTicks; // since the white flash began, or -1 before
                                    // it
    Sint32              result;
    Sint32              puddleId;   // the puddle Parch dries, or -1
    Sint32              kind;
    void               *script;     // the water's Parch script, or NULL
    Sint32              scaleY;
    Sint32              scaleX;
    Sint32              y;
    Sint32              x;
    Sint32              red;
    Sint32              green;
    Sint32              blue;
    Sint32              brighten;
    Sint32              discTile;
    Sint32              i;
    Uint8              *dest;

    caster     = scene->caster;
    puddleId   = -1;
    flashTicks = -1;
    script     = NULL;
    fdPsynergyFadeToCastColor();
    pos[0] = caster->x.fixed;
    pos[1] = caster->y.fixed;
    pos[2] = caster->z.fixed;
    slVectorAddPolarOffset(toFIXED(32), scene->angle, pos);

    i    = 0;
    kind = SPRITE_PUDDLE;
    heap = RamHeapSlots;
    for (offset = offsetof(FIELD_STATE, actors); i < FIELD_ACTOR_COUNT;
         i++, offset += sizeof(ACTOR *))
    {
        actor       = *(ACTOR **)((Uint8 *)heap->fieldState + offset);
        actorSprite = actor->sprite;
        if (actor->script != NULL
            && actorSprite->entries[0]->animationId == kind
            && actorSprite->lastNo == PUDDLE_ANIMATION_PUDDLE
            && fdPsynergyCheckOverlap(
                   pos, 4, &actor->x.fixed, actor->radius - 2)
                   >= 0)
        {
            result                            = PARCH_DRIES;
            puddleId                          = i;
            fdActorGetById(i)->priorityFlags |= ACTOR_PRIORITY_UNDERFOOT;
            goto loaded;
        }
    }
    if (fdMeasurePsynergyHeight(scene->fieldPsynergy, caster, pos) == -1)
    {
        result = PARCH_NOTHING;
        // DEAD: script is already NULL; the ROM keeps the second store.
        script = NULL;
    }
    else if (fdMapGridIsWaterMetatile(pos[0], pos[2], caster->layer) != 0)
    {
        script = fdFindPsynergyCue(
            PSYNERGY_CUE(PSYNERGY_PHASE_ACTS),
            scene->fieldPsynergy,
            fdMapGridGetMetatileBehavior(pos[0], pos[2], caster->layer));
        result = PARCH_DRIES;
        if (script == NULL)
            result = PARCH_WATER;
    }
    else
    {
        result = PARCH_NOTHING;
    }
loaded:
{
    void *src = slResourceGetTableEntry(RESOURCE_GLOW_DISC);
    dest      = (Uint8 *)OBJ_VRAM0 + PARCH_DISC_TILE_OFFSET * TILE_SIZE_4BPP
         + windowState->glyphTiles * TILE_SIZE_4BPP;
    slDecompressTaggedLZ(src, state);
}
    slDMAXCopy(state, dest, DMA_COPY_WORDS(sizeof(state->tiles) / 4), REG_DMA3);
    screen[0] = pos[0];
    screen[1] = pos[1];
    screen[2] = pos[2];
    fdCameraWorldToScreen(screen);
    state->discX      = screen[0];
    state->discY      = screen[2];
    state->discScaleX = 0;
    state->discScaleY = 0;
    slDecompressTaggedLZ(slResourceGetTableEntry(RESOURCE_WHITE_PUFF), state);
    entry    = slVRAMCacheFindFreeEntry();
    tile     = slVRAMCacheLoad(entry, 2048, state);
    particle = state->particles;
    for (i = 0; i < PARCH_PUFF_COUNT; i++)
    {
        fresh = &state->sprites[i];
        fdEffectSpriteInit(fresh, 8, 15, OBJ_SIZE_16X16, tile);
        fresh->depth         = EFFECT_SPRITE_FRONT_DEPTH;
        fresh->oam.priority  = 0;
        fresh->oam.fullColor = 1;
        fresh->oam.palette   = 0;
        particle->timer      = -1;
        particle++;
    }
    slSoundPlayStub(SE_PSYNERGY_START);
    slSynch(1);
    next    = 0;
    spawn   = 0;
    phase   = PARCH_SWELLS;
    timer   = 0;
    elapsed = 0;
    do
    {
        for (i = spawn; i != 0; i--)
        {
            Sint32 slot    = next & (PARCH_PUFF_COUNT - 1);
            sprite         = &state->sprites[slot];
            sprite->scaleX = toFIXED(1) / 5;
            sprite->scaleY = toFIXED(1) / 5;
            particle       = &state->particles[slot];
            SET_POSITION(particle, pos[0], pos[1], pos[2]);
            slVectorAddPolarOffset(
                slRandom() * 12 + toFIXED(9), slRandom(), &particle->x);
            particle->sway     = slRandomBelow(32);
            particle->swayRate = slRandomBelow(512) + 256;
            particle->rise     = slRandom() + toFIXED(1) / 5;
            particle->timer    = 0;
            next               = (next + 1) & (PARCH_PUFF_COUNT - 1);
        }
        for (i = 0, particle = state->particles; i < PARCH_PUFF_COUNT;
             i++, particle++)
        {
            if (particle->timer >= 0)
            {
                Sint32 grown;

                sprite            = &state->sprites[i];
                sprite->oam.index = tile + ((particle->timer >> 2) & 7) * 8;
                grown             = sprite->scaleX + toFIXED(1) / 10;
                // DEAD: stored again after the clamp; the ROM keeps both
                // stores.
                sprite->scaleX    = grown;
                if (grown > toFIXED(1))
                    grown = toFIXED(1);
                sprite->scaleX = grown;
                sprite->scaleY = grown;
                screen[0]      = particle->x;
                screen[1]      = particle->y;
                screen[2]      = particle->z;
                fdCameraWorldToScreen(screen);
                sprite->x = screen[0]
                          + (slSin(particle->sway * particle->swayRate) << 3);
                sprite->y = screen[2];
                fdEffectSpriteDraw(sprite);
                particle->sway++;
                particle->y += particle->rise;
                if (++particle->timer == 32)
                    particle->timer = -1;
            }
        }

        for (i = 0; i < PARCH_GLOW_COLORS; i++)
        {
            if (flashTicks == -1)
                brighten = 0;
            else
                brighten = flashTicks / 4;
            blue  = slSin((elapsed / 2 + i) * (TRIG_TURN / 32)); // green's sine
            green = FIXEDtoINT(blue * GLOW_GREEN_SWING) + GLOW_GREEN;
            blue  = slSin((elapsed / 4 + i) * (TRIG_TURN / 32)
                         + TRIG_TURN * 9 / 32);
            blue  = FIXEDtoINT(blue * GLOW_BLUE_SWING) + GLOW_BLUE;
            red   = brighten + GLOW_RED;
            if (red > RGB_LEVEL_MAX)
                red = RGB_LEVEL_MAX;
            green += brighten;
            if (green > RGB_LEVEL_MAX)
                green = RGB_LEVEL_MAX;
            blue += brighten;
            if (blue > RGB_LEVEL_MAX)
                blue = RGB_LEVEL_MAX;
            IO_WRITE16(RGB(red, green, blue),
                       &OBJ_PLTT[OBJ_PLTT_SIZE / 2 - 1 - i]);
        }
        if (flashTicks != -1 && flashTicks <= 126)
            flashTicks++;

        x        = state->discX;
        y        = state->discY;
        scaleX   = state->discScaleX;
        scaleY   = state->discScaleY;
        discTile = windowState->glyphTiles + PARCH_DISC_TILE_OFFSET;
        sprite   = &state->disc;
        fdEffectSpriteInit(sprite, 31, 31, OBJ_SIZE_64X64, discTile);
        sprite->oam.fullColor = 1;
        sprite->oam.palette   = 0;
        sprite->oam.priority =
            fdPsynergyGetCanvasPriority(scene->caster, scene->angle);
        sprite->depth  = 1;
        sprite->x      = x;
        sprite->y      = y;
        sprite->scaleX = scaleX;
        sprite->scaleY = scaleY;
        fdEffectSpriteDraw(sprite);

        if (result == PARCH_NOTHING)
        {
            switch (phase)
            {
                case PARCH_SWELLS:
                    if (timer == 10)
                        slSoundPlayStub(SE_PARCH);
                    state->discScaleX += toFIXED(3) / 256;
                    state->discScaleY  = state->discScaleX;
                    if (state->discScaleX > toFIXED(0.25) - 1)
                    {
                        phase = PARCH_HOLDS;
                        timer = -1;
                    }
                    break;
                case PARCH_HOLDS:
                    if (timer == 30)
                    {
                        phase = PARCH_EMPTY_SHRINKS;
                        timer = -1;
                    }
                    break;
                case PARCH_EMPTY_SHRINKS:
                    spawn              = 0;
                    state->discScaleX += -(toFIXED(3) / 256);
                    state->discScaleY  = state->discScaleX;
                    if (state->discScaleX <= 0)
                        phase = FIELD_PSYNERGY_FINISHED;
                    break;
            }
        }
        if (result == PARCH_WATER)
        {
            switch (phase)
            {
                case PARCH_SWELLS:
                    if (timer == 30)
                        slSoundPlayStub(SE_SPIN);
                    state->discScaleX += toFIXED(3) / 256;
                    state->discScaleY  = state->discScaleX;
                    if (state->discScaleX > toFIXED(0.75) - 1)
                    {
                        phase = PARCH_STEAMS;
                        timer = -1;
                    }
                    break;
                case PARCH_STEAMS:
                    spawn = 2;
                    if (timer == 40)
                    {
                        phase = PARCH_STEAM_THINS;
                        timer = -1;
                    }
                    break;
                case PARCH_STEAM_THINS:
                    spawn = 1;
                    if (timer == 40)
                    {
                        phase = PARCH_STEAM_SHRINKS;
                        timer = -1;
                    }
                    break;
                case PARCH_STEAM_SHRINKS:
                    spawn              = 0;
                    state->discScaleX += -(toFIXED(1) / 64);
                    state->discScaleY  = state->discScaleX;
                    if (state->discScaleX <= 0)
                        phase = FIELD_PSYNERGY_FINISHED;
                    break;
            }
        }
        if (result == PARCH_DRIES)
        {
            switch (phase)
            {
                case PARCH_SWELLS:
                    if (timer == 40)
                        slSoundPlayStub(SE_SPIN);
                    state->discScaleX += toFIXED(3) / 256;
                    state->discScaleY  = state->discScaleX;
                    if (state->discScaleX > toFIXED(0.75) - 1)
                    {
                        phase = PARCH_STEAMS;
                        timer = -1;
                    }
                    break;
                case PARCH_STEAMS:
                    if (timer == 40)
                    {
                        flashTicks = 0;
                        fdPaletteFadeSetTarget(RGB_WHITE, 0);
                        fdPaletteFadeStartInterpolation(100);
                    }
                    spawn = 2;
                    if (timer == 100)
                    {
                        phase = PARCH_STEAM_THINS;
                        timer = -1;
                    }
                    break;
                case PARCH_STEAM_THINS:
                    spawn = 1;
                    if (timer == 80)
                        phase = FIELD_PSYNERGY_FINISHED;
                    break;
            }
        }
        slSynch(1);
        timer++;
        elapsed++;
    } while (phase != FIELD_PSYNERGY_FINISHED);

    // The dried puddle's metatile loses its behaviour, and the puddle is put
    // away at the map's corner.
    if (puddleId != -1)
    {
        ACTOR *puddle = fdActorGetById(puddleId);
        fdMapGridSetMetatileBehavior(
            puddle->x.fixed, puddle->z.fixed, puddle->layer, 0);
        fdActorSetHorizontalPosWithTerrain(puddleId, 0, 0);
    }
    if (script != NULL)
        fdRunPsynergyScript(script, scene->casterId, scene->targetId);
    slVRAMCacheFreeEntry(entry);
    if (result == PARCH_DRIES)
        fdBattleEffectFadeToSavedPalettes(100);
    else
        fdPsynergyFadeFromCastColor();
    slHeapSlotRelease(HEAP_SLOT_BATTLE_EFFECT);
}

void fdBattleEffectPlotCanvasPixel(Sint32 x, Sint32 y, Sint32 color);

// Plots one pixel of the 128x64 canvas on a circle around its bottom middle
// (63, 63): a radius (16.16) and an angle, the cosine leftward and the sine
// upward.
void fdCanvasPlotPolarPixel(void  *unused,
                            FIXED  radius,
                            Sint32 angle,
                            Sint32 color)
{
    fdBattleEffectPlotCanvasPixel(
        63 - FIXEDtoINT(slMulFX(slCos(angle), radius)),
        63 - FIXEDtoINT(slMulFX(slSin(angle), radius)),
        color);
}

extern const Uint16 RingPictureTiles[];

// The picture fdBgMapDrawClipped16x16 draws, 16 tiles square.
#define CLIPPED_PICTURE_TILES 16

// Copies the Ring's 16x16-tile picture (RingPictureTiles) to the top left of
// BG0's map, leaving out the tiles that would fall off the 30x20-tile screen
// once BG0 is scrolled to show the picture at (x, y), in pixels.
void fdBgMapDrawClipped16x16(Sint32 x, Sint32 y)
{
    const Uint16 *tiles = RingPictureTiles;
    Sint32        row;
    Sint32        column;
    Sint32        sx;
    Sint32        sy;

    x /= 8;
    y /= 8;
    IWRAM_FILL_WORDS((void *)BG_SCREEN_BLOCK(4), 1024, 0);
    for (row = 0, sy = y; row < CLIPPED_PICTURE_TILES; row++, sy++)
    {
        if (sy < 0)
            continue;
        if (sy > DISPLAY_TILE_HEIGHT - 1)
            break;
        for (sx = x, column = 0; column < CLIPPED_PICTURE_TILES; column++, sx++)
        {
            if (sx < 0)
                continue;
            if (sx > DISPLAY_TILE_WIDTH - 1)
                break;
            ((Uint16 *)BG_SCREEN_BLOCK(4))[row * BG_SCREEN_WIDTH + column] =
                tiles[row * CLIPPED_PICTURE_TILES + column];
        }
    }
}
