#ifndef ALCHEMY_SCENE_GABOMBA_STATUE_H
#define ALCHEMY_SCENE_GABOMBA_STATUE_H

// The rooms inside the Gabomba Statue (gabomba_statue.c): their scripts, and
// the functions of the cogs, the ladders, the offering's clock and the channel
// puzzle; with fdActorSetMetatileOpen and scActorsSetDrawn, which other scenes
// keep copies of.

#include "types.h"
#include "resource_ids.h"

struct ACTOR;

// The C library's absolute value, which the channel puzzle measures its paths
// with.
#ifdef MODERN
static inline Sint32 abs(Sint32 value)
{
    return value < 0 ? -value : value;
}
#else
Sint32 abs(Sint32);
#endif

void          scGabombaStatueTurnCogs(Sint32 direction);

void          scGabombaStatueStopClock(void);
Sint32        scGabombaStatueRunCharges(Sint32 first, Sint32 check);

void          scGabombaStatueTurnWithCog(void);

void          scGabombaStatueRideSlidingCog(void);

void          scGabombaStatueRideRoller(void);

void          scGabombaStatueHopAcrossEastOrWest(void);

void          scGabombaStatueHopAcrossNorthOrSouth(void);

void          scGabombaStatueHearTheOffering(void);

void          scGabombaStatueClimbDownCorridorsLadder(void);

void          scGabombaStatueClimbDownLowerCogsLadder(void);

void          scGabombaStatueClimbDownSteelNortheastLadder(void);

void          scGabombaStatueClimbDownSteelEastLadder(void);
void          scGabombaStatueClimbDownMouseNorthLadder(void);

void          scGabombaStatueClimbDownMouseWestLadder(void);

void          scGabombaStatueClimbDownUpperCogsLadder(void);

void          scGabombaStatueClimbDownEyesLadder(void);

void          scGabombaStatuePinionsThrowLeaderSouth(void);
void          scGabombaStatueCogsTurnBack(void);

void          scGabombaStatuePressLeftArrowPanel(void);
void          scGabombaStatueReleaseLeftArrowPanel(void);
void          scGabombaStatuePressRightArrowPanel(void);
void          scGabombaStatueReleaseRightArrowPanel(void);

extern Sint32 GabombaStatueFlashCogScript[];
extern Sint32 GabombaStatueTurnToothScript[];
extern Uint32 GabombaStatueJennaFocusScript[];
extern Uint32 GabombaStatuePiersFocusScript[];
extern Uint32 GabombaStatueKradenFocusScript[];
extern Uint32 GabombaStatueKradenPointsScript[];
extern Sint32 GabombaStatueLookNorthAndEastScript[];
extern Sint32 GabombaStatueLookNorthAndWestScript[];

extern Uint32 GabombaStatuePinionReleaseScript[];

extern Uint32 GabombaStatueJennaWatchesScript[];
extern Uint32 GabombaStatueAkafubuComesUpScript[];

void          scGabombaStatueRestartClock(void);

void          scGabombaStatueHideCorridorsLadderTopBlock(void);
void          scGabombaStatueHideLowerCogsLadderTopBlocks(void);

Sint32        scGabombaStatueGetPuzzleSeed(void);
Sint32
scGabombaStatueSetUpChannelPuzzle(Sint32 x, Sint32 z, Sint32 seed, Sint32 id);
void scGabombaStatueFindBrokenMetatile(Uint32 *columnOut, Uint32 *rowOut);

extern Uint32 GabombaStatueLookAtChannelScript[];

void          scGabombaStatueDrawCogMetatiles(void);

void          scGabombaStatueInitCorridors(void);
void          scGabombaStatueInitLowerCogs(void);
void          scGabombaStatueInitSteel(void);
void          scGabombaStatueInitUpperCogs(void);
void          scGabombaStatueInitEyes(void);
void          scGabombaStatueInitEntrance(void);
void          scGabombaStatueStartClock(Sint32 shown);
void          scGabombaStatueResetClock(void);
Sint32        scGabombaStatueLayPath(Sint32 startX,
                                     Sint32 startZ,
                                     Sint32 endX,
                                     Sint32 endZ,
                                     Sint32 length,
                                     Sint32 direction,
                                     Sint32 lastHeading,
                                     Sint32 pathBit);
void   scGabombaStatueWritePiece(Sint32 x, Sint32 z, Sint32 kind, Sint32 state);
Sint32 scGabombaStatuePickPiece(Sint32 row, Sint32 column, Sint32 direction);
void   scGabombaStatueSetBlocksRaised(Sint32 id, Sint32 raised);

void   scGabombaStatueLoadBlockPictures(void);
void   scGabombaStatueRedrawChannel(void);
Sint32 scGabombaStatueLayChannel(Sint32 value);

void   scGabombaStatueCountDownShowingClock(void);
void   scGabombaStatueCountDown(void);
void fdActorSetMetatileOpen(Sint32 id, Uint32 kind, Sint32 flag, Sint32 layer);

void scGabombaStatueFadeByDepth(void);

void scActorsSetDrawn(Sint32 show, Sint32 first, Uint32 count);

void scGabombaStatueLandFromFall(void);

void scGabombaStatueClimbDownLadder(Sint32 x, Sint32 z);

Sint32        scGabombaStatueGetClock(void);
extern Uint32 GabombaStatueCogShapes[];

// Coils a rope at its first post (fdRopeCoil, through the overlay's own import
// row).
void scGabombaStatueCoilRope(Sint32 index, Sint32 firstPost, Sint32 secondPost);
// Places a rope between its posts, tied when its flag is set, else coiled
// (fdRopePlace, through the overlay's own import row).
void scGabombaStatuePlaceRope(Sint32 index,
                              Sint32 flag,
                              Sint32 firstPost,
                              Sint32 secondPost);

#endif
