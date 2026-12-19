// The main routine and scene changes: exits, returns from an engine, entering a
// scene. As The Broken Seal's main_routine.c, in the same order; in module 04
// it follows the field engine's picture decoders.

#include "fixes.h"
#if !FIX_FUNCTION_SIGNATURES
// UB: this unit calls fdEngineRun with entrance where the definition takes
// nothing. Under FIX_FUNCTION_SIGNATURES it calls the header's void form.
#    define OWN_fdEngineRun
#endif

#include "flags.h"
#include "field/field_engine.h"
#include "field/scene_tables.h"
#include "sounds.h"
#include "battle/battle_unit.h"
#include "field/field.h"
#include "game/stubs.h"
#include "field/lucky_dice_stubs.h"
#include "field/lucky_wheels_stubs.h"
#include "field/super_lucky_dice_stubs.h"
#include "sound/stubs.h"
#include "window/stubs.h"

#if !FIX_FUNCTION_SIGNATURES
// The ROM's caller here is compiled against this form, which takes the entrance
// where the definition takes nothing.
Sint32 fdEngineRun(Sint32 entrance);
#endif
// The scene overlay's exit table: a header word holding a scene id, then that
// scene's exits, one packed word each (and a flag word after it when
// EXIT_HAS_FLAG is set). Scene id SCENE_EXITS_END ends the exits of a scene and
// the whole table.

// The scene of a table's first exit word, the destination when no exit matches:
// nine bits, where EXIT_SCENE_MASK takes twelve.
#define EXIT_DEFAULT_SCENE_MASK 0x1ff

// Chooses the scene and entrance to go to when the party leaves the current
// scene. exitId is the kind of exit fdEngineRun ended on; the scene's exit
// table gives the first exit of that kind (or of any kind) whose flag, if it
// has one, is not set. As The Broken Seal's, where a flag word of -1 also takes
// the exit.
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
    exitTable    = ((SCENE_ENTRY_TABLE *)OverlayArea)->exits();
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
                if (flag != 0)
                {
                    if (flag != -1)
                    {
                        if (slGameFlagGet(flag))
                            continue;
                    }
                }
                destScene    = sceneId;
                destEntrance = entrance;
                break;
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
// (see gmMainRoutineRun). `result` is its result: BATTLE_OUTCOME_LOST when the
// party was defeated, which revives the leader with 1 HP and returns to the
// story battle's defeat point (fdScriptSetDefeatDestination, defeatScene) or,
// when none is set, to the restart point, usually the last Sanctum
// (fdSetRestartPoint, restartScene); the world map is then told the scene was
// left (fdWorldMapSetReturnLeavingScene). As The Broken Seal's, with no
// childhood healing.
void gmReturnFromEngine(Sint32 result)
{
    UNIT  *unit;
    Sint16 sceneId;
    Sint16 entrance;

    MainRoutineStateWork.engineResult = result;
    if (result == BATTLE_OUTCOME_LOST)
    {
        // Revive the leader before choosing the restart point.
        unit = gmUnitGet(MainRoutineStateWork.leaderActorId);
        if (unit->hp == 0)
        {
            unit->hp = 1;
            UNIT_UPDATE_GAUGES(unit);
        }
        sceneId  = MainRoutineStateWork.defeatScene;
        entrance = MainRoutineStateWork.defeatEntrance;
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
            MainRoutineStateWork.next = MainRoutineStateWork.restartScene;
            MainRoutineStateWork.entrance =
                MainRoutineStateWork.restartEntrance;
        }
        fdWorldMapSetReturnLeavingScene(MainRoutineStateWork.next,
                                        MainRoutineStateWork.entrance);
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
            slGameFlagSet(FLAG_KEEP_PARTY_POSITION);
        }
    }
}

// Returns the area sceneId belongs to. The scenes of one area share their
// music, area name and the flags kept while inside it.
Sint32 gmGetArea(Sint32 sceneId)
{
    return ScenesWork[sceneId].area;
}

// Returns the scene's attributes, the last halfword of its ScenesWork row,
// which The Broken Seal leaves 0; the field engine splits it into two nibbles.
Sint16 gmFieldGetSceneAttributes(Sint32 sceneId)
{
    return ScenesWork[sceneId].attributes;
}

// The last two 16-colour background palettes, which the minigame runners save
// and restore around a minigame; palette 15 holds the window colours
// (mnWindowColorApply).
enum
{
    MINIGAME_PALETTE_FIRST = 14, // BG palette 14
    MINIGAME_PALETTE_BYTES = 64  // palettes 14 and 15: 2 x 16 colours x 2 bytes
};

// Runs a minigame's engine, preserving BG palettes 14 and 15 in a 64-byte
// slHeapAllocate copy freed afterwards, and stores its start function's result
// for gmReturnFromEngine. The Broken Seal writes the same as an inline function
// for each minigame.
#define MAIN_ROUTINE_RUN_MINIGAME(start)                                       \
    {                                                                          \
        void *palette = (void *)&BG_PLTT_COLOR(MINIGAME_PALETTE_FIRST, 0);     \
        void *saved   = slHeapAllocate(MINIGAME_PALETTE_BYTES);                \
        slDMAXCopy(palette,                                                    \
                   saved,                                                      \
                   DMA_COPY_WORDS(MINIGAME_PALETTE_BYTES / 4),                 \
                   REG_DMA3);                                                  \
        entrance = start(entrance);                                            \
        slDMAXCopy(saved,                                                      \
                   palette,                                                    \
                   DMA_COPY_WORDS(MINIGAME_PALETTE_BYTES / 4),                 \
                   REG_DMA3);                                                  \
        slHeapRelease(saved);                                                  \
    }

// The debug start's entrance into Venus Lighthouse's grounds: the path south of
// the plaza, which venus_lighthouse_entrance.c calls ENTRANCE_PLAZA_PATH.
#define DEBUG_VENUS_LIGHTHOUSE_START 10
// The debug start's entrance into Mt. Aleph's summit, one no stretch of the
// ending uses: Alex stands on the summit while B is held, and the staff
// credits' opening follows.
#define DEBUG_MT_ALEPH_START         1

// The main routine: runs one engine after another and never returns. start, a
// GAME_START, chooses the first scene. As The Broken Seal's, with this game's
// four debug starts, rendering re-enabled after DMA 0 stops, and three
// minigames, Super Lucky Dice the third.
void gmMainRoutineRun(Sint32 start)
{
    const SCENE *table;
    const SCENE *record;
    Sint32       entrance;

    table = ScenesWork;
    // Choose the first scene before initializing the per-scene runtime.
    if (DebugMode && start == GAME_START_DEBUG_VENUS_LIGHTHOUSE)
    {
        MainRoutineStateWork.next     = SCENE_VENUS_LIGHTHOUSE_ENTRANCE;
        MainRoutineStateWork.entrance = DEBUG_VENUS_LIGHTHOUSE_START;
    }
    else if (DebugMode && start == GAME_START_DEBUG_CLEAR)
    {
        MainRoutineStateWork.next     = SCENE_CLEAR;
        MainRoutineStateWork.entrance = CLEAR_FROM_TITLE;
    }
    else if (DebugMode && start == GAME_START_DEBUG_MT_ALEPH)
    {
        MainRoutineStateWork.next     = SCENE_MT_ALEPH_SUMMIT;
        MainRoutineStateWork.entrance = DEBUG_MT_ALEPH_START;
    }
    else if (DebugMode && start == GAME_START_DEBUG_TITLE)
    {
        MainRoutineStateWork.next     = SCENE_TITLE;
        MainRoutineStateWork.entrance = TITLE_STORY_CRAWL;
    }
    else
    {
        gmMainRoutineStateInitDefaultsStub();
        MainRoutineStateWork.next     = SCENE_TITLE;
        MainRoutineStateWork.entrance = TITLE_START;
    }
    // The window colours from the options: hue, then brightness.
    mnWindowColorApplyStub(MainRoutineStateWork.windowHue,
                           MainRoutineStateWork.windowBrightness);
    slVRAMCacheReset();
    slInitEvent();
    slInitEvent();
    for (;;)
    {
        // FLAG_SKIP_SCENE_CHANGE_SOUND skips SE_STOP_ACTION_SE (The Broken
        // Seal's SE_STOP_ACTION_SE) for one scene change, then clears itself.
        if (slGameFlagGet(FLAG_SKIP_SCENE_CHANGE_SOUND))
            slGameFlagClear(FLAG_SKIP_SCENE_CHANGE_SOUND);
        else
            slSoundPlayStub(SE_STOP_ACTION_SE);
        record   = &table[MainRoutineStateWork.next];
        entrance = MainRoutineStateWork.entrance;

        DMA0_STOP();
        OamCopyEnabled = 1;
        // Drop the events, the HBlank and VCount handlers and every heap block
        // the last scene, battle or minigame left.
        slInitEvent();
        slIntFunction(IRQ_HBLANK, 0, 0);
        slIntFunction(IRQ_VCOUNT, 0, 0);
        slHeapInit();
        slPrintClear();
        slVRAMCacheReset();
        // The battle and the three minigames return a result, not an exit: the
        // return scene is chosen from the main routine's state, and no overlay
        // is loaded.
        if (MainRoutineStateWork.next >= ENGINE_SUPER_LUCKY_DICE)
        {
            switch (MainRoutineStateWork.next)
            {
                case ENGINE_BATTLE: entrance = btRunStub(entrance); break;
                case ENGINE_LUCKY_DICE:
                    MAIN_ROUTINE_RUN_MINIGAME(fdLuckyDiceStartStub);
                    break;
                case ENGINE_LUCKY_WHEELS:
                    MAIN_ROUTINE_RUN_MINIGAME(fdLuckyWheelsStartStub);
                    break;
                case ENGINE_SUPER_LUCKY_DICE:
                    MAIN_ROUTINE_RUN_MINIGAME(fdSuperLuckyDiceStartStub);
                    break;
            }
            gmReturnFromEngine(entrance);
            continue;
        }

        // A scene: set its flags and music, load its code and run it.
        gmArrive(MainRoutineStateWork.next,
                 slGameFlagGet(FLAG_KEEP_PARTY_POSITION));
        fdChooseMusic();
        if (!slGameFlagGet(FLAG_KEEP_PARTY_POSITION))
        {
            // Either flag keeps the music that is playing: FLAG_KEEP_MUSIC_ONCE
            // for this one change, FLAG_KEEP_MUSIC_HELD for as long as it stays
            // set.
            if (slGameFlagGet(FLAG_KEEP_MUSIC_ONCE)
                || slGameFlagGet(FLAG_KEEP_MUSIC_HELD))
                slGameFlagClear(FLAG_KEEP_MUSIC_ONCE);
            else
                gmPlayMusic();
        }
        else if (MainRoutineStateWork.returnMusic != -1)
        {
            // Back where the party was: resume the music saved when the Pause
            // menu last opened (field/field_engine_run.c).
            slSoundPlayStub(MainRoutineStateWork.returnMusic);
        }
        else
        {
            gmPlayMusic();
        }
        MainRoutineStateWork.mapId = record->mapIndex;
        gmLoadOverlay(0);
#if FIX_FUNCTION_SIGNATURES
        entrance = fdEngineRun();
#else
        entrance = fdEngineRun(entrance);
#endif
        gmTakeExit(entrance);
    }
}

// Loads the current scene's overlay code (its resource) into OverlayArea.
void gmLoadOverlay(Sint32 unused)
{
    const SCENE *table;

    table = ScenesWork;
    slOverlayLoad(table[MainRoutineStateWork.next].resourceId, OverlayArea);
}

// The scene's row of ScenesWork.
#define MAP_HEADER_AT(id) (&ScenesWork[id])

// Updates the flags and state that last for one scene or one area, on entering
// the current scene. As The Broken Seal's, with this game's flags, and
// fdWorldMapMarkPlaceVisited in place of the area's visited flag.
void gmArrive(Sint32 unused, Sint32 keep)
{
    Sint32 area = MAP_HEADER_AT(MainRoutineStateWork.next)->area;
    Sint32 flag;

    if (keep == 0)
    {
        // Local puzzle flags expire on every normal entry to a scene.
        for (flag = FLAG_SCENE_TEMP_FIRST; flag <= FLAG_SCENE_TEMP_LAST; flag++)
            slGameFlagClear(flag);
        if (area != MainRoutineStateWork.area)
        {
            // Area state and Retreat's destination survive moves within it.
            for (flag = FLAG_AREA_TEMP_FIRST; flag <= FLAG_AREA_TEMP_LAST;
                 flag++)
                slGameFlagClear(flag);
            slGameFlagSet(FLAG_SHOW_AREA_NAME);
            MainRoutineStateWork.encounterSteps = 0;
            MainRoutineStateWork.hazardSteps    = 0;
            slGameFlagClear(FLAG_IN_VENUS_LIGHTHOUSE);
            slGameFlagClear(FLAG_IN_MERCURY_LIGHTHOUSE);
            slGameFlagClear(FLAG_IN_MARS_LIGHTHOUSE);
            slGameFlagClear(FLAG_IN_JUPITER_LIGHTHOUSE);
            MainRoutineStateWork.retreatScene = MainRoutineStateWork.next;
            MainRoutineStateWork.retreatEntrance =
                MainRoutineStateWork.entrance;
        }
        // The Djinn's hiding flags last for one scene, even within an area, and
        // so do the flags after them to FLAG_ARRIVAL_CLEARED_LAST.
        for (flag = FLAG_DJINN_HIDING_FIRST; flag <= FLAG_ARRIVAL_CLEARED_LAST;
             flag++)
            slGameFlagClear(flag);
        slGameFlagClear(FLAG_LINK_BATTLE);
        slGameFlagClear(FLAG_RETREAT_BLOCKED);
        // FLAG_NO_ENCOUNTERS_IN_AREA stops random battles.
        slGameFlagClear(FLAG_NO_ENCOUNTERS_IN_AREA);
        slGameFlagClear(FLAG_IN_TOWN);
        slGameFlagClear(FLAG_WORLD_MAP_LEFT);
        slGameFlagClear(FLAG_SAND_CANNOT_END);
        slGameFlagClear(FLAG_CANNOT_SAVE_HERE);
        slGameFlagClear(FLAG_NO_PLACE_TO_SAVE);
        slGameFlagClear(FLAG_IN_BATTLE_ARENA);
        if (MainRoutineStateWork.ownerOverride != 0)
            slGameFlagSet(FLAG_SAILING);
        else
            slGameFlagClear(FLAG_SAILING);
        MainRoutineStateWork.returnMusic = -1;
    }
    MainRoutineStateWork.area = area;
    fdWorldMapMarkPlaceVisited(MainRoutineStateWork.next,
                               MainRoutineStateWork.entrance);
    MainRoutineStateWork.sceneType =
        MAP_HEADER_AT(MainRoutineStateWork.next)->sceneType;
    if (MainRoutineStateWork.sceneType == SCENE_TYPE_TOWN)
        slGameFlagSet(FLAG_IN_TOWN);
    gmFlagRefreshLureCapStub();
}

// Starts the current scene's field music, chosen by fdChooseMusic.
void gmPlayMusic(void)
{
    slSoundPlayStub(MainRoutineStateWork.sceneMusic);
}

#undef MAIN_ROUTINE_RUN_MINIGAME
#undef MAP_HEADER_AT
