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
extern struct MusicPlayerTrack SoundTracks0[];
extern struct MusicPlayerTrack SoundTracks1[];
extern struct MusicPlayerTrack SoundTracks2[];
extern struct MusicPlayerTrack SoundTracks3[];
extern struct MusicPlayerTrack SoundTracks4[];
extern struct MusicPlayerTrack SoundTracks5[];
extern struct MusicPlayerTrack SoundTracks6[];
extern struct MusicPlayerTrack SoundTracks7[];
const struct MusicPlayer       MPlayTable[8] = {
    {&MPlayInfoJingle,   SoundTracks0, 4,  0, 0},
    {&MPlayInfoBGM,      SoundTracks1, 10, 0, 0},
    {&MPlayInfoMenuSE,   SoundTracks2, 2,  0, 0},
    {&MPlayInfoActionSE, SoundTracks3, 2,  0, 0},
    {&MPlayInfoSE4,      SoundTracks4, 2,  0, 0},
    {&MPlayInfoSE5,      SoundTracks5, 2,  0, 0},
    {&MPlayInfoSE6,      SoundTracks6, 2,  0, 0},
    {&MPlayInfoSE7,      SoundTracks7, 2,  0, 0},
};
