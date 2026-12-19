// The main routine and scene changes: exits, returns from battle, entering.

#include "flags.h"
#include "battle/battle.h"
#include "battle/stubs.h"
#include "field/lucky_dice_stubs.h"
#include "field/lucky_wheels_stubs.h"
#include "field/script.h"
#include "field/field_psynergy_state.h"
#include "field/map_grid.h"
#include "game/stubs.h"
#include "window/stubs.h"

// The scene of a table's first exit word, the destination when no exit matches:
// nine bits, where EXIT_SCENE_MASK takes twelve.
#define EXIT_DEFAULT_SCENE_MASK 0x1ff

// Chooses the scene and entrance to go to when the party leaves the current
// scene. exitId is the kind of exit fdEngineRun ended on; the scene's exit
// table gives the first exit of that kind (or of any kind) whose flag, if it
// has one, is not set.
void gmTakeExit(Sint32 exitId)
{
    Sint16        currentScene;
    const Uint32 *exitTable;
    const Uint32 *firstExit;
    Uint32        word;
    Sint32        sceneId;
    Sint32        destScene;
    Sint32        destEntrance;
    Sint32        entrance;
    Sint32        kind;
    Sint32        flag;

    currentScene = MainRoutineStateWork.next;
    exitTable    = OverlayArea.exits();
    destScene    = EXIT_KEEP_DESTINATION;
    destEntrance = 0;
    if (exitId == EXIT_KEEP_DESTINATION)
        return;

    for (;;)
    {
        // Find the header of the current scene: exit words have high bits set.
        sceneId = *exitTable++;
        if (sceneId & ~EXIT_SCENE_MASK)
            continue;
        sceneId &= EXIT_SCENE_MASK;
        if (sceneId == SCENE_EXITS_END)
            break;
        if (sceneId != currentScene)
            continue;

        firstExit = exitTable;
        for (;;)
        {
            word     = *exitTable++;
            sceneId  = word & EXIT_SCENE_MASK;
            entrance = ENTRANCE(word);
            kind     = EXIT_ID(word);
            flag     = word & EXIT_HAS_FLAG;
            if (flag)
                flag = *exitTable++;
            if (sceneId == SCENE_EXITS_END || kind == 0)
            {
                destScene = *firstExit & EXIT_DEFAULT_SCENE_MASK;
                break;
            }
            if (kind == EXIT_ID_ANY || kind == exitId)
            {
                if (flag == 0 || gmFlagGetStub(flag) == 0)
                {
                    destScene    = sceneId;
                    destEntrance = entrance;
                    break;
                }
            }
        }
        break;
    }

    // Commit the chosen exit only after a matching scene was found.
    if (destScene != EXIT_KEEP_DESTINATION)
    {
        MainRoutineStateWork.next     = destScene;
        MainRoutineStateWork.entrance = destEntrance;
    }
}

// Chooses where the game continues after an engine other than the field engine
// (see gmMainRoutineRun). result is its result: -1 when the party was defeated,
// which revives the leader with 1 HP (and, with FLAG_CHILDHOOD, fully heals
// Isaac and Garet) and returns to the story battle's defeat point
// (fdScriptSetDefeatDestination) or, when none is set, to the restart point,
// usually the last Sanctum (fdSetRestartPoint).
void gmReturnFromEngine(Sint32 result)
{
    UNIT  *unit;
    Sint32 i;
    Sint32 sceneId;
    Sint32 entrance;

    MainRoutineStateWork.engineResult = result;
    if (result == -1)
    {
        // Revive the leader before choosing the restart point.
        unit = gmUnitGetStub(MainRoutineStateWork.leaderActorId);
        if (unit->hp == 0)
        {
            unit->hp = 1;
            UNIT_UPDATE_GAUGES(unit);
        }
        if (gmFlagGetStub(FLAG_CHILDHOOD))
        {
            for (i = 0; i < 2; i++)
            {
                unit     = gmUnitGetStub(i);
                unit->hp = unit->hpMax;
                unit->pp = unit->ppMax;
                UNIT_UPDATE_GAUGES(unit);
            }
        }
        sceneId  = MainRoutineStateWork.defeatScene;
        entrance = MainRoutineStateWork.defeatEntrance;
        if (sceneId == -1 && entrance == -1)
        {
            MainRoutineStateWork.next = MainRoutineStateWork.restartScene;
            MainRoutineStateWork.entrance =
                MainRoutineStateWork.restartEntrance;
        }
        else
        {
            if (sceneId != -1)
                MainRoutineStateWork.next = sceneId;
            else
                MainRoutineStateWork.next = MainRoutineStateWork.returnScene;
            if (entrance != -1)
                MainRoutineStateWork.entrance = entrance;
            else
                MainRoutineStateWork.entrance =
                    MainRoutineStateWork.returnEntrance;
        }
    }
    else
    {
        // An after-battle destination a script set overrides the return point.
        sceneId  = MainRoutineStateWork.afterBattleScene;
        entrance = MainRoutineStateWork.afterBattleEntrance;
        if (sceneId != -1 || entrance != -1)
        {
            if (sceneId != -1)
                MainRoutineStateWork.next = sceneId;
            else
                MainRoutineStateWork.next = MainRoutineStateWork.returnScene;
            if (entrance != -1)
                MainRoutineStateWork.entrance = entrance;
            else
                MainRoutineStateWork.entrance =
                    MainRoutineStateWork.returnEntrance;
        }
        else
        {
            MainRoutineStateWork.next     = MainRoutineStateWork.returnScene;
            MainRoutineStateWork.entrance = MainRoutineStateWork.returnEntrance;
            gmFlagSetStub(FLAG_KEEP_PARTY_POSITION);
        }
    }
}

// Returns the area sceneId belongs to. The scenes of one area share their
// music, area name and the flags kept while inside it.
Sint32 gmGetArea(Sint32 sceneId)
{
    return ScenesWork[sceneId].area;
}

// The last two 16-colour background palettes, which the minigame runners save
// and restore around a minigame; palette 15 holds the window colours
// (mnWindowColorApply).
enum
{
    MINIGAME_PALETTE_FIRST = 14, // BG palette 14
    MINIGAME_PALETTE_BYTES = 64  // palettes 14 and 15: 2 x 16 colours x 2 bytes
};

// Each runs a minigame's engine, preserving BG palettes 14 and 15 in a 64-byte
// slHeapAllocate copy freed afterwards, and returns its start function's
// result, 0, for gmReturnFromEngine.
#define MAIN_ROUTINE_DEFINE_RUN_MINIGAME(name, start)                          \
    static __inline__ Sint32 name(Sint32 entrance)                             \
    {                                                                          \
        void  *palette = (void *)&BG_PLTT_COLOR(MINIGAME_PALETTE_FIRST, 0);    \
        void  *saved   = slHeapAllocate(MINIGAME_PALETTE_BYTES);               \
        Sint32 result;                                                         \
        slDMAXCopy(palette,                                                    \
                   saved,                                                      \
                   DMA_COPY_WORDS(MINIGAME_PALETTE_BYTES / 4),                 \
                   REG_DMA3);                                                  \
        result = start(entrance);                                              \
        slDMAXCopy(saved,                                                      \
                   palette,                                                    \
                   DMA_COPY_WORDS(MINIGAME_PALETTE_BYTES / 4),                 \
                   REG_DMA3);                                                  \
        slHeapRelease(saved);                                                  \
        return result;                                                         \
    }

// Runs the Lucky Dice engine.
MAIN_ROUTINE_DEFINE_RUN_MINIGAME(gmMainRoutineRunDice, fdLuckyDiceStartStub)
// Runs the Lucky Wheels engine.
MAIN_ROUTINE_DEFINE_RUN_MINIGAME(gmMainRoutineRunSlots, fdLuckyWheelsStartStub)

// The main routine: runs one engine after another and never returns. start, a
// GAME_START, chooses the first scene.
void gmMainRoutineRun(Sint32 start)
{
    const SCENE *table;
    const SCENE *record;
    Sint32       entrance;
    Sint32       debug;

    table = ScenesWork;
    // Choose the first scene before initializing the per-scene runtime. Read
    // once: both debug starts test the same value.
    debug = DebugMode;
    if (debug && start == GAME_START_DEBUG_VALE)
    {
        MainRoutineStateWork.next     = SCENE_VALE_PLAZA;
        // Entrance 1, the value start holds here.
        MainRoutineStateWork.entrance = start;
    }
    else if (debug && start == GAME_START_DEBUG_FILE_SCREEN)
    {
        MainRoutineStateWork.next     = SCENE_FILE_SCREEN;
        MainRoutineStateWork.entrance = FILE_SCREEN_FROM_SANCTUM;
    }
    else
    {
        gmMainRoutineStateInitDefaultsStub();
        MainRoutineStateWork.next     = SCENE_TITLE;
        MainRoutineStateWork.entrance = TITLE_AFTER_RUN;
    }
    // The window colours from the options: hue, then brightness.
    mnWindowColorApplyStub(MainRoutineStateWork.windowHue,
                           MainRoutineStateWork.windowBrightness);
    slVRAMCacheReset();
    slInitEvent();
    // DEAD: a second reset of the empty event table; the ROM keeps its call.
    slInitEvent();
    for (;;)
    {
        // FLAG_SKIP_SCENE_CHANGE_SOUND skips SE_STOP_ACTION_SE for one scene
        // change, then clears itself.
        if (gmFlagGetStub(FLAG_SKIP_SCENE_CHANGE_SOUND))
            gmFlagClearStub(FLAG_SKIP_SCENE_CHANGE_SOUND);
        else
            slSoundPlayStub(SE_STOP_ACTION_SE);
        record   = &table[MainRoutineStateWork.next];
        entrance = MainRoutineStateWork.entrance;

        DMA0_STOP();
        // Drop the events, the HBlank and VCount handlers (IRQs 1 and 2) and
        // every heap block the last scene, battle or minigame left.
        slInitEvent();
        slIntFunction(IRQ_HBLANK, 0, 0);
        slIntFunction(IRQ_VCOUNT, 0, 0);
        slHeapInit();
        slPrintClear();
        slVRAMCacheReset();
        // The battle, Lucky Dice and Lucky Wheels engines return a result, not
        // an exit: the return scene is chosen from the main routine's state,
        // and no overlay is loaded.
        if (MainRoutineStateWork.next >= ENGINE_NONE)
        {
            switch (MainRoutineStateWork.next)
            {
                case ENGINE_BATTLE: entrance = btRunStub(entrance); break;
                case ENGINE_LUCKY_DICE:
                    entrance = gmMainRoutineRunDice(entrance);
                    break;
                case ENGINE_LUCKY_WHEELS:
                    entrance = gmMainRoutineRunSlots(entrance);
                    break;
                case ENGINE_NONE: entrance = 0; break;
            }
            gmReturnFromEngine(entrance);
            continue;
        }

        // A scene: set its flags and music, load its code and run it.
        gmArrive(MainRoutineStateWork.next,
                 gmFlagGetStub(FLAG_KEEP_PARTY_POSITION));
        fdChooseMusic();
        if (!gmFlagGetStub(FLAG_KEEP_PARTY_POSITION))
        {
            // Either flag keeps the music that is playing: FLAG_KEEP_MUSIC_ONCE
            // for this one change, FLAG_KEEP_MUSIC_HELD for as long as it stays
            // set.
            if (gmFlagGetStub(FLAG_KEEP_MUSIC_ONCE)
                || gmFlagGetStub(FLAG_KEEP_MUSIC_HELD))
                gmFlagClearStub(FLAG_KEEP_MUSIC_ONCE);
            else
                gmPlayMusic();
        }
        else if (MainRoutineStateWork.returnMusic != -1)
        {
            // Back where the party was: resume the music saved when the Pause
            // menu last opened (field_engine_run.c).
            slSoundPlayStub(MainRoutineStateWork.returnMusic);
        }
        else
        {
            gmPlayMusic();
        }
        MainRoutineStateWork.mapId = record->mapIndex;
        gmLoadOverlay(0);
        gmTakeExit(fdEngineRun(entrance));
    }
}

// Loads the current scene's overlay code (its resource) into OverlayArea.
void gmLoadOverlay(Sint32 unused)
{
    const SCENE *table;

    table = ScenesWork;
    slOverlayLoad(table[MainRoutineStateWork.next].resourceId, &OverlayArea);
}

// The scene id's row of ScenesWork.
#define SCENE_ROW(id)     (&ScenesWork[id])

// FLAG_AREA_VISITED has a flag for each of 128 areas.
#define AREA_VISITED_MASK 0x7f

// Updates the flags and state that last for one scene or one area, on entering
// the current scene.
void gmArrive(Sint32 unused, Sint32 keep)
{
    Sint32 area = SCENE_ROW(MainRoutineStateWork.next)->area;
    Sint32 flag;

    if (keep == 0)
    {
        // Local puzzle flags expire on every normal entry to a scene.
        for (flag = FLAG_SCENE_TEMP_FIRST; flag <= FLAG_SCENE_TEMP_LAST; flag++)
            gmFlagClearStub(flag);
        if (area != MainRoutineStateWork.area)
        {
            // Area state and Retreat's destination survive moves within it.
            for (flag = FLAG_AREA_TEMP_FIRST; flag <= FLAG_AREA_TEMP_LAST;
                 flag++)
                gmFlagClearStub(flag);
            gmFlagSetStub(FLAG_SHOW_AREA_NAME);
            MainRoutineStateWork.encounterSteps = 0;
            MainRoutineStateWork.hazardSteps    = 0;
            gmFlagClearStub(FLAG_IN_VENUS_LIGHTHOUSE);
            gmFlagClearStub(FLAG_IN_MERCURY_LIGHTHOUSE);
            gmFlagClearStub(FLAG_IN_MARS_LIGHTHOUSE);
            gmFlagClearStub(FLAG_IN_JUPITER_LIGHTHOUSE);
            MainRoutineStateWork.retreatScene = MainRoutineStateWork.next;
            MainRoutineStateWork.retreatEntrance =
                MainRoutineStateWork.entrance;
        }
        // The Djinn's hiding flags last for one scene, even within an area, and
        // so do the 16 after them to FLAG_ARRIVAL_CLEARED_LAST, which nothing
        // else uses.
        for (flag = FLAG_DJINN_HIDING_FIRST; flag <= FLAG_ARRIVAL_CLEARED_LAST;
             flag++)
            gmFlagClearStub(flag);
        gmFlagClearStub(FLAG_LINK_BATTLE);
        gmFlagClearStub(FLAG_RETREAT_BLOCKED);
        // FLAG_NO_ENCOUNTERS_IN_AREA stops random battles
        // (fdEncounterCountStepsAndSelectFormation).
        gmFlagClearStub(FLAG_NO_ENCOUNTERS_IN_AREA);
        gmFlagClearStub(FLAG_IN_TOWN);
        gmFlagClearStub(FLAG_WORLD_MAP_LEFT);
        MainRoutineStateWork.returnMusic = -1;
    }
    MainRoutineStateWork.area = area;
    gmFlagSetStub(FLAG_AREA_VISITED(area & AREA_VISITED_MASK));
    MainRoutineStateWork.sceneType =
        SCENE_ROW(MainRoutineStateWork.next)->sceneType;
    if (MainRoutineStateWork.sceneType == SCENE_TYPE_TOWN)
        gmFlagSetStub(FLAG_IN_TOWN);
    gmFlagRefreshLureCapStub();
}

// Starts the current scene's field music, chosen by fdChooseMusic.
void gmPlayMusic(void)
{
    slSoundPlayStub(MainRoutineStateWork.sceneMusic);
}

#undef EXIT_DEFAULT_SCENE_MASK
#undef AREA_VISITED_MASK
#undef SCENE_ROW
#undef MAIN_ROUTINE_DEFINE_RUN_MINIGAME
