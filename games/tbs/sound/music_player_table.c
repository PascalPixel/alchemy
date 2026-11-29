// Each music player's work area, its tracks and how many it has.

#include "sdk/sound_driver.h"

extern struct MusicPlayerInfo  MPlayInfoJingle;
extern struct MusicPlayerInfo  MPlayInfoBGM;
extern struct MusicPlayerInfo  MPlayInfoMenuSE;
extern struct MusicPlayerInfo  MPlayInfoActionSE;
extern struct MusicPlayerInfo  MPlayInfoSE4;
extern struct MusicPlayerInfo  MPlayInfoSE5;
extern struct MusicPlayerInfo  MPlayInfoSE6;
extern struct MusicPlayerInfo  MPlayInfoSE7;
extern struct MusicPlayerTrack MPlayTrackJingle[];
extern struct MusicPlayerTrack MPlayTrackBGM[];
extern struct MusicPlayerTrack MPlayTrackMenuSE[];
extern struct MusicPlayerTrack MPlayTrackActionSE[];
extern struct MusicPlayerTrack MPlayTrackSE4[];
extern struct MusicPlayerTrack MPlayTrackSE5[];
extern struct MusicPlayerTrack MPlayTrackSE6[];
extern struct MusicPlayerTrack MPlayTrackSE7[];
const struct MusicPlayer       MPlayTable[8] = {
    {&MPlayInfoJingle,   MPlayTrackJingle,   4,  0, 0},
    {&MPlayInfoBGM,      MPlayTrackBGM,      10, 0, 0},
    {&MPlayInfoMenuSE,   MPlayTrackMenuSE,   2,  0, 0},
    {&MPlayInfoActionSE, MPlayTrackActionSE, 2,  0, 0},
    {&MPlayInfoSE4,      MPlayTrackSE4,      2,  0, 0},
    {&MPlayInfoSE5,      MPlayTrackSE5,      2,  0, 0},
    {&MPlayInfoSE6,      MPlayTrackSE6,      2,  0, 0},
    {&MPlayInfoSE7,      MPlayTrackSE7,      2,  0, 0},
};
