#ifndef ALCHEMY_FIELD_ANIMATION_H
#define ALCHEMY_FIELD_ANIMATION_H

#include "field/sprite.h"

// SPR_ANIMATION.kind: the facing table a sprite animation's pictures follow
// (fdSpriteComposePicture), as The Broken Seal names them; this game's five
// pictures cover 64 sectors.
typedef enum ANIMATION_FACING_KIND
{
    ANIM_FACING_NONE                    = 0,  // The script's own picture
                                              // whatever the facing.
    ANIM_FACING_ONE_PICTURE             = 1,  // 8 sectors: one picture,
                                              // mirrored to the left.
    ANIM_FACING_FRONT_BACK              = 2,  // 8 sectors: a front and a back
                                              // picture.
    ANIM_FACING_THREE_PICTURES          = 3,  // 16 sectors: front, side and
                                              // back.
    ANIM_FACING_FOUR_PICTURES           = 4,  // Unused, with no facing table:
                                              // drawn as ANIM_FACING_NONE. The
                                              // sprite viewer rings it ten
                                              // round, as The Broken Seal's
                                              // does its four pictures.
    ANIM_FACING_FIVE_PICTURES           = 5,  // 64 sectors here, 16 in The
                                              // Broken Seal.
    ANIM_FACING_SIX_PICTURES            = 6,  // Unused, with no facing table:
                                              // drawn as ANIM_FACING_NONE. The
                                              // sprite viewer still rings it
                                              // ten round.
    ANIM_FACING_EIGHT_PICTURES          = 8,  // 8 sectors centred on the
                                              // compass directions, a picture
                                              // for each.
    ANIM_FACING_TWO_PART                = 20, // ANIM_FACING_FRONT_BACK's table
                                              // for a sprite drawn in two
                                              // parts, the second the next
                                              // sprite id (the sprite viewer).
    ANIM_FACING_FRONT_BACK_SWAPPED      = 22, // As ANIM_FACING_FRONT_BACK, with
                                              // the front picture mirrored the
                                              // other way.
    ANIM_FACING_EIGHT_NO_TABLE          = 44, // Unused, with no facing table:
                                              // rung as eight facings by the
                                              // sprite viewer, as The Broken
                                              // Seal's is.
    // Unused, with no facing table: The Broken Seal's eight pictures with three
    // mirrored, rung as eight facings by the sprite viewer.
    ANIM_FACING_EIGHT_PICTURES_MIRRORED = 88
} ANIMATION_FACING_KIND;

// The layers in SPR.entries and the timer step at normal speed.
enum
{
    SPRITE_ANIMATION_COUNT       = 4, // SPR.entries
    SPRITE_ANIMATION_NORMAL_STEP = 16 // one tick in sixteenths
};

#endif
