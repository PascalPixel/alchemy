#ifndef ALCHEMY_SCENE_EXITS_ALTMILLER_CAVE_H
#define ALCHEMY_SCENE_EXITS_ALTMILLER_CAVE_H

// SceneIdAltmillerCaveEntrance's doors and entrances: a door's one number names
// both ways.
enum
{
    ALTMILLER_CAVE_ENTRANCE_WORLD_MAP             = 1,
    ALTMILLER_CAVE_ENTRANCE_TORCH_CHAMBER         = 2,
    ALTMILLER_CAVE_ENTRANCE_TORCH_CHAMBER_PASSAGE = 3,
    ALTMILLER_CAVE_ENTRANCE_ALTMILLER_CAVE_BABI   = 4,
};

// SceneIdAltmillerCaveBabi's doors and entrances: a door's one number names
// both ways.
enum
{
    ALTMILLER_CAVE_BABI_ALTMILLER_CAVE_ENTRANCE   = 10,
    ALTMILLER_CAVE_BABI_ALTMILLER_CAVE_VIAL_CHEST = 11,
};

// SceneIdAltmillerCaveVialChest's doors and entrances: a door's one number
// names both ways.
enum
{
    ALTMILLER_CAVE_VIAL_CHEST_ALTMILLER_CAVE_BABI   = 20,
    ALTMILLER_CAVE_VIAL_CHEST_ALTMILLER_CAVE_SQUALL = 21,
};

// SceneIdAltmillerCaveSquall's doors and entrances: a door's one number names
// both ways.
enum
{
    ALTMILLER_CAVE_SQUALL_ALTMILLER_CAVE_VIAL_CHEST   = 30,
    ALTMILLER_CAVE_SQUALL_ALTMILLER_CAVE_COOKIE_CHEST = 31,
};

// SceneIdAltmillerCaveCookieChest's doors and entrances: a door's one number
// names both ways.
enum
{
    ALTMILLER_CAVE_COOKIE_CHEST_ALTMILLER_CAVE_SQUALL  = 40,
    ALTMILLER_CAVE_COOKIE_CHEST_ALTMILLER_CAVE_DRAUGHT = 41,
};

// SceneIdAltmillerCaveDraught's doors and entrances: a door's one number names
// both ways.
enum
{
    ALTMILLER_CAVE_DRAUGHT_ALTMILLER_CAVE_COOKIE_CHEST = 50,
    ALTMILLER_CAVE_DRAUGHT_ROCKS                       = 51,
    ALTMILLER_CAVE_DRAUGHT_ROCKS_PILLAR_CAVE           = 52,
    ALTMILLER_CAVE_DRAUGHT_ROCKS_CHEST                 = 53,
    ALTMILLER_CAVE_DRAUGHT_CHEST_ROCKS                 = 54,
};

#endif
