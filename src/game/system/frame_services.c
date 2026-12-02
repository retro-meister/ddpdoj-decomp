#include "common.h"
#include "coin_slot.h"
#include "task.h"
#include "entity.h"
#include "sdk/ps2sdk.h"

void stage_clear_screen_update(void);

#ifndef DEATH_LABEL
s32 free_play_text_print();
s32 free_play_text_print_p1();
s32 free_play_text_print_p2();
s32 coins_text_print();
s32 coins_text_print_p1();
s32 coins_text_print_p2();
s32 credits_with_coins_text_print();
s32 credits_with_coins_text_print_p1();
s32 credits_with_coins_text_print_p2();
s32 credits_text_print();
s32 credits_text_print_p1();
s32 credits_text_print_p2();
extern u8 g_setting_chute_type;
extern u8 g_setting_coin_mode;

void credit_status_draw(void) {
    reg_d0.w = 0;
    reg_d1.w = 0;
    reg_d0.b[0] = g_setting_coin_mode;
    reg_d1.b[0] = g_setting_chute_type;
    if (reg_d0.h[0] == 0x12) {
        if (reg_d1.b[0] != 1) {
            free_play_text_print();
            return;
        }
        free_play_text_print_p1();
        free_play_text_print_p2();
        return;
    }
    if (reg_d0.h[0] == 0x11) {
        if (reg_d1.b[0] != 1) {
            coins_text_print();
            return;
        }
        coins_text_print_p1();
        coins_text_print_p2();
        return;
    }
    if (((s16) reg_d0.h[0] < 0x11) && ((s16) reg_d0.h[0] >= 9)) {
        if (reg_d1.b[0] != 1) {
            credits_with_coins_text_print();
            return;
        }
        credits_with_coins_text_print_p1();
        credits_with_coins_text_print_p2();
        return;
    }
    if (reg_d1.b[0] != 1) {
        credits_text_print();
        return;
    }
    credits_text_print_p1();
    credits_text_print_p2();
}
#endif

void p1_coins_decrement(void) {
    reg_d0.b[0] = g_p1_coin_balance->credits;
    if (reg_d0.b[0] != 0) {
        g_p1_coin_balance->credits -= 1;
    }
}

void p2_coins_decrement(void) {
    reg_d0.b[0] = g_p2_coin_balance->credits;
    if (reg_d0.b[0] != 0) {
        g_p2_coin_balance->credits -= 1;
    }
}

void p1_credits_subtract(void) {
    reg_d1.b[0] = g_p1_coin_balance->coins;
    reg_d1.b[0] -= reg_d0.b[0];
    if ((s8) reg_d1.b[0] < 0) {
        reg_d1.w = 0;
    }
    g_p1_coin_balance->coins = reg_d1.b[0];
}

void p2_credits_subtract(void) {
    reg_d1.b[0] = g_p2_coin_balance->coins;
    reg_d1.b[0] -= reg_d0.b[0];
    if ((s8) reg_d1.b[0] < 0) {
        reg_d1.w = 0;
    }
    g_p2_coin_balance->coins = reg_d1.b[0];
}

extern s8 g_coin_meter_pending_4;
extern s8 g_coin_meter_pending_3;
extern u8 g_coin_meter_pending_2;
extern u8 g_coin_meter_pending_1;

void coin_counters_pulse(void) {
    g_coin_meter_pending_1 = 1;
    g_coin_meter_pending_2 = 1;
    g_coin_meter_pending_3 = 1;
    g_coin_meter_pending_4 = 1;
}

extern u16 g_frame_mod16;
extern u16 g_frame_mod8;
extern u16 g_frame_mod4;
extern u16 g_frame_mod3;
extern u16 g_frame_mod2;
extern u16 g_game_frame;

void frame_counters_reset(void) {
    g_game_frame = 0;
    g_frame_mod2 = 0;
    g_frame_mod3 = 0;
    g_frame_mod4 = 0;
    g_frame_mod8 = 0;
    g_frame_mod16 = 0;
    rng_cursor = 0;
}

extern s16 test_switch_read_state;
extern s16 g_test_switch_on;

void test_switch_read(void) {
    reg_d0.h[0] = (u16) test_switch_read_state;
    g_test_switch_on = 0;
    if (!(reg_d0.w & 0x80)) {
        g_test_switch_on = 1;
    }
}

s32 slowdown_reset();                            /* extern */
s32 replay_header_clear();                            /* extern */
extern u16 g_select_screen_active;
extern s16 g_test_mode_entered;
extern u16 g_attract_demo_stage;
extern u16 g_attract_demo;
extern s16 frame_counters_init_state;
extern s16 g_debug_build;
extern s16 g_publicity_build;
extern s16 g_location_test_build;
extern u8 g_replay_mode;
extern u8 g_simulation_active;

void frame_counters_init(void) {
    frame_counters_init_state = 0;
    g_game_frame = 0;
    g_frame_mod2 = 0;
    g_frame_mod3 = 0;
    g_frame_mod4 = 0;
    g_frame_mod8 = 0;
    g_frame_mod16 = 0;
    rng_cursor = 0;
    g_location_test_build = 0;
    g_select_screen_active = 0;
    slowdown_reset();
    g_publicity_build = 0;
    g_debug_build = 0;
    g_simulation_active = 0;
    g_replay_mode = 0;
    replay_header_clear();
    g_attract_demo = 0;
    g_attract_demo_stage = 0;
    g_test_mode_entered = 0;
    test_switch_read();
}

extern u16 g_frame_mod16;
extern u16 g_frame_mod8;
extern u16 g_frame_mod4;
extern u16 g_frame_mod3;
extern u16 g_frame_mod2;
extern u16 g_game_frame;

void frame_counters_advance(void) {
    g_game_frame += 1;
    if (g_frame_mod2 & 1) {
        g_frame_mod2 &= 0xFFFE;
    } else {
        g_frame_mod2 |= 1;
    }
    g_frame_mod3 += 1;
    if (g_frame_mod3 == 3) {
        g_frame_mod3 = 0;
    }
    g_frame_mod4 = g_game_frame;
    g_frame_mod8 = g_game_frame;
    g_frame_mod16 = g_game_frame;
    g_frame_mod4 &= 3;
    g_frame_mod8 &= 7;
    g_frame_mod16 &= 0xF;
}
