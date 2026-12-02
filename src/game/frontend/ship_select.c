#include "doll_select.h"
#include "replay_recording.h"
#include "common.h"
#include "black_label.h"
#include "simulation.h"
#ifdef DDPDOJ_PC
#include "pc_replay_storage.h"
#endif
#include "player.h"
#include "task.h"
#include "entity.h"

s32 color_at_brightness();
s32 sprite_palette_load();
s32 velocity_from_dir256();
extern u8 g_ship_select_pulse_finished;
extern u8 ship_select_palette_pulse_state;
extern u16 ship_select_palette_pulse_buffer[];
extern u16 g_ship_select_pulse_source[];

void ship_select_palette_pulse(void) {
    u8 *s_a0;
    u8 *s_a1;
    u8 *s_a2;
    u8 *s_a3;
    u8 *s_a4;
    u8 *s_a5;
    u8 *s_a6;
    u32 s_d0;
    u32 s_d1;
    u32 s_d2;
    u32 s_d3;
    u32 s_d4;
    u32 s_d5;
    u32 s_d6;
    u32 s_d7;
    u32 t;

    s_d0 = reg_d0.w;
    s_d1 = reg_d1.w;
    s_d2 = reg_d2.w;
    s_d3 = reg_d3.w;
    s_d4 = reg_d4.w;
    s_d5 = reg_d5.w;
    s_d6 = reg_d6.w;
    s_d7 = reg_d7.w;
    s_a0 = reg_a0;
    s_a1 = reg_a1;
    s_a2 = reg_a2;
    s_a3 = reg_a3;
    s_a4 = reg_a4;
    s_a5 = reg_a5;
    s_a6 = reg_a6;
    if (g_ship_select_pulse_finished != 0) goto restore_registers;
    reg_a6 = (u8 *)g_ship_select_state;
    if (ENTITY(reg_a6)->flags.sb[0] >= 6) goto finish_pulse;
    if (SHIP_SELECT_PANEL(reg_a6)[1].entity.flags.sb[0] < 6) goto pulse_active;
finish_pulse:
    g_ship_select_pulse_finished = 1;
    goto restore_registers;
pulse_active:
    reg_a0 = (u8 *)g_ship_select_pulse_source;
    reg_d1.w = 0;
    reg_a1 = (u8 *)ship_select_palette_pulse_buffer;
    reg_d0.h[0] = 0x50;
    ship_select_palette_pulse_state += 6;
    reg_d1.b[0] = ship_select_palette_pulse_state;
    velocity_from_dir256();
    reg_d6.h[0] = 0x800;
    reg_d6.h[0] -= reg_d2.h[0];
    reg_d7.w = 0x1F;
    reg_d6.h[0] >>= 6;
adjust_next_color:
    reg_d0.h[0] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d1.h[0] = reg_d6.h[0];
    color_at_brightness();
    *(u16 *)reg_a1 = reg_d0.h[0];
    reg_a1 += 2;
    t = reg_d7.h[0] - 1;
    reg_d7.h[0] = t;
    if (((s64) ((s64) (t & 0xFFFF) << 0x30) >> 0x30) >= 0) goto adjust_next_color;
    reg_a0 = (u8 *)ship_select_palette_pulse_buffer;
    reg_d0.h[0] = 0xB;
    sprite_palette_load();
restore_registers:
    reg_d0.w = s_d0;
    reg_d1.w = s_d1;
    reg_d2.w = s_d2;
    reg_d3.w = s_d3;
    reg_d4.w = s_d4;
    reg_d5.w = s_d5;
    reg_d6.w = s_d6;
    reg_d7.w = s_d7;
    reg_a0 = s_a0;
    reg_a1 = s_a1;
    reg_a2 = s_a2;
    reg_a3 = s_a3;
    reg_a4 = s_a4;
    reg_a5 = s_a5;
    reg_a6 = s_a6;
}

s32 text_layer_clear();
s32 attract_demo_state_clear();
s32 music_play_bgm1();
s32 voice_select();
s32 text_palette_load();
s32 join_select_objects_clear();
s32 slowdown_reset();
extern u8 settings_notice_fade_palettes_at_18[];
extern u8 g_default_text_palette[];
extern s16 g_departure_music_started;
extern s16 g_departure_ships_started;
extern u16 g_attract_demo;
extern u8 g_replay_buffer_state;
extern u8 g_replay_mode;
extern u8 g_simulation_active;

void ship_select_task_begin(void) {
    *(s8 *)(reg_a5 + 3) = 1;
    join_select_objects_clear();
    attract_demo_state_clear();
    g_attract_demo = 0;
    g_simulation_active = 0;
    replay_header_clear();
    g_replay_mode = 1;
    g_replay_buffer_state = 2;
    slowdown_reset();
    g_departure_music_started = 0;
    g_ship_select_pulse_finished = 0;
    reg_a0 = (u8 *)g_ship_select_state;
    reg_d0.h[0] = 0x6F;
    do {
        *(u16 *)reg_a0 = 0U;
        reg_a0 += 2;
    } while ((s16)(--reg_d0.h[0]) >= 0);
    reg_a0 = (u8 *)g_ship_select_state;
    reg_d0.w = 1;
    do {
        *(s8 *)(reg_a0 + 1) = 0;
        *(u8 *)reg_a0 = 0;
        reg_tmp.w = -1U;
        SHIP_SELECT_PANEL(reg_a0)->ship_start_position[0].h = (u16) reg_tmp.h[1];
        SHIP_SELECT_PANEL(reg_a0)->ship_start_position[1].h = (u16) reg_tmp.h[0];
        SHIP_SELECT_PANEL(reg_a0)->panel_zoom_offset.sh = 0;
        SHIP_SELECT_PANEL(reg_a0)->panel_spread.sh = 0;
        SHIP_SELECT_PANEL(reg_a0)->show_outer_panel.sh = 1;
        SHIP_SELECT_PANEL(reg_a0)->detail_frame_offset.sh = 0;
        SHIP_SELECT_PANEL(reg_a0)->unread_68.sh = 0;
        SHIP_SELECT_PANEL(reg_a0)->zoom_frame_delay.sh = 2;
        SHIP_SELECT_PANEL(reg_a0)->zoom_start_delay.sh = 0x140;
        reg_a0 += sizeof(ShipSelectPanel);
    } while ((s16)(--reg_d0.h[0]) >= 0);
    g_departure_ships_started = 0;
    reg_a0 = (u8 *)g_ship_select_state;
    reg_d0.b[0] = *(u8 *)(reg_a5 + 5);
    if (reg_d0.b[0] == 3) {
        *(s8 *)(reg_a0 + 1) = 1;
        SHIP_SELECT_PANEL(reg_a0)[1].entity.flags.sb[1] = 1;
    }
    if (reg_d0.b[0] == 2) {
        SHIP_SELECT_PANEL(reg_a0)[1].entity.flags.sb[1] = 1;
    }
    if (reg_d0.b[0] == 1) {
        *(s8 *)(reg_a0 + 1) = 1;
    }
    *(s8 *)(reg_a5 + 2) = 0;
    *(u8 *)(reg_a5 + 5) = 0xFFU;
    *(u8 *)(reg_a5 + 4) = 0xFFU;
    *(u8 *)(reg_a5 + 7) = 0xFFU;
    *(u8 *)(reg_a5 + 6) = 0xFFU;
    *(u8 *)(reg_a5 + 9) = 0xFFU;
    *(u8 *)(reg_a5 + 8) = 0xFFU;
    *(s16 *)(reg_a5 + 0xA) = 0;
    text_layer_clear();
    reg_a0 = (u8 *)g_default_text_palette;
    reg_d0.w = 0;
    text_palette_load();
    reg_a0 = (u8 *)settings_notice_fade_palettes_at_18;
    reg_d0.w = 2;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_opening_palettes[0];
    reg_d0.w = 0x18;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_opening_palettes[1];
    reg_d0.w = 0x19;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_opening_palettes[2];
    reg_d0.w = 0x1B;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_opening_palettes[3];
    reg_d0.w = 0x1A;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_opening_palettes[4];
    reg_d0.w = 0x1C;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_panel_palettes[0];
    reg_d0.w = 0x12;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_panel_palettes[3];
    reg_d0.w = 0x13;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_panel_palettes[7];
    reg_d0.w = 0x14;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_panel_palettes[4];
    reg_d0.w = 0x10;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_panel_palettes[1];
    reg_d0.w = 0x15;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_panel_palettes[6];
    reg_d0.w = 0x16;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_panel_palettes[5];
    reg_d0.w = 0x17;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_panel_palettes[2];
    reg_d0.w = 0x11;
    sprite_palette_load();
    reg_d0.h[0] = TASK_GAME;
    task_start();
    *(s16 *)(reg_a0 + 4) = 0;
    music_play_bgm1();
    voice_select();
    reg_a0 = (u8 *)ship_select_panel_palettes[0];
    reg_a1 = (u8 *)(g_ship_select_pulse_source);
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *)reg_a1 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
}

extern u8 g_setting_start_round;
extern u16 g_loop;

void ship_select_task_finish(void) {
    task_stop_self();
    if ((g_setting_start_round != 0) && (g_loop == 0)) {
        g_loop = 1;
    }
}


s32 p1_credit_spend_one();
s32 p2_credit_spend_one();
s32 doll_select_start();
s32 doll_select_confirm();
s32 doll_select_input();
s32 ship_select_ship_begin();
s32 ship_select_ship_confirm();
s32 ship_select_ship_update();
s32 input_get_p1_held();
s32 input_get_p2_held();
s32 select_side_begin();
s32 select_palettes_load_both();
s32 select_side_draw();
#ifdef DEATH_LABEL
s32 text_layer_clear();
s32 voice_ok();
s32 music_stop();
s32 text_palette_load();
s32 fade_white_start();
s32 fade_reset();
extern u8 g_default_text_palette[];
extern u8 g_game_mode;
extern u8 g_starting_player_mask;
#endif

#ifdef DDPDOJ_BONUS_FEATURES
extern u16 g_input_p1_pressed, g_input_p2_pressed;
void text_layer_print(void);
void sfx_menu_move(void);
void sfx_menu_confirm(void);

u16 g_black_label_single_loop;
static u16 round_select_delay, round_select_blink;
static int round_select_done, single_loop_highlighted;

static void draw_round_option(int row, const char *label, int highlighted) {
    reg_d0.w = 7;
    reg_d1.w = row;
    reg_d2.w = highlighted ? 2 : 0;
    reg_a0 = (u8 *)(highlighted ? ">" : " ");
    text_layer_print();
    reg_d0.w = 8;
    reg_a0 = (u8 *)label;
    text_layer_print();
}

void black_label_round_select(int departure_finished) {
    u16 direction = 0, pressed = 0;
    int show_cursor = 0;

    if (round_select_done) return;
    if (round_select_delay) {
        --round_select_delay;
    } else {
        if (!round_select_blink && !departure_finished) {
            if (g_ship_select_state[0].entity.flags.b[1]) {
                direction = g_input_p1_pressed;
                pressed = direction;
            }
            if (g_ship_select_state[1].entity.flags.b[1]) {
                direction = g_input_p2_pressed;
                pressed |= direction;
            }
            if (direction & 3) {
                int up = (direction & 1) != 0;
                if (up != single_loop_highlighted) {
                    single_loop_highlighted = up;
                    sfx_menu_move();
                }
            }
        }
        if (!round_select_blink && (departure_finished || (pressed & 0x70))) {
            g_black_label_single_loop = single_loop_highlighted;
            sfx_menu_confirm();
            round_select_blink = 32;
        }
        if (round_select_blink && --round_select_blink == 0) {
            round_select_done = 1;
            draw_round_option(29, "            ", 0);
            draw_round_option(25, "            ", 0);
            return;
        }
        show_cursor = !(round_select_blink & 2);
    }
    draw_round_option(29, "1 ROUND GAME", show_cursor && single_loop_highlighted);
    draw_round_option(25, "2 ROUND GAME", show_cursor && !single_loop_highlighted);
}
#endif

void ship_select_task(void) {
    u8 t1;

    t1 = *(u8 *)(reg_a5 + 3);
    if (t1 == 0) {
#ifdef DDPDOJ_BONUS_FEATURES
        if (g_black_label_active && g_loop == 0) {
            round_select_done = 0;
            single_loop_highlighted = 0;
            round_select_delay = 60;
            round_select_blink = 0;
            g_black_label_single_loop = 0;
            g_loop2_starting_lives[0] = g_loop2_starting_lives[1] = 0;
        }
#endif
        ship_select_task_begin();
        return;
    }
    if (t1 == 2) {
        ship_select_task_finish();
        return;
    }
    *(s8 *)(reg_a5 + 2) = 0;
    reg_a6 = (u8 *)g_ship_select_state;
    reg_d7.w = 1;
    do {
        if (ENTITY(reg_a6)->flags.b[1] != 0) {
            if (ENTITY(reg_a6)->flags.b[0] == 3) {
                doll_select_start();
            }
            if (ENTITY(reg_a6)->flags.b[0] == 4) {
                doll_select_input();
            }
#ifdef DEATH_LABEL
            if (ENTITY(reg_a6)->flags.b[0] == 5) {
                doll_select_confirm();
                fade_reset();
                fade_white_start();
                g_game_mode = 2;
                text_layer_clear();
                reg_d0.w = 0;
                reg_a0 = (u8 *)g_default_text_palette;
                text_palette_load();
                g_sim_rules.p1_ship_type = 0xFF;
                g_sim_rules.p1_power_style = 0xFF;
                g_sim_rules.p2_ship_type = 0xFF;
                g_sim_rules.p2_power_style = 0xFF;
                g_sim_rules.death_power_style = 0xFF;
                if (g_starting_player_mask & 1) {
                    g_sim_rules.p1_ship_type = *(u8 *)(reg_a5 + 9);
                    g_sim_rules.p1_power_style = *(u8 *)(reg_a5 + 5);
                    g_sim_rules.death_power_style = g_sim_rules.p1_power_style;
                } else {
                    g_sim_rules.p2_ship_type = *(u8 *)(reg_a5 + 8);
                    g_sim_rules.p2_power_style = *(u8 *)(reg_a5 + 4);
                    g_sim_rules.death_power_style = g_sim_rules.p2_power_style;
                }
                task_stop_self();
                voice_ok();
                music_stop();
                reg_d0.h[0] = 0x15;
                task_start();
                return;
            }
#else
            if (ENTITY(reg_a6)->flags.b[0] == 5) {
                doll_select_confirm();
            }
            if (ENTITY(reg_a6)->flags.b[0] == 6) {
                select_palettes_load_both();
            }
            if (ENTITY(reg_a6)->flags.b[0] == 7) {
                select_side_draw();
            }
#endif
            if (ENTITY(reg_a6)->flags.b[0] == 0) {
                ship_select_ship_begin();
            }
            if (ENTITY(reg_a6)->flags.b[0] == 1) {
                ship_select_ship_update();
            }
            if (ENTITY(reg_a6)->flags.b[0] == 2) {
                ship_select_ship_confirm();
            }
            if ((s32) ENTITY(reg_a6)->flags.b[0] < 7) {
                SHIP_SELECT_PANEL(reg_a6)->countdown_divider -= 1;
                if (SHIP_SELECT_PANEL(reg_a6)->countdown_divider == 0) {
                    SHIP_SELECT_PANEL(reg_a6)->countdown_divider = 2U;
                    if (SHIP_SELECT_PANEL(reg_a6)->countdown_bcd.h == 0) {
                        SHIP_SELECT_PANEL(reg_a6)->countdown_expired = 1;
                    } else {
                        reg_d0.w = 1;
                        reg_d1.b[0] = SHIP_SELECT_PANEL(reg_a6)->countdown_bcd.b[0];
                        if (reg_d1.b[0] == 0) {
                            reg_d1.b[0] = 0x99;
                        } else if (reg_d1.b[0] & 0xF) {
                            reg_d1.b[0] = reg_d1.b[0] - 1;
                        } else {
                            reg_d1.b[0] = (reg_d1.b[0] - 0x10) & 0xF0;
                            reg_d1.b[0] |= 9;
                        }
                        if (reg_d1.b[0] == 0x99) {
                            SHIP_SELECT_PANEL(reg_a6)->countdown_bcd.b[1] -= 1;
                        }
                        SHIP_SELECT_PANEL(reg_a6)->countdown_bcd.b[0] = (u8) reg_d1.b[0];
                    }
                }
            }
        } else if ((reg_d7.h[0] != 0) && (g_setting_start_round == 0)) {
            input_get_p1_held();
            if ((reg_d0.w & 0x8000) && ((reg_a0 = (u8 *)g_ship_select_state, (SHIP_SELECT_PANEL(reg_a0)[1].entity.flags.b[1] == 0)) || ((s32) SHIP_SELECT_PANEL(reg_a0)[1].entity.flags.b[0] < 6))) {
                p1_credit_spend_one();
                if (cond_flag == 0) {
                    ENTITY(reg_a6)->flags.sb[1] = 1;
                }
            }
        } else if (g_setting_start_round == 0) {
            input_get_p2_held();
            if ((reg_d0.w & 0x8000) && ((reg_a0 = (u8 *)g_ship_select_state, (*(u8 *)(reg_a0 + 1) == 0)) || ((s32) *(u8 *)reg_a0 < 6))) {
                p2_credit_spend_one();
                if (cond_flag == 0) {
                    ENTITY(reg_a6)->flags.sb[1] = 1;
                }
            }
        }
        select_side_begin();
        reg_a6 += sizeof(ShipSelectPanel);
    } while ((s16)(--reg_d7.h[0]) >= 0);
    reg_d0.w = 3;
    reg_a6 = (u8 *)g_ship_select_state;
    if (ENTITY(reg_a6)->flags.b[1] != 0) {
        reg_d0.h[0] &= 0xFFFE;
        if (ENTITY(reg_a6)->flags.b[0] == 8) {
            reg_d0.h[0] |= 1;
        }
    }
    if (SHIP_SELECT_PANEL(reg_a6)[1].entity.flags.b[1] != 0) {
        reg_d0.h[0] &= 0xFFFD;
        if (SHIP_SELECT_PANEL(reg_a6)[1].entity.flags.b[0] == 8) {
            reg_d0.h[0] |= 2;
        }
    }
    if (reg_d0.h[0] == 3) {
        *(u8 *)(reg_a5 + 3) = 2U;
    }
    ship_select_palette_pulse();
}

s32 ship_palettes_load();
s32 player_panel_show_unless_step_4();
s32 replay_start_state_save();
extern u16 g_select_screen_active;
extern u16 g_p2_ship_type;
extern u16 g_p1_ship_type;
extern s16 g_player2[];
extern s16 g_player1[];

void select_step2_task_begin(void) {
    *(s8 *)(reg_a5 + 3) = 1;
    join_select_objects_clear();
    g_departure_music_started = 0;
    g_select_screen_active = 1;
    reg_a0 = (u8 *)g_ship_select_state;
    reg_d0.h[0] = 0x6F;
    do {
        *(s16 *)reg_a0 = 0;
        reg_a0 += 2;
    } while ((s16)(--reg_d0.h[0]) >= 0);
    reg_a0 = (u8 *)g_ship_select_state;
    reg_d0.w = 1;
    do {
        *(s8 *)(reg_a0 + 1) = 0;
        *(u8 *)reg_a0 = 0;
        reg_tmp.w = -1U;
        SHIP_SELECT_PANEL(reg_a0)->ship_start_position[0].h = (u16) reg_tmp.h[1];
        SHIP_SELECT_PANEL(reg_a0)->ship_start_position[1].h = (u16) reg_tmp.h[0];
        SHIP_SELECT_PANEL(reg_a0)->panel_zoom_offset.sh = 0;
        SHIP_SELECT_PANEL(reg_a0)->panel_spread.sh = 0;
        SHIP_SELECT_PANEL(reg_a0)->show_outer_panel.sh = 1;
        SHIP_SELECT_PANEL(reg_a0)->detail_frame_offset.sh = 0;
        SHIP_SELECT_PANEL(reg_a0)->unread_68.sh = 0;
        SHIP_SELECT_PANEL(reg_a0)->zoom_frame_delay.sh = 2;
        SHIP_SELECT_PANEL(reg_a0)->zoom_start_delay.sh = 0x140;
        reg_a0 += sizeof(ShipSelectPanel);
    } while ((s16)(--reg_d0.h[0]) >= 0);
    g_departure_ships_started = 0;
    *(s8 *)(reg_a5 + 2) = 0;
    *(u8 *)(reg_a5 + 5) = 0xFFU;
    *(u8 *)(reg_a5 + 4) = 0xFFU;
    *(u8 *)(reg_a5 + 7) = 0xFFU;
    *(u8 *)(reg_a5 + 6) = 0xFFU;
    *(u8 *)(reg_a5 + 9) = 0xFFU;
    *(u8 *)(reg_a5 + 8) = 0xFFU;
    *(s16 *)(reg_a5 + 0xA) = 0;
    reg_a0 = (u8 *)g_ship_select_state;
    reg_d0.w = 0;
    if (0 > g_player1[0]) {
        reg_d0.h[0] = 1;
    } else if (0 > g_player2[0]) {
        reg_d0.h[0] = 2;
    }
    reg_a6 = (u8 *)g_ship_select_state;
    if (reg_d0.b[0] == 2) {
        SHIP_SELECT_PANEL(reg_a0)[1].entity.flags.sb[1] = 1;
        reg_d1.h[0] = PLAYER(g_player2)->ship_type.h;
        *(u8 *)(reg_a5 + 8) = (u8) reg_d1.b[0];
        reg_d1.h[0] = PLAYER(g_player2)->power_style.h;
        *(u8 *)(reg_a5 + 4) = (u8) reg_d1.b[0];
        *(u8 *)(reg_a5 + 6) = (u8) reg_d1.b[0];
        SHIP_SELECT_PANEL(reg_a6)[1].entity.flags.sb[0] = 3;
        reg_d1.w = 0;
        if (g_p2_ship_type != 0) {
            reg_d1.w = 1;
        }
        *(u16 *)(reg_a6 + 0x72) = (u16) reg_d1.h[0];
        reg_d0.w = 1;
        ship_palettes_load();
        reg_d0.w = 1;
        player_panel_show_unless_step_4();
    } else if (reg_d0.b[0] == 1) {
        *(s8 *)(reg_a0 + 1) = 1;
        reg_d1.h[0] = PLAYER(g_player1)->ship_type.h;
        *(u8 *)(reg_a5 + 9) = (u8) reg_d1.b[0];
        reg_d1.h[0] = PLAYER(g_player1)->power_style.h;
        *(u8 *)(reg_a5 + 5) = (u8) reg_d1.b[0];
        *(u8 *)(reg_a5 + 7) = (u8) reg_d1.b[0];
        ENTITY(reg_a6)->flags.sb[0] = 3;
        reg_d1.w = 0;
        if (g_p1_ship_type != 0) {
            reg_d1.w = 1;
        }
        ENTITY(reg_a6)->y.h = (u16) reg_d1.h[0];
        reg_d0.w = 0;
        ship_palettes_load();
        reg_d0.w = 0;
        player_panel_show_unless_step_4();
    }
    text_layer_clear();
    reg_a0 = (u8 *)g_default_text_palette;
    reg_d0.w = 0;
    text_palette_load();
    reg_a0 = (u8 *)settings_notice_fade_palettes_at_18;
    reg_d0.w = 2;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_opening_palettes[0];
    reg_d0.w = 0x18;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_opening_palettes[1];
    reg_d0.w = 0x19;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_opening_palettes[2];
    reg_d0.w = 0x1B;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_opening_palettes[3];
    reg_d0.w = 0x1A;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_opening_palettes[4];
    reg_d0.w = 0x1C;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_panel_palettes[0];
    reg_d0.w = 0x12;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_panel_palettes[3];
    reg_d0.w = 0x13;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_panel_palettes[7];
    reg_d0.w = 0x14;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_panel_palettes[4];
    reg_d0.w = 0x10;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_panel_palettes[1];
    reg_d0.w = 0x15;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_panel_palettes[6];
    reg_d0.w = 0x16;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_panel_palettes[5];
    reg_d0.w = 0x17;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_panel_palettes[2];
    reg_d0.w = 0x11;
    sprite_palette_load();
    if (g_replay_mode == 1) {
        replay_start_state_save(g_recorded_replay.payload.stage_start);
    }
    reg_d0.h[0] = TASK_GAME;
    task_start();
    *(s16 *)(reg_a0 + 4) = 0;
}

void select_step2_task_finish(void) {
    g_select_screen_active = 0;
    task_stop_self();
}


void select_step2_task(void) {
    u8 temp_a0;
    u8 temp_a0_2;
    u8 temp_a0_3;
    u8 temp_a0_4;
    u8 temp_a0_5;

    temp_a0 = *(u8 *)(reg_a5 + 3);
    if (temp_a0 == 0) {
        select_step2_task_begin();
        return;
    }
    if (temp_a0 == 2) {
        select_step2_task_finish();
        return;
    }
    *(s8 *)(reg_a5 + 2) = 0;
    reg_a6 = (u8 *)g_ship_select_state;
    reg_d7.w = 1;
    do {
        if (ENTITY(reg_a6)->flags.b[1] != 0) {
            temp_a0_2 = ENTITY(reg_a6)->flags.b[0];
            if (temp_a0_2 == 3) {
                doll_select_start();
                ENTITY(reg_a6)->flags.b[0] = 5U;
            }
            temp_a0_3 = ENTITY(reg_a6)->flags.b[0];
            if (temp_a0_3 == 5) {
                doll_select_confirm();
            }
            temp_a0_4 = ENTITY(reg_a6)->flags.b[0];
            if (temp_a0_4 == 6) {
                select_palettes_load_both();
            }
            temp_a0_5 = ENTITY(reg_a6)->flags.b[0];
            if (temp_a0_5 == 7) {
                select_side_draw();
            }
        }
        reg_a6 += sizeof(ShipSelectPanel);
    } while ((s16)(--reg_d7.h[0]) >= 0);
    reg_d0.w = 3;
    reg_a6 = (u8 *)g_ship_select_state;
    if (ENTITY(reg_a6)->flags.b[1] != 0) {
        reg_d0.h[0] &= 0xFFFE;
        if (ENTITY(reg_a6)->flags.b[0] == 8) {
            reg_d0.h[0] |= 1;
        }
    }
    if (SHIP_SELECT_PANEL(reg_a6)[1].entity.flags.b[1] != 0) {
        reg_d0.h[0] &= 0xFFFD;
        if (SHIP_SELECT_PANEL(reg_a6)[1].entity.flags.b[0] == 8) {
            reg_d0.h[0] |= 2;
        }
    }
    if (reg_d0.h[0] == 3) {
        *(u8 *)(reg_a5 + 3) = 2U;
    }
}

/* .sbss (the compiler lays these out in reverse) */
#ifdef DEATH_LABEL
s32 death_D_0029048C;
#endif
s16 g_departure_ships_started __attribute__((aligned(4)));
s16 g_departure_music_started __attribute__((aligned(4)));
u8 ship_select_palette_pulse_state __attribute__((aligned(4)));
u8 g_ship_select_pulse_finished __attribute__((aligned(4)));

/* .bss (the compiler lays these out in reverse) */
ShipSelectPanel g_ship_select_state[2];
u16 g_ship_select_pulse_source[32];
u16 ship_select_palette_pulse_buffer[32];

#ifdef DDPDOJ_PC
#include "pc_frame_regions.h"

_Static_assert(sizeof(ShipSelectPanel) == 0x70, "ship selection panel stride");
_Static_assert(offsetof(ShipSelectPanel, ship_start_position) == 0x56, "selected ship launch position");

const PcFrameRegion pc_ship_select_regions[] = {
    PC_FRAME_REGION(g_ship_select_state),
    PC_FRAME_REGION(g_ship_select_pulse_source),
    PC_FRAME_REGION(ship_select_palette_pulse_buffer),
    PC_FRAME_REGION(g_departure_ships_started),
    PC_FRAME_REGION(g_departure_music_started),
    PC_FRAME_REGION(ship_select_palette_pulse_state),
    PC_FRAME_REGION(g_ship_select_pulse_finished),
#ifdef DDPDOJ_BONUS_FEATURES
    PC_FRAME_REGION(g_black_label_single_loop),
    PC_FRAME_REGION(round_select_delay),
    PC_FRAME_REGION(round_select_blink),
    PC_FRAME_REGION(round_select_done),
    PC_FRAME_REGION(single_loop_highlighted),
#endif
#ifdef DEATH_LABEL
    PC_FRAME_REGION(death_D_0029048C),
#endif
    { NULL, 0 },
};
#endif
