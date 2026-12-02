#include "spare_entities.h"
#include "effect_tables.h"
#include "explosion.h"
#include "bullet_pool.h"
#include "wreck.h"
#include "spark.h"
#include "sprite_palette_data.h"
#include "player_bomb.h"
#include "player_tables.h"
#include "common.h"
#include "item_pool.h"
#include "score_cell.h"
#include "pickups.h"
#include "simulation.h"
#include "fade.h"
#include "enemy.h"
#include "player.h"
#include "entity.h"
#include "stage_doors.h"
#include "stage_tally.h"
#include "stage4_boss.h"
#include "sdk/ps2sdk.h"
#include "continue_screen.h"
#include "debug_views.h"
#include "player_slot.h"



extern u16 settings_notice_fade_palettes[];
extern u16 stage2_boss_flash_palettes[];
extern u16 stage2_boss_fade_palettes[];
extern u16 stage2_boss_enter_flash[];
extern u16 stage3_boss_enter_flash[];
extern u16 stage3_boss_final_flash[];
extern u16 stage3_boss_final_fade[];
extern u16 stage1_boss_enter_flash[];
extern u16 stage4_boss_flash_palettes[];
extern u16 stage4_boss_fade_palettes[];
extern u16 stage4_boss_enter_flash[];

void clear_bonus_p1_step(void);
void clear_bonus_p2_step(void);
void clear_bonus_unused(void);
void wrecks_update_loop(void);
void wreck_spawn_setup(void);
void wreck_init(void);
void wreck_spawn_a_init(void);
void wreck_spawn_b_init(void);

extern u16 stage2_boss_flash_palettes_at_11[];
extern u16 g_stage3_map_palettes[];
extern u16 settings_notice_fade_palettes_at_18[32];
extern u8 stage2_boss_enter_flash_at_4[];
extern u8 stage2_boss_enter_flash_at_11[];
extern u8 stage2_boss_enter_flash_at_18[];
extern u8 stage2_boss_enter_flash_at_25[];
extern u8 stage2_boss_enter_flash_at_32[];
extern u8 stage2_boss_enter_flash_at_39[];
extern u8 stage3_boss_enter_flash_at_4[];
extern u8 stage3_boss_enter_flash_at_11[];
extern u8 stage3_boss_enter_flash_at_18[];
extern u16 stage_clear_screen_update_table[];
extern u16 stage_clear_screen_update_table_2[];
extern u16 stage_clear_screen_update_table_3[];
extern u16 stage_clear_screen_update_table_4[];
extern u16 stage_clear_screen_update_table_5[];
extern u8 settings_notice_fade_palettes_at_11[];
extern u8 settings_notice_fade_palettes_at_4[];
extern u16 logo_fade_colors[];
extern u16 startup_fade_colors[];
extern u16 g_p2_laser_stop_y;
extern u16 g_p1_laser_stop_y;
extern u16 g_p2_lives;
extern u16 g_p1_lives;
extern u32 g_deferred_text[];
extern u8 g_pickups[3080];
extern void p1_continue_discount_reset(void);
extern void p2_continue_discount_reset(void);
extern void input_get_p1_held(void);
extern void input_get_p2_held(void);
extern void input_get_p1_pressed(void);
extern void input_get_p2_pressed(void);


void startup_pointers_store_a(void) {
    STORE_POINTER(g_startup_palette_fade.runs[0].palette, startup_fade_colors);
    STORE_POINTER(g_startup_palette_fade.runs[1].palette, palette_white);
    STORE_POINTER(pickup_award_setup.awards[0].sprite_frames, pickup_award_sprite_frames[0]);
    STORE_POINTER(pickup_award_setup.awards[1].sprite_frames, pickup_award_sprite_frames[1]);
    STORE_POINTER(pickup_award_setup.awards[2].sprite_frames, pickup_award_sprite_frames[2]);
    STORE_ARCADE_ADDRESS(g_logo_palette_fade.runs[0].palette, logo_fade_colors);
    STORE_ARCADE_ADDRESS(g_logo_palette_fade.runs[1].palette, palette_white);
    STORE_ARCADE_ADDRESS(g_tally_color_fade.runs[0].palette, name_entry_and_tally_colors);
    STORE_ARCADE_ADDRESS(g_tally_color_fade.runs[1].palette, stage_clear_screen_update_table);
    STORE_ARCADE_ADDRESS(g_tally_color_fade.runs[2].palette, stage_clear_screen_update_table_2);
    STORE_ARCADE_ADDRESS(g_tally_color_fade.runs[3].palette, stage_clear_screen_update_table_3);
    STORE_ARCADE_ADDRESS(g_tally_color_fade.runs[4].palette, stage_clear_screen_update_table_4);
    STORE_ARCADE_ADDRESS(g_tally_color_fade.runs[5].palette, stage_clear_screen_update_table_5);
    STORE_ARCADE_ADDRESS(g_tally_color_fade.runs[6].palette, stage_sprite_colors_1c);
    STORE_ARCADE_ADDRESS(g_tally_white_fade.runs[0].palette, palette_white);
    STORE_ARCADE_ADDRESS(g_tally_white_fade.runs[1].palette, palette_white);
    STORE_ARCADE_ADDRESS(g_tally_white_fade.runs[2].palette, palette_white);
    STORE_ARCADE_ADDRESS(g_tally_white_fade.runs[3].palette, palette_white);
    STORE_ARCADE_ADDRESS(g_tally_white_fade.runs[4].palette, palette_white);
    STORE_ARCADE_ADDRESS(g_tally_white_fade.runs[5].palette, palette_white);
    STORE_ARCADE_ADDRESS(g_tally_white_fade.runs[6].palette, palette_white);
    STORE_ARCADE_ADDRESS(g_tally_white_fade.runs[7].palette, palette_white);
    STORE_ARCADE_ADDRESS(g_tally_black_fade.runs[0].palette, palette_black);
    STORE_ARCADE_ADDRESS(g_tally_black_fade.runs[1].palette, palette_black);
    STORE_ARCADE_ADDRESS(g_tally_black_fade.runs[2].palette, palette_black);
    STORE_ARCADE_ADDRESS(g_tally_black_fade.runs[3].palette, palette_black);
    STORE_ARCADE_ADDRESS(g_tally_black_fade.runs[4].palette, palette_black);
    STORE_ARCADE_ADDRESS(g_tally_black_fade.runs[5].palette, palette_black);
    STORE_ARCADE_ADDRESS(g_tally_black_fade.runs[6].palette, palette_black);
    STORE_ARCADE_ADDRESS(g_tally_black_fade.runs[7].palette, palette_black);
    STORE_ARCADE_ADDRESS(g_tally_black_fade.runs[8].palette, palette_black);
    STORE_ARCADE_ADDRESS(g_tally_black_fade.runs[9].palette, palette_black);
    STORE_ARCADE_ADDRESS(g_tally_black_fade.runs[10].palette, palette_black);
    STORE_ARCADE_ADDRESS(g_tally_black_fade.runs[11].palette, palette_black);
    STORE_ARCADE_ADDRESS(g_tally_black_fade.runs[12].palette, palette_black);
    STORE_ARCADE_ADDRESS(g_tally_black_fade.runs[13].palette, palette_black);
    STORE_ARCADE_ADDRESS(g_tally_black_fade.runs[14].palette, palette_black);
    STORE_ARCADE_ADDRESS(g_tally_black_fade.runs[15].palette, palette_black);
    STORE_ARCADE_ADDRESS(g_tally_black_fade.runs[16].palette, palette_black);
    STORE_ARCADE_ADDRESS(g_tally_black_fade.runs[17].palette, palette_black);
    STORE_ARCADE_ADDRESS(g_tally_black_fade.runs[18].palette, palette_black);
    STORE_ARCADE_ADDRESS(continue_player1.reset_discount, p1_continue_discount_reset);
    STORE_ARCADE_ADDRESS(continue_player1.held, input_get_p1_held);
    STORE_ARCADE_ADDRESS(continue_player1.pressed, input_get_p1_pressed);
    STORE_ARCADE_ADDRESS(continue_player1.countdown_digit, &g_continue_panels[0].countdown_digit);
    STORE_ARCADE_ADDRESS(continue_player2.reset_discount, p2_continue_discount_reset);
    STORE_ARCADE_ADDRESS(continue_player2.held, input_get_p2_held);
    STORE_ARCADE_ADDRESS(continue_player2.pressed, input_get_p2_pressed);
    STORE_ARCADE_ADDRESS(continue_player2.countdown_digit, &g_continue_panels[1].countdown_digit);
    STORE_ARCADE_ADDRESS(player_starts[0].lives, &(*(u32 *)&g_p1_lives));
    STORE_ARCADE_ADDRESS(player_starts[1].lives, &(*(u32 *)&g_p2_lives));
    STORE_POINTER(debug_list_views[0].entries, g_bomb_entities.bytes);
    STORE_POINTER(debug_list_views[1].entries, ((u16 *)g_player1.bytes));
    STORE_POINTER(debug_list_views[2].entries, ((u16 *)g_player2.bytes));
    STORE_POINTER(debug_list_views[3].entries, ((u16 *)g_p1_options.active.bytes));
    STORE_POINTER(debug_list_views[4].entries, ((u16 *)g_p2_options.active.bytes));
    STORE_POINTER(debug_list_views[5].entries, ((u16 *)g_player_shots.slots[0]));
    STORE_POINTER(debug_list_views[6].entries, ((u16 *)g_player_shots.slots[1]));
    STORE_POINTER(debug_list_views[7].entries, ((u16 *)g_p1_laser_entities.bytes));
    STORE_POINTER(debug_list_views[8].entries, ((u16 *)g_p2_laser_entities.bytes));
    STORE_POINTER(debug_list_views[9].entries, ((u16 *)g_p1_laser_beam.bytes));
    STORE_POINTER(debug_list_views[10].entries, ((u16 *)g_p2_laser_beam.bytes));
    STORE_POINTER(debug_list_views[11].entries, (u16 *)&g_p1_laser_impact);
    STORE_POINTER(debug_list_views[12].entries, (u16 *)&g_p2_laser_impact);
    STORE_POINTER(debug_list_views[13].entries, g_p1_weapon_levels);
    STORE_POINTER(debug_list_views[14].entries, g_p2_weapon_levels);
    STORE_POINTER(debug_list_views[15].entries, ((u16 *)g_enemy_entity_pools.active.all));
    STORE_POINTER(debug_list_views[16].entries, ((u16 *)g_enemy_entity_pools.active.banks.secondary));
    STORE_POINTER(debug_list_views[17].entries, g_item_slots);
    STORE_POINTER(debug_list_views[18].entries, &(*(u32 *)&g_p1_laser_stop_y));
    STORE_POINTER(debug_list_views[19].entries, &(*(u32 *)&g_p2_laser_stop_y));
    STORE_POINTER(debug_list_views[20].entries, ((u16 *)ACTIVE_PICKUPS));
    STORE_POINTER(debug_list_views[21].entries, ((u16 *)g_sparks.player_slots[0]));
    STORE_POINTER(debug_list_views[22].entries, ((u16 *)g_sparks.player_slots[1]));
    STORE_POINTER(debug_list_views[23].entries, ((u16 *)g_deferred_text));
    STORE_POINTER(debug_list_views[24].entries, g_score_display.rows.players[0].digits);
    STORE_POINTER(debug_list_views[25].entries, g_score_display.rows.players[1].digits);
    STORE_POINTER(debug_list_views[26].entries, &g_extra_score_cells.pair.players[0]);
    STORE_POINTER(debug_list_views[27].entries, &g_extra_score_cells.pair.players[1]);
    STORE_POINTER(debug_list_views[28].entries, g_enemy_bullets.saved.slots);
    STORE_POINTER(debug_list_views[29].entries, g_stage_door_panels);
    STORE_POINTER(debug_list_views[30].entries, g_debris_pool.slots);
    STORE_POINTER(debug_list_views[31].entries, &g_enemy_bullets.saved.control.cancel_frames);
    STORE_POINTER(debug_list_views[32].entries, g_explosion_pool.slots);
    STORE_POINTER(debug_list_views[33].entries, g_wreck_pool.slots);
    STORE_ARCADE_ADDRESS(scripted_demos[0].runs, stage_one_demo_runs);
    STORE_ARCADE_ADDRESS(scripted_demos[1].runs, stage_two_demo_runs);
    STORE_ARCADE_ADDRESS(scripted_demos[2].runs, stage_three_demo_runs);
    STORE_ARCADE_ADDRESS(game_over_text_fade.runs[0].palette, game_over_text_colors);
    STORE_ARCADE_ADDRESS(settings_notice_fade_palettes + 4, ((u16 *)settings_notice_fade_palettes_at_4));
    STORE_ARCADE_ADDRESS(settings_notice_fade_palettes + 11, ((u16 *)settings_notice_fade_palettes_at_11));
    STORE_ARCADE_ADDRESS(settings_notice_fade_palettes + 18, ((u16 *)settings_notice_fade_palettes_at_18));
    STORE_ARCADE_ADDRESS(settings_notice_fade_palettes + 25, settings_notice_backdrop.colors);
    STORE_ARCADE_ADDRESS(ranking_entry_fade.runs[0].palette, ranking_sprite_colors_00);
    STORE_ARCADE_ADDRESS(ranking_entry_fade.runs[1].palette, ranking_sprite_colors_01);
    STORE_ARCADE_ADDRESS(ranking_entry_fade.runs[2].palette, ranking_sprite_colors_04);
    STORE_ARCADE_ADDRESS(ranking_entry_fade.runs[3].palette, ranking_sprite_colors_05);
    STORE_ARCADE_ADDRESS(ranking_entry_fade.runs[4].palette, ranking_sprite_colors_06);
    STORE_ARCADE_ADDRESS(ranking_entry_fade.runs[5].palette, name_entry_and_tally_colors);
    STORE_ARCADE_ADDRESS(ranking_entry_fade.runs[6].palette, stage_clear_screen_update_table_5);
    STORE_ARCADE_ADDRESS(stage2_boss_flash_palettes + 4, boss_flash_restore_colors);
    STORE_ARCADE_ADDRESS(stage2_boss_flash_palettes + 11, stage2_boss_flash_palettes_at_11);
    STORE_ARCADE_ADDRESS(stage2_boss_fade_palettes + 3, boss_destruction_glow_colors);
    STORE_ARCADE_ADDRESS(stage2_boss_fade_palettes + 9, boss_destruction_glow_colors);
    STORE_ARCADE_ADDRESS(stage2_boss_fade_palettes + 15, boss_destruction_glow_colors);
    STORE_ARCADE_ADDRESS(stage2_boss_fade_palettes + 21, boss_destruction_glow_colors);
    STORE_ARCADE_ADDRESS(stage2_boss_fade_palettes + 27, boss_destruction_glow_colors);
    STORE_ARCADE_ADDRESS(stage2_boss_fade_palettes + 33, boss_destruction_glow_colors);
    STORE_ARCADE_ADDRESS(stage2_boss_enter_flash + 4, ((u16 *)stage2_boss_enter_flash_at_4));
    STORE_ARCADE_ADDRESS(stage2_boss_enter_flash + 11, ((u16 *)stage2_boss_enter_flash_at_11));
    STORE_ARCADE_ADDRESS(stage2_boss_enter_flash + 18, ((u16 *)stage2_boss_enter_flash_at_18));
    STORE_ARCADE_ADDRESS(stage2_boss_enter_flash + 25, ((u16 *)stage2_boss_enter_flash_at_25));
    STORE_ARCADE_ADDRESS(stage2_boss_enter_flash + 32, ((u16 *)stage2_boss_enter_flash_at_32));
    STORE_ARCADE_ADDRESS(stage2_boss_enter_flash + 39, ((u16 *)stage2_boss_enter_flash_at_39));
    STORE_ARCADE_ADDRESS(stage3_boss_enter_flash + 4, ((u16 *)stage3_boss_enter_flash_at_4));
    STORE_ARCADE_ADDRESS(stage3_boss_enter_flash + 11, ((u16 *)stage3_boss_enter_flash_at_11));
    STORE_ARCADE_ADDRESS(stage3_boss_enter_flash + 18, ((u16 *)stage3_boss_enter_flash_at_18));
    STORE_ARCADE_ADDRESS(stage3_boss_final_flash + 4, boss_flash_restore_colors);
    STORE_ARCADE_ADDRESS(stage3_boss_final_flash + 11, g_stage3_map_palettes);
    STORE_ARCADE_ADDRESS(stage3_boss_final_flash + 18, g_stage3_map_palettes);
    STORE_ARCADE_ADDRESS(stage3_boss_final_flash + 25, g_stage3_map_palettes);
    STORE_ARCADE_ADDRESS(stage3_boss_final_flash + 32, g_stage3_map_palettes);
    STORE_ARCADE_ADDRESS(stage3_boss_final_flash + 39, g_stage3_map_palettes);
    STORE_ARCADE_ADDRESS(stage3_boss_final_flash + 46, g_stage3_map_palettes);
    STORE_ARCADE_ADDRESS(stage3_boss_final_flash + 53, g_stage3_map_palettes);
    STORE_ARCADE_ADDRESS(stage3_boss_final_flash + 60, g_stage3_map_palettes);
    STORE_ARCADE_ADDRESS(stage3_boss_final_flash + 67, g_stage3_map_palettes);
    STORE_ARCADE_ADDRESS(stage3_boss_final_flash + 74, g_stage3_map_palettes);
    STORE_ARCADE_ADDRESS(stage3_boss_final_flash + 81, g_stage3_map_palettes);
    STORE_ARCADE_ADDRESS(stage3_boss_final_flash + 88, g_stage3_map_palettes);
    STORE_ARCADE_ADDRESS(stage3_boss_final_flash + 95, g_stage3_map_palettes);
    STORE_ARCADE_ADDRESS(stage3_boss_final_flash + 102, g_stage3_map_palettes);
    STORE_ARCADE_ADDRESS(stage3_boss_final_flash + 109, g_stage3_map_palettes);
    STORE_ARCADE_ADDRESS(stage3_boss_final_fade + 3, boss_destruction_glow_colors);
    STORE_ARCADE_ADDRESS(stage3_boss_final_fade + 9, boss_destruction_glow_colors);
    STORE_ARCADE_ADDRESS(stage3_boss_final_fade + 15, boss_destruction_glow_colors);
}

extern u16 stage1_boss_background_flash_colors[];
extern u16 stage4_boss_flash_palettes_at_11[];
extern u16 stage1_boss_palette[32];
extern u8 stage4_boss_enter_flash_at_4[];
extern u8 stage4_boss_enter_flash_at_11[];
extern u8 stage4_boss_enter_flash_at_18[];


void startup_pointers_store_b(void) {
    STORE_ARCADE_ADDRESS(stage1_boss_blast_flash.runs[0].palette, ((u16 *)stage1_boss_palette));
    STORE_ARCADE_ADDRESS(stage1_boss_blast_flash.runs[1].palette, stage1_boss_entrance_colors);
    STORE_ARCADE_ADDRESS(stage1_boss_blast_flash.runs[2].palette, stage1_boss_entrance_colors);
    STORE_ARCADE_ADDRESS(stage1_boss_blast_flash.runs[3].palette, stage1_boss_entrance_colors);
    STORE_ARCADE_ADDRESS(stage1_boss_blast_flash.runs[4].palette, stage1_boss_background_flash_colors);
    STORE_ARCADE_ADDRESS(stage1_boss_final_flash.runs[0].palette, boss_flash_restore_colors);
    STORE_ARCADE_ADDRESS(stage1_boss_final_flash.runs[1].palette, stage1_boss_background_flash_colors);
    STORE_ARCADE_ADDRESS(stage1_boss_enter_flash + 4, ((u16 *)stage1_boss_palette));
    STORE_ARCADE_ADDRESS(stage1_boss_enter_flash + 11, stage1_boss_entrance_colors);
    STORE_ARCADE_ADDRESS(stage1_boss_enter_flash + 18, stage1_boss_entrance_colors);
    STORE_ARCADE_ADDRESS(stage1_boss_enter_flash + 25, stage1_boss_entrance_colors);
    STORE_ARCADE_ADDRESS(stage1_boss_enter_flash + 32, stage_sprite_colors_1f);
    STORE_ARCADE_ADDRESS(stage4_cutter_radius_choices[0], &stage4_nine_cutters_forward);
    STORE_ARCADE_ADDRESS(stage4_cutter_radius_choices[1], &stage4_nine_cutters_reverse);
    STORE_ARCADE_ADDRESS(stage4_cutter_radius_choices[2], &stage4_eight_cutters_forward);
    STORE_ARCADE_ADDRESS(stage4_cutter_radius_choices[3], &stage4_eight_cutters_reverse);
    STORE_ARCADE_ADDRESS(stage4_cutter_radius_choices[4], &stage4_nine_cutters_forward);
    STORE_ARCADE_ADDRESS(stage4_cutter_radius_choices[5], &stage4_nine_cutters_reverse);
    STORE_ARCADE_ADDRESS(stage4_cutter_radius_choices[6], &stage4_eight_cutters_forward);
    STORE_ARCADE_ADDRESS(stage4_cutter_radius_choices[7], &stage4_eight_cutters_reverse);
    STORE_ARCADE_ADDRESS(stage4_cutter_formation_choices[0], &stage4_ten_cutter_formation);
    STORE_ARCADE_ADDRESS(stage4_cutter_formation_choices[1], stage4_three_cutter_formation);
    STORE_ARCADE_ADDRESS(stage4_boss_flash_palettes + 4, boss_flash_restore_colors);
    STORE_ARCADE_ADDRESS(stage4_boss_flash_palettes + 11, stage4_boss_flash_palettes_at_11);
    STORE_ARCADE_ADDRESS(stage4_boss_fade_palettes + 3, boss_destruction_glow_colors);
    STORE_ARCADE_ADDRESS(stage4_boss_enter_flash + 4, ((u16 *)stage4_boss_enter_flash_at_4));
    STORE_ARCADE_ADDRESS(stage4_boss_enter_flash + 11, ((u16 *)stage4_boss_enter_flash_at_11));
    STORE_ARCADE_ADDRESS(stage4_boss_enter_flash + 18, ((u16 *)stage4_boss_enter_flash_at_18));
    STORE_ARCADE_ADDRESS(stage4_boss_enter_flash + 25, stage_sprite_colors_1f);
}

#ifdef DEATH_LABEL
extern u8 g_stage_clear_wait_timer;
#endif

void clear_bonus_state_clear(void) {
    s32 offset;
    u8 *chunk;

    offset = 0;
    do {
        chunk = (u8 *)&g_clear_bonus + offset;
        chunk[0] = 0;
        offset += 8;
        chunk[1] = 0;
        chunk[2] = 0;
        chunk[3] = 0;
        chunk[4] = 0;
        chunk[5] = 0;
        chunk[6] = 0;
        chunk[7] = 0;
    } while (offset < (s32)sizeof(g_clear_bonus));
    *(s8 *)(reg_a5 + 3) = 1;
    CLEAR_BONUS(reg_a6)->award_delay.sh = 0x60;
    CLEAR_BONUS(reg_a6)->fade_delay.sh = 0x10;
#ifdef DEATH_LABEL
    g_stage_clear_wait_timer = 0x78;
#endif
}

s32 next_stage_begin();
s32 replay_save_wanted_check();
s32 fade_out();
s32 fade_release();
s32 fade_is_running();
s32 replay_file_finalize();
s32 replay_start_result();
s32 replay_start_run_end();
extern u16 g_loop;
extern u16 g_stage;
extern u8 g_replay_mode;
#ifdef DEATH_LABEL
s32 stage_load_step();
extern u8 g_stage_clear_wait_timer;
extern u8 g_game_mode;
extern s16 g_loaded_stage;
extern u8 g_stage_clear_screen_shown;
extern u8 g_clear_bonus_exit_requested;
#endif

void clear_bonus_task() {
    u16 temp_a0;
    u16 temp_v1;

    reg_a6 = (u8 *)&g_clear_bonus;
    clear_bonus_unused();
    if (*(u8 *)(reg_a5 + 3) == 0) {
        clear_bonus_state_clear();
        return;
    }
#ifdef DEATH_LABEL
    if (g_stage_clear_wait_timer != 0) {
        g_stage_clear_wait_timer -= 1;
    }
    if ((g_stage_clear_wait_timer == 0) && (g_loaded_stage != g_stage) && (g_stage_clear_wait_timer == 0)) {
        stage_load_step();
    }
#endif
    temp_v1 = CLEAR_BONUS(reg_a6)->award_delay.h;
    if (temp_v1 != 0) {
        CLEAR_BONUS(reg_a6)->award_delay.h = (u16) (temp_v1 - 1);
        return;
    }
    clear_bonus_p1_step();
    clear_bonus_p2_step();
    if (CLEAR_BONUS(reg_a6)->players_counting == 0) {
        temp_a0 = CLEAR_BONUS(reg_a6)->fade_delay.h;
        if (temp_a0 != 0) {
#ifdef DEATH_LABEL
            if (temp_a0 == 1) {
                if (g_loaded_stage != g_stage) {
                    return;
                }
                if ((g_game_mode == 2) && (g_stage_clear_screen_shown == 0)) {
                    g_clear_bonus_exit_requested = 1;
                    *(s16 *)reg_a5 = 0;
                    return;
                }
            }
            {
#else
            if ((temp_a0 != 1) || (replay_save_wanted_check() == 0) || (replay_file_finalize() != 0)) {
#endif
                CLEAR_BONUS(reg_a6)->fade_delay.h -= 1;
                if (CLEAR_BONUS(reg_a6)->fade_delay.h == 0) {
                    reg_a0 = (u8 *)&g_tally_black_fade;
                    fade_out();
                    CLEAR_BONUS(reg_a6)->fade_handle[0] = (u16) reg_d0.h[1];
                    CLEAR_BONUS(reg_a6)->fade_handle[1] = (u16) reg_d0.h[0];
                }
            }
        } else {
            reg_d0.h[1] = CLEAR_BONUS(reg_a6)->fade_handle[0];
            reg_d0.h[0] = CLEAR_BONUS(reg_a6)->fade_handle[1];
            fade_is_running();
            if (cond_flag == 0) {
                reg_d0.h[1] = CLEAR_BONUS(reg_a6)->fade_handle[0];
                reg_d0.h[0] = CLEAR_BONUS(reg_a6)->fade_handle[1];
                fade_release();
                if (g_replay_mode == 2) {
                    if ((g_loop == 1) && (g_stage == 4)) {
                        replay_start_result();
                        return;
                    }
                    replay_start_run_end();
                    return;
                }
                next_stage_begin();
                *(s16 *)reg_a5 = 0;
            }
        }
    }
}

s32 p1_bomb_stock_draw();
s32 sfx_score_item_pickup_2();
s32 sfx_hyper_pickup();
s32 sfx_extend();
s32 score_add_p1();
s32 hud_p1_lives_put();
extern s32 g_p1_extend_score;
extern u16 g_p1_score_digits;
extern u16 g_p1_lives;

#ifdef DDPDOJ_BONUS_FEATURES
u16 g_loop2_starting_lives[2];
#endif

void clear_bonus_p1_step(void) {
    u8 *p;

    if (CLEAR_BONUS(reg_a6)->p1_flags & 1) {
        goto update_player_bonus;
    }
    CLEAR_BONUS(reg_a6)->p1_flags |= 1;
    if (g_player1.record.ship.flags.sh >= 0) {
        goto mark_player_done;
    }
    g_p1_extend_score = -1;
    if (g_p1_score_digits != 0) {
        goto mark_player_done;
    }
#ifdef DDPDOJ_BONUS_FEATURES
    if (g_black_label_active && g_loop == 0) {
        g_loop2_starting_lives[0] = g_p1_lives;
        goto mark_player_done;
    }
#endif
    CLEAR_BONUS(reg_a6)->players_counting += 1;
    if (g_loop == 0) {
        CLEAR_BONUS(reg_a6)->p1_phase = 1;
        return;
    }
    CLEAR_BONUS(reg_a6)->p1_phase = 2;
    return;
finish_counting:
    CLEAR_BONUS(reg_a6)->players_counting -= 1;
mark_player_done:
    CLEAR_BONUS(reg_a6)->p1_flags |= 0x80;
return_from_bonus:
    return;
update_player_bonus:
    if (CLEAR_BONUS(reg_a6)->p1_flags & 0x80) {
        goto return_from_bonus;
    }
    if (CLEAR_BONUS(reg_a6)->p1_phase == 1) {
        switch (g_p1_lives) {
        case 0:
            goto finish_counting;
        }
        reg_d0.w = 0x01000000;
        score_add_p1();
        g_p1_lives -= 1;
        hud_p1_lives_put();
        CLEAR_BONUS(reg_a6)->award_delay.sh = 0x30;
        CLEAR_BONUS(reg_a6)->award_sound_flags.b[1] |= 1;
        sfx_extend();
        sfx_hyper_pickup();
        sfx_score_item_pickup_2();
    } else if (CLEAR_BONUS(reg_a6)->p1_phase == 2) {
        if (g_p1_lives != 0) {
            reg_d0.w = MAIN_OR_DEATH_LABEL(0x05000000, 0x07000000);
            score_add_p1();
            g_p1_lives -= 1;
            hud_p1_lives_put();
            CLEAR_BONUS(reg_a6)->award_delay.sh = 0x30;
            CLEAR_BONUS(reg_a6)->award_sound_flags.b[1] |= 1;
            sfx_extend();
            sfx_hyper_pickup();
            sfx_score_item_pickup_2();
        } else {
            CLEAR_BONUS(reg_a6)->p1_phase = 3;
        }
    } else if (CLEAR_BONUS(reg_a6)->p1_phase == 3) {
        if (!(g_player1.record.ship.flags.b[1] & 0x40) && g_player_afterimages.p1_maximum.value != 0) {
            reg_d0.w = 0x10000000;
            score_add_p1();
            g_player_afterimages.p1_maximum.value = 0;
            p1_bomb_stock_draw();
            CLEAR_BONUS(reg_a6)->award_delay.sh = 0x30;
            CLEAR_BONUS(reg_a6)->award_sound_flags.b[1] |= 1;
            sfx_extend();
            sfx_hyper_pickup();
            sfx_score_item_pickup_2();
        } else {
            CLEAR_BONUS(reg_a6)->p1_phase = 4;
        }
    } else {
        p = &g_player1.record.ship.bombs.b.count;
        if (*p == 0) {
            goto finish_counting;
        }
        reg_d0.w = GAME_RULE(0x01000000, 0x00500000);
#ifdef DEATH_LABEL
        if (g_sim_rules.p1_power_style == 2) {
            *(s32 *)&reg_d0 = 0x01000000;
        } else if (g_sim_rules.p1_power_style == 4) {
            reg_d0.w = 0x01500000;
        } else {
            reg_d0.w = 0x03000000;
        }
#endif
        score_add_p1();
        *p -= 1;
        p1_bomb_stock_draw();
        CLEAR_BONUS(reg_a6)->award_delay.sh = 0x30;
        CLEAR_BONUS(reg_a6)->award_sound_flags.b[1] |= 1;
        sfx_extend();
        sfx_hyper_pickup();
        sfx_score_item_pickup_2();
    }
}

s32 p2_bomb_stock_draw();
s32 score_add_p2();
s32 hud_p2_lives_put();
extern s32 g_p2_extend_score;
extern u16 g_p2_score_digits;
extern u16 g_p2_lives;

void clear_bonus_p2_step(void) {
    u8 *p;

    if (CLEAR_BONUS(reg_a6)->p2_flags & 1) {
        goto update_player_bonus;
    }
    CLEAR_BONUS(reg_a6)->p2_flags |= 1;
    if (g_player2.record.ship.flags.sh >= 0) {
        goto mark_player_done;
    }
    g_p2_extend_score = -1;
    if (g_p2_score_digits != 0) {
        goto mark_player_done;
    }
#ifdef DDPDOJ_BONUS_FEATURES
    if (g_black_label_active && g_loop == 0) {
        g_loop2_starting_lives[1] = g_p2_lives;
        goto mark_player_done;
    }
#endif
    CLEAR_BONUS(reg_a6)->players_counting += 1;
    if (g_loop == 0) {
        CLEAR_BONUS(reg_a6)->p2_phase = 1;
        return;
    }
    CLEAR_BONUS(reg_a6)->p2_phase = 2;
    return;
finish_counting:
    CLEAR_BONUS(reg_a6)->players_counting -= 1;
mark_player_done:
    CLEAR_BONUS(reg_a6)->p2_flags |= 0x80;
return_from_bonus:
    return;
update_player_bonus:
    if (CLEAR_BONUS(reg_a6)->p2_flags & 0x80) {
        goto return_from_bonus;
    }
    if (CLEAR_BONUS(reg_a6)->p2_phase == 1) {
        switch (g_p2_lives) {
        case 0:
            goto finish_counting;
        }
        reg_d0.w = 0x01000000;
        score_add_p2();
        g_p2_lives -= 1;
        hud_p2_lives_put();
        CLEAR_BONUS(reg_a6)->award_delay.sh = 0x30;
        if (CLEAR_BONUS(reg_a6)->award_sound_flags.h & 1) {
            CLEAR_BONUS(reg_a6)->award_sound_flags.b[1] &= 0xFE;
        } else {
            sfx_extend();
            sfx_hyper_pickup();
            sfx_score_item_pickup_2();
        }
        return;
    }
    if (CLEAR_BONUS(reg_a6)->p2_phase == 2) {
        if (g_p2_lives != 0) {
            reg_d0.w = MAIN_OR_DEATH_LABEL(0x05000000, 0x07000000);
            score_add_p2();
            g_p2_lives -= 1;
            hud_p2_lives_put();
            if (CLEAR_BONUS(reg_a6)->award_sound_flags.h & 1) {
                CLEAR_BONUS(reg_a6)->award_sound_flags.b[1] &= 0xFE;
            } else {
                CLEAR_BONUS(reg_a6)->award_delay.sh = 0x30;
                sfx_extend();
                sfx_hyper_pickup();
                sfx_score_item_pickup_2();
            }
            return;
        }
        CLEAR_BONUS(reg_a6)->p2_phase = 3;
        return;
    }
    if (CLEAR_BONUS(reg_a6)->p2_phase == 3) {
        if (!(g_player2.record.ship.flags.b[1] & 0x40) && g_player_afterimages.p2_maximum.value != 0) {
            reg_d0.w = 0x10000000;
            score_add_p2();
            g_player_afterimages.p2_maximum.value = 0;
            p2_bomb_stock_draw();
            if (CLEAR_BONUS(reg_a6)->award_sound_flags.h & 1) {
                CLEAR_BONUS(reg_a6)->award_sound_flags.b[1] &= 0xFE;
            } else {
                CLEAR_BONUS(reg_a6)->award_delay.sh = 0x30;
                sfx_extend();
                sfx_hyper_pickup();
                sfx_score_item_pickup_2();
            }
            return;
        }
        CLEAR_BONUS(reg_a6)->p2_phase = 4;
        return;
    }
    p = &g_player2.record.ship.bombs.b.count;
    if (*p == 0) {
        goto finish_counting;
    }
    reg_d0.w = GAME_RULE(0x01000000, 0x00500000);
#ifdef DEATH_LABEL
    if (g_sim_rules.p2_power_style == 2) {
        *(s32 *)&reg_d0 = 0x01000000;
    } else if (g_sim_rules.p2_power_style == 4) {
        reg_d0.w = 0x01500000;
    } else {
        reg_d0.w = 0x03000000;
    }
#endif
    score_add_p2();
    *p -= 1;
    p2_bomb_stock_draw();
    if (CLEAR_BONUS(reg_a6)->award_sound_flags.h & 1) {
        CLEAR_BONUS(reg_a6)->award_sound_flags.b[1] &= 0xFE;
    } else {
        CLEAR_BONUS(reg_a6)->award_delay.sh = 0x30;
        sfx_extend();
        sfx_hyper_pickup();
        sfx_score_item_pickup_2();
    }
}

void clear_bonus_unused(void) {
}

s32 entity_follow_scroll();
extern u16 g_side_scroll_step[];

void wreck_follow_scroll(void) {
    entity_follow_scroll();
    reg_d1.h[0] = g_side_scroll_step[0];
    ENTITY(reg_a6)->x.h -= reg_d1.h[0];
}

extern u16 g_two_player_game;

void wreck_limit_get(void) {
    reg_d3.sw = 0x1D;
    if (g_loop == 0) {
        if (g_two_player_game == 0) {
            goto limited_wreck_slots;
        }
    } else {
limited_wreck_slots:
        reg_d3.sw = 0xE;
    }
}




void wrecks_clear(void) {
    memset(&g_wreck_pool, 0, sizeof(g_wreck_pool.slots) + 3 * sizeof(u16));
}


void wreck_spawn(void) {
    u32 tmp;

    wreck_limit_get();
    reg_a0 = (u8 *) g_wreck_pool.slots;
find_free_wreck:
    if (*(u16 *) reg_a0 != 0) goto try_next_wreck;
    wreck_spawn_setup();
    cond_flag = 0;
    return;
try_next_wreck:
    reg_a0 += sizeof(WreckSlot);
    tmp = reg_d3.h[0] - 1;
    reg_d3.h[0] = tmp;
    if (((s64) ((s64) (u16) tmp << 0x30) >> 0x30) >= 0) goto find_free_wreck;
    reg_d3.w = 0;
    cond_flag = 1;
    reg_d3.h[0] -= 1;
}


void wreck_spawn_a(void) {
    u32 tmp;

    wreck_limit_get();
    reg_a0 = (u8 *) g_wreck_pool.slots;
find_free_wreck:
    if (*(u16 *) reg_a0 != 0) goto try_next_wreck;
    wreck_spawn_a_init();
    cond_flag = 0;
    return;
try_next_wreck:
    reg_a0 += sizeof(WreckSlot);
    tmp = reg_d3.h[0] - 1;
    reg_d3.h[0] = tmp;
    if (((s64) ((s64) (u16) tmp << 0x30) >> 0x30) >= 0) goto find_free_wreck;
    reg_d3.w = 0;
    cond_flag = 1;
    reg_d3.h[0] -= 1;
}


void wreck_spawn_b(void) {
    u32 tmp;

    wreck_limit_get();
    reg_a0 = (u8 *) g_wreck_pool.slots;
find_free_wreck:
    if (*(u16 *) reg_a0 != 0) goto try_next_wreck;
    wreck_spawn_b_init();
    cond_flag = 0;
    return;
try_next_wreck:
    reg_a0 += sizeof(WreckSlot);
    tmp = reg_d3.h[0] - 1;
    reg_d3.h[0] = tmp;
    if (((s64) ((s64) (u16) tmp << 0x30) >> 0x30) >= 0) goto find_free_wreck;
    reg_d3.w = 0;
    cond_flag = 1;
    reg_d3.h[0] -= 1;
}

extern void (*wreck_draw_routines[8])(void);
extern u16 g_frame_mod8;
extern u16 g_frame_mod2;

void wrecks_update(void) {
    u32 temp_a0;

    reg_d7.h[0] = g_wreck_pool.counts.active;
    if (reg_d7.h[0] != 0) {
        reg_d5.w = 0;
        reg_d7.h[0] -= 1;
        reg_d4.h[0] = 0xFFC0;
        reg_d2.h[0] = 0x3FF;
        reg_d6.h[0] = g_frame_mod2;
        reg_a4 = (u8 *)wreck_draw_routines;
        reg_tmp.h[0] = reg_d6.h[0];
        reg_d6.h[0] <<= 0xF;
        temp_a0 = reg_d6.h[0];
        reg_tmp.h[0] >>= 1;
        reg_d6.h[0] = temp_a0 | reg_tmp.h[0];
        reg_tmp.w = reg_d6.w;
        reg_d6.h[0] = g_frame_mod8;
        reg_d6.h[1] = reg_tmp.h[0];
        wrecks_update_loop();
    }
}

typedef void (*Fn)(void);

extern u8 *reg_call_target_as_u8_p;

void wrecks_update_loop(void) {
    u32 t1;

    reg_a6 = (u8 *)((u8 *)g_wreck_pool.slots);
    goto check_wreck;
skip_empty_wreck:
    reg_a6 += sizeof(WreckSlot);
check_wreck:
    if (!(0 > (s64)ENTITY(reg_a6)->flags.sh)) {
        goto skip_empty_wreck;
    }
    if (0 > (s64)(s32)reg_d6.w) {
        goto follow_scroll;
    }
    reg_tmp.h[1] = WRECK(reg_a6)->animation.frames[0];
    reg_tmp.h[0] = WRECK(reg_a6)->animation.frames[1];
    reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    reg_d0.h[0] = WRECK(reg_a6)->animation.frame_offset.h;
    ENTITY(reg_a6)->draw.h = (reg_d0.h[0] != 0) ? *(u16 *)(reg_a0 + ((s16)reg_d0.h[0] & ~1)) : *(u16 *)reg_a0;
    ENTITY(reg_a6)->sprite.h = (((u16)reg_d0.h[0] + 2) != 0) ? *(u16 *)(reg_a0 + ((s16)((u16)reg_d0.h[0] + 2) & ~1)) : *(u16 *)reg_a0;
    WRECK(reg_a6)->animation.frame_offset.h -= 4;
    if (0 > (s64)WRECK(reg_a6)->animation.frame_offset.sh) {
        WRECK(reg_a6)->animation.frame_offset.h = WRECK(reg_a6)->animation.last_frame_offset;
    }
follow_scroll:
    wreck_follow_scroll();
    if (reg_d6.h[0] != 0) {
        goto draw_wreck;
    }
    reg_d0.h[0] = WRECK(reg_a6)->minimum_y.h;
    if (ENTITY(reg_a6)->y.sh < reg_d0.sh[0]) {
        goto remove_wreck;
    }
draw_wreck:
    reg_d0.w = 0;
    reg_d0.b[0] = WRECK(reg_a6)->animation.draw_layer;
    reg_a0 = *(u8 **)(reg_a4 + reg_d0.h[0] * (sizeof(void *) / 4));
    reg_call_target_as_u8_p = reg_a0;
    ((Fn)reg_call_target_as_u8_p)();
    reg_a6 += sizeof(WreckSlot);
    t1 = reg_d7.h[0] - 1;
    reg_d7.h[0] = t1;
    if (((s64)((s64)(t1 & 0xFFFF) << 0x30) >> 0x30) >= 0) {
        goto check_wreck;
    }
    return;
remove_wreck:
    ENTITY(reg_a6)->flags.sh = 0;
    g_wreck_pool.counts.active -= 1;
    reg_a6 += sizeof(WreckSlot);
    t1 = reg_d7.h[0] - 1;
    reg_d7.h[0] = t1;
    if (((s64)((s64)(t1 & 0xFFFF) << 0x30) >> 0x30) >= 0) {
        goto check_wreck;
    }
}

extern void *wreck_setups[8];
#define WRECK_SETUP(offset) (*(void **)((u8 *)wreck_setups + (((offset) & ~3) * (sizeof(void *) / 4))))
extern u32 g_saved_wreck_spawn_d0;

void wreck_spawn_setup(void) {
    g_saved_wreck_spawn_d0 = reg_d0.w;
    reg_d3.h[0] = reg_d0.h[0];
    reg_d3.h[0] &= 0x3C;
    reg_a2 = WRECK_SETUP(reg_d3.h[0]);
    *(u16 *)(reg_a0 + 0) = *(u16 *)reg_a2;
    reg_a2 += 2;
    *(u16 *)(reg_a0 + 2) = ENTITY(reg_a6)->y.h;
    *(u16 *)(reg_a0 + 4) = ENTITY(reg_a6)->x.h;
    wreck_init();
}

s32 rng_next_bit();
s32 rng_next_0_to_2();
s32 rng_next_0_to_3();
s32 entity_distance_to();
extern u8 g_boss_present_b1;

#define NEXT_W() (*(u16 *)reg_a2)

void wreck_init(void) {
    u32 save_d0;
    u8 *save_a6;
    u32 save_d1;
    u32 save_d2;
    u32 save_d3;
    u32 save_d4;
    u32 save_d5;
    u32 save_d6;
    u32 save_d7;

    if (g_stage != 4) goto check_spacing;
    if (g_boss_present_b1 & 0x40) goto initialize_wreck;
check_spacing:
    save_d0 = reg_d0.w;
    save_d1 = reg_d1.w;
    save_d2 = reg_d2.w;
    save_d3 = reg_d3.w;
    save_d4 = reg_d4.w;
    save_d5 = reg_d5.w;
    save_d6 = reg_d6.w;
    save_d7 = reg_d7.w;
    save_a6 = reg_a6;
    reg_d5.h[0] = WRECK(reg_a0)->entity.y.h;
    reg_d7.h[0] = WRECK(reg_a0)->entity.x.h;
    WRECK(reg_a0)->entity.y.h += 0x4400;
    wreck_limit_get();
    reg_d6.h[0] = reg_d3.h[0];
    g_wreck_pool.counts.same_column_remaining = 2;
    g_wreck_pool.counts.loop_wrecks_remaining = 0xA;
    reg_a6 = (u8 *)((u8 *)g_wreck_pool.slots);
check_neighbor:
    if (WRECK(reg_a6)->entity.flags.h == 0) goto next_neighbor;
    if (WRECK(reg_a6)->entity.x.h != reg_d7.h[0]) goto check_loop_limit;
    if (g_wreck_pool.counts.same_column_remaining == 0) goto reject_wreck;
    g_wreck_pool.counts.same_column_remaining -= 1;
check_loop_limit:
    if (g_loop == 0) goto check_distance;
    reg_d0.h[0] = WRECK(reg_a6)->entity.flags.h;
    reg_d0.h[0] &= 0x3C;
    reg_d0.h[0] -= 4;
    if (reg_d0.h[0] != 0) goto check_distance;
    reg_tmp.h[0] = g_wreck_pool.counts.loop_wrecks_remaining;
    g_wreck_pool.counts.loop_wrecks_remaining -= 1;
    if (reg_tmp.h[0] == 0) goto reject_wreck;
    reg_d3.h[0] = reg_d7.h[0];
    reg_d2.h[0] = reg_d5.h[0];
    entity_distance_to();
    if (reg_d0.h[0] >= 0xA00) goto next_neighbor;
    goto reject_wreck;
check_distance:
    reg_d3.h[0] = reg_d7.h[0];
    reg_d2.h[0] = reg_d5.h[0];
    entity_distance_to();
    if (reg_d0.h[0] >= 0x800) goto next_neighbor;
reject_wreck:
    WRECK(reg_a0)->entity.flags.h = 0;
    reg_d1.w = save_d1;
    reg_d2.w = save_d2;
    reg_d3.w = save_d3;
    reg_d4.w = save_d4;
    reg_d5.w = save_d5;
    reg_d6.w = save_d6;
    reg_d7.w = save_d7;
    reg_a6 = save_a6;
    reg_d0.w = g_saved_wreck_spawn_d0;
    return;
next_neighbor:
    reg_a6 += sizeof(WreckSlot);
    if ((s16)(--reg_d6.h[0]) >= 0) goto check_neighbor;
    WRECK(reg_a0)->entity.y.h = reg_d5.h[0];
    WRECK(reg_a0)->entity.x.h = reg_d7.h[0];
    reg_d0.w = save_d0;
    reg_d1.w = save_d1;
    reg_d2.w = save_d2;
    reg_d3.w = save_d3;
    reg_d4.w = save_d4;
    reg_d5.w = save_d5;
    reg_d6.w = save_d6;
    reg_d7.w = save_d7;
    reg_a6 = save_a6;
initialize_wreck:
    WRECK(reg_a0)->entity.offset_y.h = NEXT_W();
    reg_a2 += 2;
    WRECK(reg_a0)->entity.offset_x.h = NEXT_W();
    reg_a2 += 2;
    reg_d3.w = 0;
    rng_next_bit();
    if (reg_d0.b[0] != 0) goto set_appearance;
    reg_d3.b[0] |= 0x20;
set_appearance:
    WRECK(reg_a0)->entity.attr.b.flip = reg_d3.b[0];
    WRECK(reg_a0)->entity.look.h = NEXT_W();
    reg_a2 += 2;
    WRECK(reg_a0)->animation.other_18.h = NEXT_W();
    reg_a2 += 2;
    WRECK(reg_a0)->entity.attr.b.palette = 0x1E;
    rng_next_0_to_2();
    reg_d0.h[0] += reg_d0.h[0];
    reg_d0.h[0] += reg_d0.h[0];
    WRECK(reg_a0)->animation.frame_offset.h = reg_d0.h[0];
    WRECK(reg_a0)->animation.last_frame_offset = NEXT_W();
    reg_a2 += 2;
    WRECK(reg_a0)->animation.draw_layer = reg_d1.b[0];
    WRECK(reg_a0)->minimum_y.h = NEXT_W();
    reg_a2 += 2;
    reg_tmp.h[0] = NEXT_W();
    reg_a2 += 2;
    if (0 > (s16) reg_tmp.h[0]) {
        rng_next_bit();
    } else if (!reg_tmp.h[0]) {
        rng_next_0_to_2();
    } else {
        rng_next_0_to_3();
    }
    reg_d0.h[0] += reg_d0.h[0];
    reg_d0.h[0] += reg_d0.h[0];
    reg_a2 += reg_d0.h[0];
    WRECK(reg_a0)->animation.frames[0] = *(u16 *)(reg_a2 + 0);
    WRECK(reg_a0)->animation.frames[1] = *(u16 *)(reg_a2 + 2);
    reg_tmp.h[1] = WRECK(reg_a0)->animation.frames[0];
    reg_tmp.h[0] = WRECK(reg_a0)->animation.frames[1];
    reg_a2 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    reg_d0.h[0] = WRECK(reg_a0)->animation.frame_offset.h;
    WRECK(reg_a0)->entity.draw.h = (reg_d0.h[0] != 0) ? *(u16 *)(reg_a2 + ((s16) reg_d0.h[0] & ~1)) : *(u16 *)reg_a2;
    WRECK(reg_a0)->entity.sprite.h = ((reg_d0.h[0] + 2) != 0) ? *(u16 *)(reg_a2 + ((s16)(reg_d0.h[0] + 2) & ~1)) : *(u16 *)reg_a2;
    reg_d0.w = 0;
    WRECK(reg_a0)->entity.misc.b.draw_layer = reg_d0.b[0];
    cond_flag = 0;
    reg_d0.w = g_saved_wreck_spawn_d0;
    g_wreck_pool.counts.active += 1;
}

void wreck_spawn_a_init(void) {
    g_saved_wreck_spawn_d0 = reg_d0.w;
    WRECK(reg_a0)->entity.misc.b.draw_layer = 0x1F;
    reg_d3.h[0] = reg_d0.h[0];
    reg_d3.h[0] &= 0x3C;
    reg_a2 = WRECK_SETUP(reg_d3.h[0]);
    *(u16 *)reg_a0 = (u16) *(u16 *)reg_a2;
    reg_a2 += 2;
    reg_d3.h[1] = ENTITY(reg_a6)->y.h;
    reg_d3.h[0] = ENTITY(reg_a6)->x.h;
    reg_d3.w += reg_d2.w;
    *(u16 *)(reg_a0 + 2) = (u16) reg_d3.h[1];
    *(u16 *)(reg_a0 + 4) = (u16) reg_d3.h[0];
    wreck_init();
}

void wreck_spawn_b_init(void) {
    g_saved_wreck_spawn_d0 = reg_d0.w;
    WRECK(reg_a0)->entity.misc.b.draw_layer = 0x1F;
    reg_d3.h[0] = reg_d0.h[0];
    reg_d3.h[0] &= 0x3C;
    reg_a2 = WRECK_SETUP(reg_d3.h[0]);
    *(u16 *)(reg_a0 + 0) = *(u16 *)reg_a2;
    reg_a2 += 2;
    *(u16 *)(reg_a0 + 2) = reg_d2.h[1];
    *(u16 *)(reg_a0 + 4) = reg_d2.h[0];
    wreck_init();
}

/* .sbss (the compiler lays these out in reverse) */
#ifdef DEATH_LABEL
u8 g_clear_bonus_exit_requested __attribute__((aligned(4)));
#endif

WreckPool g_wreck_pool;
