/* One overlay of The Lost Age, loaded at 0x2008000: ld_script.ld includes
   this file when the build defines OVERLAY and OVERLAY_NAME for the overlay
   of that name, and the block that tests the name is the overlay. Its number
   is its row in the resource directory (system/resource_directory.s), which
   names it the same. The build finds the overlays from the lines that test a
   name, and each overlay's objects from its statements.

   A scene's .text opens with its entry table, src/scene/entry.s, which every
   scene links (each resolves its names against its own code). Its
   import table, imports.o, follows its code: the build writes it for each overlay from imports.inc, a stub for
   each main-image function the overlay's code calls. Each statement names the
   section it places, so the objects keep their order. Its globals follow in
   .bss, in the order its C first declares them (BSS_DATA keeps a global out
   of the commons). */

#define OVERLAY_BASE 0x2008000
#define RODATA(part) */games/tla/src/part.o(.rodata)
#define CACHED_ABC \
    RODATA(graphics/field/cached_a.list) \
    RODATA(graphics/field/cached_b.list) \
    RODATA(graphics/field/cached_c.list)

#ifdef MODERN
#define OVERLAY_MODERN_EXTRA \
    *libgcc.a:*(.text .text.* .rodata .rodata.* .glue_7 .glue_7t .v4_bx) \
    *(.text .text.* .glue_7 .glue_7t .v4_bx) \
    . = ALIGN(4); \
    *(.rodata .rodata.*) \
    . = ALIGN(4); \
    *(.data .data.*)
#define OVERLAY_MODERN_BSS *(.bss .bss.* COMMON)
#define OVERLAY_DISCARD *(.ARM.attributes) *(.ARM.exidx* .ARM.extab*) *(.comment) *(.note*)
#else
#define OVERLAY_MODERN_EXTRA
#define OVERLAY_MODERN_BSS
#define OVERLAY_DISCARD *(.ARM.attributes) *(.comment) *(.note*)
#endif

#define OVERLAY_LAYOUT(entry, object, body, bss_sections) \
SECTIONS \
{ \
    .text OVERLAY_BASE : \
    { \
        */games/tla/src/entry.o(.text) \
        */games/tla/src/object.o(.text) \
        */imports.o(.text) \
        body \
        OVERLAY_MODERN_EXTRA \
    } \
    .bss : \
    { \
        bss_sections \
        OVERLAY_MODERN_BSS \
    } \
    /DISCARD/ : { OVERLAY_DISCARD } \
} \
ASSERT(ADDR(.text) == OverlayArea, "Overlay does not load at OverlayArea") \
ASSERT(ADDR(.text) + SIZEOF(.text) <= ScriptedBattleSnapshot, "Overlay code and data exceed OverlayArea") \
ASSERT(ADDR(.bss) + SIZEOF(.bss) <= ScriptedBattleSnapshot, "Overlay .bss exceeds OverlayArea")

#define OVERLAY_SECTIONS(entry, object, body) \
    OVERLAY_LAYOUT(entry, object, body, */games/tla/src/object.o(.bss COMMON))

/* Standard scene: entry, scene code, imports, scene data, scene bss. */
#define SCENE(name) \
    OVERLAY_SECTIONS(scene/entry, scene/name, */games/tla/src/scene/name.o(.data))
/* Scene with shared rodata placed before, after, or between .data and .data.late. */
#define SCENE_BEFORE(name, before) \
    OVERLAY_SECTIONS(scene/entry, scene/name, before */games/tla/src/scene/name.o(.data))
#define SCENE_AFTER(name, after) \
    OVERLAY_SECTIONS(scene/entry, scene/name, */games/tla/src/scene/name.o(.data) after)
#define SCENE_SPLIT(name, mid) \
    OVERLAY_SECTIONS(scene/entry, scene/name, \
        */games/tla/src/scene/name.o(.data) mid */games/tla/src/scene/name.o(.data.late))
/* Debug room: src/debug/NAME.c. */
#define DEBUG_ROOM(name) \
    OVERLAY_SECTIONS(scene/entry, debug/name, */games/tla/src/debug/name.o(.data))

#if defined(OVERLAY_Title)
SCENE(title)
#elif defined(OVERLAY_Clear)
SCENE_SPLIT(clear,
    RODATA(graphics/clear/tilemap.list)
    RODATA(scene/clear))
#elif defined(OVERLAY_WorldMap)
SCENE_SPLIT(world_map,
    RODATA(graphics/world_map/story.list)
    RODATA(graphics/world_map/storyb.list)
    RODATA(graphics/world_map/storyc.list))
#elif defined(OVERLAY_StaffCredit)
OVERLAY_SECTIONS(scene/entry, scene/staff_credit,
    RODATA(graphics/staff_credit/graphics.list)
    */games/tla/src/scene/staff_credit.o(.data)
    RODATA(graphics/world_map/story.list)
    RODATA(graphics/world_map/storyc.list)
    */games/tla/src/scene/staff_credit.o(.data.late))
#elif defined(OVERLAY_VenusLighthouseEntrance)
SCENE_BEFORE(venus_lighthouse_entrance, RODATA(graphics/field/geyser.list))
#elif defined(OVERLAY_VenusLighthouse)
SCENE(venus_lighthouse)
#elif defined(OVERLAY_SuhallaGate)
SCENE(suhalla_gate)
#elif defined(OVERLAY_Idejima)
SCENE(idejima)
#elif defined(OVERLAY_Daila)
SCENE(daila)
#elif defined(OVERLAY_DailaRooms)
SCENE(daila_rooms)
#elif defined(OVERLAY_KandoreanTemple)
SCENE(kandorean_temple)
#elif defined(OVERLAY_ShrineOfTheSeaGod)
SCENE(shrine_of_the_sea_god)
#elif defined(OVERLAY_DehkanPlateau)
SCENE(dehkan_plateau)
#elif defined(OVERLAY_LemurianShip)
SCENE(lemurian_ship)
#elif defined(OVERLAY_LemurianShipDeck)
SCENE(lemurian_ship_deck)
#elif defined(OVERLAY_Madra)
SCENE(madra)
#elif defined(OVERLAY_MadraRooms)
SCENE(madra_rooms)
#elif defined(OVERLAY_MadraCatacombs)
SCENE(madra_catacombs)
#elif defined(OVERLAY_MadraDrawbridge)
SCENE(madra_drawbridge)
#elif defined(OVERLAY_OseniaCliffs)
SCENE(osenia_cliffs)
#elif defined(OVERLAY_Mikasalla)
SCENE(mikasalla)
#elif defined(OVERLAY_MikasallaRooms)
SCENE(mikasalla_rooms)
#elif defined(OVERLAY_Garoh)
SCENE(garoh)
#elif defined(OVERLAY_GarohRooms)
SCENE(garoh_rooms)
#elif defined(OVERLAY_YampiDesert)
SCENE_SPLIT(yampi_desert, RODATA(graphics/field/geyser.list))
#elif defined(OVERLAY_YampiDesertCave)
SCENE(yampi_desert_cave)
#elif defined(OVERLAY_AirsRock)
SCENE(airs_rock)
#elif defined(OVERLAY_AirsRockInside)
SCENE(airs_rock_inside)
#elif defined(OVERLAY_Alhafra)
SCENE(alhafra)
#elif defined(OVERLAY_AlhafraRooms)
SCENE(alhafra_rooms)
#elif defined(OVERLAY_AlhafraManor)
SCENE(alhafra_manor)
#elif defined(OVERLAY_EasternAlhafra)
SCENE(eastern_alhafra)
#elif defined(OVERLAY_EasternAlhafraShip)
SCENE(eastern_alhafra_ship)
#elif defined(OVERLAY_AlhafranCave)
SCENE(alhafran_cave)
#elif defined(OVERLAY_GondowanCliffs)
SCENE_SPLIT(gondowan_cliffs, RODATA(graphics/field/geyser.list))
#elif defined(OVERLAY_GondowanCliffsHideout)
SCENE(gondowan_cliffs_hideout)
#elif defined(OVERLAY_Naribwe)
SCENE(naribwe)
#elif defined(OVERLAY_NaribweRooms)
SCENE(naribwe_rooms)
#elif defined(OVERLAY_KibomboMountains)
SCENE(kibombo_mountains)
#elif defined(OVERLAY_Kibombo)
SCENE(kibombo)
#elif defined(OVERLAY_GabombaStatue)
SCENE_SPLIT(gabomba_statue, RODATA(graphics/field/cached_a.list))
#elif defined(OVERLAY_GabombaStatueChamber)
SCENE(gabomba_statue_chamber)
#elif defined(OVERLAY_GabombaCatacombs)
SCENE(gabomba_catacombs)
#elif defined(OVERLAY_Islets)
SCENE(islets)
#elif defined(OVERLAY_IsletCave)
SCENE(islet_cave)
#elif defined(OVERLAY_Yallam)
SCENE(yallam)
#elif defined(OVERLAY_YallamRooms)
SCENE(yallam_rooms)
#elif defined(OVERLAY_TaopoSwamp)
SCENE(taopo_swamp)
#elif defined(OVERLAY_ApojiiIslands)
SCENE_AFTER(apojii_islands, RODATA(graphics/field/ground_tiles.list))
#elif defined(OVERLAY_ApojiiIslandsCave)
SCENE(apojii_islands_cave)
#elif defined(OVERLAY_AquaRock)
OVERLAY_SECTIONS(scene/entry, scene/aqua_rock,
    */games/tla/src/scene/aqua_rock.o(.data)
    RODATA(graphics/aqua_rock/tiles.list)
    */games/tla/src/scene/aqua_rock.o(.data.late)
    RODATA(graphics/field/ground_tiles.list))
#elif defined(OVERLAY_AquaRockInside)
SCENE_SPLIT(aqua_rock_inside, RODATA(graphics/aqua_rock_inside/tiles.list))
#elif defined(OVERLAY_IzumoRooms)
SCENE(izumo_rooms)
#elif defined(OVERLAY_Izumo)
SCENE(izumo)
#elif defined(OVERLAY_IzumoRuins)
SCENE(izumo_ruins)
#elif defined(OVERLAY_GaiaRock)
SCENE(gaia_rock)
#elif defined(OVERLAY_GaiaRockInside)
SCENE(gaia_rock_inside)
#elif defined(OVERLAY_Champa)
SCENE(champa)
#elif defined(OVERLAY_ChampaRooms)
SCENE(champa_rooms)
#elif defined(OVERLAY_ChampaSanctum)
SCENE(champa_sanctum)
#elif defined(OVERLAY_ChampaCliffCaves)
SCENE_SPLIT(champa_cliff_caves, RODATA(graphics/field/explosion_palette.list))
#elif defined(OVERLAY_AnkohlRuins)
SCENE(ankohl_ruins)
#elif defined(OVERLAY_SeaOfTime)
SCENE(sea_of_time)
#elif defined(OVERLAY_LemuriaEntrance)
SCENE(lemuria_entrance)
#elif defined(OVERLAY_LemuriaDock)
SCENE(lemuria_dock)
#elif defined(OVERLAY_AncientLemuria)
SCENE(ancient_lemuria)
#elif defined(OVERLAY_Lemuria)
SCENE(lemuria)
#elif defined(OVERLAY_LemuriaRooms)
SCENE(lemuria_rooms)
#elif defined(OVERLAY_LemuriaPalace)
SCENE_SPLIT(lemuria_palace,
    RODATA(graphics/lemuria_palace/tiles.list)
    RODATA(scene/lemuria_palace))
#elif defined(OVERLAY_LemuriaSpring)
SCENE(lemuria_spring)
#elif defined(OVERLAY_TundariaTower)
SCENE(tundaria_tower)
#elif defined(OVERLAY_Settlements)
SCENE(settlements)
#elif defined(OVERLAY_MagmaRock)
SCENE(magma_rock)
#elif defined(OVERLAY_MagmaRockInside)
SCENE(magma_rock_inside)
#elif defined(OVERLAY_AttekaInlet)
SCENE(atteka_inlet)
#elif defined(OVERLAY_Contigo)
SCENE(contigo)
#elif defined(OVERLAY_ShamanVillageCave)
SCENE(shaman_village_cave)
#elif defined(OVERLAY_ShamanVillage)
SCENE(shaman_village)
#elif defined(OVERLAY_TrialRoad)
OVERLAY_SECTIONS(scene/entry, scene/trial_road,
    */games/tla/src/scene/trial_road.o(.data)
    RODATA(graphics/field/geyser.list)
    */games/tla/src/scene/trial_road.o(.data.late)
    RODATA(graphics/trial_road/picture.list)
    */games/tla/src/scene/trial_road.o(.data.last))
#elif defined(OVERLAY_JupiterLighthouseEntrance)
SCENE_BEFORE(jupiter_lighthouse_entrance, CACHED_ABC)
#elif defined(OVERLAY_JupiterLighthouseBasement)
SCENE_BEFORE(jupiter_lighthouse_basement, CACHED_ABC)
#elif defined(OVERLAY_JupiterLighthouseGroundFloor)
SCENE_BEFORE(jupiter_lighthouse_ground_floor, CACHED_ABC)
#elif defined(OVERLAY_JupiterLighthouseCentralRoom)
SCENE_BEFORE(jupiter_lighthouse_central_room, CACHED_ABC)
#elif defined(OVERLAY_JupiterLighthouseSideHalls)
SCENE_SPLIT(jupiter_lighthouse_side_halls, CACHED_ABC)
#elif defined(OVERLAY_JupiterLighthouseLockedDoors)
SCENE_BEFORE(jupiter_lighthouse_locked_doors, CACHED_ABC)
#elif defined(OVERLAY_JupiterLighthouseUpperHall)
SCENE_BEFORE(jupiter_lighthouse_upper_hall, CACHED_ABC)
#elif defined(OVERLAY_JupiterLighthouseCrackedFloor)
SCENE_BEFORE(jupiter_lighthouse_cracked_floor, CACHED_ABC)
#elif defined(OVERLAY_JupiterLighthouseRightTowerLower)
SCENE_SPLIT(jupiter_lighthouse_right_tower_lower, CACHED_ABC)
#elif defined(OVERLAY_JupiterLighthouseLeftTowerLower)
SCENE_SPLIT(jupiter_lighthouse_left_tower_lower, CACHED_ABC)
#elif defined(OVERLAY_JupiterLighthouseRightTowerUpper)
SCENE_BEFORE(jupiter_lighthouse_right_tower_upper, CACHED_ABC)
#elif defined(OVERLAY_JupiterLighthouseTerraces)
SCENE_SPLIT(jupiter_lighthouse_terraces, CACHED_ABC)
#elif defined(OVERLAY_JupiterLighthouseAerie)
SCENE_BEFORE(jupiter_lighthouse_aerie, CACHED_ABC)
#elif defined(OVERLAY_JupiterLighthouseAerieBeacon)
SCENE_SPLIT(jupiter_lighthouse_aerie_beacon, CACHED_ABC)
#elif defined(OVERLAY_Loho)
SCENE_BEFORE(loho, RODATA(graphics/field/explosion_palette.list))
#elif defined(OVERLAY_NorthernReaches)
SCENE_BEFORE(northern_reaches, RODATA(graphics/field/explosion_palette.list))
#elif defined(OVERLAY_Prox)
SCENE(prox)
#elif defined(OVERLAY_Caverns)
SCENE(caverns)
#elif defined(OVERLAY_MarsLighthouseEntrance)
SCENE(mars_lighthouse_entrance)
#elif defined(OVERLAY_MarsLighthouseStarRoom)
SCENE(mars_lighthouse_star_room)
#elif defined(OVERLAY_MarsLighthouseHall)
SCENE(mars_lighthouse_hall)
#elif defined(OVERLAY_MarsLighthouseTowers)
SCENE_SPLIT(mars_lighthouse_towers, CACHED_ABC)
#elif defined(OVERLAY_MarsLighthouseAerie)
SCENE(mars_lighthouse_aerie)
#elif defined(OVERLAY_TreasureIsle)
SCENE(treasure_isle)
#elif defined(OVERLAY_AnemosInnerSanctum)
SCENE(anemos_inner_sanctum)
#elif defined(OVERLAY_AnemosInnerSanctumDullahan)
SCENE_SPLIT(anemos_inner_sanctum_dullahan,
    RODATA(graphics/field/cached_a.list)
    RODATA(graphics/field/cached_d.list))
#elif defined(OVERLAY_MercuryLighthouse)
SCENE(mercury_lighthouse)
#elif defined(OVERLAY_Epilogue)
SCENE_BEFORE(epilogue, RODATA(graphics/epilogue/pal.list))
#elif defined(OVERLAY_MtAlephSummit)
SCENE(mt_aleph_summit)
#elif defined(OVERLAY_Lobby)
SCENE(lobby)
#elif defined(OVERLAY_TestScenes)
DEBUG_ROOM(test_scenes)
#elif defined(OVERLAY_IconTest)
DEBUG_ROOM(level)
#elif defined(OVERLAY_PsynergyTest)
DEBUG_ROOM(psynergy_test)
#elif defined(OVERLAY_PsynergyTest2)
DEBUG_ROOM(psynergy_test_2)
#elif defined(OVERLAY_ShopTest)
DEBUG_ROOM(shop_test)
#else
#error "unknown overlay"
#endif
