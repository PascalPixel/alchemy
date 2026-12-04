/* The Lost Age, all six editions: the one linker script, run through the C
   preprocessor with -DTLA_EDITION_<LANG>=1 as the C is. edition.h gives it
   LANGUAGE and the edition's features, so an edition's differences here are the
   same tests the C makes.

   The build preprocesses it once for the main image, and once for each
   overlay with OVERLAY and OVERLAY_<its name> defined; it reads each
   image's objects from the statements below, in order, and links them in
   that order.

   The main image lists its objects in the order the Game Pak holds them;
   each statement names the sections of its object it places there. */
#include "edition.h"

/* The shift test (make SHIFT=n) moves everything after the header n bytes,
   so every module starts n bytes later; 0 in every other build. */
#ifndef ROM_SHIFT
#define ROM_SHIFT 0
#endif
#if ROM_SHIFT % 4 != 0
#error "SHIFT must be a multiple of 4: words and Thumb literal pools in byte-aligned sections would misalign"
#endif

/* Where each stub call module starts, and the resource directory after them.
   Twelve banks stay at the same address across all six editions; four move
   by edition. */
#define FIELD_BANK_START            0x08020000
#define WINDOW_BANK_START           0x08038000
#define BATTLE_BANK_START           0x08118000
#define BATTLE_EFFECT_BANK_START    0x08138000
#define CREDITS_BANK_START          0x081a0000
#define TITLE_BANK_START            0x081a6000
#define LUCKY_DICE_BANK_START       0x081ac000
#define LUCKY_WHEELS_BANK_START     0x081b2000
#define SUPER_LUCKY_DICE_BANK_START 0x081b8000
#define SOUND_BANK_START            0x081c0000
#define SPRITE_BANK_START           0x08300000
#define RESOURCE_DIRECTORY_START    0x08680000

#if LANGUAGE == LANGUAGE_JAPANESE
#define GAME_BANK_START             0x080a8000
#define FIELD_ENGINE_BANK_START       0x080c8000
#define MENU_BANK_START             0x080f8000
#define SHOP_BANK_START             0x08108000
#elif LANGUAGE == LANGUAGE_GERMAN
#define GAME_BANK_START             0x080ba000
#define FIELD_ENGINE_BANK_START       0x080d5000
#define MENU_BANK_START             0x08102000
#define SHOP_BANK_START             0x08110000
#elif LANGUAGE == LANGUAGE_SPANISH
#define GAME_BANK_START             0x080b6000
#define FIELD_ENGINE_BANK_START       0x080d1000
#define MENU_BANK_START             0x080fe000
#define SHOP_BANK_START             0x0810c000
#elif LANGUAGE == LANGUAGE_FRENCH
#define GAME_BANK_START             0x080b2000
#define FIELD_ENGINE_BANK_START       0x080cd000
#define MENU_BANK_START             0x080fa000
#define SHOP_BANK_START             0x08108000
#else
#define GAME_BANK_START             0x080ad000
#define FIELD_ENGINE_BANK_START       0x080c8000
#define MENU_BANK_START             0x080f8000
#define SHOP_BANK_START             0x08108000
#endif

#ifdef OVERLAY
#include "src/system/overlay/overlay.ld"
#else
OUTPUT_ARCH(arm)
ENTRY(slEntry)
/* The ropes call slAtan as returning a halfword, under this name. */
slTrigAtanHalfword = slAtan;
/* The mixer's line limit, 0 for none. */
MaxLines = 0;
/* The start-up copies of player_work_copy.c: each address no link filled in, as 0, and each call
   that leaves the sound library, 0x1a70 bytes before its twin's callee. BiosCpuSet's lands on
   its own bl. The rest are mplay_main.s's. */
slSoundMainRAMRomWorkCopy = 0;
RamSoundMixerWorkCopy = 0;
SoundInfoWorkCopy = 0;
CgbChansWorkCopy = 0;
SoundModeWorkCopy = 0;
NumMusicPlayersWorkCopy = 0;
MPlayTableWorkCopy = 0;
MPlayMemAccAreaWorkCopy = 0;
SongNumStartMPlayTableWorkCopy = 0;
SongNumStartSongTableWorkCopy = 0;
SongNumStartOrChangeMPlayTableWorkCopy = 0;
SongNumStartOrChangeSongTableWorkCopy = 0;
BiosCpuSetWorkCopy = m4aSoundInitWorkCopy + 0xe;
SoundMainWorkCopy = StubsSound - 0x7e4;
MPlayStartWorkCopy = slSoundInit + 0x68;
/* MidiKeyToFreqWorkCopy's tables, as 0, and where its calls to the multiply land. */
ScaleTableWorkCopy = 0;
FreqTableWorkCopy = 0;
umul3232H32WorkCopyTarget = StubsSound - 0x7f4;
DecompressMoveToFrontLzCommandsCodeSize = slDecompressMoveToFrontLZCommandsEnd - slDecompressMoveToFrontLZCommandsCode;
mnScanlineWindowBuildSpansCodeSize = mnTileDecompress4bppCode - mnScanlineWindowBuildSpansCode;
mnGlyphDrawCodeSize = mnScanlineWindowBuildSpansCode - mnGlyphDrawCode;
BattleEffectDecodePictureBlockSize = BattleEffectDecodePictureEnd - BattleEffectDecodePictureCode;
RenderDecodePictureBlockSize = fdRenderDecodePictureEnd - fdRenderDecodePictureCode;
ModelDecodeCodeSize = btModelDecodeEnd - btModelDecodeCode;
GridDrawOutlineCodeSize = fdResourceGetMetadataRecordStub - fdGridDrawOutlineCode;
fdWorldMapUpdateAffineLinesCodeSize = fdRenderConvertMapCode - fdWorldMapUpdateAffineLinesCode;
ASSERT(btColorBufferScale - ColorBufferScaleKernelCode == ColorBufferScaleKernelSize, "ColorBufferScaleKernelSize (color_scale.s) is not the size of the kernel and its entry")

MEMORY
{
    EWRAM (rwx) : ORIGIN = 0x2000000, LENGTH = 256K
    IWRAM (rwx) : ORIGIN = 0x3000000, LENGTH = 32K
    ROM    (rx) : ORIGIN = 0x8000000, LENGTH = 32M
}
SECTIONS
{
    ewram (NOLOAD) :
    {
        "*/games/tla/src/system/ewram.o"(.ewram)
    } > EWRAM
    PartyDjinnRecovery = MainRoutineStateWork + 12;
    MapScreenChoice = MainRoutineStateWork + 704;
    LinkPeerSignatures = SerialPeerPayloads + 4;
    CreditsGreyColors = WaitForFlashWriteWork;
    HauresMoundCorners = MapGridMetatileBuffer + 0x4f0;
    IrisTileBuffer = MapGridMetatileBuffer + 0x578;
    HauresMoundStrip = MapGridMetatileBuffer + 0xae8;
    HauresMoundStripEnd = MapGridMetatileBuffer + 0xbe0;
    HauresMoundShades = MapGridMetatileBuffer + 0xfa0;
    SeracMeshEnd = MapGridMetatileBuffer + 0x2540;
    EffectScratch = MapGridMetatileBuffer + 0x4000;
    FloraPetalTiles = MapGridMetatileBuffer + 0x4002;
    FloraSpritePalettes = MapGridMetatileBuffer + 0x4260;
    MapScreenCursorMarker = WorldMapStateWork + 1568;
    MapScreenCursor = WorldMapStateWork + 1580;
    MapScreenScrollX = WorldMapStateWork + 1584;
    MapScreenScrollY = WorldMapStateWork + 1588;
    MapScreenZoomed = WorldMapStateWork + 1600;
    MapScreenFirstListOnly = WorldMapStateWork + 1602;
    MapScreenGlideTargetX = WorldMapStateWork + 1604;
    MapScreenGlideTargetY = WorldMapStateWork + 1608;
    MapScreenNameRedrawDelay = MapScreenNameRedrawPending + 2;
    MapSceneEditsOffset = MapScene + 2;
    MapSceneBoundsOffset = MapScene + 4;
    MapScenePoints = MapScene + 8;
    .rom_start :
    {
        "*/games/tla/src/system/rom_start.o"(.text)
        "*/games/tla/src/system/sl_header.o"(.rodata)
        "*/games/tla/src/system/stubs.o"(.text)
        "*/games/tla/src/system/crt0.o"(.text)
        "*/games/tla/src/system/channel_update_entry.o"(.text)
    } > ROM
    iwram_slots 0x3000000 (NOLOAD) :
    {
        "*/games/tla/src/system/iwram.o"(.iwram_slots)
    } > IWRAM
    .iwram_resident 0x3000100 :
    {
        "*/games/tla/src/system/sl_irq.o"(.text)
        "*/games/tla/src/system/irq_table.o"(.data)
        "*/games/tla/src/system/sl_mul.o"(.text)
        "*/games/tla/src/system/sl_arith.o"(.text.divide_fx)
        "*/games/tla/src/system/sl_word.o"(.text.fill)
        "*/games/tla/src/system/sl_arith.o"(.text.square_root)
        "*/games/tla/src/system/sl_small.o"(.text)
        "*/games/tla/src/system/sl_mtx.o"(.text)
        "*/games/tla/src/system/sl_div.o"(.text)
        "*/games/tla/src/system/decompress_sprite_lz.o"(.text)
        "*/games/tla/src/system/sl_word.o"(.text.copy)
        "*/games/tla/src/system/sl_irq.o"(.text.halt)
        "*/games/tla/src/system/resident_mixer.o"(.text)
    } > IWRAM AT>ROM
    iwram (NOLOAD) :
    {
        "*/games/tla/src/system/iwram.o"(.iwram)
    } > IWRAM
    NumberTextHexEnd = NumberTextBuffer + 8;
    NumberTextDecimalEnd = NumberTextBuffer + 10;
    .rom_main :
    {
        "*/games/tla/src/system/decompress_byte_lz.o"(.text)
        "*/games/tla/src/system/sl_objsort.o"(.text)
        "*/games/tla/src/system/sl_palcode.o"(.text)
        "*/games/tla/src/system/decompress_halfword_lz.o"(.text)
        "*/games/tla/src/system/sl_div.o"(.text.rom)
        "*/games/tla/src/system/sl_mul.o"(.text.multiply_high_entry)
        "*/games/tla/src/system/sl_mul_arm.o"(.text.multiply_high)
        "*/games/tla/src/system/sl_mul.o"(.text.multiply_high_add_entry)
        "*/games/tla/src/system/sl_mul_arm.o"(.text.multiply_high_add)
        "*/games/tla/src/system/trig.o"(.text .rodata)
        "*/games/tla/src/system/sl_tbl_recip.o"(.rodata)
        "*/games/tla/src/system/decompress_tagged_lz.o"(.text)
        "*/games/tla/src/system/sl_memfast.o"(.text)
        "*/games/tla/src/system/sl_irq.o"(.text.gamepak_stop)
        "*/games/tla/src/system/sl_sys.o"(.text)
        "*/games/tla/src/system/sl_module.o"(.text)
        "*/games/tla/src/system/sl_frame.o"(.text)
        "*/games/tla/src/system/sl_per.o"(.text)
        "*/games/tla/src/system/sl_vblank.o"(.text)
        "*/games/tla/src/system/sl_bgsync.o"(.text)
        "*/games/tla/src/system/sl_coloff.o"(.text)
        "*/games/tla/src/system/sl_obj.o"(.text)
        "*/games/tla/src/system/sl_objvram.o"(.text)
        "*/games/tla/src/system/sl_event.o"(.text)
        "*/games/tla/src/system/sl_math.o"(.text)
        "*/games/tla/src/system/sl_text.o"(.text)
        "*/games/tla/src/system/sl_mem.o"(.text)
        "*/games/tla/src/system/sl_matrix2.o"(.text)
        "*/games/tla/src/system/sl_projset.o"(.text)
        "*/games/tla/src/system/sl_project.o"(.text)
        "*/games/tla/src/system/sl_expand.o"(.text)
        "*/games/tla/src/system/sl_bup.o"(.text)
        "*/games/tla/src/system/sl_serial.o"(.text)
        "*/games/tla/src/system/sl_flags.o"(.text)
        "*/games/tla/src/system/bios.o"(.text)
        "*/games/common/sdk/flash/flash.o"(.text)
        "*/games/common/sdk/flash/sst.o"(.text)
        "*/games/common/sdk/flash/program_flash_sector.o"(.text)
        "*/games/common/sdk/flash/atmel.o"(.text)
        "*libgcc.a:_call_via_rX.o"(.text)
        "*/games/tla/src/system/irq_table.o"(.rodata)
        "*/games/tla/src/system/math_table.o"(.rodata)
        "*/games/tla/src/graphics/palettes/palettes.list.o"(.rodata)
        "*/games/tla/src/system/number_text.o"(.rodata)
        "*/games/tla/src/system/sl_mtx.o"(.text.rom)
        "*/games/tla/src/system/sl_bup.o"(.rodata)
        "*/games/tla/src/system/sl_serial.o"(.rodata)
        "*/games/common/sdk/flash/flashtab.o"(.rodata)
        "*/games/common/sdk/flash/flash.o"(.rodata)
        "*/games/common/sdk/flash/flashsst.o"(.rodata)
        "*/games/common/sdk/flash/sst.o"(.rodata)
        "*/games/common/sdk/flash/flashmx.o"(.rodata)
        "*/games/common/sdk/flash/program_flash_sector.o"(.rodata)
        "*/games/common/sdk/flash/flashat.o"(.rodata)
        "*/games/common/sdk/flash/atmel.o"(.rodata)
        . = ABSOLUTE(ROM_SHIFT + FIELD_BANK_START);
        "*/games/tla/src/field/stubs.o"(.text)
        "*/games/tla/src/field/sprite_color_tables.o"(.rodata)
        "*/games/tla/src/field/picture_decode.o"(.text .data)
        "*/games/tla/src/field/draw_map.o"(.text)
        "*/games/tla/src/field/world_map_scanlines.o"(.text)
        "*/games/tla/src/field/field_arm_entries.o"(.text.world_map_lines_entry)
        "*/games/tla/src/field/world_map_lines.o"(.text)
        "*/games/tla/src/field/field_arm_entries.o"(.text.world_map_lines_call_thumb)
        "*/games/tla/src/field/map_grid_convert.o"(.text)
        "*/games/tla/src/field/field_arm_entries.o"(.text.grid_outline_entry)
        "*/games/tla/src/field/grid_outline.o"(.text)
        "*/games/tla/src/field/field.o"(.text)
        "*/games/tla/src/field/actor_shadow.list.o"(.rodata)
        "*/games/tla/src/field/sprite_sources.o"(.rodata)
        "*/games/tla/src/field/facing.o"(.rodata)
        "*/games/tla/src/field/terrain_tables.o"(.data)
        "*/games/tla/src/field/map_grid_data.o"(.rodata)
        "*/games/tla/src/map/resources.o"(.rodata)
        . = ABSOLUTE(ROM_SHIFT + WINDOW_BANK_START);
        "*/games/tla/src/window/stubs.o"(.text)
        "*/games/tla/src/window/message_decode.o"(.text)
        "*/games/tla/src/window/glyph_arm_entries.o"(.text)
        "*/games/tla/src/window/glyph_arm.o"(.text)
        "*/games/tla/src/window/window_spans_entries.o"(.text)
        "*/games/tla/src/window/window_spans.o"(.text)
        "*/games/tla/src/window/decompress_4bpp.o"(.text)
        "*/games/tla/src/window/expand_masked.o"(.text)
        "*/games/tla/src/window/expand_opaque.o"(.text)
        "*/games/tla/src/window/window.o"(.text)
        "*/games/tla/src/window/screens.o"(.text)
        "*/games/tla/src/graphics/ui/slider.list.o"(.rodata)
        "*/games/tla/src/graphics/ui/marks.o"(.rodata)
        "*/games/tla/src/graphics/ui/menu_icons/list.o"(.rodata)
        "*/games/tla/src/graphics/ui/pointing_hand.list.o"(.rodata)
        "*/games/tla/src/graphics/ui/menu_titles.o"(.rodata)
        "*/games/tla/src/graphics/font/text.o"(.rodata)
        "*/games/tla/src/window/articles.o"(.rodata)
        "*/games/tla/src/graphics/ui/sprite_cursors.list.o"(.rodata)
        "*/games/tla/src/window/scales.o"(.rodata)
        "*/games/tla/src/graphics/ui/page_arrow.list.o"(.rodata)
        "*/games/tla/src/window/text_tables.o"(.rodata)
        "*/games/tla/src/window/progress.list.o"(.rodata)
        "*/games/tla/src/window/progress_bar_rows.o"(.rodata)
        "*/games/tla/src/window/screen_tables.o"(.rodata)
        "*/games/tla/src/window/shift_prompt.list.o"(.rodata)
        "*/games/tla/src/window/expand_nibble_table.o"(.data)
        "*/games/tla/src/window/djinn_blink.list.o"(.rodata)
        "*/games/tla/src/window/status_tables.o"(.rodata)
        "*/games/tla/src/window/icon_menu_tables.o"(.data)
        "*/games/tla/src/window/debug_labels.o"(.rodata)
        "*/games/tla/text/messages.o"(.rodata)
        /* Only German and Italian link the item genders, each its own table. */
#if LANGUAGE == LANGUAGE_GERMAN || LANGUAGE == LANGUAGE_ITALIAN
        "*/games/tla/src/window/item_genders.o"(.rodata)
#endif
        "*/games/tla/src/window/message_speed.o"(.rodata)
        /* Only German links the counted nouns: their own object, since its table
           is word-aligned while the message speeds before it start at an odd
           address, which no one section holding both can do. */
#if LANGUAGE == LANGUAGE_GERMAN
        "*/games/tla/src/window/counted_nouns.o"(.rodata)
#endif
        "*/games/tla/src/graphics/ui/slider_palette.list.o"(.rodata)
        "*/games/tla/src/window/debug_tables.o"(.rodata)
        "*/games/tla/src/window/keyboard.list.o"(.rodata)
        "*/games/tla/src/window/fixed_tile_blocks.o"(.data)
        . = ABSOLUTE(ROM_SHIFT + GAME_BANK_START);
        "*/games/tla/src/game/stubs.o"(.text)
        "*/games/tla/src/game/game.o"(.text)
        "*/games/tla/src/game/game.o"(.rodata)
        . = ABSOLUTE(ROM_SHIFT + FIELD_ENGINE_BANK_START);
        "*/games/tla/src/field/engine_stubs.o"(.text)
        "*/games/tla/src/field/advance_with_gravity.o"(.text)
        "*/games/tla/src/field/field_engine_sprite_color_tables.o"(.rodata)
        "*/games/tla/src/field/picture_decode.o"(.text.field_engine .data.field_engine)
        "*/games/tla/src/game/main_routine.o"(.text)
        "*/games/tla/src/field/field_engine.o"(.text)
        "*/games/tla/src/field/actor_step_angle.o"(.text)
        "*/games/tla/src/field/script_commands.o"(.text)
        "*/games/tla/src/field/field_effect_move.o"(.text)
        "*/games/tla/src/field/field_effect_spawn_resident.o"(.text)
        "*/games/tla/src/field/field_effect_advance_motion.o"(.text)
        "*/games/tla/src/field/field_psynergy.o"(.text)
        "*/games/tla/src/graphics/field_effects/field_effects.list.o"(.rodata)
        "*/games/tla/src/field/arrow_glint.list.o"(.rodata)
        "*/games/tla/src/field/encounter_zones.o"(.rodata)
        "*/games/tla/src/field/encounter_rules.o"(.rodata)
        "*/games/tla/src/field/world_map_encounter_rules.o"(.rodata)
        "*/games/tla/src/field/music_rules.o"(.rodata)
        "*/games/tla/src/field/area_name_rules.o"(.rodata)
        "*/games/tla/src/field/return_rules.o"(.rodata)
        "*/games/tla/src/field/battle_background_rules.o"(.rodata)
        "*/games/tla/src/field/battle_music.o"(.rodata)
        "*/games/tla/src/graphics/palette_editor/swatch.list.o"(.rodata)
        "*/games/tla/src/field/field_engine_tables.o"(.rodata)
        "*/games/tla/src/field/psynergy_reach.o"(.rodata)
        "*/games/tla/src/field/field_effect_scripts.o"(.rodata)
        "*/games/tla/src/field/field_effect_scripts.o"(.data)
        "*/games/tla/src/field/speaker_voices.o"(.rodata)
        "*/games/tla/src/field/script_commands_tables.o"(.rodata)
        "*/games/tla/src/field/rope_vine_pictures.list.o"(.rodata)
        "*/games/tla/src/field/script_commands_scripts.o"(.rodata)
        "*/games/tla/src/field/field_effect_tables.o"(.rodata)
        "*/games/tla/src/field/burst_spark_palette.list.o"(.rodata)
        "*/games/tla/src/field/field_psynergy_tables.o"(.rodata)
        "*/games/tla/src/field/world_map_cursor_angles.o"(.rodata)
        "*/games/tla/src/field/world_map_places.o"(.rodata)
        "*/games/tla/src/field/scenes.o"(.rodata)
        "*/games/tla/src/field/actor_placement.o"(.rodata)
        "*/games/tla/src/field/scene_items.o"(.data)
        "*/games/tla/src/field/screen_transition_shapes.o"(.data)
        "*/games/tla/src/field/actor_scripts.o"(.rodata)
        "*/games/tla/src/field/field_effect_particles.list.o"(.rodata)
        "*/games/tla/src/field/field_effect_data.o"(.rodata)
        "*/games/tla/src/field/burst_glow.list.o"(.rodata)
        "*/games/tla/src/field/field_psynergy_lookups.o"(.rodata)
        . = ABSOLUTE(ROM_SHIFT + MENU_BANK_START);
        "*/games/tla/src/menu/stubs.o"(.text)
        "*/games/tla/src/menu/menu.o"(.text)
        "*/games/tla/src/graphics/ui/menu_sprites.list.o"(.rodata)
        "*/games/tla/src/menu/status_panel_strings.o"(.rodata)
        "*/games/tla/src/menu/class_change_arrow.list.o"(.rodata)
        "*/games/tla/src/menu/menu_strings.o"(.rodata)
        "*/games/tla/src/menu/menu_pattern_masks.o"(.rodata)
        "*/games/tla/src/menu/menu_tiles.list.o"(.rodata)
        "*/games/tla/src/menu/djinn_menu_strings.o"(.rodata)
        "*/games/tla/src/menu/menu_tables.o"(.data)
        . = ABSOLUTE(ROM_SHIFT + SHOP_BANK_START);
        "*/games/tla/src/shop/stubs.o"(.text)
        "*/games/tla/src/shop/shop.o"(.text)
        "*/games/tla/src/graphics/ui/shop_sprites.list.o"(.rodata)
        "*/games/tla/src/shop/shop_tables.o"(.rodata)
        . = ABSOLUTE(ROM_SHIFT + BATTLE_BANK_START);
        "*/games/tla/src/battle/stubs.o"(.text)
        "*/games/tla/src/battle/background_decode.o"(.text)
        "*/games/tla/src/battle/color_scale.o"(.text.kernel_entry)
        "*/games/tla/src/battle/color_scale_kernel.o"(.text)
        "*/games/tla/src/battle/color_scale.o"(.text)
        "*/games/tla/src/battle/battle.o"(.text)
        "*/games/tla/src/battle/battle_tables.o"(.rodata)
        "*/games/tla/src/battle/battle_tables.o"(.data)
        "*/games/tla/src/battle/ability_staging.o"(.rodata)
        "*/games/tla/src/battle/turn_end_tables.o"(.rodata)
        "*/games/tla/src/battle/element_glow_tables.o"(.rodata)
        "*/games/tla/src/battle/unused_portrait_pairs.o"(.rodata)
        "*/games/tla/src/graphics/ui/battle_message_arrow.list.o"(.rodata)
        "*/games/tla/src/battle/scripted_battle_units.o"(.data)
        "*/games/tla/src/battle/debug_parameter_sets.o"(.data)
        "*/games/tla/src/battle/battle_unit_tables.o"(.rodata)
        "*/games/tla/src/battle/battle_unit_tables.o"(.data)
        "*/games/tla/src/battle/knockback_tables.o"(.rodata)
        "*/games/tla/src/battle/action_weights.o"(.data)
        "*/games/tla/src/battle/transition/curtain.list.o"(.rodata)
        "*/games/tla/src/battle/highlight_tables.o"(.data)
        "*/games/tla/src/battle/formations.o"(.data)
        "*/games/tla/src/battle/battle_sprites.o"(.data)
        . = ABSOLUTE(ROM_SHIFT + BATTLE_EFFECT_BANK_START);
        "*/games/tla/src/battle_effect/stubs.o"(.text)
        "*/games/tla/src/battle_effect/advance_with_gravity.o"(.text)
        "*/games/tla/src/battle_effect/render_fill_mesh_kernels.o"(.text)
        "*/games/tla/src/battle_effect/render_kernels.o"(.text)
        "*/games/tla/src/battle_effect/battle_effect.o"(.text)
        "*/games/tla/src/battle_effect/battle_effect_constants.o"(.rodata)
        "*/games/tla/src/battle_effect/blitter_fragments.o"(.text)
        "*/games/tla/src/battle_effect/blitter_color_fragments.o"(.text)
        "*/games/tla/src/battle_effect/blitter_template.o"(.text)
        "*/games/tla/src/battle_effect/blitter_operands.o"(.rodata)
        "*/games/tla/src/battle_effect/battle_effect_table.o"(.rodata)
        . = ABSOLUTE(ROM_SHIFT + CREDITS_BANK_START);
        "*/games/tla/src/menu/credits_stubs.o"(.text)
        "*/games/tla/src/menu/credits_background_decode.o"(.text)
        "*/games/tla/src/menu/credits.o"(.text)
        "*/games/tla/src/menu/credits.o"(.rodata)
        "*/games/tla/src/menu/credits.o"(.data)
        "*/games/tla/src/graphics/credits/font.list.o"(.rodata)
        . = ABSOLUTE(ROM_SHIFT + TITLE_BANK_START);
        "*/games/tla/src/menu/title_stubs.o"(.text)
        "*/games/tla/src/menu/title_intro.o"(.text)
        "*/games/tla/src/graphics/title/prompt.list.o"(.rodata)
        "*/games/tla/src/menu/title_intro.o"(.rodata)
        "*/games/tla/src/menu/title_intro.o"(.data)
        . = ABSOLUTE(ROM_SHIFT + LUCKY_DICE_BANK_START);
        "*/games/tla/src/field/lucky_dice_stubs.o"(.text)
        "*/games/tla/src/field/lucky_dice.o"(.text)
        "*/games/tla/src/field/lucky_dice.o"(.rodata)
        . = ABSOLUTE(ROM_SHIFT + LUCKY_WHEELS_BANK_START);
        "*/games/tla/src/field/lucky_wheels_stubs.o"(.text)
        "*/games/tla/src/field/lucky_wheels.o"(.text)
        "*/games/tla/src/field/lucky_wheels.o"(.rodata)
        . = ABSOLUTE(ROM_SHIFT + SUPER_LUCKY_DICE_BANK_START);
        "*/games/tla/src/field/super_lucky_dice_stubs.o"(.text)
        "*/games/tla/src/field/super_lucky_dice.o"(.text)
        "*/games/tla/src/field/super_lucky_dice.o"(.rodata)
        . = ABSOLUTE(ROM_SHIFT + SOUND_BANK_START);
        "*/games/tla/src/sound/stubs.o"(.text)
        "*/games/tla/src/sound/sdk/leftover_driver.o"(.text)
        "*/games/tla/src/sound/sdk/leftover_driver.o"(.text.set_lfo_speed)
        "*/games/tla/src/sound/sdk/midi_key_to_freq_work_copy.o"(.text)
        "*/games/tla/src/sound/sdk/dummy_func_work_copy.o"(.text)
        "*/games/tla/src/sound/sdk/player_work_copy.o"(.text)
        "*/games/tla/src/sound/sdk/mplay_main.o"(.text)
        "*/games/tla/src/sound/sound.o"(.text)
        "*/games/tla/src/sound/sdk/bios_sound_driver_mode.o"(.text)
        "*/games/tla/src/sound/sound_test.o"(.text)
        "*/games/common/sdk/sound/umul_high.o"(.text .padding)
    } > ROM
    .iwram_mixer 0x3006000 :
    {
        "*/games/common/sdk/sound/mixer.o"(.text .rodata .data .padding)
    } > IWRAM AT>ROM
    iwram_high 0x3006fc0 (NOLOAD) :
    {
        "*/games/tla/src/system/iwram_high.o"(.iwram_high)
    } > IWRAM
    .rom_tail :
    {
        "*/games/common/sdk/sound/clear_buffer.o"(.text)
        "*/games/common/sdk/sound/sound.o"(.text)
        "*/games/common/sdk/sound/sound_get_jump_list.o"(.text)
        "*/games/common/sdk/sound/driver.o"(.text)
        "*/games/common/sdk/sound/empty_callback.o"(.text)
        "*/games/tla/src/sound/sound_test.o"(.rodata)
        "*/games/common/sdk/sound/tables.o"(.rodata)
        "*/games/tla/sound/voice_groups.o"(.rodata)
        "*/games/tla/sound/programmable_wave_samples.o"(.rodata)
        "*/games/tla/sound/music_player_table.o"(.rodata)
        /* The music player count: MPlayTable's rows, 12 bytes each. */
        NumMusicPlayers = ABSOLUTE((. - MPlayTable) / 12);
        "*/games/tla/sound/song_table.o"(.rodata)
        "*/games/tla/sound/direct_sound_samples.o"(.rodata)
        "*/games/tla/sound/songs/mus_silence.o"(.rodata)
        "*/games/tla/sound/songs/mus_super_lucky_dice.o"(.rodata)
        "*/games/tla/sound/songs/mus_alhafra.o"(.rodata)
        "*/games/tla/sound/songs/mus_champa.o"(.rodata)
        "*/games/tla/sound/songs/mus_daila.o"(.rodata)
        "*/games/tla/sound/songs/mus_apojii_islands.o"(.rodata)
        "*/games/tla/sound/songs/mus_izumo_festival.o"(.rodata)
        "*/games/tla/sound/songs/mus_izumo.o"(.rodata)
        "*/games/tla/sound/songs/mus_the_wise_ones_trap.o"(.rodata)
        "*/games/tla/sound/songs/mus_kandorean_temple_caves.o"(.rodata)
        "*/games/tla/sound/songs/mus_kibombo.o"(.rodata)
        "*/games/tla/sound/songs/mus_rituals.o"(.rodata)
        "*/games/tla/sound/songs/mus_lemuria.o"(.rodata)
        "*/games/tla/sound/songs/mus_madra.o"(.rodata)
        "*/games/tla/sound/songs/mus_islands.o"(.rodata)
        "*/games/tla/sound/songs/mus_garoh.o"(.rodata)
        "*/games/tla/sound/songs/mus_yallam.o"(.rodata)
        "*/games/tla/sound/songs/mus_childrens_song.o"(.rodata)
        "*/games/tla/sound/songs/mus_childrens_song_short.o"(.rodata)
        "*/games/tla/sound/songs/mus_airs_rock.o"(.rodata)
        "*/games/tla/sound/songs/mus_aqua_rock.o"(.rodata)
        "*/games/tla/sound/songs/mus_madra_catacombs.o"(.rodata)
        "*/games/tla/sound/songs/mus_caverns.o"(.rodata)
        "*/games/tla/sound/songs/mus_gaia_rock.o"(.rodata)
        "*/games/tla/sound/songs/mus_inside_the_gabomba_statue.o"(.rodata)
        "*/games/tla/sound/songs/mus_jupiter_lighthouse.o"(.rodata)
        "*/games/tla/sound/songs/mus_magma_rock.o"(.rodata)
        "*/games/tla/sound/songs/mus_mars_lighthouse.o"(.rodata)
        "*/games/tla/sound/songs/mus_tundaria_tower.o"(.rodata)
        "*/games/tla/sound/songs/mus_taopo_swamp.o"(.rodata)
        "*/games/tla/sound/songs/mus_ankohl_ruins.o"(.rodata)
        "*/games/tla/sound/songs/mus_karst_and_agatio.o"(.rodata)
        "*/games/tla/sound/songs/mus_briggs_steals_ship.o"(.rodata)
        "*/games/tla/sound/songs/mus_confrontation.o"(.rodata)
        "*/games/tla/sound/songs/mus_shaman_village.o"(.rodata)
        "*/games/tla/sound/songs/mus_shebas_past.o"(.rodata)
        "*/games/tla/sound/songs/mus_alex.o"(.rodata)
        "*/games/tla/sound/songs/mus_main_theme_title.o"(.rodata)
        "*/games/tla/sound/songs/mus_to_the_open_sea.o"(.rodata)
        "*/games/tla/sound/songs/mus_a_journey_around_the_world.o"(.rodata)
        "*/games/tla/sound/songs/mus_journey_to_save_the_world.o"(.rodata)
        "*/games/tla/sound/songs/mus_staff_credit.o"(.rodata)
        "*/games/tla/sound/songs/mus_battle_jenna.o"(.rodata)
        "*/games/tla/sound/songs/mus_battle_the_lost_age.o"(.rodata)
        "*/games/tla/sound/songs/mus_briggs_battle.o"(.rodata)
        "*/games/tla/sound/songs/mus_aqua_hydra.o"(.rodata)
        "*/games/tla/sound/songs/mus_battle_with_flame_dragon.o"(.rodata)
        "*/games/tla/sound/songs/mus_battle_with_doom_dragon.o"(.rodata)
        "*/games/tla/sound/songs/mus_test_your_skills.o"(.rodata)
        "*/games/tla/sound/songs/mus_battle_on_the_sea.o"(.rodata)
        "*/games/tla/sound/songs/mus_battle_with_karst_and_agatio.o"(.rodata)
        "*/games/tla/sound/songs/mus_victory.o"(.rodata)
        "*/games/tla/sound/songs/mus_defeated.o"(.rodata)
        "*/games/tla/sound/songs/mus_wind_adepts.o"(.rodata)
        "*/games/tla/sound/songs/mus_fated_connection_with_sworn_enemies.o"(.rodata)
        "*/games/tla/sound/songs/mus_prox.o"(.rodata)
        "*/games/tla/sound/songs/mus_alchemy_unleashed.o"(.rodata)
        "*/games/tla/sound/songs/mus_unused_title_after_prologue.o"(.rodata)
        "*/games/tla/sound/songs/mus_sea_of_time.o"(.rodata)
        "*/games/tla/sound/songs/mus_epilogue.o"(.rodata)
        "*/games/tla/sound/songs/mus_the_broken_seal.o"(.rodata)
        "*/games/tla/sound/songs/mus_unused_title.o"(.rodata)
        "*/games/tla/sound/songs/mus_password_entry.o"(.rodata)
        "*/games/tla/sound/songs/mus_mercury_lighthouse.o"(.rodata)
        "*/games/tla/sound/songs/mus_epilogue_villagers.o"(.rodata)
        "*/games/tla/sound/songs/mus_the_adventure_resumes.o"(.rodata)
        "*/games/tla/sound/songs/mus_title_after_prologue.o"(.rodata)
        "*/games/tla/sound/songs/mus_trial_road.o"(.rodata)
        "*/games/tla/sound/songs/mus_puzzle_solved.o"(.rodata)
        "*/games/tla/sound/songs/mus_a_new_ally.o"(.rodata)
        "*/games/tla/sound/songs/mus_recovering_after_combat.o"(.rodata)
        "*/games/tla/sound/songs/mus_treasure_found.o"(.rodata)
        "*/games/tla/sound/songs/mus_poison_cured.o"(.rodata)
        "*/games/tla/sound/songs/mus_saved.o"(.rodata)
        "*/games/tla/sound/songs/mus_overnight_at_the_inn.o"(.rodata)
        "*/games/tla/sound/songs/mus_curse_lifted.o"(.rodata)
        "*/games/tla/sound/songs/mus_exorcised.o"(.rodata)
        "*/games/tla/sound/songs/mus_level_up.o"(.rodata)
        "*/games/tla/sound/songs/mus_lucky.o"(.rodata)
        "*/games/tla/sound/songs/mus_very_lucky.o"(.rodata)
        "*/games/tla/sound/songs/mus_super_lucky.o"(.rodata)
        "*/games/tla/sound/songs/mus_unused_silence_jingle.o"(.rodata)
        "*/games/tla/sound/songs/se_bell.o"(.rodata)
        "*/games/tla/sound/songs/se_shop_purchase.o"(.rodata)
        "*/games/tla/sound/songs/se_shop_sell.o"(.rodata)
        "*/games/tla/sound/songs/se_curse.o"(.rodata)
        "*/games/tla/sound/songs/se_launch.o"(.rodata)
        "*/games/tla/sound/songs/se_coin_payout.o"(.rodata)
        "*/games/tla/sound/songs/se_drip.o"(.rodata)
        "*/games/tla/sound/songs/se_tremor.o"(.rodata)
        "*/games/tla/sound/songs/se_triple_tone_low.o"(.rodata)
        "*/games/tla/sound/songs/se_triple_tone_high.o"(.rodata)
        "*/games/tla/sound/songs/se_chime.o"(.rodata)
        "*/games/tla/sound/songs/se_menu_cursor_move.o"(.rodata)
        "*/games/tla/sound/songs/se_menu_confirm.o"(.rodata)
        "*/games/tla/sound/songs/se_menu_cancel.o"(.rodata)
        "*/games/tla/sound/songs/se_menu_error.o"(.rodata)
        "*/games/tla/sound/songs/se_ice.o"(.rodata)
        "*/games/tla/sound/songs/se_tolbi_spring_toss_prompt.o"(.rodata)
        "*/games/tla/sound/songs/se_item_remove.o"(.rodata)
        "*/games/tla/sound/songs/se_footstep.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_footstep_low.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_static_crackle.o"(.rodata)
        "*/games/tla/sound/songs/se_scuffle.o"(.rodata)
        "*/games/tla/sound/songs/se_djinni_flees.o"(.rodata)
        "*/games/tla/sound/songs/se_map_exit.o"(.rodata)
        "*/games/tla/sound/songs/se_chest_open.o"(.rodata)
        "*/games/tla/sound/songs/se_chest_close.o"(.rodata)
        "*/games/tla/sound/songs/se_recovery.o"(.rodata)
        "*/games/tla/sound/songs/se_landing_thud.o"(.rodata)
        "*/games/tla/sound/songs/se_stairs_up.o"(.rodata)
        "*/games/tla/sound/songs/se_stairs_down.o"(.rodata)
        "*/games/tla/sound/songs/se_psynergy_start.o"(.rodata)
        "*/games/tla/sound/songs/se_psynergy_sparkle.o"(.rodata)
        "*/games/tla/sound/songs/se_water.o"(.rodata)
        "*/games/tla/sound/songs/se_impact.o"(.rodata)
        "*/games/tla/sound/songs/se_heavy_impact.o"(.rodata)
        "*/games/tla/sound/songs/se_click.o"(.rodata)
        "*/games/tla/sound/songs/se_whoosh.o"(.rodata)
        "*/games/tla/sound/songs/se_kirin.o"(.rodata)
        "*/games/tla/sound/songs/se_item_break.o"(.rodata)
        "*/games/tla/sound/songs/se_djinni_set.o"(.rodata)
        "*/games/tla/sound/songs/se_spin.o"(.rodata)
        "*/games/tla/sound/songs/se_rumble.o"(.rodata)
        "*/games/tla/sound/songs/se_swirl.o"(.rodata)
        "*/games/tla/sound/songs/se_crack.o"(.rodata)
        "*/games/tla/sound/songs/se_clatter.o"(.rodata)
        "*/games/tla/sound/songs/se_crash.o"(.rodata)
        "*/games/tla/sound/songs/se_enemy_cry.o"(.rodata)
        "*/games/tla/sound/songs/se_beast_cry.o"(.rodata)
        "*/games/tla/sound/songs/se_boss_roar.o"(.rodata)
        "*/games/tla/sound/songs/se_monster_roar.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_defeat_cry.o"(.rodata)
        "*/games/tla/sound/songs/se_light_appear.o"(.rodata)
        "*/games/tla/sound/songs/se_jump.o"(.rodata)
        "*/games/tla/sound/songs/se_high_jump.o"(.rodata)
        "*/games/tla/sound/songs/se_cast.o"(.rodata)
        "*/games/tla/sound/songs/se_switch.o"(.rodata)
        "*/games/tla/sound/songs/se_switch_mechanism.o"(.rodata)
        "*/games/tla/sound/songs/se_gate_move.o"(.rodata)
        "*/games/tla/sound/songs/se_door_open.o"(.rodata)
        "*/games/tla/sound/songs/se_door_close.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_noise_swell.o"(.rodata)
        "*/games/tla/sound/songs/se_rattle.o"(.rodata)
        "*/games/tla/sound/songs/se_wave.o"(.rodata)
        "*/games/tla/sound/songs/se_wave_high.o"(.rodata)
        "*/games/tla/sound/songs/se_scatter.o"(.rodata)
        "*/games/tla/sound/songs/se_bird_wings.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_ambient_wind_low.o"(.rodata)
        "*/games/tla/sound/songs/se_map_transition.o"(.rodata)
        "*/games/tla/sound/songs/se_unlock.o"(.rodata)
        "*/games/tla/sound/songs/se_ambient_wind.o"(.rodata)
        "*/games/tla/sound/songs/se_ambient_water.o"(.rodata)
        "*/games/tla/sound/songs/se_thunder.o"(.rodata)
        "*/games/tla/sound/songs/se_thunder_loud.o"(.rodata)
        "*/games/tla/sound/songs/se_note_low.o"(.rodata)
        "*/games/tla/sound/songs/se_note_mid.o"(.rodata)
        "*/games/tla/sound/songs/se_note_high.o"(.rodata)
        "*/games/tla/sound/songs/se_kolima_bridge_hop.o"(.rodata)
        "*/games/tla/sound/songs/se_thunder_card.o"(.rodata)
        "*/games/tla/sound/songs/se_gathering_power.o"(.rodata)
        "*/games/tla/sound/songs/se_wind_funnel.o"(.rodata)
        "*/games/tla/sound/songs/se_settle.o"(.rodata)
        "*/games/tla/sound/songs/se_boom.o"(.rodata)
        "*/games/tla/sound/songs/se_gem_set.o"(.rodata)
        "*/games/tla/sound/songs/se_stone_rumble.o"(.rodata)
        "*/games/tla/sound/songs/se_pop_up.o"(.rodata)
        "*/games/tla/sound/songs/se_push.o"(.rodata)
        "*/games/tla/sound/songs/se_sol_sanctum_light_up.o"(.rodata)
        "*/games/tla/sound/songs/se_falling_light.o"(.rodata)
        "*/games/tla/sound/songs/se_thump.o"(.rodata)
        "*/games/tla/sound/songs/se_stone_grind.o"(.rodata)
        "*/games/tla/sound/songs/se_warp.o"(.rodata)
        "*/games/tla/sound/songs/se_tablet_rise_high.o"(.rodata)
        "*/games/tla/sound/songs/se_shriek.o"(.rodata)
        "*/games/tla/sound/songs/se_doll_placed.o"(.rodata)
        "*/games/tla/sound/songs/se_tablet_rise.o"(.rodata)
        "*/games/tla/sound/songs/se_sparks.o"(.rodata)
        "*/games/tla/sound/songs/se_wise_one_quest.o"(.rodata)
        "*/games/tla/sound/songs/se_gabomba_voice.o"(.rodata)
        "*/games/tla/sound/songs/se_kolima_bridge_post.o"(.rodata)
        "*/games/tla/sound/songs/se_water_column.o"(.rodata)
        "*/games/tla/sound/songs/se_sparkle_fall.o"(.rodata)
        "*/games/tla/sound/songs/se_ascend.o"(.rodata)
        "*/games/tla/sound/songs/se_flame_flare.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_noise_puff.o"(.rodata)
        "*/games/tla/sound/songs/se_dust_puff.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_ambient_stream_high.o"(.rodata)
        "*/games/tla/sound/songs/se_curse_fall.o"(.rodata)
        "*/games/tla/sound/songs/se_rush.o"(.rodata)
        "*/games/tla/sound/songs/se_bane_escape.o"(.rodata)
        "*/games/tla/sound/songs/se_mercury_lighthouse_door_open.o"(.rodata)
        "*/games/tla/sound/songs/se_hidden_passage_open.o"(.rodata)
        "*/games/tla/sound/songs/se_mercury_lighthouse_mechanism.o"(.rodata)
        "*/games/tla/sound/songs/se_power_up.o"(.rodata)
        "*/games/tla/sound/songs/se_heavy_stop.o"(.rodata)
        "*/games/tla/sound/songs/se_rising_chimes.o"(.rodata)
        "*/games/tla/sound/songs/se_splash_small.o"(.rodata)
        "*/games/tla/sound/songs/se_burst.o"(.rodata)
        "*/games/tla/sound/songs/se_floor_switch.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_static_burst.o"(.rodata)
        "*/games/tla/sound/songs/se_gush.o"(.rodata)
        "*/games/tla/sound/songs/se_shimmer.o"(.rodata)
        "*/games/tla/sound/songs/se_rise_with_sparks.o"(.rodata)
        "*/games/tla/sound/songs/se_whirlwind.o"(.rodata)
        "*/games/tla/sound/songs/se_lift.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_warble_tone.o"(.rodata)
        "*/games/tla/sound/songs/se_cloud_billows.o"(.rodata)
        "*/games/tla/sound/songs/se_log_push.o"(.rodata)
        "*/games/tla/sound/songs/se_topple.o"(.rodata)
        "*/games/tla/sound/songs/se_sparkling_passage.o"(.rodata)
        "*/games/tla/sound/songs/se_splash.o"(.rodata)
        "*/games/tla/sound/songs/se_water_drain.o"(.rodata)
        "*/games/tla/sound/songs/se_water_level.o"(.rodata)
        "*/games/tla/sound/songs/se_crunch.o"(.rodata)
        "*/games/tla/sound/songs/se_cart_roll.o"(.rodata)
        "*/games/tla/sound/songs/se_run_back.o"(.rodata)
        "*/games/tla/sound/songs/se_gust.o"(.rodata)
        "*/games/tla/sound/songs/se_colosso_countdown.o"(.rodata)
        "*/games/tla/sound/songs/se_colosso_go.o"(.rodata)
        "*/games/tla/sound/songs/se_push_step.o"(.rodata)
        "*/games/tla/sound/songs/se_heavy_move.o"(.rodata)
        "*/games/tla/sound/songs/se_log_fall.o"(.rodata)
        "*/games/tla/sound/songs/se_water_move.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_curse_rumble.o"(.rodata)
        "*/games/tla/sound/songs/se_lemurian_ship_lift.o"(.rodata)
        "*/games/tla/sound/songs/se_sandstorm.o"(.rodata)
        "*/games/tla/sound/songs/se_ambient_stream.o"(.rodata)
        "*/games/tla/sound/songs/se_glitter.o"(.rodata)
        "*/games/tla/sound/songs/se_colosso_lettering.o"(.rodata)
        "*/games/tla/sound/songs/se_gabomba_statue_arrow.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_falling_hiss.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_black_crystal_set_low.o"(.rodata)
        "*/games/tla/sound/songs/se_black_crystal_set.o"(.rodata)
        "*/games/tla/sound/songs/se_colosso_warrior_appear.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_colosso_warrior_roar.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_animal_a.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_animal_b.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_animal_c.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_animal_d.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_girl_a.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_girl_b.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_girl_c.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_girl_d.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_boy_a.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_boy_b.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_boy_c.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_boy_d.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_young_woman_a.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_young_woman_b.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_young_woman_c.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_young_woman_d.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_young_man_a.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_young_man_b.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_young_man_c.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_young_man_d.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_woman_a.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_woman_b.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_woman_c.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_woman_d.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_old_man_a.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_old_man_b.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_old_man_c.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_old_man_d.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_man_a.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_man_b.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_man_c.o"(.rodata)
        "*/games/tla/sound/songs/se_voice_man_d.o"(.rodata)
        "*/games/tla/sound/songs/se_stop_action_se.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_take_flight_high.o"(.rodata)
        "*/games/tla/sound/songs/se_take_flight.o"(.rodata)
        "*/games/tla/sound/songs/se_eruption_columns.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_eruption_columns_low.o"(.rodata)
        "*/games/tla/sound/songs/se_stop_exit_se.o"(.rodata)
        "*/games/tla/sound/songs/se_tolbi_spring_toss.o"(.rodata)
        "*/games/tla/sound/songs/se_tolbi_spring_obstacle_hit.o"(.rodata)
        "*/games/tla/sound/songs/se_lucky_dice_throw.o"(.rodata)
        "*/games/tla/sound/songs/se_lucky_dice_number.o"(.rodata)
        "*/games/tla/sound/songs/se_lucky_wheels_spin.o"(.rodata)
        "*/games/tla/sound/songs/se_lucky_wheels_hold.o"(.rodata)
        "*/games/tla/sound/songs/se_lucky_wheels_stop_prompt.o"(.rodata)
        "*/games/tla/sound/songs/se_lucky_wheels_stop.o"(.rodata)
        "*/games/tla/sound/songs/se_materialize.o"(.rodata)
        "*/games/tla/sound/songs/se_star_bounce.o"(.rodata)
        "*/games/tla/sound/songs/se_fall.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_sparkling_lettering.o"(.rodata)
        "*/games/tla/sound/songs/se_lash.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_cast_low.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_spin_away_single.o"(.rodata)
        "*/games/tla/sound/songs/se_jupiter_lighthouse_beams.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_mars_lighthouse_doorway_a.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_clatter_brief.o"(.rodata)
        "*/games/tla/sound/songs/se_howl.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_howl_slow.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_gabomba_jaws_open_held.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_clatter_slow.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_clatter_swell.o"(.rodata)
        "*/games/tla/sound/songs/se_sea_of_time_opens.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_sandstorm_low.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_static_wash.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_static_wash_rising.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_tick.o"(.rodata)
        "*/games/tla/sound/songs/se_bookshelf_slide.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_hiss_cascade.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_hiss_cascade_low.o"(.rodata)
        "*/games/tla/sound/songs/se_sand_emerge.o"(.rodata)
        "*/games/tla/sound/songs/se_parch.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_parch_high.o"(.rodata)
        "*/games/tla/sound/songs/se_sand_end.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_curse_rumble_low.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_settle_short.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_tablet_rise_low.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_hiss_puffs_low.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_bookshelf_slide_high.o"(.rodata)
        "*/games/tla/sound/songs/se_drop_through_hole.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_flutter.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_ring_flutter.o"(.rodata)
        "*/games/tla/sound/songs/se_flame_grow.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_flame_grow_low.o"(.rodata)
        "*/games/tla/sound/songs/se_rise_with_sparks_high.o"(.rodata)
        "*/games/tla/sound/songs/se_rise_with_sparks_low.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_thunder_run.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_coin_payout_low.o"(.rodata)
        "*/games/tla/sound/songs/se_mars_lighthouse_doorway.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_mars_lighthouse_doorway_b.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_warbling_bloop.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_coin_payout_a.o"(.rodata)
        "*/games/tla/sound/songs/se_eyes_glow.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_lucky_wheels_hold_low.o"(.rodata)
        "*/games/tla/sound/songs/se_spiral.o"(.rodata)
        "*/games/tla/sound/songs/se_pound.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_spin_away_b.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_spin_away_high_a.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_current_held.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_loud_current_a.o"(.rodata)
        "*/games/tla/sound/songs/se_crumble.o"(.rodata)
        "*/games/tla/sound/songs/se_ice_crack.o"(.rodata)
        "*/games/tla/sound/songs/se_flash.o"(.rodata)
        "*/games/tla/sound/songs/se_ankohl_ruins_piece.o"(.rodata)
        "*/games/tla/sound/songs/se_statue_stirs.o"(.rodata)
        "*/games/tla/sound/songs/se_gabomba_jaws_open.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_loud_current_b.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_low_drone_fall.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_gabomba_statue_hole_high.o"(.rodata)
        "*/games/tla/sound/songs/se_gabomba_statue_hole.o"(.rodata)
        "*/games/tla/sound/songs/se_lemurian_ship_lift_fast.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_ice_crack_single.o"(.rodata)
        "*/games/tla/sound/songs/se_button_press.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_spark.o"(.rodata)
        "*/games/tla/sound/songs/se_gabomba_statue_cogs.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_low_buzz.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_arpeggio_rising.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_surf_fall.o"(.rodata)
        "*/games/tla/sound/songs/se_statue_rise.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_statue_stirs_short.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_impact_doubled.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_ring_arpeggio.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_rumble_low.o"(.rodata)
        "*/games/tla/sound/songs/se_dragon_flicker.o"(.rodata)
        "*/games/tla/sound/songs/se_sand_move.o"(.rodata)
        "*/games/tla/sound/songs/se_current.o"(.rodata)
        "*/games/tla/sound/songs/se_rising_rings.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_spin_away_crash.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_coin_payout_b.o"(.rodata)
        "*/games/tla/sound/songs/se_spin_away.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_spin_away_high_b.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_spin_away_high_c.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_kolima_bridge_hop.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_whirlwind_low_a.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_whirlwind_low_b.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_rise_with_sparks_short.o"(.rodata)
        "*/games/tla/sound/songs/se_bird_call.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_coin_payout_c.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_coin_payout_high.o"(.rodata)
        "*/games/tla/sound/songs/se_unused_wade_short.o"(.rodata)
        "*/games/tla/sound/songs/se_wade.o"(.rodata)
        "*/games/tla/sound/songs/mus_village_theme.o"(.rodata)
        "*/games/tla/sound/songs/mus_gondowan_settlement.o"(.rodata)
        "*/games/tla/sound/songs/mus_an_unsettling_feeling.o"(.rodata)
        "*/games/tla/sound/songs/mus_lemurian_palace.o"(.rodata)
        "*/games/tla/sound/songs/mus_sinking_into_sorrow.o"(.rodata)
        "*/games/tla/sound/songs/mus_reuniting_with_hama.o"(.rodata)
        "*/games/tla/sound/songs/mus_port_town_theme.o"(.rodata)
        "*/games/tla/sound/songs/mus_colosso_intro.o"(.rodata)
        "*/games/tla/sound/songs/mus_colosseum.o"(.rodata)
        "*/games/tla/sound/songs/mus_try_your_luck.o"(.rodata)
        "*/games/tla/sound/songs/mus_tolbi.o"(.rodata)
        "*/games/tla/sound/songs/mus_anemos_inner_sanctum.o"(.rodata)
        "*/games/tla/sound/songs/mus_contigo.o"(.rodata)
        "*/games/tla/sound/songs/mus_elemental_stars.o"(.rodata)
        "*/games/tla/sound/songs/mus_dungeon_theme.o"(.rodata)
        "*/games/tla/sound/songs/mus_suhalla_gate.o"(.rodata)
        "*/games/tla/sound/songs/mus_yampi_desert.o"(.rodata)
        "*/games/tla/sound/songs/mus_remote_village.o"(.rodata)
        "*/games/tla/sound/songs/mus_venus_lighthouse_entrance.o"(.rodata)
        "*/games/tla/sound/songs/mus_dehkan_plateau.o"(.rodata)
        "*/games/tla/sound/songs/mus_gabomba_catacombs.o"(.rodata)
        "*/games/tla/sound/songs/mus_babis_theme.o"(.rodata)
        "*/games/tla/sound/songs/mus_set_sail_on_the_karagol_sea.o"(.rodata)
        "*/games/tla/sound/songs/mus_idejima.o"(.rodata)
        "*/games/tla/sound/songs/mus_venus_lighthouse.o"(.rodata)
        "*/games/tla/sound/songs/mus_battle_the_broken_seal.o"(.rodata)
        "*/games/tla/sound/songs/mus_battle_with_star_magician.o"(.rodata)
        "*/games/tla/sound/songs/mus_battle_with_valukar.o"(.rodata)
        "*/games/tla/sound/songs/mus_battle_with_sentinel.o"(.rodata)
        "*/games/tla/sound/songs/mus_battle_with_dullahan.o"(.rodata)
        "*/games/tla/sound/songs/mus_to_be_continued.o"(.rodata)
        . = ABSOLUTE(ROM_SHIFT + SPRITE_BANK_START);
        "*/games/tla/src/graphics/sprite/sprites.o"(.rodata)
        . = ABSOLUTE(ROM_SHIFT + RESOURCE_DIRECTORY_START);
        "*/games/tla/src/system/resource_directory.o"(.rodata)
        "*/games/tla/src/graphics/ui/ui.list.o"(.rodata.a)
        "*/games/tla/src/graphics/field/clock_digits.list.o"(.rodata)
        "*/games/tla/src/graphics/title/title.list.o"(.rodata.c)
        "*/games/tla/src/graphics/title/title.list.o"(.rodata)
        "*/games/tla/src/graphics/title/title.list.o"(.rodata.d)
        "*/games/tla/src/graphics/title/title.list.o"(.rodata.a)
        "*/games/tla/src/graphics/title/logo_on_black.list.o"(.rodata)
        "*/games/tla/src/graphics/title/title.list.o"(.rodata.b)
        "*/games/tla/src/graphics/ui/headings.o"(.rodata)
        "*/games/tla/src/graphics/battle_backgrounds/battle_backgrounds.list.o"(.rodata)
        "*/games/tla/src/graphics/battle_backgrounds/stone_corridor.list.o"(.rodata)
        "*/games/tla/src/graphics/battle_backgrounds/battle_backgrounds.list.o"(.rodata.a)
        "*/games/tla/src/graphics/ending/ending.list.o"(.rodata)
        "*/games/tla/src/graphics/lucky_wheels/lucky_wheels.list.o"(.rodata)
        "*/games/tla/src/graphics/lucky_dice/board.list.o"(.rodata)
        "*/games/tla/src/graphics/lucky_wheels/dome.list.o"(.rodata)
        "*/games/tla/src/graphics/lucky_dice/lucky_dice.list.o"(.rodata)
        "*/games/tla/src/graphics/lucky_wheels/lucky_wheels.list.o"(.rodata.a)
        "*/games/tla/src/graphics/summon/summon.list.o"(.rodata)
        "*/games/tla/src/graphics/summon/crimson_beast.list.o"(.rodata)
        "*/games/tla/src/graphics/summon/summon.list.o"(.rodata.a)
        "*/games/tla/src/graphics/summon/summon.list.o"(.rodata.d)
        "*/games/tla/src/graphics/summon/summon.list.o"(.rodata.b)
        "*/games/tla/src/graphics/summon/golden_dragon.list.o"(.rodata)
        "*/games/tla/src/graphics/summon/summon.list.o"(.rodata.c)
        "*/games/tla/src/graphics/battle_effects/battle_effects.list.o"(.rodata)
        "*/games/tla/src/graphics/battle_effects/music_note_sheet.list.o"(.rodata)
        "*/games/tla/src/graphics/battle_effects/battle_effects.list.o"(.rodata.a)
        "*/games/tla/src/graphics/battle_effects/corner_rune_a.list.o"(.rodata)
        "*/games/tla/src/graphics/battle_effects/battle_effects.list.o"(.rodata.b)
        "*/games/tla/src/graphics/battle_effects/cloud_puff.list.o"(.rodata)
        "*/games/tla/src/graphics/battle_effects/battle_effects.list.o"(.rodata.c)
        "*/games/tla/src/graphics/battle_effects/comet_b.list.o"(.rodata)
        "*/games/tla/src/graphics/battle_effects/battle_effects.list.o"(.rodata.d)
        "*/games/tla/src/graphics/battle_effects/rock_wall.list.o"(.rodata)
        "*/games/tla/src/graphics/battle_effects/battle_effects.list.o"(.rodata.e)
        "*/games/tla/src/graphics/battle_effects/paths.o"(.rodata)
        "*/games/tla/src/map/world/blocks.list.o"(.rodata)
        "*/games/tla/src/map/default/default.list.o"(.rodata)
        "*/games/tla/src/graphics/world_map/palette_a.list.o"(.rodata)
        "*/games/tla/src/map/default/default.list.o"(.rodata.a)
        "*/games/tla/src/graphics/world_map/world_map.list.o"(.rodata)
        "*/games/tla/src/graphics/world_map/anim_c.list.o"(.rodata)
        "*/games/tla/src/graphics/world_map/world_map.list.o"(.rodata.a)
        "*/games/tla/src/graphics/field/field.list.o"(.rodata)
        "*/games/tla/src/graphics/lettering/banner.list.o"(.rodata)
        "*/games/tla/src/graphics/ui/ui.list.o"(.rodata)
        "*/games/tla/src/graphics/field_effects/field_effects.list.o"(.rodata.a)
        "*/games/tla/src/graphics/field_effects/field_effects.list.o"(.rodata.d)
        "*/games/tla/src/graphics/field_effects/field_effects.list.o"(.rodata.b)
        "*/games/tla/src/graphics/field_effects/coloured_orbs.list.o"(.rodata)
        "*/games/tla/src/graphics/field_effects/field_effects.list.o"(.rodata.c)
        "*/games/tla/src/graphics/field/green_panel.list.o"(.rodata)
        "*/games/tla/src/graphics/ui/menu_sprites_packed.list.o"(.rodata)
        "*/games/tla/src/graphics/monster/monster.list.o"(.rodata)
        "*/games/tla/src/graphics/monster/serpent.list.o"(.rodata)
        "*/games/tla/src/graphics/monster/monster.list.o"(.rodata.a)
        "*/games/tla/src/map/maps.o"(.rodata)
        "*/games/tla/src/system/overlay/overlays.list.o"(.rodata)
    } > ROM
    IwramResidentRom = LOADADDR(.iwram_resident);
    slSoundMainRAMRom = LOADADDR(.iwram_mixer) + 1;
    MixerCallViaR3Rom = LOADADDR(.iwram_mixer) + (MixerCallViaR3 - ADDR(.iwram_mixer));
    /DISCARD/ : { *(.ARM.attributes) *(.comment) *(.note*) }
}
ASSERT(StubsSystem - RomStart == 0xc0 + ROM_SHIFT, "Cartridge header (rom_start + sl_header) is not 0xc0 bytes")
ASSERT(OverlayArea == 0x02008000, "OverlayArea is not at 0x02008000 (OVERLAY_BASE)")
ASSERT(ADDR(ewram) + SIZEOF(ewram) <= 0x02040000, "EWRAM sections exceed 256 KB")
ASSERT((LOADADDR(.iwram_resident) & 3) == 0 && (SIZEOF(.iwram_resident) & 3) == 0, ".iwram_resident is not word-aligned")
ASSERT(ADDR(iwram_slots) + SIZEOF(iwram_slots) <= ADDR(.iwram_resident), "iwram_slots overlaps .iwram_resident")
ASSERT(ADDR(iwram) + SIZEOF(iwram) <= ADDR(.iwram_mixer), "IWRAM resident code and variables overlap .iwram_mixer")
ASSERT(ADDR(.iwram_mixer) + SIZEOF(.iwram_mixer) <= ADDR(iwram_high), ".iwram_mixer overlaps iwram_high")
ASSERT(ADDR(.iwram_mixer) + SIZEOF(.iwram_mixer) <= 0x03007f00, ".iwram_mixer reaches the GBA stack area")
ASSERT(IrqVector == 0x03007ffc, "IrqVector is not at the GBA BIOS IRQ vector 0x03007ffc")
ASSERT(ADDR(.rom_tail) + SIZEOF(.rom_tail) <= (ROM_SHIFT ? 0x0a000000 : 0x09000000), "ROM image exceeds Game Pak size")
#endif
