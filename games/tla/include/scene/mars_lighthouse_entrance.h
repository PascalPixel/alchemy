#ifndef ALCHEMY_SCENE_MARS_LIGHTHOUSE_ENTRANCE_H
#define ALCHEMY_SCENE_MARS_LIGHTHOUSE_ENTRANCE_H

// Mars Lighthouse's entrance: its scripts of fireballs, ice and teleport
// circles, and the teleport and cracked-tile functions other scenes keep a copy
// of and declare from here.

#include "types.h"
#include "field/metatile_target.h"

struct ACTOR;
struct METATILE_TARGET;
struct METATILE_TARGET_ENTRY;
struct MAP_METATILE;
struct POSITION;

// The main hall and the dead-end room up its stairs: the west torch's fireball
// cracks the big sheet of ice, and Felix examines the shaft of ice.
void   scMarsLighthouseEntranceBlazeTorch(void);
void   scMarsLighthouseEntranceShootFireballAtIceSheet(void);
void   scMarsLighthouseEntranceCrackIceSheet(void);
void   scMarsLighthouseEntranceDrawCrackedSheet(void);
void   scMarsLighthouseEntranceCheckIce(void);

// The Teleport Lapis chest and its north circle.
void   scMarsLighthouseEntranceBlockRetreatAtChest(void);
void   scMarsLighthouseEntranceTeleportFromNorthCircle(void);

// Balm's rooms, the hidden circle among the stone posts and the rooms beyond
// the first black ice: the two urn torches' fireballs crack one sheet of ice
// and melt the way south, and Reveal shows the hidden circle.
void   scMarsLighthouseEntranceShootBalmFireball(void);
void   scMarsLighthouseEntranceTeleportFromBalm(void);
void   scMarsLighthouseEntranceTeleportFromHiddenCircle(void);
void   scMarsLighthouseEntranceRevealTeleportCircle(void);
void   scMarsLighthouseEntranceHideTeleportCircle(void);
void   scMarsLighthouseEntranceBlazeHiddenCircleWestTorch(void);
void   scMarsLighthouseEntranceShootFireballAtHiddenCircleIceSheet(void);
void   scMarsLighthouseEntranceWatchFireballCrackHiddenCircleIce(void);
void   scMarsLighthouseEntranceCrackHiddenCircleIceSheet(void);
void   scMarsLighthouseEntranceBlazeHiddenCircleEastTorch(void);
void   scMarsLighthouseEntranceShootFireballThroughIce(void);
void   scMarsLighthouseEntranceWatchFireballMeltIce(void);
void   scMarsLighthouseEntranceMeltIceInPath(void);

// The dragon face's rooms: the face wakes as Felix steps onto the long hall's
// black ice, its fireballs roll along the hall and carry him off if they hit
// him, and two circles join the rooms.
void   scMarsLighthouseEntranceWakeDragonFace(void);
void   scMarsLighthouseEntranceShootDragonFaceLowerFireball(void);
void   scMarsLighthouseEntranceClearFireballRow(void);
void   scMarsLighthouseEntranceSlideFromEdge(void);
Bool   scMarsLighthouseEntranceRideFireballIfHit(void);
Sint32 scMarsLighthouseEntranceRideFireball(void);
void   scMarsLighthouseEntranceTeleportFromDragonFaceNorth(void);
void   scMarsLighthouseEntranceTeleportFromDragonFaceSouth(void);

// The ice cones Pound beats into the floor, and the one a fireball flings away.
void   scMarsLighthouseEntranceStartPoundIceCone(Sint32 phase, Sint32 frame);
void   scMarsLighthouseEntranceScatterIceChips(Sint32 id);
void   scMarsLighthouseEntranceFlingIceCone(struct ACTOR *actor);

// The cracked floor: Felix drops through a crack, the hole's mask hiding him as
// he sinks.
void   scMarsLighthouseEntranceFallThroughCrack(
      const struct MAP_METATILE *metatile);
void   scMarsLighthouseEntranceDrawHoleMask(void);
void   scCrackedTileCrack(METATILE_TARGET *table, METATILE_TARGET_ENTRY *entry);

// The leader is thrown back by the flames that struck them
// (shared/leader_knock_back.c).
Sint32 fdLeaderKnockBack(void);

// Sends a sparkle from a torch along its path, at whose end it sets a fireball
// rolling toward `facing` (scActorPark).
Sint32 scActorAttach(Sint32      torchId,
                     Sint32      sparkleId,
                     Sint32      fireballId,
                     Sint32      facing,
                     const void *path);
void   scActorRollAndCrumble(struct ACTOR *actor);

// The flame throwers and their flames.
Sint32 scFlameThrowersHasHitLeader(void);
// A flame thrower's flame sent forward, backward, east or west from `pos` at
// `speed` (shared/flame_thrower_send_*.c); `offScreen` keeps its sprite's
// picture loaded out of sight.
void   scFlameThrowerSendForward(Sint32 *pos, Sint32 speed, Sint32 offScreen);
void   scFlameThrowerSendBackward(Sint32 *pos, Sint32 speed, Sint32 offScreen);
void   scFlameThrowerSendEast(Sint32 *pos, Sint32 speed, Sint32 offScreen);
void   scFlameThrowerSendWest(Sint32 *pos, Sint32 speed, Sint32 offScreen);

// The leader's slide across the ice.
void   scLeaderSlideOnIceFromEdge(void);
void   fdLeaderSlideOnIce(void);
void   fdLeaderSlideOnIceAhead(void);
void   scLeaderSetSlideStopped(Sint32 stopped);
void   fdLeaderStopIfPending(void);

// The teleport circles' shimmer, and the leader's arrival on one.
void   scTeleportStartShimmer(void);
void   scTeleportStopShimmer(void);
void   scTeleportArriveWhirling(void);

// Helpers the scene shares with others (shared/).
Bool   fdActorIsTouching(struct ACTOR *a, struct ACTOR *b);
Bool   fdActorIsBeside(struct ACTOR *a, struct ACTOR *b);
Sint32 scListCountEntries(Uint16 *list);
void   fdPaletteCycleFade(void);
void fdActorSetMetatileOpen(Sint32 id, Uint32 kind, Sint32 flag, Sint32 layer);

#endif
