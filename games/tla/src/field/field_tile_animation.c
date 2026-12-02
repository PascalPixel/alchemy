// World map tile preloading and still image, and timed map changes: the map
// animations, the blend script, the palette cycle and the World Map region
// tint. Part of field.c.

#include "graphics/palette_cycles.h"

// A tileset animation script's commands, a halfword each where a source tile
// would stand (fdTilesetAnimationUpdate and fdTilesetAnimationStartAll).

#define TILESET_ANIM_LOOP                  0xffff // back to the start of the script
#define TILESET_ANIM_OPCODE_MASK           0xff00 // the high byte: the command
#define TILESET_ANIM_JUMP                  0xfe00 // low byte: the halfword pair to jump to
#define TILESET_ANIM_STOP                  0xff // TILESET_ANIM_JUMP's low byte to stop
#define TILESET_ANIM_ARGUMENT_MASK         0xff // the low byte: the command's argument

// A layout with wide tiles animates 64-byte (256-colour) tiles in char block 2;
// others animate 16-colour ones in char block 1.
#define TILESET_ANIM_WIDE_TILE_BYTES       (TILE_SIZE_4BPP * 2)

// Marker command and flags; a marker comes before an animation's script.
#define TILESET_ANIM_MARKER                0xfd00 // low four bits: the animation it starts
#define TILESET_ANIM_MARKER_PAUSED         0x80 // a marker's bit: start it paused
#define TILESET_ANIM_MARKER_ANIMATION_MASK 0xf // a marker's animation

// The first source tile read from MapGridAnimationTiles rather than VRAM, for
// 32-byte and for 64-byte (wide) tiles: both bases put it at its start.
#define TILESET_ANIM_RAM_TILE              1536
#define TILESET_ANIM_RAM_WIDE_TILE         512

// The blend script's other commands (fdBlendScriptRun; BLEND_SCRIPT_LOOP and
// BLEND_SCRIPT_JUMP are map_grid.h's): as the tileset animations', and a BLDCNT
// value, told apart by its top four bits.
#define BLEND_SCRIPT_OPCODE_MASK           0xff00
#define BLEND_SCRIPT_STOP                  0xff
#define BLEND_SCRIPT_ARGUMENT_MASK         0xff
#define BLEND_SCRIPT_BLDCNT_MASK           0xf000
#define BLEND_SCRIPT_BLDCNT                (BLDCNT_TGT2_OBJ | BLDCNT_TGT2_BD)

// A world map collision tile: 4 by 4 values of 4 bits, each for 4 by 4 pixels,
// in 8 bytes. The collision buffer holds the 256 tiles of the lower layer's,
// then the upper layer's.
#define WORLD_MAP_COLLISION_TILE_BYTES     8
#define WORLD_MAP_COLLISION_TILES          256

// The last world map collision the flying ship crosses once it is up, counting
// on from the sea and the shallows (fdWorldMapIsFlyable); of the collisions
// after it, only 10 lets it over.
#define WORLD_MAP_COLLISION_FLYABLE_LAST   8

// The ticks a world map graphics set takes to reload, one step a tick, counted
// down from this: its palette, animations and shapes, then each tile set
// decoded and copied to VRAM.
#define WORLD_MAP_RELOAD_STEPS             12

// Loads the first of the 2x2 world map tiles around the player that is not
// shown yet (at most one a tick), without drawing it. When the region under the
// party picks another graphics set, reloads that set over the next
// WORLD_MAP_RELOAD_STEPS ticks, unless a screen transition is running.
void fdWorldMapPreloadCurrentTileBlock(void)
{
    WORLD_MAP_VIEW     *perspective = (WORLD_MAP_VIEW *)RamHeapSlots->mapGrid;
    Sint32              x           = 0;
    Sint32              y           = 0;
    Sint32              firstQuarterX;
    Sint32              firstQuarterY;
    Sint32              layer;
    Sint32              row;
    Sint32              column;
    Sint32              tile;
    WORLD_MAP_METATILE *block;
    const Uint32       *resources;
    Sint32              value;
    Uint8              *buf;

    if (perspective->origin != NULL)
    {
        Sint32 *p = perspective->origin;

        x         = *p++;
        y         = p[1];
    }
    firstQuarterX = WORLD_MAP_TILE(x - toFIXED(256));
    firstQuarterY = WORLD_MAP_TILE(y - toFIXED(320));
    for (layer = 0; layer <= 1; layer++)
    {
        for (row = 0; row <= 1; row++)
        {
            for (column = 0; column <= 1; column++)
            {
                tile  = WORLD_MAP_TILE_INDEX(firstQuarterX + column,
                                            firstQuarterY + row);
                tile  = perspective->tileIds[tile];
                tile += layer * WORLD_MAP_LAYER_TILES;
                if (fdWorldMapWriteLayerMetatileTile(layer,
                                                     firstQuarterX + column,
                                                     firstQuarterY + row,
                                                     tile,
                                                     0)
                    != 0)
                    return;
            }
        }
    }
    block = (WORLD_MAP_METATILE *)RamMapBlocks
          + (((x / toFIXED(WORLD_MAP_METATILE_PIXELS))
              & (WORLD_MAP_VIEW_METATILES - 1))
             + (((y / toFIXED(WORLD_MAP_METATILE_PIXELS))
                 & (WORLD_MAP_VIEW_METATILES - 1))
                * WORLD_MAP_VIEW_METATILES));
    fdWorldMapUpdateRegionTint(block->region, 1);
    value     = block->region;
    resources = WorldMapGraphicsResources[fdWorldMapGetRegionGroupGraphics(
        value / WORLD_MAP_REGION_GROUP)];
    if (resources != perspective->resources)
    {
        perspective->resources   = resources;
        perspective->reloadSteps = WORLD_MAP_RELOAD_STEPS;
    }
    value = fdScreenTransitionIsScanlineActiveStub();
    if (perspective->reloadSteps == 0)
        return;
    if (value != 0)
        return;
    buf = slHeapAllocate(BG_PLTT_SIZE);
    switch (perspective->reloadSteps)
    {
        case WORLD_MAP_RELOAD_STEPS:
        {
            Sint16 backdropColor = *(Sint16 *)BG_PLTT;

            slDecompressByteLZ(
                slResourceGetTableEntry(resources[WORLD_MAP_SET_PALETTE]), buf);
            *(Sint16 *)buf = backdropColor;
            slDMAXCopy(buf,
                       (void *)BG_PLTT,
                       DMA_COPY_WORDS(PALETTE_FADE_BG_COLORS / 2),
                       REG_DMA3);
            {
                Uint8 *animation = MAPGRID_ANIMATION_SCRIPT;
                fdPaletteFadeLoadPaletteStub(buf);
                slDecompressTaggedLZ(
                    slResourceGetTableEntry(resources[WORLD_MAP_SET_ANIMATION]),
                    animation);
                fdTilesetAnimationStartAll((const Uint16 *)animation);
            }
            slDecompressTaggedLZ(
                slResourceGetTableEntry(
                    resources[WORLD_MAP_SET_METATILE_ATTRIBUTES]),
                MapGridShapes);
            break;
        }
        case 11:
            slDecompressTaggedLZ(
                slResourceGetTableEntry(resources[WORLD_MAP_SET_TILES_1]),
                BgTileBuffer);
            break;
        case 10:
            slDMAXCopy(BgTileBuffer,
                       (void *)BG_CHAR_BLOCK(2),
                       DMA_COPY_WORDS(WORLD_MAP_TILE_SET_BYTES / 4),
                       REG_DMA3);
            break;
        case 9:
            slDecompressTaggedLZ(
                slResourceGetTableEntry(resources[WORLD_MAP_SET_TILES_2]),
                WORLD_MAP_TILE_SET(1));
            break;
        case 8:
            slDMAXCopy(WORLD_MAP_TILE_SET(1),
                       (void *)(BG_CHAR_BLOCK(2) + WORLD_MAP_TILE_SET_BYTES),
                       DMA_COPY_WORDS(WORLD_MAP_TILE_SET_BYTES / 4),
                       REG_DMA3);
            break;
        case 7:
            slDecompressTaggedLZ(
                slResourceGetTableEntry(resources[WORLD_MAP_SET_TILES_3]),
                WORLD_MAP_TILE_SET(2));
            break;
        case 6:
            slDMAXCopy(WORLD_MAP_TILE_SET(2),
                       (void *)BG_CHAR_BLOCK(3),
                       DMA_COPY_WORDS(WORLD_MAP_TILE_SET_BYTES / 4),
                       REG_DMA3);
            break;
        case 5:
            slDecompressTaggedLZ(
                slResourceGetTableEntry(resources[WORLD_MAP_SET_TILES_4]),
                WORLD_MAP_TILE_SET(3));
            break;
        case 4:
            slDMAXCopy(WORLD_MAP_TILE_SET(3),
                       (void *)(BG_CHAR_BLOCK(3) + WORLD_MAP_TILE_SET_BYTES),
                       DMA_COPY_WORDS(WORLD_MAP_TILE_SET_BYTES / 4),
                       REG_DMA3);
            break;
        case 3:
            slDecompressTaggedLZ(
                slResourceGetTableEntry(resources[WORLD_MAP_SET_TILES_5]),
                MapGridAnimationTiles);
            break;
        case 1:
            slDecompressTaggedLZ(
                slResourceGetTableEntry(resources[WORLD_MAP_SET_TILES_6]),
                &WorldMapStateWork);
            break;
    }
    perspective->reloadSteps--;
    slHeapRelease(buf);
}

// VBlank: shows BG1 and copies the decoded picture's tiles into VRAM.
void fdWorldMapPresentStillImage(void)
{
    IO_WRITE16(BGCNT_PRIORITY(3) | BGCNT_CHAR_BASE(2) | BGCNT_SCREEN_BASE(8)
                   | BGCNT_WRAP | BGCNT_SIZE(2),
               &REG_BG3CNT);
    IO_WRITE16(BGCNT_PRIORITY(3) | BGCNT_CHAR_BASE(3) | BGCNT_SCREEN_BASE(10)
                   | BGCNT_WRAP | BGCNT_SIZE(2),
               &REG_BG2CNT);
    IO_WRITE16(BGCNT_PRIORITY(2) | BGCNT_256_COLORS | BGCNT_SCREEN_BASE(6),
               &REG_BG1CNT);
    slDMAXCopy(RamMapMetatileBuffer,
               BG_CHAR_BLOCK(0) + STILL_IMAGE_FIRST_TILE * TILE_SIZE_8BPP,
               DMA_COPY_WORDS(STILL_IMAGE_TILES_ACROSS * STILL_IMAGE_TILE_ROWS
                              * TILE_SIZE_8BPP / 4),
               REG_DMA3);
}

// Freezes the world map's perspective view as a still image on BG1: decodes the
// area's tiles again where a field Psynergy used their buffer, saves BG1's
// tiles, draws the current affine frame into pixels and hands the window and
// VBlank to it.
void fdWorldMapStartStillImage(void)
{
    WORLD_MAP_AFFINE_STATE *affineState = RamHeapSlots->worldMapAffine;
    WORLD_MAP_VIEW *perspective = (WORLD_MAP_VIEW *)RamHeapSlots->mapGrid;
    const Uint32   *resources;

    perspective->animationActive = 1;
    slSuspendEvent(fdTilesetAnimationUpdate);
    perspective->viewHeld = 1;
    resources             = perspective->resources;
    slDecompressTaggedLZ(
        slResourceGetTableEntry(resources[WORLD_MAP_SET_TILES_1]),
        BgTileBuffer);
    if (perspective->tileBufUsed != 0)
        slDecompressTaggedLZ(
            slResourceGetTableEntry(resources[WORLD_MAP_SET_TILES_2]),
            WORLD_MAP_TILE_SET(1));
    perspective->tileBufUsed = 0;
    slDMAXCopy((void *)BG_CHAR_BLOCK(1),
               DecodeBuffer,
               DMA_COPY_WORDS(WORLD_MAP_TILE_SET_BYTES / 4),
               REG_DMA3);
    slSynch(1);
    fdTileMapDrawRowsFromRam(affineState->pages[TickCount & 1],
                             RamMapMetatileBuffer);
    perspective->windowTop       = STILL_IMAGE_WINDOW_TOP;
    perspective->windowBottom    = STILL_IMAGE_WINDOW_BOTTOM;
    UserFunction                 = fdWorldMapPresentStillImage;
    perspective->stillImageShown = 1;
}

// VBlank: shows BG1 and copies the area's tiles back into VRAM.
void fdWorldMapEndStillImage(void)
{
    IO_WRITE16(BGCNT_PRIORITY(2) | BGCNT_CHAR_BASE(2) | BGCNT_SCREEN_BASE(8)
                   | BGCNT_WRAP | BGCNT_SIZE(2),
               &REG_BG3CNT);
    IO_WRITE16(BGCNT_PRIORITY(2) | BGCNT_CHAR_BASE(3) | BGCNT_SCREEN_BASE(10)
                   | BGCNT_WRAP | BGCNT_SIZE(2),
               &REG_BG2CNT);
    IO_WRITE16(BGCNT_PRIORITY(1) | BGCNT_SCREEN_BASE(5), &REG_BG1CNT);
    slDMAXCopy(BgTileBuffer,
               (void *)BG_CHAR_BLOCK(2),
               DMA_COPY_WORDS(4 * WORLD_MAP_TILE_SET_BYTES / 4),
               REG_DMA3);
}

// Reloads the world map area's palette and tiles after the still image, puts
// the default metatiles back and returns to the perspective view.
void fdWorldMapLoadAreaGraphics(void)
{
    WORLD_MAP_VIEW *perspective;
    const Uint32   *resources;
    Uint8          *buf;
    Sint16          backdropColor;

    perspective   = (WORLD_MAP_VIEW *)RamHeapSlots->mapGrid;
    buf           = RamMapMetatileBuffer;
    resources     = perspective->resources;
    backdropColor = *(Sint16 *)BG_PLTT;
    slDecompressByteLZ(
        slResourceGetTableEntry(resources[WORLD_MAP_SET_PALETTE]), buf);
    *(Sint16 *)buf = backdropColor;
    slDMAXCopy(buf,
               (void *)BG_PLTT,
               DMA_COPY_WORDS(PALETTE_FADE_BG_COLORS / 2),
               REG_DMA3);
    slDecompressTaggedLZ(
        slResourceGetTableEntry(resources[WORLD_MAP_SET_TILES_1]),
        BgTileBuffer);
    slDecompressTaggedLZ(
        slResourceGetTableEntry(resources[WORLD_MAP_SET_TILES_2]),
        WORLD_MAP_TILE_SET(1));
    slDecompressTaggedLZ(
        slResourceGetTableEntry(resources[WORLD_MAP_SET_TILES_3]),
        WORLD_MAP_TILE_SET(2));
    slDecompressTaggedLZ(
        slResourceGetTableEntry(resources[WORLD_MAP_SET_TILES_4]),
        WORLD_MAP_TILE_SET(3));
    slDecompressTaggedLZ(
        slResourceGetTableEntry(resources[WORLD_MAP_SET_TILES_5]),
        MapGridAnimationTiles);
    slDecompressTaggedLZ(
        slResourceGetTableEntry(resources[WORLD_MAP_SET_TILES_6]),
        &WorldMapStateWork);
    // The VBlank copies the tiles back and the next tick shows the ground; only
    // then is the still image's buffer refilled with the metatiles.
    UserFunction              = fdWorldMapEndStillImage;
    perspective->windowTop    = 0;
    perspective->windowBottom = DISPLAY_HEIGHT - 1;
    slSynch(1);
    slDecompressTaggedLZ(
        slResourceGetTableEntry(RESOURCE_DEFAULT_MAP_METATILES), buf);
    fdWorldMapUpdateCurrentTileBlock();
    perspective->animationActive = 0;
    slResumeEvent(fdTilesetAnimationUpdate);
    perspective->viewHeld        = 0;
    perspective->stillImageShown = 0;
    fdWorldMapUpdateRegionTint(perspective->tintRegion, 0);
    slSynch(1);
}

// Puts the default world map metatiles back after the still image and returns
// to the perspective view, without reloading the area's palette or tiles.
void fdWorldMapLoadDefaultMetatilesAndUpdateBlock(void)
{
    WORLD_MAP_VIEW *perspective = (WORLD_MAP_VIEW *)RamHeapSlots->mapGrid;

    UserFunction                = fdWorldMapEndStillImage;
    perspective->windowTop      = 0;
    perspective->windowBottom   = DISPLAY_HEIGHT - 1;
    slSynch(1);
    slDecompressTaggedLZ(
        slResourceGetTableEntry(RESOURCE_DEFAULT_MAP_METATILES),
        RamMapMetatileBuffer);
    fdWorldMapUpdateCurrentTileBlock();
    slResumeEvent(fdTilesetAnimationUpdate);
    slSynch(1);
}

// Each tick: runs the 16 tileset animations.
void fdTilesetAnimationUpdate(void)
{
    MAP_STATE *map = RamHeapSlots->mapGrid;
    Uint32     channelIndex;

    for (channelIndex = 0; channelIndex < ARRAY_COUNT(map->animation);
         channelIndex++)
    {
        const Uint16 *commands;
        Uint32        srcTileOrOpcode;
        Uint32        tileCount;
        Uint32        destTile;

        // A tileset animation with no script, or paused by a script, keeps its
        // place.
        if ((map->animation + channelIndex)->start == NULL
            || (map->animation + channelIndex)->paused != 0)
            continue;
        // While the wait lasts the tileset animation only counts down; when it
        // is over, commands run in this same tick until one sets a new wait or
        // stops.
    next:
        if ((map->animation + channelIndex)->timer == 0)
        {
            commands        = (map->animation + channelIndex)->cursor;
            srcTileOrOpcode = *commands++;
            if (srcTileOrOpcode == TILESET_ANIM_LOOP)
            {
                (map->animation + channelIndex)->cursor =
                    (map->animation + channelIndex)->start;
                goto next;
            }
            // TILESET_ANIM_STOP leaves the cursor on itself, so the tileset
            // animation stays stopped until it is started again;
            // TILESET_ANIM_JUMP jumps to the halfword pair its low byte names.
            if ((srcTileOrOpcode & TILESET_ANIM_OPCODE_MASK)
                == TILESET_ANIM_JUMP)
            {
                if ((srcTileOrOpcode & TILESET_ANIM_ARGUMENT_MASK)
                    == TILESET_ANIM_STOP)
                    continue;
                (map->animation + channelIndex)->cursor =
                    (map->animation + channelIndex)->start
                    + (srcTileOrOpcode & TILESET_ANIM_ARGUMENT_MASK) * 2;
                goto next;
            }
            tileCount                              = *commands++;
            destTile                               = commands[0];
            (map->animation + channelIndex)->timer = commands[1];
            // A source tile from TILESET_ANIM_RAM_TILE
            // (TILESET_ANIM_RAM_WIDE_TILE for 64-byte tiles) is read from RAM,
            // at the start of MapGridAnimationTiles.
            if (map->wideTiles == 0)
            {
                if (srcTileOrOpcode >= TILESET_ANIM_RAM_TILE)
                    slDMAXCopy(RamDecodeBuffer
                                   + srcTileOrOpcode * TILE_SIZE_4BPP,
                               BG_CHAR_BLOCK(1) + destTile * TILE_SIZE_4BPP,
                               DMA_COPY_WORDS(tileCount * (TILE_SIZE_4BPP / 4)),
                               REG_DMA3);
                else
                    slDMAXCopy(BG_CHAR_BLOCK(1)
                                   + srcTileOrOpcode * TILE_SIZE_4BPP,
                               BG_CHAR_BLOCK(1) + destTile * TILE_SIZE_4BPP,
                               DMA_COPY_WORDS(tileCount * (TILE_SIZE_4BPP / 4)),
                               REG_DMA3);
            }
            else
            {
                if (srcTileOrOpcode >= TILESET_ANIM_RAM_WIDE_TILE)
                    slDMAXCopy(
                        RamMapBlocks
                            + srcTileOrOpcode * TILESET_ANIM_WIDE_TILE_BYTES,
                        BG_CHAR_BLOCK(2)
                            + destTile * TILESET_ANIM_WIDE_TILE_BYTES,
                        DMA_COPY_WORDS(tileCount
                                       * (TILESET_ANIM_WIDE_TILE_BYTES / 4)),
                        REG_DMA3);
                else
                    slDMAXCopy(
                        BG_CHAR_BLOCK(2)
                            + srcTileOrOpcode * TILESET_ANIM_WIDE_TILE_BYTES,
                        BG_CHAR_BLOCK(2)
                            + destTile * TILESET_ANIM_WIDE_TILE_BYTES,
                        DMA_COPY_WORDS(tileCount
                                       * (TILESET_ANIM_WIDE_TILE_BYTES / 4)),
                        REG_DMA3);
            }
            // A copy with a wait of 0 lets the next command run at once.
            (map->animation + channelIndex)->cursor += 4;
            goto next;
        }
        else
        {
            (map->animation + channelIndex)->timer--;
        }
    }
}

// Resumes tileset animation channelIndex.
void fdTilesetAnimationResume(Uint32 channelIndex)
{
    MAP_STATE     *map     = RamHeapSlots->mapGrid;
    MAP_ANIMATION *channel = &map->animation[channelIndex];

    channel->paused        = 0;
}

// Pauses tileset animation channelIndex.
void fdTilesetAnimationPause(Uint32 channelIndex)
{
    MAP_STATE     *map     = RamHeapSlots->mapGrid;
    MAP_ANIMATION *channel = &map->animation[channelIndex];

    channel->paused        = 1;
}

// Starts the tileset animations a map's animation script lists: each
// TILESET_ANIM_MARKER starts the tileset animation its low four bits name there
// (paused with TILESET_ANIM_MARKER_PAUSED).
void fdTilesetAnimationStartAll(const Uint16 *script)
{
    MAP_STATE *map = RamHeapSlots->mapGrid;
    Sint32     channelsStarted;
    Uint32     marker;

    channelsStarted = 0;
    slWordsClearEntry(map->animation, sizeof(map->animation));
    // Each tileset animation's script starts just after its marker and runs on
    // through the rest of the stream; the scan steps over the halfwords between
    // markers.
    marker = *script++;
    // The stream ends at the TILESET_ANIM_LOOP every script after a marker runs
    // on to.
    while (marker != TILESET_ANIM_LOOP)
    {
        if ((marker & TILESET_ANIM_OPCODE_MASK) == TILESET_ANIM_MARKER)
        {
            MAP_ANIMATION *channel;
            Uint32 channelIndex = marker & TILESET_ANIM_MARKER_ANIMATION_MASK;
            Uint32 paused       = 0;

            if (marker & TILESET_ANIM_MARKER_PAUSED)
                paused = 1;
            channel         = &map->animation[channelIndex];
            channel->start  = script;
            channel->cursor = script;
            channel->timer  = 0;
            channel->paused = paused;
            channelsStarted++;
        }
        marker = *script++;
    }
    // A map with no tileset animations never adds the update, nor adds it
    // twice.
    if (channelsStarted != 0 && slFindEvent(fdTilesetAnimationUpdate) == -1)
        slSetEvent(fdTilesetAnimationUpdate, EVENT_PASS_TICK);
}

// Suspends the tileset animations, unless the world map's still image is shown.
void fdTilesetAnimationSuspendAll(void)
{
    if (((MAP_STATE *)RamHeapSlots->mapGrid)->animationActive == 0)
        slSuspendEvent(fdTilesetAnimationUpdate);
}

// Resumes the tileset animations, unless the world map's still image is shown.
void fdTilesetAnimationResumeAll(void)
{
    if (((MAP_STATE *)RamHeapSlots->mapGrid)->animationActive == 0)
        slResumeEvent(fdTilesetAnimationUpdate);
}

// Each tick: runs the map's blend script.
void fdBlendScriptRun(void)
{
    MAP_STATE          *map = RamHeapSlots->mapGrid;
    BLEND_SCRIPT_STATE *blend;
    Uint16             *commands;
    Uint32              instruction;
    Uint32              delayOrJumpIndex;
    Uint16              delay;

    blend = &map->blend;
    if (blend->script == 0)
        return;
    if (blend->paused != 0)
        return;

    // As with the tileset animations, commands run in one tick until a level
    // sets a wait; a BLDCNT command and the jumps take no time.
again:
    delayOrJumpIndex = blend->delay;
    delay            = delayOrJumpIndex;
    if (delay == 0)
    {
        commands    = blend->cursor;
        instruction = *commands;
        commands++;
        if (instruction == BLEND_SCRIPT_LOOP)
        {
            blend->cursor = blend->script;
            goto again;
        }

        if ((instruction & BLEND_SCRIPT_OPCODE_MASK) == BLEND_SCRIPT_JUMP)
        {
            delayOrJumpIndex = instruction & BLEND_SCRIPT_ARGUMENT_MASK;
            if (delayOrJumpIndex == BLEND_SCRIPT_STOP)
                return;
            blend->cursor = blend->script + delayOrJumpIndex * 2;
            goto again;
        }

        // A BLDCNT value is told apart by its top four bits being 3, its second
        // target's sprite and backdrop bits.
        if ((instruction & BLEND_SCRIPT_BLDCNT_MASK) == BLEND_SCRIPT_BLDCNT)
        {
            REG_BLDCNT        = instruction;
            map->blendControl = instruction;
            blend->cursor++;
            goto again;
        }

        // An alpha blend takes the level as BLDALPHA; a fade to white or black
        // takes it as BLDY.
        if ((map->blendControl & BLDCNT_EFFECT_MASK) == BLDCNT_EFFECT_BLEND)
            REG_BLDALPHA = instruction;
        else
            REG_BLDY = instruction;
        blend->delay   = commands[0];
        blend->cursor += 2;
        goto again;
    }
    // Counts the wait down by one.
    blend->delay = delayOrJumpIndex - 1;
}

// Starts a map's blend script, unless it is empty. Clears the map state's
// three-word blend state first, then adds fdBlendScriptRun as an event.
void fdBlendScriptStart(Uint16 *script)
{
    BLEND_SCRIPT_STATE *blend;
    Sint32              hasScript;
    volatile Uint32     zero;

    // A fixed-source DMA of the zero word clears script, cursor, delay and
    // paused; a script that is only its end marker leaves the blend unset.
    hasScript = 0;
    zero      = 0;
    blend     = &((MAP_STATE *)RamHeapSlots->mapGrid)->blend;
    slDMAXCopy((const void *)&zero,
               blend,
               DMA_FILL_WORDS(sizeof(*blend) / 4),
               REG_DMA3);
    if (*script != BLEND_SCRIPT_LOOP)
    {
        blend->script = script;
        blend->cursor = script;
        blend->delay  = 0;
        blend->paused = 0;
        hasScript     = 1;
    }
    if (hasScript)
        slSetEvent(fdBlendScriptRun, EVENT_PASS_TICK);
}

// Suspends the blend script; scenes reach it through fdBlendScriptSuspendStub.
void fdBlendScriptSuspend(void)
{
    slSuspendEvent(fdBlendScriptRun);
}

// Resumes the blend script, through fdBlendScriptResumeStub.
void fdBlendScriptResume(void)
{
    slResumeEvent(fdBlendScriptRun);
}

#include "palette_cycle_initialize.c"

#include "palette_cycle_add.c"

// Unused: stops the palette cycles and frees their queue
// (HEAP_SLOT_PALETTE_CYCLES).
UNUSED void fdPaletteQueueStop(void)
{
    slCloseEvent(fdPaletteCycleStep);
    slHeapSlotRelease(HEAP_SLOT_PALETTE_CYCLES);
}

// Unused: starts running the palette cycles each tick.
UNUSED void fdPaletteCycleStart(void)
{
    slSetEvent(fdPaletteCycleStep, EVENT_PASS_TICK);
}

// Each tick: advances each palette cycle whose timer has run out by one colour,
// writing the rotated colours back to the palette.
void fdPaletteCycleStep(void)
{
    PALETTE_CYCLE_STATE *paletteQueue = RamHeapSlots->paletteCycles;
    Uint8                cycleIndex;
    // BUG: four queued cycles become zero here, so none advance.
    Uint16               activeCycles = paletteQueue->count & 3;
    Uint16               rotatedColors[PALETTE_COLORS];

    for (cycleIndex = 0; cycleIndex < activeCycles; cycleIndex++)
    {
        PALETTE_CYCLE *cycle = &paletteQueue->entries[cycleIndex];
        if (cycle->timer == 0)
        {
            Uint16  rotationOffset = cycle->pos;
            Uint16  colorCount     = cycle->count;
            void   *paletteColors  = cycle->src;
            Uint16 *savedColors    = cycle->colors;
            Uint8   colorIndex;

            // Each saved colour moves rotationOffset places down, the first
            // ones wrapping round to the end.
            for (colorIndex = colorCount - rotationOffset;
                 colorIndex < colorCount;
                 colorIndex++)
                rotatedColors[colorIndex] = *savedColors++;
            for (colorIndex = 0; colorIndex < colorCount - rotationOffset;
                 colorIndex++)
                rotatedColors[colorIndex] = *savedColors++;
            slDMAXCopy(rotatedColors,
                       paletteColors,
                       DMA_COPY_HALFWORDS(colorCount),
                       REG_DMA3);
            // The next step rotates one place further, back to none after a
            // full turn, and waits delay ticks.
            rotationOffset++;
            if (rotationOffset >= colorCount)
                rotationOffset = 0;
            cycle->pos   = rotationOffset;
            cycle->timer = cycle->delay;
        }
        else
        {
            cycle->timer--;
        }
    }
}

// The encounter regions the world map is tinted in
// (WORLD_MAP_ENCOUNTER_REGION), and their tints in BLDY's sixteenths: the Sea
// of Time brightened, and the land around Kibombo darkened until the Gabomba
// ceremony ends.
#define TINT_SEA_OF_TIME_REGION 9
#define TINT_BRIGHT             12
#define TINT_KIBOMBO_REGION     18
#define TINT_DARK               6

// Tints the world map for the encounter region under the party, any region but
// the Sea of Time's and Kibombo's clearing the tint. Gradually, the tint moves
// one step every 16 ticks; at once, it jumps there. While a menu is open the
// tint stays as it is.
void fdWorldMapUpdateRegionTint(Sint32 region, Sint32 gradual)
{
    WORLD_MAP_VIEW *perspective = (WORLD_MAP_VIEW *)RamHeapSlots->mapGrid;

    if (perspective->tintRegion != region)
    {
        perspective->tintRegion = region;
        if (region == TINT_SEA_OF_TIME_REGION)
            perspective->tintTarget = TINT_BRIGHT;
        else if (region == TINT_KIBOMBO_REGION
                 && !slGameFlagGet(FLAG_GABOMBA_CEREMONY_ENDED))
            perspective->tintTarget = -TINT_DARK;
        else
            perspective->tintTarget = 0;
    }
    if (slGameFlagGet(FLAG_MENU_OPEN))
        return;
    if (gradual == 0)
    {
        perspective->tint = perspective->tintTarget;
    }
    else
    {
        region = perspective->tintTarget - perspective->tint;
        if (region == 0)
            return;
        if (TickCount & 15)
            return;
        if (region < 0)
            region = -1;
        else
            region = 1;
        perspective->tint += region;
    }
    if (perspective->tint > 0)
    {
        IO_WRITE_QUEUE_PUSH((Uint32)&REG_BLDCNT,
                            BLDCNT_TGT1_BG1 | BLDCNT_TGT1_BG2 | BLDCNT_TGT1_BG3
                                | BLDCNT_EFFECT_LIGHTEN | BLDCNT_TGT2_ALL,
                            IO_WRITE_HALFWORD);
        IO_WRITE_QUEUE_PUSH(
            (Uint32)&REG_BLDY, (Uint16)perspective->tint, IO_WRITE_HALFWORD);
    }
    else
    {
        IO_WRITE_QUEUE_PUSH((Uint32)&REG_BLDCNT,
                            BLDCNT_TGT1_BG1 | BLDCNT_TGT1_BG2 | BLDCNT_TGT1_BG3
                                | BLDCNT_EFFECT_DARKEN | BLDCNT_TGT2_ALL,
                            IO_WRITE_HALFWORD);
        IO_WRITE_QUEUE_PUSH(
            (Uint32)&REG_BLDY, (Uint16)-perspective->tint, IO_WRITE_HALFWORD);
    }
}
