#ifndef ALCHEMY_FACING_H
#define ALCHEMY_FACING_H

// The constant tables of facing.c: which picture of an animation an actor shows
// for each way it faces, the fixed camera's matrix, the actor scripts for
// footprints, splashes, ripples, wakes and sand grains, the World Map camera's
// lean for the direction pad, and the World Map's graphics sets.

#include "fixed_math.h"
#include "types.h"

// A facing table entry: the picture to draw, counted from the sprite
// animation's base picture (bits 0-2), mirrored when bit 7 is set.
#define FACING_MIRRORED_BIT        0x80
#define MIRRORED(picture)          (FACING_MIRRORED_BIT | (picture))
// WorldMapKeyHeadings' entry when no direction is held, or only an opposite
// pair: no heading, since every real one is a multiple of an eighth turn.
#define WORLD_MAP_KEY_HEADING_NONE 65535

// The facing tables: the picture each heading draws, by how many pictures a
// sprite animation has for its facings.
extern const Uint8  AnimationFacingOnePicture[16];
extern const Uint8  AnimationFacingFrontBackSwapped[8];
extern const Uint8  AnimationFacingFrontBack[8];
extern const Uint8  AnimationFacingThreePictures[16];
extern const Uint8  AnimationFacingFivePictures[64];
extern const Uint8  AnimationFacingEightPictures[8];
extern const FIXED  ActorSpriteFullScale[2];
extern const FIXED  CameraFixedViewMatrix[12];
extern const Sint32 ActorFootprintScript[];
extern const Sint32 ActorSplashScript[];
extern const Sint32 ActorRippleScript[];
extern const Sint16 WorldMapKeyHeadings[16];
extern const Sint32 WorldMapKeyYaws[16];
extern const Sint32 ActorSandPuffScript[];
extern const Sint32 SandGrainScript[];
extern const Uint32 WorldMapGraphicsResources[4][9];
#endif
