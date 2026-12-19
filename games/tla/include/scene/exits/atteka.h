#ifndef ALCHEMY_SCENE_EXITS_ATTEKA_H
#define ALCHEMY_SCENE_EXITS_ATTEKA_H

// SceneIdAttekaInlet's doors and entrances: a door's one number names both
// ways.
enum
{
    ATTEKA_INLET_LEMURIAN_SHIP_CABINS     = 1,
    ATTEKA_INLET_ATTEKA_INLET_GEODE_SOUTH = 2,
    ATTEKA_INLET_ATTEKA_INLET_GEODE_NORTH = 3,
    ATTEKA_INLET_WORLD_MAP_WEST           = 4,
};

// SceneIdAttekaInletGeode's doors and entrances: a door's one number names both
// ways.
enum
{
    ATTEKA_INLET_GEODE_ATTEKA_INLET_SOUTH = 1,
    ATTEKA_INLET_GEODE_WORLD_MAP_NORTH    = 2,
    ATTEKA_INLET_GEODE_CONTIGO_SHOPS      = 3,
    ATTEKA_INLET_GEODE_ATTEKA_INLET_NORTH = 5,
};

// SceneIdAttekaInletGeode's exits that no entrance shares a number with.
enum
{
    ATTEKA_INLET_GEODE_TO_WORLD_MAP_SOUTH = 6,
};

// SceneIdContigo's doors and entrances: a door's one number names both ways.
enum
{
    CONTIGO_WORLD_MAP                      = 1,
    CONTIGO_CONTIGO_SHOPS_SOUTH            = 2,
    CONTIGO_CONTIGO_SHOPS_SOUTHWEST        = 3,
    CONTIGO_CONTIGO_LUCKY_DICE_SOUTHWEST   = 4,
    CONTIGO_CONTIGO_SHOPS_WEST             = 5,
    CONTIGO_CONTIGO_LUCKY_DICE_NORTHEAST   = 6,
    CONTIGO_CONTIGO_LUCKY_DICE_EAST        = 7,
    CONTIGO_CONTIGO_SHOPS_EAST             = 8,
    CONTIGO_CONTIGO_SHOPS_NORTHEAST_A      = 9,
    CONTIGO_CONTIGO_SHOPS_NORTHEAST_B      = 10,
    CONTIGO_CONTIGO_SHOPS_NORTH            = 11,
    CONTIGO_CONTIGO_GEOGLYPH               = 12,
    CONTIGO_FROM_ANEMOS_INNER_SANCTUM_GATE = 99,
};

// SceneIdContigoShops's doors and entrances: a door's one number names both
// ways.
enum
{
    CONTIGO_SHOPS_CONTIGO_SOUTH       = 1,
    CONTIGO_SHOPS_CONTIGO_SOUTHWEST   = 2,
    CONTIGO_SHOPS_CONTIGO_NORTHEAST_B = 3,
    CONTIGO_SHOPS_CONTIGO_NORTH       = 4,
    CONTIGO_SHOPS_CONTIGO_EAST        = 5,
    CONTIGO_SHOPS_CONTIGO_NORTHEAST_A = 6,
    CONTIGO_SHOPS_CONTIGO_WEST        = 7,
    CONTIGO_SHOPS_ATTEKA_INLET_GEODE  = 21,
};

// SceneIdContigoLuckyDice's doors and entrances: a door's one number names both
// ways.
enum
{
    CONTIGO_LUCKY_DICE_CONTIGO_NORTHEAST = 8,
    CONTIGO_LUCKY_DICE_CONTIGO_EAST      = 9,
    CONTIGO_LUCKY_DICE_CONTIGO_SOUTHWEST = 10,
};

// SceneIdContigoGeoglyph's doors and entrances: a door's one number names both
// ways.
enum
{
    CONTIGO_GEOGLYPH_CONTIGO                                 = 21,
    CONTIGO_GEOGLYPH_ANEMOS_INNER_SANCTUM_DULLAHAN_NORTH     = 22,
    CONTIGO_GEOGLYPH_ANEMOS_INNER_SANCTUM_DULLAHAN_NORTHEAST = 23,
    CONTIGO_GEOGLYPH_ANEMOS_INNER_SANCTUM_DULLAHAN_SOUTH     = 24,
};

#endif
