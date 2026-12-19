#ifndef ALCHEMY_SCENE_EXITS_H
#define ALCHEMY_SCENE_EXITS_H

// The default entrance and the title, file menu and credits are here.
// Each location's doors and entrances are in scene/exits/.

// The ways between scenes. A door has one number in its scene, which is both
// its row in the exit table for leaving through it (SCENE_EXIT) and the
// entrance the party arrives at when it comes back through it, so it has one
// name: the scene's, then where the door leads (MADRA_WORLD_MAP). Where Camelot
// gave a door's two sides different numbers, or a way goes only one way, the
// entrance is named by where the party arrives from (_FROM_) and the exit by
// where it leads (_TO_).

// Where two scenes share several doors, each is named by the compass point it
// lies at on the map of the place the other opens off; doors that no compass
// point tells apart yet take letters (GONDOWAN_CLIFFS_WORLD_MAP_A and _B). An
// entrance that another scene's script sends the party to is named for that
// scene or for the moment it is reached (CLEAR_FROM_EPILOGUE,
// YAMPI_DESERT_SCORPION_PIT_AFTER_KING_SCORPION_BATTLE).

// The entrance a scene's table lists first: gmTakeExit sends the party there
// when an exit has no row of its own, and the debug scene selector starts
// there.
typedef enum DEFAULT_ENTRANCE
{
    ENTRANCE_DEFAULT = 0
} DEFAULT_ENTRANCE;

// SceneIdTitle's entrances, named by what each plays.
enum
{
    TITLE_START =
        1, // The publisher's and Camelot's logos and the intro, then the
           // clear-data screen (power-on, and after saving the clear data).
    TITLE_PROLOGUE =
        2, // The intro without its prompt, then the prologue with Jenna.
    TITLE_FROM_IDEJIMA = 3, // At the end of the prologue: the intro once more,
                            // then the game with Felix.
    TITLE_STORY_CRAWL =
        8, // A new game, once the clear-data screen has its difficulty: the
           // story crawl ("Ages ago, or so the stories tell...") over
           // mnCreditsRun's slide show, then TITLE_PROLOGUE.
    TITLE_TO_BE_CONTINUED = 10, // Unused: nothing sends the party here. The
                                // Golden Sun logo with "To Be Continued" under
                                // it, held up to a minute, then TITLE_PROLOGUE.
};

// SceneIdClear's doors and entrances: a door's one number names both ways.
enum
{
    CLEAR_FROM_TITLE    = 1, // From the title's intro, to the file menu; the
                             // Battle Arena's way out comes back here too.
    CLEAR_FROM_EPILOGUE = 2, // From the end of the epilogue, which offers to
                             // save the cleared game.
};

// SceneIdStaffCredit's doors and entrances: a door's one number names both
// ways.
enum
{
    STAFF_CREDIT_FROM_PROX_SOUTH_GATE = 0,
    STAFF_CREDIT_FROM_MT_ALEPH_SUMMIT =
        72, // Unused: from Mt. Aleph's summit straight to the credits, which
            // open on the World Map by Jupiter Lighthouse (mt_aleph_summit.c's
            // ENTRANCE_SKIP_TO_CREDITS).
};

#endif
