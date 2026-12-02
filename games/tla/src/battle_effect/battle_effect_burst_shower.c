// The burst shower: a stream of shots from the user at the targets, which most
// monster breaths and a few Djinn play, each with its own picture. And the two
// HBlank DMAs that wave a layer line by line from the effect's line table. Part
// of battle_effect.c.

// The burst shower's styles, its mode argument (btEffectRunBurstShower): The
// Broken Seal's eight, named for how they look, then this game's, each named
// for the effect that plays it.
typedef enum BURST_SHOWER_MODE
{
    BURST_SHOWER_MODE_FLASH,     // flash bursts: the fire breaths
    BURST_SHOWER_MODE_ICE,       // unused: in the ice block palette
    BURST_SHOWER_MODE_SPRAY,     // in the water spray palette: Water Breath
    BURST_SHOWER_MODE_PINK,      // pink, fired from 16 pixels higher: Acid
                                 // Breath
    BURST_SHOWER_MODE_DJINNI,    // in a Mars Djinni's palette, 28 pixels in
                                 // front: Deadly Gas
    BURST_SHOWER_MODE_LIGHTNING, // no bursts: a violet lightning bolt (Storm
                                 // Breath)
    BURST_SHOWER_MODE_GREY,      // grey; the targets flash black: Dark Breath
    BURST_SHOWER_MODE_FACES,     // demon faces from 16 pixels in front: Evil
                                 // Blessing
    BURST_SHOWER_MODE_PETRA,
    BURST_SHOWER_MODE_FUGUE,
    BURST_SHOWER_MODE_AGING_GAS,
    BURST_SHOWER_MODE_FIRE_DANCE,
    BURST_SHOWER_MODE_TOXIC_BREATH,
    BURST_SHOWER_MODE_SAND_BREATH,
    BURST_SHOWER_MODE_DESERT_GASP,
    BURST_SHOWER_MODE_BLACK_ICE,
    BURST_SHOWER_MODE_TYPHOON_BLOW,
    BURST_SHOWER_MODE_DJINNFEST,
    BURST_SHOWER_MODE_HEAT_KISS,
    BURST_SHOWER_MODE_FIRE_DANCE_PHOENIX,
    BURST_SHOWER_MODE_GRAVEL_BLOW,
    BURST_SHOWER_MODE_DARKSOL_GASP,
    BURST_SHOWER_MODE_FURY,
    BURST_SHOWER_MODE_STORM_BREATH_STRONG,
    BURST_SHOWER_MODE_CHAR
} BURST_SHOWER_MODE;

// Where the burst shower keeps its pictures in the effect's sprite sheet: the
// notes, hearts or smoke of the modes that load them first, at 0.
typedef enum BURST_SHOWER_SHEET
{
    BURST_SHOWER_BUBBLE      = 4096, // the bubble, each row written twice
    BURST_SHOWER_PICTURE     = 3158, // the mode's bursts, faces, bolts or rocks
    BURST_SHOWER_ROCK_SHARDS = 5266, // Gravel Blow's rock shards, base of
                                     // SpireShardPictures
    BURST_SHOWER_DJINNI      = 26048 // the prelude's small Djinni
} BURST_SHOWER_SHEET;

// VioletLightningSheetA's bolts, one every 72x64 bytes, drawn 62 tall;
// MusicNoteSheet's three 32x32 notes; BlueBeamSheet's 24x24 bubble, each row
// written twice so that it draws 48 tall, round at the canvas's double width.
#define VIOLET_LIGHTNING_WIDTH     72
#define VIOLET_LIGHTNING_HEIGHT    62
#define VIOLET_LIGHTNING_BYTES     (VIOLET_LIGHTNING_WIDTH * 64)
#define MUSIC_NOTE_WIDTH           32
#define MUSIC_NOTE_HEIGHT          32
#define MUSIC_NOTE_COUNT           3
// DemonFaceSheet's face.
#define DEMON_FACE_WIDTH           32
#define DEMON_FACE_HEIGHT          64
// The levels the music notes are darkened by; a drawn pixel keeps level 1.
#define MUSIC_NOTE_DIMMING         16
// The holes punched at random in each of the six burst or smoke pictures of the
// sand, ice and Char modes, more in each later one.
#define FLASH_BURST_HOLES(picture) ((picture) * 512 + 1024)
#define SMOKE_PUFF_HOLES(picture)  ((picture) * 256 + 512)

// One fired a tick from tick 0.
#define BURST_SHOWER_BURSTS        48
// Ticks each shot lives.
#define BURST_SHOWER_BURST_LIFE    24
// Ticks each music note lives.
#define BURST_SHOWER_NOTE_LIFE     32
// Aging Gas fires AGING_GAS_BURSTS shots, and AGING_GAS_MOTES motes burst from
// the first target, of which the first AGING_GAS_DRAWN_MOTES are drawn into the
// user.
#define AGING_GAS_BURSTS           16
#define AGING_GAS_MOTES            128
#define AGING_GAS_DRAWN_MOTES      24

// Restarts DMA channel 0 as an H-blank transfer of the effect state's line
// table into BG2X, one word a line.
void btEffectArmBg2AffineHBlankDMA(void)
{
    BATTLE_EFFECT_STATE *state   = RamHeapSlots->battleEffect;
    volatile Uint16     *channel = REG_DMA0;
    Uint16               control = channel[DMA_CONTROL_HALF];

    channel[DMA_CONTROL_HALF]  = control & (Uint16)~DMA_START_TIMING_DRQ_REPEAT;
    channel[DMA_CONTROL_HALF] &= (Uint16)~DMA_ENABLE;
    (void)channel[DMA_CONTROL_HALF];
    syDMAXCopy(state->bg2xLines,
               (void *)&REG_BG2X,
               DMA_HBLANK_WORD_PER_LINE,
               (volatile Uint32 *)channel);
}

// btEffectArmBg2AffineHBlankDMA for BG1HOFS and BG1VOFS: the line table moves
// layer 1.
void btEffectArmBg1HBlankDMA(void)
{
    BATTLE_EFFECT_STATE *state   = RamHeapSlots->battleEffect;
    volatile Uint16     *channel = REG_DMA0;
    Uint16               control = channel[DMA_CONTROL_HALF];

    channel[DMA_CONTROL_HALF]  = control & (Uint16)~DMA_START_TIMING_DRQ_REPEAT;
    channel[DMA_CONTROL_HALF] &= (Uint16)~DMA_ENABLE;
    (void)channel[DMA_CONTROL_HALF];
    syDMAXCopy(state->bg2xLines,
               (void *)&REG_BG1HOFS,
               DMA_HBLANK_WORD_PER_LINE,
               (volatile Uint32 *)channel);
}

// Abilities: Fire Breath, Salamander, Cerberus, Wyvern, Chimera, Macetail, Fire
// Dragon, Flame Breath.
void btEffectRunFireBreath(BATTLE_EFFECT_PARM *args)
{
    btEffectRunBurstShower(args, BURST_SHOWER_MODE_FLASH);
}

// Abilities: Toxic Breath.
void btEffectRunToxicBreath(BATTLE_EFFECT_PARM *args)
{
    btEffectRunBurstShower(args, BURST_SHOWER_MODE_TOXIC_BREATH);
}

// Abilities: Water Breath, Aqua Breath.
void btEffectRunWaterBreath(BATTLE_EFFECT_PARM *args)
{
    btEffectRunBurstShower(args, BURST_SHOWER_MODE_SPRAY);
}

// Abilities: Dark Breath.
void btEffectRunDarkBreath(BATTLE_EFFECT_PARM *args)
{
    btEffectRunBurstShower(args, BURST_SHOWER_MODE_GREY);
}

// Abilities: Acid Breath.
void btEffectRunAcidBreath(BATTLE_EFFECT_PARM *args)
{
    btEffectRunBurstShower(args, BURST_SHOWER_MODE_PINK);
}

// Abilities: Storm Breath.
void btEffectRunStormBreath(BATTLE_EFFECT_PARM *args)
{
    btEffectRunBurstShower(args, BURST_SHOWER_MODE_LIGHTNING);
}

// Storm Breath as its second, stronger row (power 220 against 190) casts it.
//
// Abilities: Storm Breath.
void btEffectRunStormBreathStrong(BATTLE_EFFECT_PARM *args)
{
    btEffectRunBurstShower(args, BURST_SHOWER_MODE_STORM_BREATH_STRONG);
}

// Abilities: Evil Blessing.
void btEffectRunEvilBlessing(BATTLE_EFFECT_PARM *args)
{
    btEffectRunBurstShower(args, BURST_SHOWER_MODE_FACES);
}

// Abilities: Darksol Gasp.
void btEffectRunDarksolGasp(BATTLE_EFFECT_PARM *args)
{
    btEffectRunBurstShower(args, BURST_SHOWER_MODE_DARKSOL_GASP);
}

// Abilities: Deadly Gas.
void btEffectRunDeadlyGas(BATTLE_EFFECT_PARM *args)
{
    btEffectRunBurstShower(args, BURST_SHOWER_MODE_DJINNI);
}

// Abilities: Petra.
void btEffectRunPetra(BATTLE_EFFECT_PARM *args)
{
    btEffectRunBurstShower(args, BURST_SHOWER_MODE_PETRA);
}

// Abilities: Char.
void btEffectRunChar(BATTLE_EFFECT_PARM *args)
{
    btEffectRunBurstShower(args, BURST_SHOWER_MODE_CHAR);
}

// Abilities: Fury.
void btEffectRunFury(BATTLE_EFFECT_PARM *args)
{
    btEffectRunBurstShower(args, BURST_SHOWER_MODE_FURY);
}

// Abilities: Fugue.
void btEffectRunFugue(BATTLE_EFFECT_PARM *args)
{
    btEffectRunBurstShower(args, BURST_SHOWER_MODE_FUGUE);
}

// Abilities: Sand Breath.
void btEffectRunSandBreath(BATTLE_EFFECT_PARM *args)
{
    btEffectRunBurstShower(args, BURST_SHOWER_MODE_SAND_BREATH);
}

// Abilities: Desert Gasp.
void btEffectRunDesertGasp(BATTLE_EFFECT_PARM *args)
{
    btEffectRunBurstShower(args, BURST_SHOWER_MODE_DESERT_GASP);
}

// Abilities: Black Ice.
void btEffectRunBlackIce(BATTLE_EFFECT_PARM *args)
{
    btEffectRunBurstShower(args, BURST_SHOWER_MODE_BLACK_ICE);
}

// Abilities: Typhoon Blow.
void btEffectRunTyphoonBlow(BATTLE_EFFECT_PARM *args)
{
    btEffectRunBurstShower(args, BURST_SHOWER_MODE_TYPHOON_BLOW);
}

// Abilities: Djinnfest.
void btEffectRunDjinnfest(BATTLE_EFFECT_PARM *args)
{
    btEffectRunBurstShower(args, BURST_SHOWER_MODE_DJINNFEST);
}

// Abilities: Heat Kiss.
void btEffectRunHeatKiss(BATTLE_EFFECT_PARM *args)
{
    btEffectRunBurstShower(args, BURST_SHOWER_MODE_HEAT_KISS);
}

// Fire Dance as the Phoenix, the Fire Bird and the Wonder Bird use it
// (ABILITY_FIRE_DANCE_PHOENIX).
//
// Abilities: Fire Dance.
void btEffectRunFireDancePhoenix(BATTLE_EFFECT_PARM *args)
{
    btEffectRunBurstShower(args, BURST_SHOWER_MODE_FIRE_DANCE_PHOENIX);
}

// Abilities: Gravel Blow.
void btEffectRunGravelBlow(BATTLE_EFFECT_PARM *args)
{
    btEffectRunBurstShower(args, BURST_SHOWER_MODE_GRAVEL_BLOW);
}

// The user takes its leap pose and animates fast while the burst shower plays.
//
// Abilities: Wheeze, Aging Gas.
void btEffectRunAgingGas(BATTLE_EFFECT_PARM *args)
{
    ACTOR *actor;

    actor = (ACTOR *)btObjectGetStub(args->user)->object;
    fdActorSelectAnimationStub(actor, POSE_LEAP);
    fdActorSetAnimationSpeedStub(actor, ANIM_STEP_NORMAL * 3);
    btEffectRunBurstShower(args, BURST_SHOWER_MODE_AGING_GAS);
    fdActorSetAnimationSpeedStub(actor, ANIM_STEP_NORMAL);
}

// The user takes its leap pose and animates fast while the burst shower plays.
//
// Abilities: Gel, Fire Dance (the Salamander Rod's unleash).
void btEffectRunFireDance(BATTLE_EFFECT_PARM *args)
{
    ACTOR *actor;

    actor = (ACTOR *)btObjectGetStub(args->user)->object;
    fdActorSelectAnimationStub(actor, POSE_LEAP);
    fdActorSetAnimationSpeedStub(actor, ANIM_STEP_NORMAL * 3);
    btEffectRunBurstShower(args, BURST_SHOWER_MODE_FIRE_DANCE);
    fdActorSetAnimationSpeedStub(actor, ANIM_STEP_NORMAL);
}

// The user fires one shot a tick at a point near one of the targets, taking
// them in turn, and each target is hit in turn; the blend fades over the last
// eight ticks. The mode picks the picture (flash bursts, music notes, hearts,
// smoke, bubbles, demon faces, rock shards) and how it is prepared, the
// colours, the blending and where the shots leave from. Storm Breath shows a
// violet lightning bolt at the user instead; Aging Gas also draws motes into
// the user; Char sparkles glints around the targets; and Fire Dance, Desert
// Gasp and Heat Kiss hand over to Dull or Impair at the end. A Djinni's prelude
// sets it swaying behind the user.
void btEffectRunBurstShower(BATTLE_EFFECT_PARM *args, Uint32 mode)
{
    void                *canvas;
    BATTLE_EFFECT_STATE *state;
    Sint32               tick;
    Uint8               *sheet;
    Sint32               target;
    Sint32               i;
    Sint32               j;
    Sint32               launchTicks;
    Sint32               row;
    Sint32               column;
    Uint8               *palette;
    Sint32               origin[3];
    Sint32               djinniTarget[3];
    SCREEN_POINT         userPos;
    SCREEN_POINT         targets[8];
    SCREEN_POINT         aim;
    SCREEN_POINT         screen;
    DRAW_RECTANGLE       pair[2];

    canvas = RamHeapSlots->battleCanvas;
    state  = RamHeapSlots->battleEffect;
    sheet  = RamHeapSlots->battleSheet;
    if (mode == BURST_SHOWER_MODE_AGING_GAS
        || mode == BURST_SHOWER_MODE_FIRE_DANCE
        || mode == BURST_SHOWER_MODE_SAND_BREATH
        || mode == BURST_SHOWER_MODE_DESERT_GASP
        || mode == BURST_SHOWER_MODE_BLACK_ICE
        || mode == BURST_SHOWER_MODE_DJINNFEST
        || mode == BURST_SHOWER_MODE_HEAT_KISS
        || mode == BURST_SHOWER_MODE_FIRE_DANCE_PHOENIX)
        btEffectStartCanvasLayer(BGCNT_PRIORITY(1));
    else
        btEffectStartCanvasLayer(0);

    // The prelude: a Djinni behind the user, Mars for Fugue, Fury and Char and
    // Venus otherwise.
    if (args->prelude == 1)
    {
        if (mode == BURST_SHOWER_MODE_FUGUE || mode == BURST_SHOWER_MODE_FURY
            || mode == BURST_SHOWER_MODE_CHAR)
        {
            btEffectRunDjinniEntrance(args,
                                      DJINNI_ENTRANCE(ELEMENT_MARS,
                                                      args->side,
                                                      DJINNI_ANCHOR_OVER_USER),
                                      origin,
                                      djinniTarget);
            btResourceLoadAndDecompress(RESOURCE_MARS_DJINN_SMALL_SHEET,
                                        state->sheet + BURST_SHOWER_DJINNI,
                                        1,
                                        0);
        }
        else
        {
            btEffectRunDjinniEntrance(args,
                                      DJINNI_ENTRANCE(ELEMENT_VENUS,
                                                      args->side,
                                                      DJINNI_ANCHOR_OVER_USER),
                                      origin,
                                      djinniTarget);
            btResourceLoadAndDecompress(RESOURCE_VENUS_DJINN_SMALL_SHEET,
                                        state->sheet + BURST_SHOWER_DJINNI,
                                        1,
                                        0);
        }
        REG_BG2CNT = BGCNT_PRIORITY(1) | BGCNT_CHAR_BASE(1) | BGCNT_256_COLORS
                   | BGCNT_SCREEN_BASE(7);
    }
    btResourceLoadAndDecompress(RESOURCE_YELLOW_GLOW_SHEET, sheet, 0, 0);
    REG_BLDALPHA = EFFECT_BLEND_ADD;

    // The blitters: the first keeps the brighter pixel, the second adds, both
    // mirrored for the far side.
    if (args->prelude == 1)
    {
        if (args->side == EFFECT_SIDE_ENEMIES)
        {
            btEffectBuildCanvasBlitters(0, pair);
        }
        else
        {
            EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE,
                                EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X,
                                BLITTER_MAX);
            pair[0] = RamHeapSlots->ramCode;
            EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                                EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X,
                                BLITTER_ADDITIVE);

            pair[1] = RamHeapSlots->ramCodePaired;
        }
    }
    else if (mode == BURST_SHOWER_MODE_GRAVEL_BLOW)
    {
        EFFECT_LOAD_BLITTER(
            HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_TRANSPARENT);
        pair[0] = RamHeapSlots->ramCode;
        EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                            EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X,
                            BLITTER_TRANSPARENT);

        pair[1]      = RamHeapSlots->ramCodePaired;
        REG_BLDALPHA = BLEND_ALPHA(16, 3);
    }
    else if (mode == BURST_SHOWER_MODE_FACES
             || mode == BURST_SHOWER_MODE_DARKSOL_GASP)
    {
        EFFECT_LOAD_BLITTER(
            HEAP_SLOT_RAM_CODE, EFFECT_CLIP_BOUNDS, BLITTER_MAX);
        pair[0] = RamHeapSlots->ramCode;
        EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                            EFFECT_CLIP_BOUNDS | COMPOSITE_FLIP_X,
                            BLITTER_MAX);

        pair[1] = RamHeapSlots->ramCodePaired;
    }
    else
    {
        btEffectBuildCanvasBlitters(args->side, pair);
    }

    // The pictures and the colors.
    btResourceLoadAndDecompress(RESOURCE_TORNADO_SHEET, state->sheet, 1, 0);
    if (mode == BURST_SHOWER_MODE_LIGHTNING
        || mode == BURST_SHOWER_MODE_STORM_BREATH_STRONG)
    {
        btResourceLoadAndDecompress(RESOURCE_VIOLET_LIGHTNING_SHEET_A,
                                    state->sheet + BURST_SHOWER_PICTURE,
                                    1,
                                    1);
    }
    else if (mode == BURST_SHOWER_MODE_FUGUE
             || mode == BURST_SHOWER_MODE_DJINNFEST)
    {
        // The notes darkened: a drawn pixel keeps level 1.
        btResourceLoadAndDecompress(
            RESOURCE_MUSIC_NOTE_SHEET, state->sheet, 0, 0);
        for (i = 0; i != MUSIC_NOTE_COUNT * PICTURE_BYTES(MUSIC_NOTE); i++)
        {
            Uint8 *cell  = state->sheet + i;
            Uint32 value = *cell;
            Uint8  level = value;

            if (level == 0)
                *cell = 0;
            else if (level <= MUSIC_NOTE_DIMMING)
                *cell = 1;
            else
                *cell = value - MUSIC_NOTE_DIMMING;
        }
        if (mode == BURST_SHOWER_MODE_DJINNFEST)
            syWordsCopy((void *)BG_PLTT,
                        syResourceGetTableEntry(RESOURCE_ORANGE_PALETTE_B),
                        SHEET_PALETTE_BYTES);
    }
    else if (mode == BURST_SHOWER_MODE_GRAVEL_BLOW)
    {
        btResourceLoadAndDecompress(
            RESOURCE_BOULDER_SHEET, state->sheet + BURST_SHOWER_PICTURE, 1, 1);
    }
    else if (mode == BURST_SHOWER_MODE_FACES)
    {
        btResourceLoadAndDecompress(RESOURCE_DEMON_FACE_SHEET,
                                    state->sheet + BURST_SHOWER_PICTURE,
                                    1,
                                    1);
    }
    else if (mode == BURST_SHOWER_MODE_FURY)
    {
        btResourceLoadAndDecompress(RESOURCE_DEMON_FACE_SHEET,
                                    state->sheet + BURST_SHOWER_PICTURE,
                                    1,
                                    1);
        syWordsCopy((void *)BG_PLTT,
                    syResourceGetTableEntry(RESOURCE_ORANGE_PALETTE_B),
                    SHEET_PALETTE_BYTES);
    }
    else if (mode == BURST_SHOWER_MODE_DARKSOL_GASP)
    {
        // A violet ramp from colour 1, blended 16:4.
        for (i = 1; i != CANVAS_LEVEL_BRIGHTEST + 1; i++)
        {
            Sint32 red   = RGB_LEVEL_MAX / 2 - i / 4;
            Sint32 color = RGB(red, 0, RGB_LEVEL_MAX - i / 2);

            BG_PLTT[i]   = color;
        }
        btResourceLoadAndDecompress(RESOURCE_DEMON_FACE_SHEET,
                                    state->sheet + BURST_SHOWER_PICTURE,
                                    1,
                                    0);
        REG_BLDALPHA = BLEND_ALPHA(16, 4);
    }
    else if (mode == BURST_SHOWER_MODE_HEAT_KISS)
    {
        btResourceLoadAndDecompress(RESOURCE_HEART_SHEET, state->sheet, 1, 1);
        syWordsCopy((void *)BG_PLTT,
                    syResourceGetTableEntry(RESOURCE_ORANGE_PALETTE_B),
                    SHEET_PALETTE_BYTES);
    }
    else if (mode == BURST_SHOWER_MODE_FIRE_DANCE_PHOENIX)
    {
        btResourceLoadAndDecompress(RESOURCE_SMOKE_SHEET, state->sheet, 1, 0);
        syWordsCopy((void *)BG_PLTT,
                    syResourceGetTableEntry(RESOURCE_ORANGE_PALETTE_B),
                    SHEET_PALETTE_BYTES);
    }
    else if (mode == BURST_SHOWER_MODE_CHAR)
    {
        // Six smoke pictures, each with more holes punched at random.
        btResourceLoadAndDecompress(
            RESOURCE_SMOKE_SHEET, state->sheet + BURST_SHOWER_PICTURE, 1, 0);
        for (i = 0; i != 6; i++)
        {
            for (j = 0; j != SMOKE_PUFF_HOLES(i); j++)
                state
                    ->sheet[BURST_SHOWER_PICTURE + i * PICTURE_BYTES(SMOKE_PUFF)
                            + syRandom() % PICTURE_BYTES(SMOKE_PUFF)] = 0;
        }
        syWordsCopy((void *)BG_PLTT,
                    syResourceGetTableEntry(RESOURCE_ORANGE_PALETTE_B),
                    SHEET_PALETTE_BYTES);
    }
    else if (mode == BURST_SHOWER_MODE_TOXIC_BREATH
             || mode == BURST_SHOWER_MODE_TYPHOON_BLOW)
    {
        // The bubble, each row written twice.
        btResourceLoadAndDecompress(
            RESOURCE_BLUE_BEAM_SHEET, state->sheet, 1, 1);
        for (row = 0; row != BLUE_BUBBLE_HEIGHT; row++)
        {
            for (column = 0; column != BLUE_BUBBLE_WIDTH; column++)
            {
                state->sheet[BURST_SHOWER_BUBBLE + row * 2 * BLUE_BUBBLE_WIDTH
                             + column] =
                    state->sheet[row * BLUE_BUBBLE_WIDTH + column];
                state->sheet[BURST_SHOWER_BUBBLE + row * 2 * BLUE_BUBBLE_WIDTH
                             + BLUE_BUBBLE_WIDTH + column] =
                    state->sheet[row * BLUE_BUBBLE_WIDTH + column];
            }
        }
        if (mode == BURST_SHOWER_MODE_TOXIC_BREATH)
            syWordsCopy((void *)BG_PLTT,
                        syResourceGetTableEntry(RESOURCE_LIME_PALETTE),
                        SHEET_PALETTE_BYTES);
        else
            syWordsCopy((void *)BG_PLTT,
                        syResourceGetTableEntry(RESOURCE_ICE_BLOCK_SHEET),
                        SHEET_PALETTE_BYTES);
    }
    else
    {
        btResourceLoadAndDecompress(RESOURCE_FLASH_BURST_SHEET,
                                    state->sheet + BURST_SHOWER_PICTURE,
                                    1,
                                    1);
        if (mode == BURST_SHOWER_MODE_GREY)
        {
            // A grey ramp, unblended.
            for (i = 0; i != CANVAS_LEVEL_BRIGHTEST + 1; i++)
            {
                Sint32 level = i / 4;

                BG_PLTT[i]   = RGB(level, level, level);
            }
            REG_BLDCNT = 0;
        }
        else
        {
            switch (mode)
            {
                case BURST_SHOWER_MODE_SAND_BREATH:
                case BURST_SHOWER_MODE_DESERT_GASP:
                case BURST_SHOWER_MODE_BLACK_ICE:
                    // Six flash pictures, each with more holes punched at
                    // random.
                    for (i = 0; i != 6; i++)
                    {
                        for (j = 0; j != FLASH_BURST_HOLES(i); j++)
                            state->sheet[BURST_SHOWER_PICTURE
                                         + i * PICTURE_BYTES(FLASH_BURST)
                                         + (syRandom()
                                            & (PICTURE_BYTES(FLASH_BURST)
                                               - 1))] = 0;
                    }
                    if (mode == BURST_SHOWER_MODE_BLACK_ICE)
                    {
                        REG_BLDCNT = 0;
                        for (i = 0; i != CANVAS_LEVEL_BRIGHTEST + 1; i++)
                        {
                            Sint32 level = i / 4;

                            BG_PLTT[i]   = RGB(level, level, level);
                        }
                        palette = NULL;
                    }
                    else if (mode == BURST_SHOWER_MODE_SAND_BREATH)
                    {
                        REG_BLDCNT = 0;
                        palette =
                            syResourceGetTableEntry(RESOURCE_ROCK_SPIRE_SHEET);
                    }
                    else
                    {
                        palette =
                            syResourceGetTableEntry(RESOURCE_ORANGE_PALETTE_B);
                    }
                    break;
                case BURST_SHOWER_MODE_FLASH:
                    palette =
                        syResourceGetTableEntry(RESOURCE_FLASH_BURST_SHEET);
                    break;
                case BURST_SHOWER_MODE_ICE:
                    palette = syResourceGetTableEntry(RESOURCE_ICE_BLOCK_SHEET);
                    break;
                case BURST_SHOWER_MODE_SPRAY:
                case BURST_SHOWER_MODE_TYPHOON_BLOW:
                    palette =
                        syResourceGetTableEntry(RESOURCE_WATER_SPRAY_SHEET);
                    break;
                case BURST_SHOWER_MODE_PINK:
                    palette = syResourceGetTableEntry(RESOURCE_PINK_PALETTE);
                    break;
                case BURST_SHOWER_MODE_PETRA:
                    palette = syResourceGetTableEntry(RESOURCE_BLAST_SHEET);
                    break;
                case BURST_SHOWER_MODE_AGING_GAS:
                    palette = syResourceGetTableEntry(RESOURCE_GREY_PALETTE_A);
                    break;
                case BURST_SHOWER_MODE_FIRE_DANCE:
                    palette =
                        syResourceGetTableEntry(RESOURCE_ORANGE_PALETTE_B);
                    break;
                default:
                    palette =
                        syResourceGetTableEntry(RESOURCE_MARS_DJINN_SHEET);
                    break;
            }
            if (palette != NULL)
                syWordsCopy((void *)BG_PLTT, palette, SHEET_PALETTE_BYTES);
        }
    }

    // The trail: none for the rock modes, else halved or to 3/4.
    if (mode == BURST_SHOWER_MODE_SAND_BREATH
        || mode == BURST_SHOWER_MODE_BLACK_ICE
        || mode == BURST_SHOWER_MODE_GRAVEL_BLOW)
    {
        EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_CLEAR, 0);
    }
    else if (mode == BURST_SHOWER_MODE_FACES || mode == BURST_SHOWER_MODE_FUGUE
             || mode == BURST_SHOWER_MODE_DJINNFEST
             || mode == BURST_SHOWER_MODE_HEAT_KISS
             || mode == BURST_SHOWER_MODE_FIRE_DANCE_PHOENIX
             || mode == BURST_SHOWER_MODE_CHAR)
    {
        EFFECT_SET_TRANSFER(state, CANVAS_COPY_AND_FADE, CANVAS_FADE_HALF);
    }
    else
    {
        EFFECT_SET_TRANSFER(
            state, CANVAS_COPY_AND_FADE, CANVAS_FADE_THREE_QUARTERS);
    }
    sySetEvent(btEffectTransferCanvas, EVENT_PASS_VBLANK);
    EFFECT_FREE_PARTICLES(i, state->particles, 64);
    {
        Sint32        showerTicks;
        SCREEN_POINT *user;
        Sint32        k;
        if (mode == BURST_SHOWER_MODE_PETRA
            || mode == BURST_SHOWER_MODE_FIRE_DANCE
            || mode == BURST_SHOWER_MODE_DESERT_GASP)
            showerTicks = 32;
        else if (mode == BURST_SHOWER_MODE_GRAVEL_BLOW)
            showerTicks = 64;
        else if (mode == BURST_SHOWER_MODE_HEAT_KISS)
            showerTicks = 48;
        else
            showerTicks = 56;

        // Where the shots leave from, and where the targets are.
        btEffectPosProjectSprite(args->user, user = &userPos);
        for (i = 0; i != args->targetCount; i++)
            btEffectPosProjectScaledBattler(args->targets[i], &targets[i]);
        if (mode == BURST_SHOWER_MODE_TOXIC_BREATH
            || mode == BURST_SHOWER_MODE_BLACK_ICE)
        {
            if (args->side == EFFECT_SIDE_ENEMIES)
                user->x -= 24;
            else
                user->x += 24;
        }
        if (mode == BURST_SHOWER_MODE_GRAVEL_BLOW)
        {
            if (args->side == EFFECT_SIDE_ENEMIES)
                user->x -= 48;
            else
                user->x += 48;
        }
        if (mode == BURST_SHOWER_MODE_DARKSOL_GASP)
        {
            if (args->side == EFFECT_SIDE_ENEMIES)
                user->x -= 16;
            else
                user->x += 16;
            user->y -= 40;
        }
        if (mode == BURST_SHOWER_MODE_TYPHOON_BLOW)
        {
            if (args->side == EFFECT_SIDE_ENEMIES)
                user->x -= 32;
            else
                user->x += 32;
        }
        if (mode == BURST_SHOWER_MODE_PINK)
            user->y -= 16;
        if (mode == BURST_SHOWER_MODE_PETRA)
            user->y -= 40;
        if (mode == BURST_SHOWER_MODE_CHAR)
            user->y -= 48;
        if (mode == BURST_SHOWER_MODE_FURY)
            user->y -= 40;
        if (mode == BURST_SHOWER_MODE_FUGUE)
            user->y -= 40;
        if (mode == BURST_SHOWER_MODE_DJINNFEST)
            user->y -= 16;
        if (mode == BURST_SHOWER_MODE_FIRE_DANCE_PHOENIX)
            user->y -= 16;
        if (mode == BURST_SHOWER_MODE_AGING_GAS)
        {
            user->y -= 24;
            for (i = 0; i != args->targetCount; i++)
                targets[i].y += 80;
        }
        if (mode == BURST_SHOWER_MODE_DJINNI)
        {
            if (args->side == EFFECT_SIDE_PARTY)
                user->x += 28;
            else
                user->x -= 28;
        }
        if (mode == BURST_SHOWER_MODE_FACES)
        {
            if (args->side == EFFECT_SIDE_PARTY)
                user->x += 16;
            else
                user->x -= 16;
        }
        if (mode == BURST_SHOWER_MODE_LIGHTNING
            || mode == BURST_SHOWER_MODE_STORM_BREATH_STRONG)
        {
            user->x /= 3;
            if (mode == BURST_SHOWER_MODE_STORM_BREATH_STRONG)
                user->y -= 16;
            REG_BG2PA = Q_8_8(1) / 3; // three times as wide
        }

        // Aging Gas: motes burst from the middle of the first target.
        if (mode == BURST_SHOWER_MODE_AGING_GAS)
        {
            MOTION_OBJECT *object;
            Sint32         half;

            object = btObjectGetStub(args->targets[0])->object;
            half   = btUnitGetEffectHeightStub(args->targets[0]) / 2;
            for (i = 0; i != AGING_GAS_MOTES; i++)
            {
                PARTICLE *mote = &PARTICLES[i];

                SET_POSITION(mote, object->x, object->y + half, object->z);
                mote->velocityX = ((syRandom() & 0xff) - 128) << 10;
                mote->velocityY = ((syRandom() & 0xff) - 128) << 10;
                mote->velocityZ = ((syRandom() & 0xff) - 128) << 10;
                mote->variant   = 0;
            }
        }

        for (tick = 0; tick != showerTicks; tick++)
        {
            target = tick % args->targetCount;

            // Fade out over the last eight ticks.
            if (tick >= showerTicks - 8)
                REG_BLDALPHA = EFFECT_BLEND_CANVAS(-((tick - showerTicks) * 2));
            if (mode == BURST_SHOWER_MODE_PETRA && tick > 15)
                btEffectStepPaletteToResource(RESOURCE_CYAN_PALETTE);
            if (mode == BURST_SHOWER_MODE_AGING_GAS && tick > 31)
                btEffectStepPaletteToResource(RESOURCE_BLAST_SHEET);
            if (tick == 4)
            {
                if (mode == BURST_SHOWER_MODE_FUGUE
                    || mode == BURST_SHOWER_MODE_DJINNFEST)
                    sySoundPlayStub(MUS_VERY_LUCKY);
                else
                    sySoundPlayStub(SE_WHOOSH);
            }
            if (mode == BURST_SHOWER_MODE_PETRA)
            {
                // Petra shows no damage during the shower.
            }
            else if (mode == BURST_SHOWER_MODE_GREY)
            {
                // Dark Breath's tick 60 is past its 56, so its damage shows
                // only once the shower has ended.
                if (tick == 60)
                    EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);
            }
            else if (mode == BURST_SHOWER_MODE_CHAR)
            {
                if (tick == 48)
                    EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);
            }
            else if (tick == 24)
            {
                EFFECT_SHOW_DAMAGE(SE_HEAVY_IMPACT);
            }

            // The Djinni sways, and after tick 56 would rise two pixels a tick.
            // Only a Djinni's cast brings a prelude here (Petra, Char, Fury,
            // Fugue), and none of their showers runs past tick 55, so the rise
            // is never seen: only Gravel Blow's 64 ticks would reach it.
            if (args->prelude == 1)
            {
                Sint32 x = (FIXEDtoINT(-sySin(tick * (TRIG_TURN / 32)) * 4))
                         + origin[0] / 2 - SMALL_DJINNI_WIDTH / 2;
                Sint32 y = (FIXEDtoINT(syCos(tick * (TRIG_TURN / 32)) * 2))
                         + origin[1] - 24;

                if (tick > 56)
                    y = y - tick * 2 + 112;
                // Drawn twice over its first four ticks, so that it appears
                // brighter.
                if (tick <= 3)
                    pair[1](canvas,
                            state->sheet + BURST_SHOWER_DJINNI,
                            x,
                            y,
                            SMALL_DJINNI_WIDTH,
                            SMALL_DJINNI_HEIGHT);
                pair[1](canvas,
                        state->sheet + BURST_SHOWER_DJINNI,
                        x,
                        y,
                        SMALL_DJINNI_WIDTH,
                        SMALL_DJINNI_HEIGHT);
            }

            if (mode == BURST_SHOWER_MODE_LIGHTNING
                || mode == BURST_SHOWER_MODE_STORM_BREATH_STRONG)
            {
                // One big picture at the user, three ticks a picture.
                if (args->side == EFFECT_SIDE_PARTY)
                    pair[0](canvas,
                            state->sheet + BURST_SHOWER_PICTURE
                                + tick / 3 % 3 * VIOLET_LIGHTNING_BYTES,
                            user->x - 2,
                            user->y - 32,
                            VIOLET_LIGHTNING_WIDTH,
                            VIOLET_LIGHTNING_HEIGHT);
                else
                    pair[0](canvas,
                            state->sheet + BURST_SHOWER_PICTURE
                                + tick / 3 % 3 * VIOLET_LIGHTNING_BYTES,
                            user->x - 70,
                            user->y - 32,
                            VIOLET_LIGHTNING_WIDTH,
                            VIOLET_LIGHTNING_HEIGHT);
            }
            else
            {
                // Launch a shot at a point near this tick's target.
                aim.x = targets[target].x + (syRandom() & 31) - 16;
                if (mode == BURST_SHOWER_MODE_FUGUE
                    || mode == BURST_SHOWER_MODE_DJINNFEST
                    || mode == BURST_SHOWER_MODE_FIRE_DANCE_PHOENIX)
                    aim.y = targets[target].y + (syRandom() & 127) - 32;
                else if (mode == BURST_SHOWER_MODE_TOXIC_BREATH
                         || mode == BURST_SHOWER_MODE_BLACK_ICE
                         || mode == BURST_SHOWER_MODE_HEAT_KISS
                         || mode == BURST_SHOWER_MODE_GRAVEL_BLOW
                         || mode == BURST_SHOWER_MODE_DARKSOL_GASP
                         || mode == BURST_SHOWER_MODE_FURY
                         || mode == BURST_SHOWER_MODE_TYPHOON_BLOW)
                    aim.y = targets[target].y + (syRandom() & 127) - 64;
                else if (mode == BURST_SHOWER_MODE_CHAR)
                    aim.y = targets[target].y + syRandom() % 96 - 32;
                else if (mode == BURST_SHOWER_MODE_FIRE_DANCE)
                {
                    // The random height is thrown away; Fire Dance's shots
                    // weave.
                    aim.y = targets[target].y + (syRandom() & 255) - 192;
                    aim.y = targets[target].y
                          + (FIXEDtoINT(sySin(tick * (TRIG_TURN / 16)) << 8))
                          - 128;
                }
                else
                    aim.y = targets[target].y + (syRandom() & 63) - 16;
                launchTicks = AGING_GAS_BURSTS;
                if (mode != BURST_SHOWER_MODE_AGING_GAS)
                    launchTicks = BURST_SHOWER_BURSTS;
                if (tick < launchTicks)
                {
                    PARTICLE *shot = &state->particles[tick];
                    // the canvas is half as wide
                    Sint32    x    = user->x * (toFIXED(1) / 2);
                    Sint32    y;
                    Sint32    dx;
                    Sint32    dy;

                    shot->x         = x;
                    y               = toFIXED(user->y);
                    shot->y         = y;
                    dx              = aim.x - user->x;
                    shot->velocityX = dx * (toFIXED(1) / 32);
                    dy              = aim.y - user->y;
                    shot->velocityY = dy * (toFIXED(1) / 32);
                    shot->x         = x + dx * (toFIXED(1) / 16);
                    shot->y         = y + dy * (toFIXED(1) / 16);
                    shot->variant   = 0;
                }
            }

            // Draw and move the shots in flight.
            for (i = 0; i != ARRAY_COUNT(state->particles); i++)
            {
                PARTICLE *shot = &state->particles[i];
                Sint32    age  = shot->variant;
                Sint32    picture;

                if (age < 0)
                    continue;
                if (mode == BURST_SHOWER_MODE_FACES
                    || mode == BURST_SHOWER_MODE_DARKSOL_GASP)
                {
                    // Never true here: Fury takes the branch below.
                    if (mode == BURST_SHOWER_MODE_FURY && (i & 1))
                        continue;
                    if (age > 7)
                        pair[args->side](
                            canvas,
                            state->sheet + BURST_SHOWER_PICTURE,
                            FIXED_INTEGER_PART(shot->x) - DEMON_FACE_WIDTH / 2,
                            FIXED_INTEGER_PART(shot->y) - DEMON_FACE_HEIGHT / 2,
                            DEMON_FACE_WIDTH,
                            DEMON_FACE_HEIGHT);
                }
                else if (mode == BURST_SHOWER_MODE_FURY)
                {
                    if (i & 1)
                        continue;
                    if (age > 2)
                        pair[0](
                            canvas,
                            state->sheet + BURST_SHOWER_PICTURE,
                            FIXED_INTEGER_PART(shot->x) - DEMON_FACE_WIDTH / 2,
                            FIXED_INTEGER_PART(shot->y) - DEMON_FACE_HEIGHT / 2,
                            DEMON_FACE_WIDTH,
                            DEMON_FACE_HEIGHT);
                }
                else if (mode == BURST_SHOWER_MODE_TOXIC_BREATH
                         || mode == BURST_SHOWER_MODE_TYPHOON_BLOW)
                {
                    if (age > 1)
                        pair[0](
                            canvas,
                            state->sheet + BURST_SHOWER_BUBBLE,
                            FIXED_INTEGER_PART(shot->x) - BLUE_BUBBLE_WIDTH / 2,
                            FIXED_INTEGER_PART(shot->y) - BLUE_BUBBLE_HEIGHT,
                            BLUE_BUBBLE_WIDTH,
                            BLUE_BUBBLE_HEIGHT * 2);
                }
                else if (mode == BURST_SHOWER_MODE_FUGUE
                         || mode == BURST_SHOWER_MODE_DJINNFEST)
                {
                    picture = i / 2 % 3;

                    // Every other shot, wobbling up and down.
                    if (i & 1)
                    {
                        Sint32 y =
                            shot->y
                            + (sySin((i * 2 + tick) * (TRIG_TURN / 32)) << 5);

                        pair[1](
                            canvas,
                            state->sheet + picture * PICTURE_BYTES(MUSIC_NOTE),
                            FIXED_INTEGER_PART(shot->x) - MUSIC_NOTE_WIDTH / 2,
                            FIXEDtoINT(y) - MUSIC_NOTE_HEIGHT / 2,
                            MUSIC_NOTE_WIDTH,
                            MUSIC_NOTE_HEIGHT);
                    }
                }
                else if (mode == BURST_SHOWER_MODE_GRAVEL_BLOW)
                {
                    Sint32       picture      = i % 5 * 3 + age % 3;
                    Uint32       width        = SpireShardWidths[picture];
                    Sint32       x            = FIXED_INTEGER_PART(shot->x);
                    Uint32       half         = width >> 1;
                    const Uint8 *shardHeights = SpireShardHeights;
                    Uint32       height;
                    Sint32       y;
                    x      -= half;
                    height  = shardHeights[picture];
                    y       = FIXED_INTEGER_PART(shot->y) - (height >> 1);

                    pair[0](canvas,
                            state->sheet + SpireShardPictures[picture]
                                + BURST_SHOWER_ROCK_SHARDS,
                            x,
                            y,
                            width,
                            height);
                }
                else if (mode == BURST_SHOWER_MODE_FIRE_DANCE_PHOENIX)
                {
                    FIXED  wobble = sySin((i * 2 + tick) * (TRIG_TURN / 32));
                    Sint32 y;
                    picture = age >> 2;
                    y       = FIXEDtoINT(shot->y + (wobble << 5));

                    pair[1](canvas,
                            state->sheet + picture * PICTURE_BYTES(SMOKE_PUFF),
                            FIXED_INTEGER_PART(shot->x) - SMOKE_PUFF_WIDTH / 2,
                            y - SMOKE_PUFF_HEIGHT / 2,
                            SMOKE_PUFF_WIDTH,
                            SMOKE_PUFF_HEIGHT);
                }
                else if (mode == BURST_SHOWER_MODE_HEAT_KISS)
                {
                    if (age > 1)
                        pair[0](canvas,
                                state->sheet,
                                FIXED_INTEGER_PART(shot->x) - HEART_WIDTH / 2,
                                FIXED_INTEGER_PART(shot->y) - HEART_HEIGHT / 2,
                                HEART_WIDTH,
                                HEART_HEIGHT);
                }
                else if (mode == BURST_SHOWER_MODE_DJINNI)
                {
                    if (age > 5)
                        pair[0](canvas,
                                state->sheet + BURST_SHOWER_PICTURE
                                    + age / 4 * PICTURE_BYTES(FLASH_BURST),
                                FIXED_INTEGER_PART(shot->x)
                                    - FLASH_BURST_WIDTH / 2,
                                FIXED_INTEGER_PART(shot->y)
                                    - FLASH_BURST_HEIGHT / 2,
                                FLASH_BURST_WIDTH,
                                FLASH_BURST_HEIGHT);
                }
                else if (mode == BURST_SHOWER_MODE_CHAR)
                {
                    if (age > 1)
                        pair[1](
                            canvas,
                            state->sheet + BURST_SHOWER_PICTURE
                                + age / 4 * PICTURE_BYTES(SMOKE_PUFF),
                            FIXED_INTEGER_PART(shot->x) - SMOKE_PUFF_WIDTH / 2,
                            FIXED_INTEGER_PART(shot->y) - SMOKE_PUFF_HEIGHT / 2,
                            SMOKE_PUFF_WIDTH,
                            SMOKE_PUFF_HEIGHT);
                }
                else if (mode != BURST_SHOWER_MODE_LIGHTNING)
                {
                    if (age > 1)
                        pair[0](canvas,
                                state->sheet + BURST_SHOWER_PICTURE
                                    + age / 4 * PICTURE_BYTES(FLASH_BURST),
                                FIXED_INTEGER_PART(shot->x)
                                    - FLASH_BURST_WIDTH / 2,
                                FIXED_INTEGER_PART(shot->y)
                                    - FLASH_BURST_HEIGHT / 2,
                                FLASH_BURST_WIDTH,
                                FLASH_BURST_HEIGHT);
                }
                shot->x += shot->velocityX;
                shot->y += shot->velocityY;
                if (mode == BURST_SHOWER_MODE_AGING_GAS)
                    shot->velocityY -= toFIXED(1) / 4;
                shot->variant++;
                if (mode == BURST_SHOWER_MODE_FUGUE
                    || mode == BURST_SHOWER_MODE_DJINNFEST)
                {
                    if (shot->variant == BURST_SHOWER_NOTE_LIFE)
                        shot->variant = -1;
                }
                else if (shot->variant == BURST_SHOWER_BURST_LIFE)
                {
                    shot->variant = -1;
                }
            }

            // Char: three glints a tick around each target being hit.
            if (mode == BURST_SHOWER_MODE_CHAR)
            {
                for (i = 0; i != args->targetCount; i++)
                {
                    if (tick >= i * 4 + 16 && tick < showerTicks - 8)
                    {
                        for (k = 0; k != 3; k++)
                        {
                            Sint32 picture = i & 3;
                            Sint32 angle;
                            Sint32 x;
                            Sint32 y;
                            Uint32 flip;

                            angle  = syRandom() & TRIG_ANGLE_MASK;
                            x      = FIXEDtoINT(sySin(angle) << 4);
                            x     += targets[i].x / 2;
                            x -= BattleEffectGlintPictureWidths[picture] >> 1;
                            y  = FIXEDtoINT(syCos(angle) << 4);
                            y += targets[i].y;
                            y -= BattleEffectGlintPictureHeights[picture] >> 1;

                            EFFECT_RELEASE_BLITTERS();
                            flip = syRandom();
                            EFFECT_LOAD_BLITTER(HEAP_SLOT_RAM_CODE_PAIRED,
                                                BurstShowerGlintFlips[flip & 3]
                                                    | EFFECT_CLIP_BOUNDS,
                                                BLITTER_ADDITIVE);
                            (RamHeapSlots->ramCodePaired)(
                                canvas,
                                state->sheet
                                    + BattleEffectGlintPictures[picture],
                                x,
                                y,
                                BattleEffectGlintPictureWidths[picture],
                                BattleEffectGlintPictureHeights[picture]);
                            syHeapSlotRelease(HEAP_SLOT_RAM_CODE_PAIRED);
                            btEffectBuildCanvasBlitters(args->side, pair);
                        }
                    }
                }
            }

            // The hits.
            if (mode == BURST_SHOWER_MODE_FUGUE
                || mode == BURST_SHOWER_MODE_DJINNFEST)
            {
                // The notes hit no one during the shower.
            }
            else if (mode == BURST_SHOWER_MODE_LIGHTNING
                     || mode == BURST_SHOWER_MODE_STORM_BREATH_STRONG)
            {
                for (i = 0; i != args->targetCount; i++)
                {
                    if (tick >= i * 4 + 2 && (tick & 7) == i)
                    {
                        state->shakeFrame = 8;
                        btEffectTintBattler(args->targets[i],
                                            SPRITE_COLOR_WHITE,
                                            POSE_DAMAGE,
                                            i,
                                            4);
                    }
                }
            }
            else if (mode == BURST_SHOWER_MODE_AGING_GAS)
            {
                if (tick == 18)
                {
                    state->shakeFrame = 4;
                    btEffectTintBattler(args->targets[0],
                                        SPRITE_COLOR_WHITE,
                                        POSE_DAMAGE,
                                        0,
                                        4);
                }
                if (tick == 46)
                    btEffectTintBattler(args->user,
                                        SPRITE_COLOR_WHITE,
                                        TINT_KEEP,
                                        TINT_KEEP,
                                        0);
                if (tick == 54)
                    btEffectTintBattler(args->user,
                                        SPRITE_COLOR_NORMAL,
                                        TINT_KEEP,
                                        TINT_KEEP,
                                        0);
            }
            else if (mode == BURST_SHOWER_MODE_PETRA)
            {
                if (tick == 20)
                {
                    for (i = 0; i != args->targetCount; i++)
                        btEffectTintBattler(args->targets[i],
                                            SPRITE_COLOR_GREY,
                                            POSE_DAMAGE,
                                            i,
                                            60);
                }
            }
            else
            {
                for (i = 0; i != args->targetCount; i++)
                {
                    if (tick >= i * 4 + 16 && tick < showerTicks - 8
                        && (tick & 3) == i)
                    {
                        state->shakeFrame = 8;
                        if (mode == BURST_SHOWER_MODE_GREY)
                            btEffectTintBattler(args->targets[i],
                                                SPRITE_COLOR_BLACK,
                                                POSE_DAMAGE,
                                                i,
                                                3);
                        else
                            btEffectTintBattler(args->targets[i],
                                                SPRITE_COLOR_WHITE,
                                                POSE_DAMAGE,
                                                i,
                                                3);
                        if (mode != BURST_SHOWER_MODE_FIRE_DANCE
                            && mode != BURST_SHOWER_MODE_DESERT_GASP)
                            btEffectStartActorMotion(args->targets[i],
                                                     1,
                                                     toFIXED(1),
                                                     toFIXED(4),
                                                     toFIXED(2),
                                                     tick + 100);
                    }
                }
            }

            // Aging Gas: from tick 16 the motes are drawn into the user, and go
            // out once past it.
            if (mode == BURST_SHOWER_MODE_AGING_GAS && tick > 15)
            {
                MOTION_OBJECT *object;
                Sint32         half;
                BATTLE_CAMERA *camera;

                object = btObjectGetStub(args->user)->object;
                half   = btUnitGetEffectHeightStub(args->user) / 2;
                camera = RamHeapSlots->cameraState;
                syInitMatrix();
                syLookAtLoad(camera->eye, camera->focus);
                for (i = 0; i != AGING_GAS_DRAWN_MOTES; i++)
                {
                    PARTICLE *mote   = &PARTICLES[i];
                    Sint32    height = 12;

                    if (mote->variant >= 0)
                    {
                        btEffectPosProjectPoint((Sint32 *)mote, &screen);
                        screen.x >>= 1;
                        pair[0](canvas,
                                sheet + BattleEffectMotePictures[5],
                                screen.x - 3,
                                screen.y - height / 2,
                                6,
                                height);
                        btParticleAdvanceWithGravity3D(mote, 62, 0);
                        if (tick > i + 16)
                        {
                            Sint32 dx = (object->x - mote->x) >> 7;
                            Sint32 dy = (object->y + half - mote->y) >> 8;
                            Sint32 dz = (object->z - mote->z) >> 8;

                            mote->velocityX += dx;
                            mote->velocityY += dy;
                            mote->velocityZ += dz;
                            if ((object->x < 0 ? -object->x : object->x)
                                < (mote->x < 0 ? -mote->x : mote->x))
                                mote->variant = -1;
                        }
                    }
                }
            }
            btCameraShake(4, 4);
            if (mode != BURST_SHOWER_MODE_GREY)
                btEffectCountDownBattlerTints();
            EFFECT_PRESENT_CANVAS(state);
        }

        syCloseEvent(btEffectTransferCanvas);
        EFFECT_RELEASE_BLITTERS();
        if (mode == BURST_SHOWER_MODE_FIRE_DANCE
            || mode == BURST_SHOWER_MODE_DESERT_GASP
            || mode == BURST_SHOWER_MODE_HEAT_KISS)
        {
            // Hand over to the canvas effect: clear both canvases first.
            syWordsClear((void *)BG_CHAR_BLOCK(1), CANVAS_VIEW_BYTES);
            syWordsClear(canvas, CANVAS_VIEW_BYTES);
            args->prelude = 0;
            syCloseEvent(btEffectDarkenBackgroundStep);
            if (mode == BURST_SHOWER_MODE_DESERT_GASP)
                btEffectRunImpair(args);
            else
                btEffectRunDull(args);
        }
        else
        {
            btEffectEndCanvasLayer();
        }
    }
}

#undef VIOLET_LIGHTNING_WIDTH
#undef VIOLET_LIGHTNING_HEIGHT
#undef VIOLET_LIGHTNING_BYTES
#undef MUSIC_NOTE_WIDTH
#undef MUSIC_NOTE_HEIGHT
#undef MUSIC_NOTE_COUNT
#undef DEMON_FACE_WIDTH
#undef DEMON_FACE_HEIGHT
#undef MUSIC_NOTE_DIMMING
#undef FLASH_BURST_HOLES
#undef SMOKE_PUFF_HOLES
#undef BURST_SHOWER_BURSTS
#undef BURST_SHOWER_BURST_LIFE
#undef BURST_SHOWER_NOTE_LIFE
#undef AGING_GAS_BURSTS
#undef AGING_GAS_MOTES
#undef AGING_GAS_DRAWN_MOTES
