cmake_minimum_required(VERSION 3.24)
project(turismo_native_foundation LANGUAGES C CXX)
# Ship the Windows runtime inside the executable. Apply this before creating
# any target so native C libraries and the C++ application use the same CRT.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT MSVC OR NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
    # The decompiled game code keeps the original 32-bit pointer ABI.
    message(FATAL_ERROR "Build with MSVC for 32-bit x86: cmake -G \"Visual Studio 17 2022\" -A Win32")
endif()
set(SDL3_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/vendor/SDL3-3.4.2" CACHE PATH "SDL3 VC development package")
find_package(SDL3 CONFIG REQUIRED PATHS "${SDL3_ROOT}/cmake" NO_DEFAULT_PATH)
add_library(turismo_formats STATIC formats.cpp system_data.cpp car_database.cpp sound_banks.cpp adpcm.cpp)
target_sources(turismo_formats PRIVATE sequence_bank.cpp)
target_sources(turismo_formats PRIVATE sequence_timeline.cpp)

add_library(turismo_license_catalog STATIC license_catalog.cpp)
target_sources(turismo_license_catalog PRIVATE license_records.cpp license_rewards.cpp generated/native/lic_record_license_record.c generated/native/lic_record_license_completion_masks.c)
target_include_directories(turismo_license_catalog PRIVATE physics_compat ../src/GTMAIN ../include)
target_compile_definitions(turismo_license_catalog PRIVATE VERSION_US)
target_link_libraries(turismo_license_catalog PUBLIC turismo_formats)

add_library(turismo_license_control INTERFACE)
target_link_libraries(turismo_license_control INTERFACE turismo_license_catalog turismo_physics)

target_sources(turismo_formats PRIVATE simulation_car_rules.cpp)
target_sources(turismo_formats PRIVATE simulation_entry.cpp)

target_sources(turismo_formats PRIVATE simulation_resources.cpp)
target_sources(turismo_formats PRIVATE simulation_state.cpp)
target_sources(turismo_formats PRIVATE simulation_trade.cpp)
add_library(turismo_original_replay STATIC original_replay.cpp)
target_link_libraries(turismo_original_replay PUBLIC turismo_formats turismo_replay_input)

add_library(turismo_original_race_replay STATIC original_race_replay.cpp)
target_link_libraries(turismo_original_race_replay PUBLIC turismo_original_replay turismo_physics)

target_sources(turismo_formats PRIVATE simulation_dealer.cpp)
target_sources(turismo_formats PRIVATE simulation_shop.cpp)
target_sources(turismo_formats PRIVATE owned_part_choices.cpp generated/native/owned_tune_populate_part_slots.c generated/native/owned_part_get_type.c generated/native/owned_part_fits_car.c)
set_source_files_properties(generated/native/owned_tune_populate_part_slots.c PROPERTIES COMPILE_DEFINITIONS VERSION_US)

add_library(turismo_simulation_navigation STATIC simulation_navigation.cpp
    generated/native/simulation_cursor_navigate.c generated/native/simulation_cursor_move.c
    generated/native/simulation_cursor_snap.c generated/native/simulation_cursor_glide.c
    generated/native/simulation_cursor_hit_rects.c generated/native/simulation_cursor_snap_nearest.c
    generated/native/simulation_cursor_sqrt.c)
target_link_libraries(turismo_simulation_navigation PUBLIC turismo_formats)
add_library(turismo_simulation_screen STATIC simulation_screen.cpp simulation_logo.cpp)
target_sources(turismo_simulation_screen PRIVATE simulation_trade_screen.cpp)

target_sources(turismo_simulation_screen PRIVATE simulation_preview.cpp)
target_sources(turismo_simulation_screen PRIVATE simulation_spec.cpp)
target_sources(turismo_simulation_screen PRIVATE simulation_parts.cpp)

add_library(turismo_simulation_car_stats STATIC simulation_car_stats.cpp car_charts.cpp generated/native/chart_compute_dyno.c
    generated/native/chart_build_gears.c ../src/GTMAIN/dyno_bounds_reset.c ../src/GTMAIN/dyno_bounds_update.c)
target_include_directories(turismo_simulation_car_stats PRIVATE ../include)
target_compile_definitions(turismo_simulation_car_stats PRIVATE VERSION_US)
target_link_libraries(turismo_simulation_car_stats PUBLIC turismo_physics)
add_library(turismo_chart_drawing STATIC chart_drawing.cpp generated/native/chart_draw_dyno_chart_draw.c
    generated/native/chart_draw_dyno_peak_draw_us.c generated/native/chart_draw_gear_chart_draw.c
    generated/native/chart_draw_chart_line_draw.c generated/native/chart_draw_chart_curve_draw.c)
target_include_directories(turismo_chart_drawing PRIVATE ../src/GTMAIN)
target_compile_definitions(turismo_chart_drawing PRIVATE VERSION_US)
target_link_libraries(turismo_chart_drawing PUBLIC turismo_simulation_car_stats turismo_result_drawing)

target_link_libraries(turismo_simulation_screen PUBLIC turismo_simulation_car_stats)

add_library(turismo_simulation_font STATIC simulation_font.cpp generated/native/simulation_font_data.c)
target_link_libraries(turismo_simulation_font PUBLIC turismo_renderer)

target_link_libraries(turismo_simulation_screen PUBLIC turismo_simulation_navigation turismo_renderer turismo_platform turismo_engine_audio)
target_link_libraries(turismo_simulation_screen PUBLIC turismo_simulation_font)
target_link_libraries(turismo_simulation_screen PUBLIC turismo_license_catalog)
add_library(turismo_license_description STATIC license_description.cpp license_briefing.cpp generated/native/license_description_text.c generated/native/license_briefing_input.c generated/native/license_briefing_scroll.c)
target_compile_definitions(turismo_license_description PRIVATE VERSION_US)
target_link_libraries(turismo_license_description PUBLIC turismo_font)

target_sources(turismo_simulation_navigation PRIVATE simulation_layout.cpp generated/native/simulation_widget_type.c generated/native/simulation_widget_flags.c)
target_sources(turismo_simulation_navigation PRIVATE simulation_list.cpp generated/native/simulation_scroll_event.c)

target_compile_definitions(turismo_simulation_navigation PRIVATE VERSION_US)

add_library(turismo_replay_input STATIC replay_input.cpp ../src/GTMAIN/input_stream_record.c
    ../src/GTMAIN/input_stream_put_run.c ../src/GTMAIN/input_stream_play.c ../src/GTMAIN/input_stream_finish.c)
target_include_directories(turismo_replay_input PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}" ../include ../src/GTMAIN)
target_link_libraries(turismo_replay_input PUBLIC turismo_formats)

add_library(turismo_quick_menu STATIC quick_menu.cpp generated/native/gtmain_quick_quick_menu_update.c
    generated/native/gtmain_quick_spin_quick_menu_car.c generated/native/gtmain_quick_scroll_menu_input.c generated/native/gtmain_quick_menu_step_cursor.c)
target_include_directories(turismo_quick_menu PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}" ../include ../src/GTMAIN)
target_compile_definitions(turismo_quick_menu PRIVATE VERSION_US)
target_compile_options(turismo_quick_menu PRIVATE $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/EHs> $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/EHc->)

add_library(turismo_result_sequence STATIC result_sequence.cpp
    generated/native/gtmain_results_result_start_music.c
    generated/native/gtmain_results_vs_result_update.c
    generated/native/gtmain_results_result_update.c generated/native/gtmain_results_speed_test_result_update.c generated/native/gtmain_results_result_animate.c
    generated/native/gtmain_results_result_spin_car.c generated/native/gtmain_results_scroll_menu_clamp_window.c
    generated/native/gtmain_results_scroll_menu_set_selected.c generated/native/gtmain_results_scroll_menu_sync_previous.c
    generated/native/gtmain_results_scroll_menu_input.c generated/native/gtmain_results_menu_step_cursor.c)
target_include_directories(turismo_result_sequence PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}" ../include ../src/GTMAIN)
target_compile_definitions(turismo_result_sequence PRIVATE VERSION_US)
target_compile_options(turismo_result_sequence PRIVATE $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/EHs> $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/EHc->)

target_sources(turismo_formats PRIVATE xa_audio.cpp)
target_sources(turismo_formats PRIVATE xa_music.cpp)
target_sources(turismo_formats PRIVATE xa_resampler.cpp)
target_sources(turismo_formats PRIVATE xa_player.cpp)
target_sources(turismo_formats PRIVATE movie_audio.cpp)
target_sources(turismo_formats PRIVATE race_music.cpp)
target_sources(turismo_formats PRIVATE music_shuffle.cpp)

target_sources(turismo_formats PRIVATE save_game.cpp ../src/GTOS/calc_edc.c)
add_library(turismo_speed_records STATIC speed_test_records.cpp ../src/GTMAIN/speed_test_record.c ../src/GTMAIN/speed_test_records.c)
target_link_libraries(turismo_speed_records PUBLIC turismo_formats)
target_include_directories(turismo_speed_records PRIVATE ../include ../src/GTMAIN)
target_compile_definitions(turismo_speed_records PRIVATE VERSION_US)
foreach(symbol store_speed_test_record speed_test_records speed_test_400m_records speed_test_1000m_records speed_test_max_speed_records g_gtmain_race_entries g_gtmain_car0_finish_time g_gtmain_session_max_speed show_400m_result show_speed_test_time_result show_max_speed_result crt_memset crt_memmove)
    target_compile_definitions(turismo_speed_records PRIVATE "${symbol}=native_speed_records_${symbol}")
endforeach()

add_library(turismo_driver_camera STATIC driver_camera.cpp)
target_link_libraries(turismo_driver_camera PUBLIC turismo_fixed_math SDL3::SDL3)

target_include_directories(turismo_formats PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
add_library(turismo_opponents STATIC opponents.cpp generated/native/gtmain_opponent_car_pick.c
    generated/native/gtmain_car_color_group.c ../src/GTMAIN/color_code.c
    ../src/GTMAIN/gtmain_race_tables.c ../src/GTMAIN/gtmain_class_records_jp.c)
target_include_directories(turismo_opponents PRIVATE ../include)
target_compile_definitions(turismo_opponents PRIVATE VERSION_US)
target_link_libraries(turismo_opponents PUBLIC turismo_formats)
target_sources(turismo_opponents PRIVATE championship.cpp championship_rewards.cpp generated/native/championship_targets.c)

add_library(turismo_render_settings STATIC render_settings.cpp)
add_library(turismo_renderer STATIC gpu.cpp gpu_device.cpp)
target_link_libraries(turismo_renderer PUBLIC turismo_formats turismo_render_settings)

add_library(turismo_car_assets STATIC car_assets.cpp race_car_assets.cpp machine_assets.cpp generated/native/gtos_car_specs.c generated/native/gtos_car_maps.c)
target_link_libraries(turismo_car_assets PUBLIC turismo_renderer)

add_library(turismo_codec STATIC mdec.cpp movie_stream.cpp)
target_link_libraries(turismo_codec PUBLIC turismo_formats)
add_library(turismo_font STATIC font.cpp generated/native/gtos_font_data.c)
target_link_libraries(turismo_font PUBLIC turismo_renderer)
add_library(turismo_ending_credits STATIC ending_credits.cpp generated/native/ending_credits_data.c
    generated/native/ending_credits_layout_build.c generated/native/ending_credits_reset.c
    generated/native/ending_credits_remaining_scroll.c generated/native/ending_credits_roll.c
    generated/native/ending_credits_draw_text.c)
target_include_directories(turismo_ending_credits PRIVATE ../src/GTEND)
target_compile_definitions(turismo_ending_credits PRIVATE VERSION_US)
target_link_libraries(turismo_ending_credits PUBLIC turismo_font)

add_library(turismo_menu STATIC menu.cpp arcade_assets.cpp course_assets.cpp generated/native/gtos_maker_data.c generated/native/gtos_scroll_menu_poll.c generated/native/gtos_scroll_menu_draw.c
    ../src/GTOS/menu_step_value.c ../src/GTOS/scroll_menu_reset.c ../src/GTOS/scroll_menu_set_selected.c
    ../src/GTOS/scroll_menu_sync_previous.c ../src/GTOS/scroll_menu_total_height.c
    ../src/GTOS/menu_palette_color.c ../src/GTOS/menu_pulse_channel.c ../src/GTOS/menu_pulse_rgb.c
    ../src/GTOS/pack_gray_rgb.c ../src/GTOS/draw_sprite.c ../src/GTOS/draw_arrow_up.c ../src/GTOS/draw_arrow_down.c
    ../src/GTOS/font_string_width.c)
target_sources(turismo_menu PRIVATE generated/native/gtos_choice_draw.c
    ../src/GTOS/menu_list_update.c ../src/GTOS/menu_list_idle.c ../src/GTOS/menu_list_reset.c
    ../src/GTOS/menu_list_draw.c ../src/GTOS/menu_list_draw_item.c
    ../src/GTOS/choice_input.c ../src/GTOS/choice_open_first.c ../src/GTOS/choice_open_second.c
    ../src/GTOS/choice_restart_slide.c ../src/GTOS/draw_arrow_left.c ../src/GTOS/draw_arrow_right.c)
target_include_directories(turismo_menu PRIVATE ../include ../src/GTOS)
target_compile_definitions(turismo_menu PRIVATE VERSION_US)
target_compile_options(turismo_menu PRIVATE $<$<AND:$<COMPILE_LANGUAGE:C>,$<C_COMPILER_ID:MSVC>>:/std:c11> $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/EHs> $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/EHc->)
target_link_libraries(turismo_menu PUBLIC turismo_font)
# These portable game routines are compiled directly, without copies or an interpreter.
add_library(turismo_math STATIC ../src/GTMAIN/wrap_angle.c ../src/GTMAIN/angle_delta.c)
add_library(turismo_fixed_math STATIC fixed_math.cpp generated/native/gtos_trig.c
    generated/native/gtmain_atan2_short.c generated/native/gtmain_atan_tables.c)
target_include_directories(turismo_fixed_math PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
add_library(turismo_engine_audio STATIC engine_controller.cpp audio_envelope.cpp sample_voice.cpp audio_mixer.cpp engine_player.cpp player_engine_audio.cpp generated/native/gtmain_engine_sound.c)

target_sources(turismo_engine_audio PRIVATE audio_spatial.cpp)
target_sources(turismo_engine_audio PRIVATE race_effects.cpp)
target_sources(turismo_engine_audio PRIVATE sequence_instruments.cpp)
target_sources(turismo_engine_audio PRIVATE sequence_player.cpp)
target_sources(turismo_engine_audio PRIVATE audio_reverb.cpp)
target_sources(turismo_engine_audio PRIVATE simulation_audio.cpp)

target_include_directories(turismo_engine_audio PRIVATE physics_compat)
target_compile_definitions(turismo_engine_audio PRIVATE VERSION_US)
target_link_libraries(turismo_engine_audio PUBLIC turismo_formats turismo_fixed_math)

add_library(turismo_model_renderer STATIC model_renderer.cpp wheel_geometry.cpp showroom.cpp environment_map.cpp ../src/GTOS/gtos_geom_table.c ../src/GTMAIN/gtmain_atan_table.c)
target_link_libraries(turismo_model_renderer PUBLIC turismo_car_assets turismo_fixed_math)
add_library(turismo_platform STATIC platform.cpp negcon_adapter.cpp vulkan_renderer.cpp)
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/vendor/Vulkan-Headers/include/vulkan/vulkan.h")
    target_include_directories(turismo_platform PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/vendor/Vulkan-Headers/include")
else()
    # Headers only: the loader is opened at run time through SDL_Vulkan.
    find_path(TURISMO_VULKAN_INCLUDE_DIR vulkan/vulkan.h REQUIRED)
    target_include_directories(turismo_platform PRIVATE "${TURISMO_VULKAN_INCLUDE_DIR}")
endif()
target_link_libraries(turismo_platform PUBLIC SDL3::SDL3 turismo_formats turismo_render_settings turismo_renderer)
# Window/taskbar icon: assets/turismo.ico if present, else the game's memory-card save icon
# (src/GTMENU/gtmenu_save_icon.s) into generated/icon by tools/prepare_icon.py.
find_package(Python3 REQUIRED COMPONENTS Interpreter)
set(TURISMO_ICON_DIR "${CMAKE_CURRENT_SOURCE_DIR}/generated/icon")
# A user-supplied assets/turismo.ico replaces the save icon (embedded as-is).
set(TURISMO_USER_ICON "${CMAKE_CURRENT_SOURCE_DIR}/assets/turismo.ico")
set(TURISMO_USER_ICON_DEPENDS "")
if(EXISTS "${TURISMO_USER_ICON}")
    set(TURISMO_USER_ICON_DEPENDS "${TURISMO_USER_ICON}")
endif()
# Re-run configure when the user icon is added or removed.
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/assets")
add_custom_command(OUTPUT "${TURISMO_ICON_DIR}/turismo.ico" "${TURISMO_ICON_DIR}/window_icon.hpp" "${TURISMO_ICON_DIR}/icon_preview.png"
    COMMAND Python3::Interpreter "${CMAKE_CURRENT_SOURCE_DIR}/tools/prepare_icon.py"
    DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tools/prepare_icon.py" "${CMAKE_CURRENT_SOURCE_DIR}/../src/GTMENU/gtmenu_save_icon.s" ${TURISMO_USER_ICON_DEPENDS}
    COMMENT "Preparing the window icon" VERBATIM)
add_custom_target(turismo_icon DEPENDS "${TURISMO_ICON_DIR}/turismo.ico" "${TURISMO_ICON_DIR}/window_icon.hpp")
add_dependencies(turismo_platform turismo_icon)
target_include_directories(turismo_platform PRIVATE "${TURISMO_ICON_DIR}")

file(GLOB BOOT_NATIVE_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/generated/native/boot_*.c")
if(NOT BOOT_NATIVE_SOURCES)
    message(FATAL_ERROR "Run tools/prepare_assets.py and tools/prepare_native.py before configuring")
endif()
add_library(turismo_boot STATIC boot.cpp ${BOOT_NATIVE_SOURCES} ../src/BOOT/state_checksum.c)
target_include_directories(turismo_boot PRIVATE ../src/BOOT ../include)
target_compile_definitions(turismo_boot PRIVATE VERSION_US _CRT_SECURE_NO_WARNINGS add_sprt=boot_add_sprt)
target_compile_options(turismo_boot PRIVATE $<$<AND:$<COMPILE_LANGUAGE:C>,$<C_COMPILER_ID:MSVC>>:/std:c11>)
target_compile_options(turismo_boot PRIVATE $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/EHs> $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/EHc->)
target_link_libraries(turismo_boot PUBLIC turismo_platform turismo_renderer)
add_library(turismo_title STATIC title.cpp opening_movie.cpp ending_movie.cpp generated/native/gtos_title_screen_update.c generated/native/gtos_codec_table.c
    ../src/GTOS/title_screen_done.c ../src/GTOS/title_blink_cursor.c
    ../src/GTOS/read_pad0_state.c ../src/GTOS/reset_pad.c ../src/GTOS/player_pad_update.c
    ../src/GTOS/player_pad_init.c ../src/GTOS/pad_btn_clear.c ../src/GTOS/pad_btn_update.c ../src/GTOS/pad_repeat_step.c)
target_include_directories(turismo_title PRIVATE ../include)
target_compile_definitions(turismo_title PRIVATE VERSION_US)
target_compile_options(turismo_title PRIVATE $<$<AND:$<COMPILE_LANGUAGE:C>,$<C_COMPILER_ID:MSVC>>:/std:c11> $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/EHs> $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/EHc->)
target_link_libraries(turismo_title PUBLIC turismo_platform turismo_renderer turismo_codec turismo_engine_audio turismo_ending_credits)
add_library(turismo_menu_stack STATIC menu_stack.cpp generated/native/gtos_menu_loop.c
    ../src/GTOS/menu_push_screen.c ../src/GTOS/menu_pop_screen.c ../src/GTOS/menu_set_footer_mode.c)
target_include_directories(turismo_menu_stack PRIVATE ../include)
target_compile_definitions(turismo_menu_stack PRIVATE VERSION_US)
target_compile_options(turismo_menu_stack PRIVATE $<$<AND:$<COMPILE_LANGUAGE:C>,$<C_COMPILER_ID:MSVC>>:/std:c11> $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/EHs> $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/EHc->)
target_link_libraries(turismo_menu_stack PUBLIC turismo_menu turismo_title)
add_library(turismo_arcade STATIC arcade.cpp generated/native/gtos_arcade_top_update.c
    generated/native/gtos_clear_info_course_card.c ../src/GTOS/clear_information_enter.c
    ../src/GTOS/arcade_ending_unlocked.c ../src/GTOS/arcade_hifi_unlocked.c
    generated/native/gtos_maker_select.c generated/native/gtos_maker_select_enter_west.c generated/native/gtos_maker_select_draw_us.c
    ../src/GTOS/arcade_bonus_makers.c ../src/GTOS/arcade_entry_unlocked.c
    generated/native/gtos_arcade_top_draw.c generated/native/gtos_arcade_top_enter.c generated/native/gtos_arcade_top_return.c
    generated/native/gtos_arcade_level_update.c generated/native/gtos_arcade_level_draw.c generated/native/gtos_arcade_level_enter.c
    generated/native/gtos_draw_color_swatch.c ../src/GTOS/draw_menu_background.c)
target_sources(turismo_arcade PRIVATE course.cpp course_movie.cpp race_assets.cpp course_renderer.cpp course_surface.cpp course_walls.cpp sky.cpp generated/native/gtos_race_codes.c
    generated/native/gtos_course_select_enter.c generated/native/gtos_course_select_update.c generated/native/gtos_course_select_draw.c
    generated/native/gtos_course_draw_card.c generated/native/gtos_course_draw_record_row.c generated/native/gtos_format_lap_time.c
    ../src/GTOS/draw_time.c ../src/GTOS/time_has_hours.c machine.cpp generated/native/gtos_machine_select_enter.c
    generated/native/gtos_machine_select_update.c generated/native/gtos_machine_select_draw.c
    generated/native/gtos_draw_car_badge.c generated/native/gtos_draw_car_stat_bars.c
    generated/native/gtos_draw_text_spaced.c ../src/GTOS/font_text_width_spaced.c
    ../src/GTOS/machine_default_color.c ../src/GTOS/machine_select_return.c)
target_link_libraries(turismo_arcade PUBLIC turismo_model_renderer)
target_sources(turismo_arcade PRIVATE battle_selection.cpp generated/native/gtos_battle_2p_update_player.c)
target_sources(turismo_arcade PRIVATE battle_drawing.cpp generated/native/gtos_battle_2p_select_draw.c generated/native/gtos_battle_2p_maker_draw.c generated/native/gtos_battle_card_overlay.c)
target_sources(turismo_arcade PRIVATE battle_screen.cpp)
# Original GTOS memory-card screen over the virtual cards (prepare_memory_card.py).
set(TURISMO_MEMORY_CARD_UNITS mc_screen mc_screen_state_west mc_setup_west mc_prompt_input_us prompt_answer
    mc_dialog_draw_line mc_dialog_draw_two_lines_us mc_dialog_set_font mc_enable_cancel mc_disable_cancel
    mc_init_save_header mc_clear_save_buffer mc_call_draw_callback game_data_pack game_data_unpack jis_to_sjis
    gtos_mc_icons draw_gradient_rect mc_read_dir_frames mc_resolve_sector mc_find_dir_entry arcade_mc_bg_draw lz77_decompress)
list(TRANSFORM TURISMO_MEMORY_CARD_UNITS PREPEND generated/native/gtos_mc_)
list(TRANSFORM TURISMO_MEMORY_CARD_UNITS APPEND .c)
target_sources(turismo_arcade PRIVATE memory_card.cpp memory_card_gtos.cpp generated/native/gtos_mc_kanji_west.c ${TURISMO_MEMORY_CARD_UNITS})
# Original GTMENU save/load pages of the Simulation menu over the same cards.
set(TURISMO_SAVE_LOAD_UNITS save_load_state_machine save_load_draw_page_west save_load_draw_choice
    save_load_darken_choices save_load_darken_other save_load_hide_other save_load_draw_footer_us save_load_open
    save_load_return_to_menu_us save_load_draw save_load_event pulse_box darken_box draw_text_in_box save_icon)
list(TRANSFORM TURISMO_SAVE_LOAD_UNITS PREPEND generated/native/gtmenu_sl_)
list(TRANSFORM TURISMO_SAVE_LOAD_UNITS APPEND .c)
target_sources(turismo_simulation_screen PRIVATE memory_card_simulation.cpp ${TURISMO_SAVE_LOAD_UNITS})
target_include_directories(turismo_simulation_screen PRIVATE ../src/GTMENU)
target_link_libraries(turismo_simulation_screen PUBLIC turismo_arcade)
target_include_directories(turismo_arcade PRIVATE ../include ../src/GTOS)
target_compile_definitions(turismo_arcade PRIVATE VERSION_US)
target_sources(turismo_arcade PRIVATE game_options.cpp generated/native/gtos_native_option_edit_general.c
    options_screen.cpp generated/native/gtos_native_option_draw_general_page.c generated/native/gtos_native_view_status.c
    generated/native/gtos_native_options_meter_bar_draw.c generated/native/gtos_native_option_draw_choice_row.c
    generated/native/gtos_native_option_edit_view_status.c generated/native/gtos_native_option_clamp_value.c
    generated/native/gtos_native_option_view_volume_index.c)
target_sources(turismo_arcade PRIVATE controller_profiles.cpp generated/native/native_controller_defaults.c
    generated/native/native_pad_bind_actions.c ../src/GTOS/pad_digital_binding.c
    ../src/GTOS/negcon_btn_to_axis.c ../src/GTOS/negcon_axis_to_btn.c
    ../src/GTMAIN/player_pad_map.c ../src/GTMAIN/player_pad_axes_reset.c)
target_sources(turismo_arcade PRIVATE negcon_calibration.cpp
    generated/native/calibration_negcon_calib_enter.c generated/native/calibration_negcon_calib_update.c
    generated/native/calibration_negcon_calib_move_cursor.c generated/native/calibration_negcon_clamp_steer_range.c
    generated/native/calibration_step_clamped_value.c generated/native/calibration_clamp_int.c
    generated/native/calibration_min_int.c generated/native/calibration_max_int.c)
target_sources(turismo_arcade PRIVATE negcon_screen.cpp negcon_drawing.cpp options_preview.cpp generated/native/calibration_negcon_calib_draw.c
    generated/native/calibration_negcon_draw_steer_gauge.c generated/native/calibration_negcon_draw_pedal_gauge.c
    generated/native/calibration_negcon_draw_steer_capture_gauge.c generated/native/calibration_gauge_draw_band.c
    generated/native/calibration_gauge_draw_labeled_value.c generated/native/calibration_gauge_scale_x.c
    generated/native/calibration_draw_numeric_text.c generated/native/calibration_numeric_text_width.c
    generated/native/calibration_format_signed_byte.c)

target_compile_options(turismo_arcade PRIVATE $<$<AND:$<COMPILE_LANGUAGE:C>,$<C_COMPILER_ID:MSVC>>:/std:c11> $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/EHs> $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/EHc->)
target_link_libraries(turismo_arcade PUBLIC turismo_menu_stack)

add_library(turismo_result_drawing STATIC result_drawing.cpp result_menu.cpp record_name.cpp
    generated/native/gtmain_results_draw_speed_test_result_screen.c
    generated/native/gtmain_results_draw_vs_result_draw.c
    generated/native/gtmain_name_keyboard_state_init.c generated/native/gtmain_name_keyboard_input.c
    generated/native/gtmain_name_keyboard_draw.c generated/native/gtmain_name_keyboard_draw_field_fixed.c
    generated/native/gtmain_name_keyboard_draw_field_var.c
    generated/native/gtmain_results_draw_result_screen.c generated/native/gtmain_results_draw_result_time_row.c
    generated/native/gtmain_results_draw_result_draw_names.c generated/native/gtmain_results_draw_text_slide_in_fast.c
    generated/native/gtmain_results_draw_menu_layout_find.c generated/native/gtmain_results_draw_format_race_time.c
    generated/native/gtmain_results_draw_menu_palette_color.c)
target_link_libraries(turismo_result_drawing PUBLIC turismo_result_sequence turismo_arcade)
target_sources(turismo_result_drawing PRIVATE speed_test_result.cpp)
target_link_libraries(turismo_result_drawing PUBLIC turismo_speed_records)

target_sources(turismo_result_drawing PRIVATE record_name_screen.cpp)
add_library(turismo_license_ui STATIC license_ui.cpp)
add_library(turismo_license_menu STATIC license_menu.cpp generated/native/lic_menu_license_menu_init.c generated/native/lic_menu_license_menu_update.c generated/native/lic_menu_license_passed.c generated/native/lic_menu_scroll_menu_input.c generated/native/lic_menu_scroll_menu_reset.c generated/native/lic_menu_scroll_menu_set_selected.c generated/native/lic_menu_menu_step_cursor.c)
target_compile_definitions(turismo_license_menu PRIVATE VERSION_US)
target_include_directories(turismo_license_menu PRIVATE ../include ../src/GTMAIN)
target_link_libraries(turismo_license_menu PUBLIC turismo_formats)

add_library(turismo_license_menu_screen STATIC license_menu_screen.cpp generated/native/lic_view_license_menu_draw.c generated/native/lic_view_draw_arrow_left.c generated/native/lic_view_draw_arrow_right.c generated/native/lic_view_draw_full_screen_image.c)
add_library(turismo_license_records_menu STATIC license_records_menu.cpp generated/native/lic_records_license_records_update.c generated/native/lic_records_license_records_draw.c generated/native/lic_records_draw_license_test_records.c generated/native/lic_records_tab_bar_input.c generated/native/lic_records_scroll_menu_input.c generated/native/lic_records_scroll_menu_clamp_window.c generated/native/lic_records_menu_step_cursor.c)
target_compile_definitions(turismo_license_records_menu PRIVATE VERSION_US)
target_include_directories(turismo_license_records_menu PRIVATE ../include ../src/GTMAIN)
target_link_libraries(turismo_license_records_menu PUBLIC turismo_quick_drawing turismo_license_description turismo_result_drawing)
target_link_libraries(turismo_license_menu_screen PUBLIC turismo_license_records_menu)

target_compile_definitions(turismo_license_menu_screen PRIVATE VERSION_US)
target_include_directories(turismo_license_menu_screen PRIVATE ../include ../src/GTMAIN)
target_link_libraries(turismo_license_menu_screen PUBLIC turismo_license_menu turismo_quick_drawing turismo_physics turismo_result_drawing)

target_link_libraries(turismo_license_ui PUBLIC turismo_physics turismo_result_drawing turismo_license_menu_screen)

add_library(turismo_license_result STATIC license_result.cpp generated/native/lic_result_license_result_init.c generated/native/lic_result_license_result_update.c)
target_sources(turismo_license_result PRIVATE generated/native/lic_result_license_acquired_init.c generated/native/lic_result_license_acquired_update.c)
target_compile_definitions(turismo_license_result PRIVATE VERSION_US)
target_include_directories(turismo_license_result PRIVATE physics_compat ../include ../src/GTMAIN)
target_link_libraries(turismo_license_result PUBLIC turismo_champion_model)
add_library(turismo_license_result_screen STATIC license_result_screen.cpp generated/native/lic_draw_license_result_draw_2.c generated/native/lic_draw_draw_sliding_title.c)
target_sources(turismo_license_result_screen PRIVATE generated/native/lic_draw_license_acquired_draw.c)
target_include_directories(turismo_license_result_screen PRIVATE ../src/GTMAIN)
target_compile_definitions(turismo_license_result_screen PRIVATE VERSION_US)
target_link_libraries(turismo_license_result_screen PUBLIC turismo_license_result turismo_prize_menu turismo_car_assets turismo_license_catalog)
target_link_libraries(turismo_license_ui PUBLIC turismo_license_result_screen turismo_champion_screen)

add_library(turismo_quick_drawing STATIC quick_drawing.cpp quick_screen.cpp grid_menu.cpp record_drawing.cpp ranking_menu.cpp speed_record_menu.cpp
    generated/native/gtmain_speed_list_challenge_records.c generated/native/gtmain_speed_list_challenge_records_screen.c
    generated/native/gtmain_speed_list_scroll_menu_input.c generated/native/gtmain_speed_list_menu_step_cursor.c
    generated/native/gtmain_speed_list_scroll_menu_clamp_window.c generated/native/gtmain_speed_list_backdrop.c
    generated/native/gtmain_rank_tab_bar_input.c generated/native/gtmain_rank_scroll_menu_input.c
    generated/native/gtmain_rank_menu_step_cursor.c generated/native/gtmain_rank_scroll_menu_clamp_window.c
    generated/native/gtmain_records_draw_row.c
    generated/native/gtmain_grid_race_grid_draw.c generated/native/gtmain_grid_race_grid_update.c
    generated/native/gtmain_grid_scroll_menu_input.c generated/native/gtmain_grid_menu_step_cursor.c
    generated/native/gtmain_quick_draw_quick_menu_draw.c
    generated/native/gtmain_quick_draw_race_menu_names.c generated/native/gtmain_quick_draw_scroll_menu_height.c)
add_library(turismo_prize_menu STATIC prize_menu.cpp prize_screen.cpp generated/native/prize_prize_result_update.c generated/native/prize_prize_result_draw_west.c
    generated/native/prize_text_slide_in.c generated/native/prize_credit_amount.c generated/native/prize_format_credit_amount.c
    generated/native/prize_fixed_number_text_width.c generated/native/prize_draw_fixed_number_text.c generated/native/prize_menu_pulse_color.c)
add_library(turismo_champion_model STATIC champion_model.cpp generated/native/champion_spin_object_init.c generated/native/champion_spin_object_update.c)
target_link_libraries(turismo_champion_model PUBLIC turismo_model_renderer)
add_library(turismo_champion_screen STATIC champion_screen.cpp car_award_screen.cpp generated/native/champion_screen.c generated/native/award_machine_get_update.c generated/native/award_machine_get_draw.c)
add_library(turismo_pit_menu STATIC pit_menu.cpp generated/native/pit_input.c generated/native/pit_choice_input.c generated/native/pit_choice_open_first.c
    generated/native/pit_choice_open_second.c generated/native/pit_scroll_menu_input.c generated/native/pit_menu_step_cursor.c)
add_library(turismo_setup_sliders STATIC setup_sliders.cpp generated/native/setup_tune_setting_input.c
    generated/native/setup_setting_slider_input.c generated/native/setup_menu_step_cursor.c)
target_link_libraries(turismo_setup_sliders PUBLIC turismo_formats)
target_compile_options(turismo_setup_sliders PRIVATE $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/EHs> $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/EHc->)

add_library(turismo_car_setup_values STATIC car_setup_values.cpp generated/native/setup_data_setup_level_to_value.c
    generated/native/setup_data_tune_write_downforce.c)
foreach(kind spring_rate ride_height damper camber stabilizer brake_balance turbo_boost gear_ratios downforce)
    target_sources(turismo_car_setup_values PRIVATE generated/native/setup_data_setting_load_${kind}.c)
    if(NOT kind STREQUAL "downforce")
        target_sources(turismo_car_setup_values PRIVATE generated/native/setup_data_setting_save_${kind}.c)
    endif()
endforeach()
target_link_libraries(turismo_car_setup_values PUBLIC turismo_setup_sliders)

target_include_directories(turismo_car_setup_values PRIVATE ../src/GTMAIN)
target_compile_definitions(turismo_car_setup_values PRIVATE VERSION_US)
target_compile_options(turismo_car_setup_values PRIVATE $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/EHs> $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/EHc->)

add_library(turismo_setup_navigation STATIC setup_navigation.cpp setup_page_values.cpp generated/native/setup_navigation_tune_icon_menu_input.c
    generated/native/setup_navigation_setup_page_select.c generated/native/setup_navigation_menu_step_cursor.c)
target_link_libraries(turismo_setup_navigation PUBLIC turismo_car_setup_values)
target_sources(turismo_setup_navigation PRIVATE parts_navigation.cpp generated/native/parts_navigation_tune_icon_menu_input.c generated/native/parts_navigation_setup_page_select.c generated/native/parts_navigation_menu_step_cursor.c)
target_include_directories(turismo_setup_navigation PRIVATE ../include)

add_library(turismo_setup_drawing STATIC setup_drawing.cpp setup_screen.cpp setup_menu_screen.cpp owned_part_screen.cpp parts_menu_screen.cpp generated/native/setup_draw_icons.c generated/native/setup_draw_help.c generated/native/setup_draw_category_icons.c
    generated/native/setup_draw_setting_slider_list_draw.c generated/native/setup_draw_setting_slider_row_draw.c
    generated/native/setup_draw_tune_value_draw.c generated/native/setup_draw_tune_number_sprite_draw.c
    generated/native/setup_draw_draw_arrow_up.c generated/native/setup_draw_draw_arrow_down.c)
foreach(unit setup_page_draw setup_row_pair_draw setup_row_single_draw setup_row_gears_draw setup_row_set_color fixed_number_text_width draw_fixed_number_text)
    target_sources(turismo_setup_drawing PRIVATE generated/native/setup_draw_${unit}.c)
endforeach()
target_link_libraries(turismo_setup_drawing PUBLIC turismo_setup_navigation turismo_result_drawing turismo_chart_drawing)

target_compile_definitions(turismo_setup_drawing PRIVATE VERSION_US)
target_include_directories(turismo_setup_drawing PRIVATE ../src/GTMAIN)

target_compile_definitions(turismo_pit_menu PRIVATE VERSION_US)
target_compile_options(turismo_pit_menu PRIVATE $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/EHs> $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/EHc->)
target_include_directories(turismo_pit_menu PRIVATE ../include ../src/GTMAIN)
target_link_libraries(turismo_pit_menu PUBLIC turismo_formats)

add_library(turismo_pit_drawing STATIC pit_drawing.cpp pit_screen.cpp pit_entries.cpp
    generated/native/pit_tune_details_draw.c generated/native/pit_tune_details_input.c generated/native/pit_tune_details_row_draw.c)
target_compile_definitions(turismo_pit_drawing PRIVATE VERSION_US)
target_include_directories(turismo_pit_drawing PRIVATE ../include ../src/GTMAIN)
target_compile_options(turismo_pit_drawing PRIVATE $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/EHs> $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/EHc->)
target_link_libraries(turismo_pit_drawing PUBLIC turismo_pit_menu turismo_result_drawing)

target_compile_definitions(turismo_champion_screen PRIVATE VERSION_US)
target_compile_options(turismo_champion_screen PRIVATE $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/EHs> $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/EHc->)
target_include_directories(turismo_champion_screen PRIVATE ../include ../src/GTMAIN)
target_link_libraries(turismo_champion_screen PUBLIC turismo_champion_model turismo_prize_menu)

target_compile_definitions(turismo_prize_menu PRIVATE VERSION_US)
target_include_directories(turismo_prize_menu PRIVATE ../include ../src/GTMAIN)
target_link_libraries(turismo_prize_menu PUBLIC turismo_result_drawing)

target_link_libraries(turismo_quick_drawing PUBLIC turismo_quick_menu turismo_result_drawing)
target_sources(turismo_quick_drawing PRIVATE free_run_menu.cpp generated/native/gtmain_free_tab_bar_input.c generated/native/gtmain_free_record_time.c)

target_compile_definitions(turismo_quick_drawing PRIVATE VERSION_US)
target_compile_options(turismo_quick_drawing PRIVATE $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/EHs> $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/EHc->)
target_compile_definitions(turismo_result_drawing PRIVATE VERSION_US)
target_compile_options(turismo_result_drawing PRIVATE $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/EHs> $<$<AND:$<COMPILE_LANGUAGE:CXX>,$<CXX_COMPILER_ID:MSVC>>:/EHc->)

add_library(turismo_physics STATIC wheel_contact.cpp race_vibration.cpp ../src/GTMAIN/update_wheel_offsets.c
    course_camera_path.cpp replay_camera.cpp ../src/GTMAIN/camera_path_sample.c ../src/GTMAIN/camera_path_linear.c ../src/GTMAIN/camera_path_spline.c
    replay_controls.cpp replay_file.cpp replay_browser.cpp ../src/GTMAIN/car_controls_decode.c
    powertrain_setup.cpp generated/native/gtmain_engine_torque_curve.c generated/native/gtmain_engine_init_turbo_curve.c
    generated/native/gtmain_curve_eval_i32.c ../src/GTMAIN/car_build_transmission.c
    car_parameter_setup.cpp generated/native/gtmain_car_physics_init.c generated/native/gtmain_car_find_peak_slip_angle.c
    generated/native/gtmain_fixed_sqrt.c generated/native/gtmain_aero_constants.c
    ../src/GTMAIN/car_build_tire_curves.c ../src/GTMAIN/car_set_physics_mode.c
    ../src/GTMAIN/car_speed_limit.c ../src/GTMAIN/drag.c ../src/GTMAIN/downforce.c
    race_car_setup.cpp generated/native/gtmain_car_place.c generated/native/gtmain_course_surface_probe.c
    generated/native/gtmain_drive_aids.c
    generated/native/gtmain_car_update_corners.c generated/native/gtmain_car_reset.c
    ../src/GTMAIN/car_copy_corners.c ../src/GTMAIN/car_reset_heading.c ../src/GTMAIN/car_wheels.c
    ../src/GTMAIN/car_tires.c ../src/GTMAIN/car_set_control_mode.c ../src/GTMAIN/car_set_transmission_mode.c
    ../src/GTMAIN/car_update_time_step.c
    player_physics.cpp wall_collision.cpp generated/native/gtmain_car_collisions.c generated/native/gtmain_car_scale_step_delta.c ../src/GTMAIN/car_wall_hit_response.c
    dynamics.cpp generated/native/gtmain_step_car_dynamics.c generated/native/gtmain_car_apply_collision_force.c
    driving_controls.cpp generated/native/gtmain_car_apply_player_input.c generated/native/gtmain_car_update_player_controls.c
    generated/native/gtmain_player_control_defaults.c ../src/GTMAIN/car_apply_abs.c ../src/GTMAIN/car_apply_tcs.c ../src/GTMAIN/pedal_levels.c
    generated/native/gtmain_car_update_tire_wear.c generated/native/gtmain_car_cache_step_deltas.c
    ../src/GTMAIN/car_wheel_loads.c ../src/GTMAIN/update_car_slip_angles.c ../src/GTMAIN/car_calc_slip_angles.c
    ../src/GTMAIN/calc_slip_angle.c ../src/GTMAIN/car_update_wheel_grip.c
    generated/native/gtmain_update_wheel_contacts.c generated/native/gtmain_contact_constants.c
    generated/native/gtmain_solve_wheel_suspension.c suspension.cpp
    generated/native/gtmain_update_car_suspensions.c generated/native/gtmain_build_euler_basis.c
    ../src/GTMAIN/chassis_height.c ../src/GTMAIN/pit_jack_lift_height.c
    body_pose.cpp generated/native/gtmain_car_update_body_pose.c generated/native/gtmain_car_update_telemetry.c
    generated/native/gtmain_update_car_body_poses.c generated/native/gtmain_yaw_gains.c
    race_car_pose.cpp generated/native/gtmain_car_pose_convert.c generated/native/gtmain_asin_table.c
    ../src/GTMAIN/asin_fixed.c ../src/GTMAIN/rotation_from_matrix.c
    drivetrain.cpp generated/native/gtmain_car_engine_torque.c generated/native/gtmain_car_update_gearbox.c
    generated/native/gtmain_car_select_gear.c ../src/GTMAIN/engine_calc_turbo_boost.c ../src/GTMAIN/engine_calc_boost_clamped.c
    generated/native/gtmain_car_drivetrain.c generated/native/gtmain_curve_table_lookup.c
    generated/native/gtmain_car_wheel_spin.c generated/native/gtmain_car_integrate_longitudinal.c
    generated/native/gtmain_car_integrate_world_velocity.c generated/native/gtmain_car_integrate_yaw_and_lateral.c
    generated/native/gtmain_car_calc_lateral_forces.c generated/native/gtmain_surface_grip.c
    ../src/GTMAIN/car_cornering_forces.c ../src/GTMAIN/tire_curve_eval_signed.c ../src/GTMAIN/tire_curve_eval_angle.c)
target_include_directories(turismo_physics PUBLIC physics_compat PRIVATE ../src/GTMAIN ../include)
target_sources(turismo_physics PRIVATE license_control.cpp
    generated/native/license_race_ctrl.c generated/native/license_race_ctrl_check.c
    generated/native/license_race_ctrl_finish.c generated/native/license_race_ctrl_abort.c
    generated/native/license_car_count_offtrack_wheels.c generated/native/license_car_corner_course_span.c
    generated/native/license_oval_track_distance.c)
target_link_libraries(turismo_physics PUBLIC turismo_license_catalog)
target_sources(turismo_physics PRIVATE generated/native/gtmain_car_update_pit_state.c ../src/GTMAIN/car_set_notice.c)

target_link_libraries(turismo_physics PUBLIC turismo_result_drawing)
target_compile_definitions(turismo_physics PRIVATE VERSION_US)
target_compile_options(turismo_physics PRIVATE $<$<AND:$<COMPILE_LANGUAGE:C>,$<C_COMPILER_ID:MSVC>>:/std:c11>)
target_link_libraries(turismo_physics PUBLIC turismo_arcade turismo_math turismo_opponents turismo_engine_audio turismo_driver_camera turismo_replay_input)
target_sources(turismo_physics PRIVATE rear_mirror.cpp)
target_sources(turismo_physics PRIVATE frame_interpolation.cpp)

target_link_libraries(turismo_physics PUBLIC turismo_championship_table)
target_sources(turismo_physics PRIVATE race.cpp race_hud.cpp race_meter.cpp race_timing.cpp license_session.cpp ../src/GTMAIN/car_lap_timing.c)
target_sources(turismo_physics PRIVATE ../src/GTMAIN/tire_temperature_color.c)

target_link_libraries(turismo_physics PUBLIC turismo_license_description)
target_sources(turismo_physics PRIVATE race_standings.cpp ../src/GTMAIN/race_standings.c)
target_sources(turismo_physics PRIVATE race_pause.cpp generated/native/gtmain_pause_menu_update.c)

target_sources(turismo_physics PRIVATE race_rules.cpp ../src/GTMAIN/gtmain_car_table.c
    generated/native/gtmain_ai_update_catchup.c generated/native/gtmain_ai_catchup_boost.c
    generated/native/gtmain_ai_catchup_slowdown.c generated/native/gtmain_car_progress.c
    generated/native/gtmain_battle_apply_catchup.c generated/native/gtmain_catchup_boost_level.c
    generated/native/gtmain_tire_temperature_level.c)

target_sources(turismo_physics PRIVATE race_finish.cpp ../src/GTMAIN/car_mark_finished.c
    generated/native/gtmain_battle_finish_west.c generated/native/gtmain_battle_finish_update.c
    generated/native/gtmain_race_standings_sort.c generated/native/gtmain_arcade_finish_west.c
    generated/native/gtmain_time_attack_finish_west.c generated/native/gtmain_arcade_finish_update.c
    generated/native/gtmain_time_attack_finish_update.c generated/native/gtmain_speed_test_goal_start.c generated/native/gtmain_special_event_finish_update.c generated/native/gtmain_max_speed_finish_start.c)
target_sources(turismo_physics PRIVATE generated/native/gtmain_car_collision_detect.c
    generated/native/gtmain_car_collision_project_corners.c generated/native/gtmain_car_collision_resolve.c
    generated/native/gtmain_car_collision_separate.c ../src/GTMAIN/car_collision_reset.c ../src/GTMAIN/car_proximity.c)

target_sources(turismo_physics PRIVATE driving_lines.cpp
    generated/native/gtmain_course_lines_init.c generated/native/gtmain_course_line_follow.c
    generated/native/gtmain_course_line_pick.c generated/native/gtmain_course_line_toward_1.c
    generated/native/gtmain_course_line_toward_2.c generated/native/gtmain_course_line_rejoin.c
    generated/native/gtmain_course_line_pit_in.c generated/native/gtmain_course_line_pit_stop.c
    generated/native/gtmain_course_line_pit_entry.c generated/native/gtmain_car_set_line.c)
target_sources(turismo_physics PRIVATE ai_controls.cpp generated/native/gtmain_ai_drive_race.c
    generated/native/gtmain_ai_sample_lookahead.c generated/native/gtmain_car_update_ai.c
    generated/native/gtmain_car_start.c generated/native/gtmain_car_set_drive_mode.c
    ../src/GTMAIN/ai_lerp_by_speed.c ../src/GTMAIN/ai_clamp_control.c ../src/GTMAIN/car_collision_clear_car.c)

add_executable(turismo native_main.cpp user_paths.cpp windows_console.cpp)
if(WIN32)
    # GUI subsystem: launching the game opens no console window. main() stays
    # the entry point; output goes to the launching terminal or turismo.log.
    set_target_properties(turismo PROPERTIES WIN32_EXECUTABLE ON)
    if(MSVC)
        target_link_options(turismo PRIVATE /ENTRY:mainCRTStartup)
    endif()
    # Embeds generated/icon/turismo.ico as icon resource 1 (Explorer, taskbar).
    target_sources(turismo PRIVATE turismo.rc)
    set_source_files_properties(turismo.rc PROPERTIES OBJECT_DEPENDS "${TURISMO_ICON_DIR}/turismo.ico")
    target_include_directories(turismo PRIVATE "${TURISMO_ICON_DIR}")
    add_dependencies(turismo turismo_icon)
endif()
target_link_libraries(turismo PRIVATE turismo_speed_records)
target_link_libraries(turismo PRIVATE turismo_license_ui)
add_library(turismo_simulation_time_trial STATIC simulation_time_trial.cpp)
target_link_libraries(turismo_simulation_time_trial PUBLIC turismo_physics turismo_quick_drawing)

target_link_libraries(turismo PRIVATE turismo_simulation_time_trial)

target_link_libraries(turismo PRIVATE turismo_boot turismo_title turismo_arcade turismo_physics turismo_result_drawing turismo_quick_drawing)
add_library(turismo_title_demo STATIC title_demo.cpp)
target_link_libraries(turismo_title_demo PUBLIC turismo_original_race_replay)
target_link_libraries(turismo PRIVATE turismo_title_demo)

target_link_libraries(turismo PRIVATE turismo_simulation_screen)
add_custom_command(TARGET turismo POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_FILE:SDL3::SDL3>" "$<TARGET_FILE_DIR:turismo>")

add_library(turismo_pit_session STATIC pit_session.cpp)
add_library(turismo_championship_progress STATIC championship_progress.cpp)
add_library(turismo_championship_finish STATIC championship_finish.cpp generated/native/champ_finish_championship_finish_update.c generated/native/champ_finish_choice_box_input.c)
target_compile_definitions(turismo_championship_finish PRIVATE VERSION_US)
target_include_directories(turismo_championship_finish PUBLIC .)

set(TURISMO_CHAMP_RESULT_SOURCES generated/native/champ_result_championship_result_draw.c generated/native/champ_result_result_banner.c
    generated/native/champ_result_two_choice_boxes.c generated/native/champ_result_choice_box.c generated/native/champ_result_choice_box_blink.c generated/native/champ_result_caption.c
    generated/native/champ_result_race_standings_draw.c generated/native/champ_result_format_race_time.c generated/native/champ_result_arcade_draw.c)
set_source_files_properties(${TURISMO_CHAMP_RESULT_SOURCES} PROPERTIES COMPILE_DEFINITIONS VERSION_US)
add_library(turismo_championship_table STATIC championship_table.cpp generated/native/championship_table_draw.c ${TURISMO_CHAMP_RESULT_SOURCES})
target_include_directories(turismo_championship_table PRIVATE ../src/GTMAIN physics_compat)
target_link_libraries(turismo_championship_table PUBLIC turismo_opponents turismo_arcade turismo_championship_finish)

target_link_libraries(turismo_championship_progress PUBLIC turismo_physics)

target_link_libraries(turismo_pit_session PUBLIC turismo_pit_drawing turismo_physics turismo_setup_drawing turismo_simulation_car_stats)
add_library(turismo_championship_session STATIC championship_session.cpp)
add_library(turismo_speed_test_session STATIC speed_test_session.cpp)
target_link_libraries(turismo_speed_test_session PUBLIC turismo_physics turismo_result_drawing turismo_quick_drawing)
target_link_libraries(turismo PRIVATE turismo_speed_test_session)

target_link_libraries(turismo_championship_session PUBLIC turismo_championship_progress turismo_pit_session turismo_quick_drawing turismo_champion_screen turismo_simulation_car_stats turismo_championship_table)
target_link_libraries(turismo PRIVATE turismo_championship_session)

target_sources(turismo_physics PRIVATE battle_race.cpp battle_runner.cpp battle_replay_file.cpp)

if(MSVC)
    foreach(target turismo_formats turismo_platform)
        target_compile_options(${target} PRIVATE /W4 /EHsc)
    endforeach()
endif()

# turismo-setup.exe: copies the game files from the user's own disc image
# (.cue/.bin/.iso) into data\ beside it. Plain Win32, static CRT, no SDL.
#
# Windows release layout (tools/package_windows.py runs cmake --install and
# zips the result into dist\turismo-windows-x86-YYYYMMDD.zip):
#   turismo.exe, SDL3.dll, turismo-setup.exe, README.txt, SDL3-LICENSE.txt
#   data\README.txt      the user's own disc files go here (not shipped)
if(WIN32)
    add_executable(turismo-setup WIN32 tools/disc_extract/disc_extract.cpp
        tools/disc_extract/turismo-setup.rc tools/disc_extract/turismo-setup.manifest)
    target_compile_definitions(turismo-setup PRIVATE UNICODE _UNICODE)
    target_include_directories(turismo-setup PRIVATE "${TURISMO_ICON_DIR}")
    set_source_files_properties(tools/disc_extract/turismo-setup.rc PROPERTIES OBJECT_DEPENDS "${TURISMO_ICON_DIR}/turismo.ico")
    add_dependencies(turismo-setup turismo_icon)
    target_link_libraries(turismo-setup PRIVATE comctl32 comdlg32 shell32 user32 gdi32)
    if(MSVC)
        target_compile_options(turismo-setup PRIVATE /W4 /utf-8)
    endif()
    install(TARGETS turismo turismo-setup RUNTIME DESTINATION .)
    install(FILES "$<TARGET_FILE:SDL3::SDL3>" windows/README.txt DESTINATION .)
    install(FILES "${SDL3_ROOT}/LICENSE.txt" DESTINATION . RENAME SDL3-LICENSE.txt)
    install(FILES windows/data-README.txt DESTINATION data RENAME README.txt)
endif()
