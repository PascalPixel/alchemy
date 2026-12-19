#ifndef ALCHEMY_SCENE_EXITS_SUHALLA_H
#define ALCHEMY_SCENE_EXITS_SUHALLA_H

// SceneIdRockRooms's entrances and exits.
enum
{
    ROCK_ROOMS_FROM_SUHALLA_GATE_CHECKPOINT =
        10, // The house at the gate to Suhalla, the one room of the rooms map
            // that is not Lunpa's.
};

// SceneIdSuhallaDesertNorth's doors and entrances: a door's one number names
// both ways.
enum
{
    SUHALLA_DESERT_NORTH_WORLD_MAP            = 1,
    SUHALLA_DESERT_NORTH_SUHALLA_DESERT_SOUTH = 2,
};

// SceneIdSuhallaDesertSouth's doors and entrances: a door's one number names
// both ways.
enum
{
    SUHALLA_DESERT_SOUTH_SUHALLA_DESERT_NORTH      = 1,
    SUHALLA_DESERT_SOUTH_WORLD_MAP                 = 2,
    SUHALLA_DESERT_SOUTH_SUHALLA_DESERT_CAVES_EAST = 3,
    SUHALLA_DESERT_SOUTH_SUHALLA_DESERT_CAVES_WEST = 4,
};

// SceneIdSuhallaDesertCaves's doors and entrances: a door's one number names
// both ways.
enum
{
    SUHALLA_DESERT_CAVES_SUHALLA_DESERT_SOUTH_WEST = 1,
    SUHALLA_DESERT_CAVES_WEST_EAST                 = 2,
    SUHALLA_DESERT_CAVES_EAST_WEST                 = 3,
    SUHALLA_DESERT_CAVES_SUHALLA_DESERT_SOUTH_EAST = 4,
};

// SceneIdSuhalla's doors and entrances: a door's one number names both ways.
enum
{
    SUHALLA_INN         = 1,
    SUHALLA_SANCTUM     = 2,
    SUHALLA_SHOP        = 3,
    SUHALLA_HOUSE_SOUTH = 4,
    SUHALLA_HOUSE_EAST  = 5,
    SUHALLA_SIXTH_UNUSED =
        6,  // In the table at (120, 272), facing east, but led to by no exit.
    SUHALLA_WORLD_MAP = 10,
    SUHALLA_AFTER_BABI_SPOKE =
        90, // In no table row and led to by no exit or script: only the debug
            // scene selector reaches it. Arriving by it sets
            // FLAG_BABI_SPOKE_AFTER_COLOSSO, marking Babi's audience as held,
            // as Babi's Palace's BABI_PALACE_AFTER_COLOSSO sets the story's
            // flags up to Colosso.
};

// SceneIdSuhalla's exits that no entrance shares a number with.
enum
{
    SUHALLA_TO_WORLD_MAP_NORTH = 11,
    SUHALLA_TO_WORLD_MAP_EAST  = 12,
};

// SceneIdTimberRoomsA's doors and entrances: a door's one number names both
// ways.
enum
{
    TIMBER_ROOMS_A_INN = 1,
    TIMBER_ROOMS_A_SANCTUM =
        2, // The room behind Suhalla's sanctum door; the room holds the
           // sanctum; through SUHALLA_SANCTUM.
    TIMBER_ROOMS_A_SHOP =
        3, // The shop behind Suhalla's south-west door; through SUHALLA_SHOP.
    TIMBER_ROOMS_A_HOUSE_SOUTH = 4, // The room behind Suhalla's house south
                                    // door; through SUHALLA_HOUSE_SOUTH.
    TIMBER_ROOMS_A_HOUSE_EAST = 5, // The room behind Suhalla's house east door;
                                   // through SUHALLA_HOUSE_EAST.
    TIMBER_ROOMS_A_SANCTUM_NORTH =
        6, // Before the priest in Suhalla Sanctum, where a party defeated in
           // Suhalla wakes.
    // No exit leads here.
    TIMBER_ROOMS_A_SHOP_UNUSED         = 7,
    TIMBER_ROOMS_A_INN_GUEST_ROOM_WEST = 10,
    TIMBER_ROOMS_A_INN_GUEST_ROOM_EAST = 11,
    TIMBER_ROOMS_A_GUEST_ROOM_WEST_INN = 12,
    TIMBER_ROOMS_A_GUEST_ROOM_EAST_INN = 13,
    TIMBER_ROOMS_A_INN_LOFT            = 14,
    TIMBER_ROOMS_A_LOFT_INN            = 15,
    TIMBER_ROOMS_A_AFTER_BABI_SPOKE =
        90, // In no table row and led to by no exit or script: only the debug
            // scene selector reaches it. Arriving by it marks Babi's audience
            // as held, as SUHALLA_AFTER_BABI_SPOKE does.
};

// SceneIdTimberRoomsA's exits that no entrance shares a number with.
enum
{
    TIMBER_ROOMS_A_INN_TO_SUHALLA         = 1,
    TIMBER_ROOMS_A_SANCTUM_TO_SUHALLA     = 2,
    TIMBER_ROOMS_A_SHOP_TO_SUHALLA        = 3,
    TIMBER_ROOMS_A_HOUSE_SOUTH_TO_SUHALLA = 4,
    TIMBER_ROOMS_A_HOUSE_EAST_TO_SUHALLA  = 5,
};

// SceneIdSuhallaGateCheckpoint's doors and entrances: a door's one number names
// both ways.
enum
{
    SUHALLA_GATE_CHECKPOINT_WORLD_MAP_SOUTH       = 1,
    SUHALLA_GATE_CHECKPOINT_SUHALLA_GATE_DEW_WEST = 2,
    SUHALLA_GATE_CHECKPOINT_ROCK_ROOMS            = 3,
    SUHALLA_GATE_CHECKPOINT_SUHALLA_GATE_DEW_EAST = 4,
    SUHALLA_GATE_CHECKPOINT_WORLD_MAP_EAST        = 5,
};

// SceneIdSuhallaGateDew's doors and entrances: a door's one number names both
// ways.
enum
{
    SUHALLA_GATE_DEW_SUHALLA_GATE_CHECKPOINT_WEST = 1,
    SUHALLA_GATE_DEW_WEST_EAST                    = 2,
    SUHALLA_GATE_DEW_EAST_WEST                    = 3,
    SUHALLA_GATE_DEW_SUHALLA_GATE_CHECKPOINT_EAST = 4,
    SUHALLA_GATE_DEW_GATEWAY_CAVE                 = 5,
};

// SceneIdGatewayCave's doors and entrances: a door's one number names both
// ways.
enum
{
    GATEWAY_CAVE_SUHALLA_GATE_DEW = 1,
    GATEWAY_CAVE_NORTH_SOUTH      = 2,
    GATEWAY_CAVE_SOUTH_NORTH      = 3,
    GATEWAY_CAVE_WORLD_MAP        = 4,
};

#endif
