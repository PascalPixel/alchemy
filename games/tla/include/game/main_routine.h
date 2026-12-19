#ifndef ALCHEMY_MAIN_ROUTINE_H
#define ALCHEMY_MAIN_ROUTINE_H

// The main routine, which runs the game's engines one after another, and the
// scene changes between them.

#include "types.h"

// gmMainRoutineRun's mode: where the game starts. Only GAME_START_TITLE is
// passed (slInit, gmRestartQuest); the others are its debug starts.
typedef enum GAME_START
{
    GAME_START_TITLE                  = 0, // the Title, with the state cleared
    GAME_START_DEBUG_VENUS_LIGHTHOUSE = 1, // SCENE_VENUS_LIGHTHOUSE_ENTRANCE
    GAME_START_DEBUG_CLEAR            = 2, // SCENE_CLEAR, as from the title
    GAME_START_DEBUG_MT_ALEPH         = 3, // SCENE_MT_ALEPH_SUMMIT
    GAME_START_DEBUG_TITLE            = 4  // the story crawl
    // (TITLE_STORY_CRAWL)
} GAME_START;

// game/main_routine.c documents each.
void   gmTakeExit(Sint32 exitId);
void   gmReturnFromEngine(Sint32 result);
Sint32 gmGetArea(Sint32 sceneId);
void   gmLoadOverlay(Sint32 unused);
void   gmArrive(Sint32 unused, Sint32 keep);
#ifndef OWN_gmFieldGetSceneAttributes
Sint16 gmFieldGetSceneAttributes(Sint32 sceneId);
#endif
#endif
