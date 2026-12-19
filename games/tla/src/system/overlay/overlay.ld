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
#define TEXT(part)   */games/tla/src/part.o(.text)
#define RODATA(part) */games/tla/src/part.o(.rodata)
#define DATA(part)   */games/tla/src/part.o(.data)
#define CACHED_ABC \
    RODATA(graphics/field/cached_a.list) \
    RODATA(graphics/field/cached_b.list) \
    RODATA(graphics/field/cached_c.list)

#define FIELD_EFFECT_TEXT \
    TEXT(scene/shared/actor_set_sprite_priority) \
    TEXT(field/field_effect_move) \
    TEXT(scene/shared/field_effect_spawn)

#define SILHOUETTE_ACTOR_TEXT \
    TEXT(scene/shared/actor_set_sprite_priority) \
    TEXT(scene/shared/actor_create_silhouette) \
    TEXT(scene/shared/scene_create_actor) \
    TEXT(field/field_effect_move)

#define SILHOUETTE_IMPORTED_ACTOR_TEXT \
    TEXT(scene/shared/actor_set_sprite_priority) \
    TEXT(scene/shared/actor_create_silhouette) \
    TEXT(scene/shared/scene_create_imported_actor) \
    TEXT(field/field_effect_move)

#define GROUND_PARTICLES_TEXT \
    TEXT(scene/shared/ground_particles_draw) \
    TEXT(scene/shared/ground_particles_start) \
    TEXT(scene/shared/ground_particles_set_anchor)

#define VENT_ACCESSORS_TEXT \
    TEXT(scene/shared/vent_advance_counter) \
    TEXT(scene/shared/vent_set_gust) \
    TEXT(scene/shared/vent_set_id)

#define POUND_TARGET_TEXT \
    TEXT(scene/shared/pound_sink_target) \
    TEXT(scene/shared/actor_set_metatile_open)

#define CRACKED_TILE_TEXT \
    FIELD_EFFECT_TEXT \
    TEXT(scene/shared/cracked_tile_mask) \
    TEXT(scene/shared/cracked_tile_find) \
    TEXT(scene/shared/leader_center_in_metatile) \
    TEXT(scene/shared/cracked_tile_crack) \
    TEXT(scene/shared/cracked_tile_fall) \
    TEXT(field/field_effect_advance_motion) \
    TEXT(scene/shared/cracked_tile_drop_in) \
    TEXT(scene/shared/cracked_tile_step) \
    TEXT(scene/shared/cracked_tile_place_landing)

#define FIELD_EFFECT_DATA      DATA(scene/shared/field_effect_duration_scripts)
#define DEFAULT_ENTRANCES_DATA DATA(scene/shared/scene_entrances_default)
#define MAPLESS_ENTRANCES_DATA DATA(scene/shared/scene_entrances_mapless)
#define DOOR_WALK_DATA         DATA(scene/shared/leader_walk_through_door_script)
#define PUSH_DATA \
    DATA(scene/shared/push_kinds) \
    DATA(scene/shared/push_leader_steps)
#define DUST_SCRIPTS_DATA \
    DATA(scene/shared/dust_scatter_script) \
    DATA(scene/shared/dust_burst_script)

#define LIGHT_SPRITES_TEXT(add) \
    TEXT(scene/shared/light_sprites_draw) \
    TEXT(scene/shared/light_sprites_init_channel_pieces) \
    TEXT(scene/shared/light_sprites_init_path_glows) \
    TEXT(scene/shared/light_sprites_init_energy_block_glow) \
    TEXT(scene/shared/add) \
    TEXT(scene/shared/light_sprites_set_priority)

#define JUPITER_LIGHTHOUSE_WHIRLWIND_TEXT(carry, update, smoke, add) \
    TEXT(scene/shared/carry) \
    TEXT(scene/shared/position_flat_distance) \
    TEXT(scene/shared/update) \
    TEXT(scene/shared/whirlwind_spawn) \
    TEXT(scene/shared/smoke) \
    TEXT(scene/shared/jupiter_lighthouse_place_raised_actors) \
    LIGHT_SPRITES_TEXT(add)

#define JUPITER_LIGHTHOUSE_TEXT(carry, update, smoke, add) \
    TEXT(scene/shared/scene_set_arrival_flags) \
    TEXT(scene/shared/palette_cycle_set_pauses_in_scripts) \
    TEXT(scene/shared/palette_cycle_step) \
    TEXT(scene/shared/jupiter_lighthouse_load_palettes) \
    TEXT(scene/shared/actor_raise_from_metatile) \
    JUPITER_LIGHTHOUSE_WHIRLWIND_TEXT(carry, update, smoke, add) \
    CRACKED_TILE_TEXT

#define JUPITER_LIGHTHOUSE_LOWER_TEXT \
    JUPITER_LIGHTHOUSE_TEXT(whirlwind_carry_leader_lower, whirlwind_update_lower, actor_emit_smoke, light_sprites_add)
#define JUPITER_LIGHTHOUSE_UPPER_TEXT \
    JUPITER_LIGHTHOUSE_TEXT(whirlwind_carry_leader, whirlwind_update, actor_emit_smoke, light_sprites_add)
#define JUPITER_LIGHTHOUSE_BEACON_TEXT \
    JUPITER_LIGHTHOUSE_TEXT(whirlwind_carry_leader, whirlwind_update, actor_emit_smoke_unused, light_sprites_add_counted)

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

#define OVERLAY_LAYOUT_EX(entry, pre_text, object, post_text, body, bss_sections) \
SECTIONS \
{ \
    .text OVERLAY_BASE : \
    { \
        */games/tla/src/entry.o(.text) \
        pre_text \
        */games/tla/src/object.o(.text) \
        post_text \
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

#define OVERLAY_LAYOUT(entry, object, body, bss_sections) \
    OVERLAY_LAYOUT_EX(entry, , object, , body, bss_sections)

#define OVERLAY_SCENE(name, pre_text, post_text, body) \
    OVERLAY_LAYOUT_EX(scene/entry, pre_text, scene/name, post_text, body, \
        */games/tla/src/scene/name.o(.bss COMMON))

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
OVERLAY_SCENE(title, , ,
    MAPLESS_ENTRANCES_DATA
    DATA(scene/title))
#elif defined(OVERLAY_Clear)
SCENE_SPLIT(clear,
    RODATA(graphics/clear/tilemap.list)
    RODATA(scene/clear))
#elif defined(OVERLAY_WorldMap)
OVERLAY_SCENE(world_map, , TEXT(scene/shared/world_map_gauge),
    DATA(scene/world_map)
    RODATA(graphics/world_map/story.list)
    RODATA(graphics/world_map/storyb.list)
    RODATA(graphics/world_map/storyc.list)
    */games/tla/src/scene/world_map.o(.data.late))
#elif defined(OVERLAY_StaffCredit)
OVERLAY_SCENE(staff_credit, , TEXT(scene/shared/world_map_gauge),
    RODATA(graphics/staff_credit/graphics.list)
    */games/tla/src/scene/staff_credit.o(.data)
    RODATA(graphics/world_map/story.list)
    RODATA(graphics/world_map/storyc.list)
    */games/tla/src/scene/staff_credit.o(.data.late))
#elif defined(OVERLAY_VenusLighthouseEntrance)
SCENE_BEFORE(venus_lighthouse_entrance, RODATA(graphics/field/geyser.list))
#elif defined(OVERLAY_VenusLighthouse)
OVERLAY_SCENE(venus_lighthouse, TEXT(scene/shared/actor_set_sprite_priority), ,
    DATA(scene/venus_lighthouse))
#elif defined(OVERLAY_SuhallaGate)
SCENE(suhalla_gate)
#elif defined(OVERLAY_Idejima)
SCENE(idejima)
#elif defined(OVERLAY_Daila)
SCENE(daila)
#elif defined(OVERLAY_DailaRooms)
SCENE(daila_rooms)
#elif defined(OVERLAY_KandoreanTemple)
OVERLAY_SCENE(kandorean_temple, FIELD_EFFECT_TEXT, ,
    FIELD_EFFECT_DATA
    DATA(scene/kandorean_temple))
#elif defined(OVERLAY_ShrineOfTheSeaGod)
OVERLAY_SCENE(shrine_of_the_sea_god, FIELD_EFFECT_TEXT, ,
    FIELD_EFFECT_DATA
    DATA(scene/shrine_of_the_sea_god))
#elif defined(OVERLAY_DehkanPlateau)
OVERLAY_SCENE(dehkan_plateau, , ,
    DUST_SCRIPTS_DATA
    FIELD_EFFECT_DATA
    DATA(scene/dehkan_plateau))
#elif defined(OVERLAY_LemurianShip)
OVERLAY_SCENE(lemurian_ship, , ,
    DOOR_WALK_DATA
    DATA(scene/lemurian_ship))
#elif defined(OVERLAY_LemurianShipDeck)
SCENE(lemurian_ship_deck)
#elif defined(OVERLAY_Madra)
OVERLAY_SCENE(madra, , ,
    DEFAULT_ENTRANCES_DATA
    DATA(scene/madra))
#elif defined(OVERLAY_MadraRooms)
SCENE(madra_rooms)
#elif defined(OVERLAY_MadraCatacombs)
OVERLAY_SCENE(madra_catacombs, , ,
    DOOR_WALK_DATA
    DATA(scene/madra_catacombs))
#elif defined(OVERLAY_MadraDrawbridge)
SCENE(madra_drawbridge)
#elif defined(OVERLAY_OseniaCliffs)
SCENE(osenia_cliffs)
#elif defined(OVERLAY_Mikasalla)
SCENE(mikasalla)
#elif defined(OVERLAY_MikasallaRooms)
SCENE(mikasalla_rooms)
#elif defined(OVERLAY_Garoh)
OVERLAY_SCENE(garoh, FIELD_EFFECT_TEXT, ,
    FIELD_EFFECT_DATA
    DATA(scene/garoh))
#elif defined(OVERLAY_GarohRooms)
OVERLAY_SCENE(garoh_rooms, , ,
    DEFAULT_ENTRANCES_DATA
    DATA(scene/garoh_rooms))
#elif defined(OVERLAY_YampiDesert)
OVERLAY_SCENE(yampi_desert, FIELD_EFFECT_TEXT, ,
    FIELD_EFFECT_DATA
    DATA(scene/yampi_desert)
    RODATA(graphics/field/geyser.list)
    */games/tla/src/scene/yampi_desert.o(.data.late))
#elif defined(OVERLAY_YampiDesertCave)
OVERLAY_SCENE(yampi_desert_cave, , ,
    PUSH_DATA
    DATA(scene/yampi_desert_cave))
#elif defined(OVERLAY_AirsRock)
OVERLAY_SCENE(airs_rock, SILHOUETTE_ACTOR_TEXT, ,
    FIELD_EFFECT_DATA
    DATA(scene/airs_rock))
#elif defined(OVERLAY_AirsRockInside)
OVERLAY_SCENE(airs_rock_inside, , ,
    FIELD_EFFECT_DATA
    DATA(scene/airs_rock_inside))
#elif defined(OVERLAY_Alhafra)
SCENE(alhafra)
#elif defined(OVERLAY_AlhafraRooms)
SCENE(alhafra_rooms)
#elif defined(OVERLAY_AlhafraManor)
SCENE(alhafra_manor)
#elif defined(OVERLAY_EasternAlhafra)
OVERLAY_SCENE(eastern_alhafra, , POUND_TARGET_TEXT,
    PUSH_DATA
    DATA(scene/eastern_alhafra))
#elif defined(OVERLAY_EasternAlhafraShip)
SCENE(eastern_alhafra_ship)
#elif defined(OVERLAY_AlhafranCave)
OVERLAY_SCENE(alhafran_cave, , POUND_TARGET_TEXT,
    DATA(scene/alhafran_cave))
#elif defined(OVERLAY_GondowanCliffs)
OVERLAY_SCENE(gondowan_cliffs, , ,
    FIELD_EFFECT_DATA
    DATA(scene/gondowan_cliffs)
    RODATA(graphics/field/geyser.list)
    */games/tla/src/scene/gondowan_cliffs.o(.data.late))
#elif defined(OVERLAY_GondowanCliffsHideout)
SCENE(gondowan_cliffs_hideout)
#elif defined(OVERLAY_Naribwe)
SCENE(naribwe)
#elif defined(OVERLAY_NaribweRooms)
OVERLAY_SCENE(naribwe_rooms, , ,
    DEFAULT_ENTRANCES_DATA
    DATA(scene/naribwe_rooms))
#elif defined(OVERLAY_KibomboMountains)
SCENE(kibombo_mountains)
#elif defined(OVERLAY_Kibombo)
SCENE(kibombo)
#elif defined(OVERLAY_GabombaStatue)
OVERLAY_SCENE(gabomba_statue, FIELD_EFFECT_TEXT, POUND_TARGET_TEXT,
    FIELD_EFFECT_DATA
    DATA(scene/gabomba_statue)
    RODATA(graphics/field/cached_a.list)
    */games/tla/src/scene/gabomba_statue.o(.data.late))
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
OVERLAY_SCENE(taopo_swamp, , VENT_ACCESSORS_TEXT,
    DATA(scene/taopo_swamp))
#elif defined(OVERLAY_ApojiiIslands)
OVERLAY_SCENE(apojii_islands, SILHOUETTE_ACTOR_TEXT, GROUND_PARTICLES_TEXT,
    FIELD_EFFECT_DATA
    DATA(scene/apojii_islands)
    RODATA(graphics/field/ground_tiles.list))
#elif defined(OVERLAY_ApojiiIslandsCave)
SCENE(apojii_islands_cave)
#elif defined(OVERLAY_AquaRock)
OVERLAY_SCENE(aqua_rock,
    TEXT(scene/shared/actor_set_sprite_priority)
    TEXT(scene/shared/actor_create_silhouette),
    GROUND_PARTICLES_TEXT,
    FIELD_EFFECT_DATA
    DATA(scene/aqua_rock)
    RODATA(graphics/aqua_rock/tiles.list)
    */games/tla/src/scene/aqua_rock.o(.data.late)
    RODATA(graphics/field/ground_tiles.list))
#elif defined(OVERLAY_AquaRockInside)
OVERLAY_SCENE(aqua_rock_inside, SILHOUETTE_ACTOR_TEXT, VENT_ACCESSORS_TEXT,
    FIELD_EFFECT_DATA
    DATA(scene/aqua_rock_inside)
    RODATA(graphics/aqua_rock_inside/tiles.list)
    DATA(scene/shared/dust_burst_script)
    */games/tla/src/scene/aqua_rock_inside.o(.data.late))
#elif defined(OVERLAY_IzumoRooms)
SCENE(izumo_rooms)
#elif defined(OVERLAY_Izumo)
SCENE(izumo)
#elif defined(OVERLAY_IzumoRuins)
OVERLAY_SCENE(izumo_ruins, , ,
    DUST_SCRIPTS_DATA
    FIELD_EFFECT_DATA
    DATA(scene/izumo_ruins))
#elif defined(OVERLAY_GaiaRock)
OVERLAY_SCENE(gaia_rock, , ,
    DATA(scene/gaia_rock)
    DATA(scene/shared/debris_script)
    DATA(scene/shared/stone_head_rise_script))
#elif defined(OVERLAY_GaiaRockInside)
OVERLAY_SCENE(gaia_rock_inside, SILHOUETTE_ACTOR_TEXT, ,
    FIELD_EFFECT_DATA
    DATA(scene/gaia_rock_inside)
    DATA(scene/shared/debris_script)
    DATA(scene/shared/stone_head_rise_script))
#elif defined(OVERLAY_Champa)
SCENE(champa)
#elif defined(OVERLAY_ChampaRooms)
SCENE(champa_rooms)
#elif defined(OVERLAY_ChampaSanctum)
OVERLAY_SCENE(champa_sanctum, , ,
    DEFAULT_ENTRANCES_DATA
    DATA(scene/champa_sanctum))
#elif defined(OVERLAY_ChampaCliffCaves)
SCENE_SPLIT(champa_cliff_caves, RODATA(graphics/field/explosion_palette.list))
#elif defined(OVERLAY_AnkohlRuins)
OVERLAY_SCENE(ankohl_ruins, SILHOUETTE_IMPORTED_ACTOR_TEXT, ,
    FIELD_EFFECT_DATA
    DATA(scene/ankohl_ruins))
#elif defined(OVERLAY_SeaOfTime)
OVERLAY_SCENE(sea_of_time, SILHOUETTE_IMPORTED_ACTOR_TEXT, ,
    FIELD_EFFECT_DATA
    DATA(scene/sea_of_time))
#elif defined(OVERLAY_LemuriaEntrance)
SCENE(lemuria_entrance)
#elif defined(OVERLAY_LemuriaDock)
SCENE(lemuria_dock)
#elif defined(OVERLAY_AncientLemuria)
SCENE(ancient_lemuria)
#elif defined(OVERLAY_Lemuria)
SCENE(lemuria)
#elif defined(OVERLAY_LemuriaRooms)
OVERLAY_SCENE(lemuria_rooms, , ,
    DEFAULT_ENTRANCES_DATA
    DATA(scene/lemuria_rooms))
#elif defined(OVERLAY_LemuriaPalace)
SCENE_SPLIT(lemuria_palace,
    RODATA(graphics/lemuria_palace/tiles.list)
    RODATA(scene/lemuria_palace))
#elif defined(OVERLAY_LemuriaSpring)
SCENE(lemuria_spring)
#elif defined(OVERLAY_TundariaTower)
OVERLAY_SCENE(tundaria_tower,
    TEXT(scene/shared/actor_set_sprite_priority)
    TEXT(field/field_effect_move), ,
    FIELD_EFFECT_DATA
    DATA(scene/tundaria_tower))
#elif defined(OVERLAY_Settlements)
OVERLAY_SCENE(settlements, FIELD_EFFECT_TEXT, ,
    FIELD_EFFECT_DATA
    DATA(scene/settlements))
#elif defined(OVERLAY_MagmaRock)
OVERLAY_SCENE(magma_rock,
    TEXT(scene/shared/actor_set_sprite_priority)
    TEXT(scene/shared/actor_create_silhouette),
    TEXT(scene/shared/rock_end_falling),
    FIELD_EFFECT_DATA
    DATA(scene/shared/push_leader_steps)
    DATA(scene/shared/magma_rock_ember_scripts)
    DATA(scene/magma_rock))
#elif defined(OVERLAY_MagmaRockInside)
OVERLAY_SCENE(magma_rock_inside,
    TEXT(scene/shared/actor_set_sprite_priority)
    TEXT(scene/shared/actor_create_silhouette),
    TEXT(scene/shared/rock_end_falling),
    FIELD_EFFECT_DATA
    DATA(scene/shared/push_leader_steps)
    DATA(scene/shared/magma_rock_ember_scripts)
    DATA(scene/magma_rock_inside))
#elif defined(OVERLAY_AttekaInlet)
SCENE(atteka_inlet)
#elif defined(OVERLAY_Contigo)
OVERLAY_SCENE(contigo, , ,
    DATA(scene/shared/light_ring_tiles)
    FIELD_EFFECT_DATA
    DATA(scene/contigo))
#elif defined(OVERLAY_ShamanVillageCave)
OVERLAY_SCENE(shaman_village_cave, , ,
    DEFAULT_ENTRANCES_DATA
    DATA(scene/shaman_village_cave))
#elif defined(OVERLAY_ShamanVillage)
OVERLAY_SCENE(shaman_village,
    TEXT(scene/shared/actor_set_sprite_priority)
    TEXT(field/field_effect_move), ,
    FIELD_EFFECT_DATA
    DATA(scene/shaman_village))
#elif defined(OVERLAY_TrialRoad)
OVERLAY_SCENE(trial_road, , ,
    DATA(scene/trial_road)
    RODATA(graphics/field/geyser.list)
    DUST_SCRIPTS_DATA
    */games/tla/src/scene/trial_road.o(.data.late)
    RODATA(graphics/trial_road/picture.list)
    */games/tla/src/scene/trial_road.o(.data.last))
#elif defined(OVERLAY_JupiterLighthouseEntrance)
OVERLAY_SCENE(jupiter_lighthouse_entrance, , JUPITER_LIGHTHOUSE_LOWER_TEXT,
    CACHED_ABC
    FIELD_EFFECT_DATA
    DEFAULT_ENTRANCES_DATA
    DATA(scene/jupiter_lighthouse_entrance))
#elif defined(OVERLAY_JupiterLighthouseBasement)
OVERLAY_SCENE(jupiter_lighthouse_basement, ,
    JUPITER_LIGHTHOUSE_WHIRLWIND_TEXT(whirlwind_carry_leader_lower, whirlwind_update_lower, actor_emit_smoke, light_sprites_add)
    CRACKED_TILE_TEXT,
    CACHED_ABC
    FIELD_EFFECT_DATA
    DEFAULT_ENTRANCES_DATA
    DATA(scene/jupiter_lighthouse_basement))
#elif defined(OVERLAY_JupiterLighthouseGroundFloor)
OVERLAY_SCENE(jupiter_lighthouse_ground_floor, ,
    JUPITER_LIGHTHOUSE_TEXT(whirlwind_carry_leader_lower, whirlwind_update_lower, actor_emit_smoke_unused, light_sprites_add),
    CACHED_ABC
    FIELD_EFFECT_DATA
    DEFAULT_ENTRANCES_DATA
    DATA(scene/jupiter_lighthouse_ground_floor))
#elif defined(OVERLAY_JupiterLighthouseCentralRoom)
OVERLAY_SCENE(jupiter_lighthouse_central_room, , JUPITER_LIGHTHOUSE_LOWER_TEXT,
    CACHED_ABC
    FIELD_EFFECT_DATA
    DEFAULT_ENTRANCES_DATA
    DATA(scene/jupiter_lighthouse_central_room))
#elif defined(OVERLAY_JupiterLighthouseSideHalls)
OVERLAY_SCENE(jupiter_lighthouse_side_halls, ,
    LIGHT_SPRITES_TEXT(light_sprites_add)
    CRACKED_TILE_TEXT,
    PUSH_DATA
    DATA(scene/jupiter_lighthouse_side_halls)
    CACHED_ABC
    FIELD_EFFECT_DATA
    DEFAULT_ENTRANCES_DATA
    */games/tla/src/scene/jupiter_lighthouse_side_halls.o(.data.late))
#elif defined(OVERLAY_JupiterLighthouseLockedDoors)
OVERLAY_SCENE(jupiter_lighthouse_locked_doors, , JUPITER_LIGHTHOUSE_UPPER_TEXT,
    CACHED_ABC
    FIELD_EFFECT_DATA
    DEFAULT_ENTRANCES_DATA
    DATA(scene/jupiter_lighthouse_locked_doors))
#elif defined(OVERLAY_JupiterLighthouseUpperHall)
OVERLAY_SCENE(jupiter_lighthouse_upper_hall, ,
    LIGHT_SPRITES_TEXT(light_sprites_add)
    CRACKED_TILE_TEXT,
    CACHED_ABC
    FIELD_EFFECT_DATA
    DATA(scene/jupiter_lighthouse_upper_hall))
#elif defined(OVERLAY_JupiterLighthouseCrackedFloor)
OVERLAY_SCENE(jupiter_lighthouse_cracked_floor, ,
    JUPITER_LIGHTHOUSE_TEXT(whirlwind_carry_leader, whirlwind_update, actor_emit_smoke, light_sprites_add_counted),
    CACHED_ABC
    FIELD_EFFECT_DATA
    DEFAULT_ENTRANCES_DATA
    DATA(scene/jupiter_lighthouse_cracked_floor))
#elif defined(OVERLAY_JupiterLighthouseRightTowerLower)
OVERLAY_SCENE(jupiter_lighthouse_right_tower_lower, ,
    TEXT(scene/shared/scene_set_arrival_flags)
    TEXT(scene/shared/palette_cycle_set_pauses_in_scripts)
    TEXT(scene/shared/palette_cycle_step)
    TEXT(scene/shared/jupiter_lighthouse_load_palettes)
    TEXT(scene/shared/actor_raise_from_metatile)
    TEXT(scene/shared/whirlwind_carry_leader)
    TEXT(scene/shared/position_flat_distance)
    TEXT(scene/shared/whirlwind_update)
    TEXT(scene/shared/whirlwind_spawn)
    TEXT(scene/shared/actor_emit_smoke)
    TEXT(scene/shared/jupiter_lighthouse_place_raised_actors)
    TEXT(scene/shared/actors_set_metatiles_open)
    TEXT(scene/shared/pound_sink_target)
    TEXT(scene/shared/actor_set_metatile_open)
    LIGHT_SPRITES_TEXT(light_sprites_add_counted)
    CRACKED_TILE_TEXT,
    DATA(scene/jupiter_lighthouse_right_tower_lower)
    CACHED_ABC
    FIELD_EFFECT_DATA
    */games/tla/src/scene/jupiter_lighthouse_right_tower_lower.o(.data.late))
#elif defined(OVERLAY_JupiterLighthouseLeftTowerLower)
OVERLAY_SCENE(jupiter_lighthouse_left_tower_lower, ,
    LIGHT_SPRITES_TEXT(light_sprites_add)
    CRACKED_TILE_TEXT,
    PUSH_DATA
    DATA(scene/jupiter_lighthouse_left_tower_lower)
    CACHED_ABC
    FIELD_EFFECT_DATA
    DEFAULT_ENTRANCES_DATA
    */games/tla/src/scene/jupiter_lighthouse_left_tower_lower.o(.data.late))
#elif defined(OVERLAY_JupiterLighthouseRightTowerUpper)
OVERLAY_SCENE(jupiter_lighthouse_right_tower_upper, , JUPITER_LIGHTHOUSE_UPPER_TEXT,
    CACHED_ABC
    FIELD_EFFECT_DATA
    DEFAULT_ENTRANCES_DATA
    DATA(scene/jupiter_lighthouse_right_tower_upper))
#elif defined(OVERLAY_JupiterLighthouseTerraces)
OVERLAY_SCENE(jupiter_lighthouse_terraces, , JUPITER_LIGHTHOUSE_UPPER_TEXT,
    DATA(scene/jupiter_lighthouse_terraces)
    CACHED_ABC
    FIELD_EFFECT_DATA
    */games/tla/src/scene/jupiter_lighthouse_terraces.o(.data.late))
#elif defined(OVERLAY_JupiterLighthouseAerie)
OVERLAY_SCENE(jupiter_lighthouse_aerie, , ,
    CACHED_ABC
    FIELD_EFFECT_DATA
    DATA(scene/jupiter_lighthouse_aerie))
#elif defined(OVERLAY_JupiterLighthouseAerieBeacon)
OVERLAY_SCENE(jupiter_lighthouse_aerie_beacon, , JUPITER_LIGHTHOUSE_BEACON_TEXT,
    DATA(scene/jupiter_lighthouse_aerie_beacon)
    CACHED_ABC
    FIELD_EFFECT_DATA
    */games/tla/src/scene/jupiter_lighthouse_aerie_beacon.o(.data.late))
#elif defined(OVERLAY_Loho)
SCENE_BEFORE(loho, RODATA(graphics/field/explosion_palette.list))
#elif defined(OVERLAY_NorthernReaches)
SCENE_BEFORE(northern_reaches, RODATA(graphics/field/explosion_palette.list))
#elif defined(OVERLAY_Prox)
OVERLAY_SCENE(prox, FIELD_EFFECT_TEXT, TEXT(scene/shared/rock_end_falling),
    FIELD_EFFECT_DATA
    DOOR_WALK_DATA
    DATA(scene/prox))
#elif defined(OVERLAY_Caverns)
OVERLAY_SCENE(caverns, SILHOUETTE_IMPORTED_ACTOR_TEXT, ,
    FIELD_EFFECT_DATA
    DATA(scene/caverns))
#elif defined(OVERLAY_MarsLighthouseEntrance)
OVERLAY_SCENE(mars_lighthouse_entrance, ,
    TEXT(scene/shared/actors_set_metatiles_open)
    POUND_TARGET_TEXT,
    DATA(scene/mars_lighthouse_entrance))
#elif defined(OVERLAY_MarsLighthouseStarRoom)
OVERLAY_SCENE(mars_lighthouse_star_room, ,
    TEXT(scene/shared/cracked_tile_find)
    TEXT(scene/shared/leader_center_in_metatile)
    TEXT(scene/shared/cracked_tile_crack)
    TEXT(scene/shared/cracked_tile_fall)
    TEXT(field/field_effect_advance_motion)
    TEXT(scene/shared/cracked_tile_drop_in)
    TEXT(scene/shared/cracked_tile_step)
    TEXT(scene/shared/cracked_tile_place_landing),
    DATA(scene/shared/debris_script)
    DATA(scene/mars_lighthouse_star_room))
#elif defined(OVERLAY_MarsLighthouseHall)
SCENE(mars_lighthouse_hall)
#elif defined(OVERLAY_MarsLighthouseTowers)
OVERLAY_SCENE(mars_lighthouse_towers, , ,
    DATA(scene/mars_lighthouse_towers)
    PUSH_DATA
    CACHED_ABC
    */games/tla/src/scene/mars_lighthouse_towers.o(.data.late))
#elif defined(OVERLAY_MarsLighthouseAerie)
SCENE(mars_lighthouse_aerie)
#elif defined(OVERLAY_TreasureIsle)
OVERLAY_SCENE(treasure_isle, SILHOUETTE_ACTOR_TEXT, ,
    FIELD_EFFECT_DATA
    DATA(scene/treasure_isle))
#elif defined(OVERLAY_AnemosInnerSanctum)
OVERLAY_SCENE(anemos_inner_sanctum, ,
    TEXT(scene/shared/cracked_tile_step)
    TEXT(scene/shared/cracked_tile_place_landing),
    DATA(scene/anemos_inner_sanctum))
#elif defined(OVERLAY_AnemosInnerSanctumDullahan)
OVERLAY_SCENE(anemos_inner_sanctum_dullahan, SILHOUETTE_IMPORTED_ACTOR_TEXT, ,
    FIELD_EFFECT_DATA
    DATA(scene/anemos_inner_sanctum_dullahan)
    RODATA(graphics/field/cached_a.list)
    RODATA(graphics/field/cached_d.list)
    */games/tla/src/scene/anemos_inner_sanctum_dullahan.o(.data.late))
#elif defined(OVERLAY_MercuryLighthouse)
SCENE(mercury_lighthouse)
#elif defined(OVERLAY_Epilogue)
OVERLAY_SCENE(epilogue, , ,
    RODATA(graphics/epilogue/pal.list)
    MAPLESS_ENTRANCES_DATA
    DATA(scene/epilogue))
#elif defined(OVERLAY_MtAlephSummit)
OVERLAY_SCENE(mt_aleph_summit, FIELD_EFFECT_TEXT, ,
    FIELD_EFFECT_DATA
    DATA(scene/mt_aleph_summit))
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
