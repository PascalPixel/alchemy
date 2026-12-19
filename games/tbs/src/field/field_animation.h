#ifndef ALCHEMY_FIELD_ANIMATION_H
#define ALCHEMY_FIELD_ANIMATION_H

#include "field/sprite.h"

// Animation script commands.
typedef enum ANIMATION_COMMAND
{
    ANIMCMD_END      = 239, // blank the layer and stop its script
    ANIMCMD_SET_KIND = 240, // use facing table `arg`
    ANIMCMD_HOLD     = 241, // stay on this command and tick for good
    ANIMCMD_WAIT     = 245, // keep the current tick `arg` ticks longer
    ANIMCMD_JUMP     = 253, // continue at script position `arg`
    ANIMCMD_PLAY     = 254, // switch to animation `arg`
    ANIMCMD_BLANK    = 255  // show nothing for `arg`
} ANIMATION_COMMAND;

// The layers in SPR.entries and the timer step at normal speed.
enum
{
    ANIM_LAYER_COUNT             = 4, // SPR.entries
    SPRITE_ANIMATION_NORMAL_STEP = 16 // one tick in sixteenths
};

#endif
