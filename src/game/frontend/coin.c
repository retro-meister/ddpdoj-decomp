#include "common.h"
#include "coin_slot.h"

#include "arcade_frontend.h"
void credit_display_changed_check_coins(void);
void credit_display_changed_check_side(void);
void credit_display_changed_check_side_coins(u8 arg0);
void credit_display_changed(void);
void credit_display_unchanged(void);
void p1_continue_discount_reset(void);
void p2_continue_discount_reset(void);
void p1_credit_spend(void);
void p2_credit_spend(void);
void credit_spend_accept(void);
void credit_spend_refuse(void);
void coin_slots_clear(void);
void free_play_text_print_at(void);

extern u8 coin_init_table[];
extern u8 coin_init_table_2[];
extern u8 g_p2_displayed_credits;
extern u8 g_p2_displayed_coins;
extern u8 g_p1_displayed_credits;
extern u8 g_p1_displayed_coins;
extern u8 g_credits_per_coin;
extern u8 g_coins_per_credit;
extern u16 g_coin_port_pressed;
extern u16 g_coin_port_previous;
extern u16 g_coin_port_active_bits;
extern s8 g_coin_meter_pending_4;
extern s8 g_coin_meter_pending_3;
extern u8 g_coin_meter_pending_2;
extern u8 g_coin_meter_pending_1;
extern u8 g_coin_meter_frames_left;
extern u8 g_coin_meter_phase;
extern s16 coin_init_state;
extern u8 g_setting_coin_mode;

void coin_init(void) {
    s8 temp_v1;

    reg_a0 = coin_init_table;
    reg_d0.w = 0;
    g_p1_coin_balance->coins = 0;
    g_p1_coin_balance->credits = 0;
    reg_d0.b[0] = g_setting_coin_mode;
    g_p2_coin_balance->coins = 0;
    coin_init_state = 0;
    g_coin_meter_phase = 0;
    g_coin_meter_frames_left = 0;
    g_coin_meter_pending_1 = 0;
    g_coin_meter_pending_2 = 0;
    g_coin_meter_pending_3 = 0;
    g_coin_meter_pending_4 = 0;
    g_coin_port_active_bits = 0;
    g_coin_port_previous = 0;
    g_coin_port_pressed = 0;
    g_p1_displayed_coins = 0;
    g_p1_displayed_credits = 0;
    g_p2_coin_balance->credits = 0;
    g_p2_displayed_coins = 0;
    g_p2_displayed_credits = 0;
    temp_v1 = *(s8 *)(reg_a0 + reg_d0.h[0]);
    reg_a0 = coin_init_table_2;
    g_coins_per_credit = temp_v1;
    g_credits_per_coin = *(s8 *)(reg_a0 + reg_d0.h[0]);
    p1_continue_discount_reset();
    p2_continue_discount_reset();
    coin_slots_clear();
}

extern u8 g_p1_displayed_coins;

void credit_display_changed_check(void) {
    if (reg_d0.h[0] != 0) {
        credit_display_changed_check_side();
        return;
    }
    reg_d0.b[0] = g_p1_coin_balance->coins;
    reg_d1.b[0] = g_p1_displayed_coins;
    if (reg_d0.h[0] == reg_d1.h[0]) {
        credit_display_changed_check_coins();
        return;
    }
    g_p1_displayed_coins = reg_d0.b[0];
    credit_display_changed();
}

extern u8 g_p1_displayed_credits;

void credit_display_changed_check_coins(void) {
    reg_d0.b[0] = g_p1_coin_balance->credits;
    reg_d1.b[0] = g_p1_displayed_credits;
    if (reg_d0.h[0] == reg_d1.h[0]) {
        credit_display_unchanged();
        return;
    }
    g_p1_displayed_credits = reg_d0.b[0];
    credit_display_changed();
}

extern u8 g_p2_displayed_coins;
extern u8 g_setting_chute_type;

void credit_display_changed_check_side(void) {
#ifndef DDPDOJ_PC
    extern void credit_display_changed(u8);
#endif
    reg_d0.b[0] = g_p1_coin_balance->coins;
    if (g_setting_chute_type == 1) {
        reg_d0.b[0] = g_p2_coin_balance->coins;
    }
    reg_d1.b[0] = g_p2_displayed_coins;
    if (reg_d0.h[0] == reg_d1.h[0]) {
        credit_display_changed_check_side_coins(g_p1_coin_balance->coins);
        return;
    }
    g_p2_displayed_coins = reg_d0.b[0];
#ifdef DDPDOJ_PC
    credit_display_changed();
#else
    credit_display_changed(g_p1_coin_balance->coins);
#endif
}

extern u8 g_p2_displayed_credits;

void credit_display_changed_check_side_coins(u8 arg0) {
#ifndef DDPDOJ_PC
    extern void credit_display_unchanged(u8);
    extern void credit_display_changed(u8);
#endif
    reg_d0.b[0] = g_p1_coin_balance->credits;
    if (g_setting_chute_type == 1) {
        reg_d0.b[0] = g_p2_coin_balance->credits;
    }
    reg_d1.b[0] = g_p2_displayed_credits;
    if (reg_d0.h[0] == reg_d1.h[0]) {
#ifdef DDPDOJ_PC
        credit_display_unchanged();
#else
        credit_display_unchanged(g_p1_coin_balance->credits);
#endif
        return;
    }
    g_p2_displayed_credits = reg_d0.b[0];
#ifdef DDPDOJ_PC
    credit_display_changed();
#else
    credit_display_changed(g_p1_coin_balance->credits);
#endif
}

void credit_display_changed() {
    (*(u8 *)&cond_flag) = 1;
}

void credit_display_unchanged() {
    (*(u8 *)&cond_flag) = 0;
}

extern u8 g_coins_per_credit;

void credits_get(void) {
    reg_d0.b[0] = g_setting_coin_mode;
    if (reg_d0.b[0] == 0x12) {
        reg_d0.w = 0;
        reg_d1.w = 0;
    } else if (reg_d0.b[0] == 0x11) {
        reg_d0.w = 0;
        reg_d1.w = 0;
        reg_d0.b[0] = g_p1_coin_balance->start_price;
        reg_d1.b[0] = g_p1_coin_balance->coins;
    } else {
        reg_d0.w = 0;
        reg_d1.w = 0;
        reg_d0.b[0] = g_coins_per_credit;
        reg_d1.b[0] = g_p1_coin_balance->coins;
    }
}


void coins_get(void) {
    reg_d0.b[0] = g_setting_coin_mode;
    if (reg_d0.b[0] == 0x12) {
        reg_d0.w = 0;
        reg_d1.w = 0;
        return;
    }
    if (reg_d0.b[0] == 0x11) {
        reg_d0.w = 0;
        reg_d1.w = 0;
        if (g_setting_chute_type != 1) {
            reg_d0.b[0] = g_p2_coin_balance->start_price;
            reg_d1.b[0] = g_p1_coin_balance->coins;
            return;
        }
        reg_d0.b[0] = g_p2_coin_balance->start_price;
        reg_d1.b[0] = g_p2_coin_balance->coins;
        return;
    }
    reg_d0.w = 0;
    reg_d1.w = 0;
    if (g_setting_chute_type != 1) {
        reg_d0.b[0] = g_coins_per_credit;
        reg_d1.b[0] = g_p1_coin_balance->coins;
        return;
    }
    reg_d0.b[0] = g_coins_per_credit;
    reg_d1.b[0] = g_p2_coin_balance->coins;
}

extern u8 g_coin_meter_pending_2;
extern u8 g_coin_meter_pending_1;

void coin_counter_pulses_take(void) {
    reg_d0.w = 0;
    if (g_coin_meter_pending_1 != 0) {
        g_coin_meter_pending_1 -= 1;
        reg_d0.h[0] |= 1;
    }
    if (g_coin_meter_pending_2 != 0) {
        g_coin_meter_pending_2 -= 1;
        reg_d0.h[0] |= 2;
    }
    if ((u8)g_coin_meter_pending_3 != 0) {
        (*(u8 *)&g_coin_meter_pending_3) -= 1;
        reg_d0.h[0] |= 4;
    }
    if ((u8)g_coin_meter_pending_4 != 0) {
        (*(u8 *)&g_coin_meter_pending_4) -= 1;
        reg_d0.h[0] |= 8;
    }
    if (reg_d0.h[0] != 0) {
        cond_flag = 1;
        return;
    }
    cond_flag = 0;
}

void p1_credits_get(void) {
    reg_d0.b[0] = g_setting_coin_mode;
    if (reg_d0.b[0] == 0x12) {
        reg_d0.w = 0;
        reg_d1.w = 0;
        return;
    }
    reg_d0.w = 0;
    reg_d1.w = 0;
    reg_d0.b[0] = g_p1_coin_balance->credits;
    reg_d1.b[0] = g_p2_coin_balance->credits;
}

void p2_credits_get(void) {
    reg_d0.b[0] = g_setting_coin_mode;
    if (reg_d0.b[0] == 0x12) {
        reg_d0.w = 0;
        reg_d1.w = 0;
        return;
    }
    reg_d0.w = 0;
    reg_d1.w = 0;
    reg_d0.b[0] = g_p1_coin_balance->coins;
    reg_d1.b[0] = g_p2_coin_balance->coins;
}


void p1_continue_discount_reset(void) {
    g_p1_coin_balance->start_price = 2;
}

void p2_continue_discount_reset(void) {
    g_p2_coin_balance->start_price = 2;
}


void p1_credit_spend_one(void) {
    reg_d3.sw = 1;
    p1_credit_spend();
}

s32 p1_coins_decrement();
s32 p1_credits_subtract();

void p1_credit_spend(void) {
    reg_d0.b[0] = g_setting_coin_mode;
    if (reg_d0.b[0] == 0x12) {
        credit_spend_accept();
        return;
    }
    if (reg_d0.b[0] == 0x11) {
        p2_credits_get();
        reg_d2.w = 0;
        reg_d2.b[0] = g_p1_coin_balance->start_price;
        if ((s16)(reg_d2.h[0]) > (s16) reg_d0.h[0]) {
            credit_spend_refuse();
            return;
        }
        if (reg_d3.h[0] == 0) {
            credit_spend_accept();
            return;
        }
        reg_d0.h[0] = reg_d2.h[0];
        g_p1_coin_balance->start_price = 1;
        p1_credits_subtract();
        credit_spend_accept();
        return;
    }
    p1_credits_get();
    if (reg_d0.h[0] == 0) {
        credit_spend_refuse();
        return;
    }
    if (reg_d3.h[0] == 0) {
        credit_spend_accept();
        return;
    }
    p1_coins_decrement();
    credit_spend_accept();
}


void p2_credit_spend_one(void) {
    reg_d3.sw = 1;
    p2_credit_spend();
}

s32 p2_coins_decrement();
s32 p2_credits_subtract();

void p2_credit_spend(void) {
    reg_d0.b[0] = g_setting_coin_mode;
    if (reg_d0.b[0] == 0x12) {
        credit_spend_accept();
        return;
    }
    reg_d1.b[0] = g_setting_chute_type;
    if (reg_d1.b[0] != 1) {
        if (reg_d0.b[0] == 0x11) {
            p2_credits_get();
            reg_d2.w = 0;
            reg_d2.b[0] = g_p2_coin_balance->start_price;
            if ((s16)(reg_d2.h[0]) > (s16) reg_d0.h[0]) {
                credit_spend_refuse();
                return;
            }
            if (reg_d3.h[0] == 0) {
                credit_spend_accept();
                return;
            }
            reg_d0.h[0] = reg_d2.h[0];
            g_p2_coin_balance->start_price = 1;
            p1_credits_subtract();
            credit_spend_accept();
            return;
        }
        p1_credits_get();
        if (reg_d0.h[0] == 0) {
            credit_spend_refuse();
            return;
        }
        if (reg_d3.h[0] == 0) {
            credit_spend_accept();
            return;
        }
        p1_coins_decrement();
        credit_spend_accept();
        return;
    }
    if (reg_d0.b[0] == 0x11) {
        p2_credits_get();
        reg_d2.w = 0;
        reg_d2.b[0] = g_p2_coin_balance->start_price;
        if ((s16)(reg_d2.h[0]) > (s16) reg_d1.h[0]) {
            credit_spend_refuse();
            return;
        }
        if (reg_d3.h[0] == 0) {
            credit_spend_accept();
            return;
        }
        reg_d0.h[0] = reg_d2.h[0];
        g_p2_coin_balance->start_price = 1;
        p2_credits_subtract();
        credit_spend_accept();
        return;
    }
    p1_credits_get();
    if (reg_d1.h[0] == 0) {
        credit_spend_refuse();
        return;
    }
    if (reg_d3.h[0] == 0) {
        credit_spend_accept();
        return;
    }
    p2_coins_decrement();
    credit_spend_accept();
}

void credit_spend_accept(void) {
    (*(u8 *)&cond_flag) = 0;
}

void credit_spend_refuse(void) {
    (*(u8 *)&cond_flag) = 1;
}

extern u8 g_credits_per_coin;

void coin_to_credit(void) {
    u32 s0;
    u32 s1;

    s0 = reg_d0.w;
    s1 = reg_d1.w;
    reg_d0.b[0] = ((CoinBalance *)reg_a0)->signed_credits;
    if (reg_d0.b[0] == 9) goto finish_coin_conversion;
    reg_d0.b[0] = g_setting_coin_mode;
    if (reg_d0.b[0] == 0x12) goto finish_coin_conversion;
    if (reg_d0.b[0] == 0x11) {
        ((CoinBalance *)reg_a0)->signed_coins += 1;
        if (((CoinBalance *)reg_a0)->signed_coins > 9) {
            ((CoinBalance *)reg_a0)->signed_coins = 9;
        }
    }
    if ((s8)reg_d0.b[0] >= 9 && (s8)reg_d0.b[0] < 0x11) {
        ((CoinBalance *)reg_a0)->signed_coins += 1;
        reg_d1.b[0] = g_coins_per_credit;
        if (((CoinBalance *)reg_a0)->signed_coins == reg_d1.b[0]) {
            ((CoinBalance *)reg_a0)->signed_coins = 0;
            ((CoinBalance *)reg_a0)->signed_credits += 1;
            if (((CoinBalance *)reg_a0)->signed_credits > 9) {
                ((CoinBalance *)reg_a0)->signed_credits = 9;
            }
        }
    }
    if (0 <= (s8)reg_d0.b[0] && (s8)reg_d0.b[0] < 9) {
        reg_d1.b[0] = g_credits_per_coin;
        ((CoinBalance *)reg_a0)->signed_credits += (s8)reg_d1.b[0];
        if (((CoinBalance *)reg_a0)->signed_credits > 9) {
            ((CoinBalance *)reg_a0)->signed_credits = 9;
        }
    }
finish_coin_conversion:
    reg_d1.w = s1;
    reg_d0.w = s0;
}

void coin_slots_clear(void) {
    reg_a0 = (u8 *)g_coin_slot_1;
    reg_d0.w = 1;
    do {
        ((CoinSlot *)reg_a0)->pulse.phase = 0;
        ((CoinSlot *)reg_a0)->pulse.unread_00 = 0;
        ((CoinSlot *)reg_a0)->pulse.held_frames = 0;
        ((CoinSlot *)reg_a0)->result.status = 0;
        reg_a0 = (u8 *)g_coin_slot_2;
    } while ((s16)(--reg_d0.h[0]) >= 0);
}

extern u16 g_arcade_coin_port;
extern u8 g_stage_load_state;

void coin_update(void) {
    u8 *sa0, *sa1, *sa2, *sa3, *sa4, *sa5, *sa6;
    u32 sd0, sd1, sd2, sd3, sd4, sd5, sd6, sd7;
    u8 v;
    u16 c;
    u32 count;

    if (g_stage_load_state != 0) return;
    if (g_setting_coin_mode == 0x12) return;
    sd0 = reg_d0.w;
    sd1 = reg_d1.w;
    sd2 = reg_d2.w;
    sd3 = reg_d3.w;
    sd4 = reg_d4.w;
    sd5 = reg_d5.w;
    sd6 = reg_d6.w;
    sd7 = reg_d7.w;
    sa0 = reg_a0;
    sa1 = reg_a1;
    sa2 = reg_a2;
    sa3 = reg_a3;
    sa4 = reg_a4;
    sa5 = reg_a5;
    sa6 = reg_a6;
    reg_a0 = (u8 *)&g_arcade_coin_port;
    reg_d0.h[0] = *(u16 *)reg_a0;
    reg_a0 = (u8 *)g_coin_slot_1;
    reg_d7.w = 1;
    reg_d0.h[0] = ~(s16)reg_d0.h[0];
read_slot:
    v = ((CoinSlot *)reg_a0)->pulse.phase;
    if (v != 0) goto check_held;
    if ((reg_d0.w & 1) == 0) goto advance_slot;
    ((CoinSlot *)reg_a0)->pulse.phase = 1;
    ((CoinSlot *)reg_a0)->result.status = 0;
    ((CoinSlot *)reg_a0)->pulse.held_frames = 1;
    goto advance_slot;
check_held:
    if (v != 1) goto check_release;
    if ((reg_d0.w & 1) == 0) goto wait_for_release;
    c = ((CoinSlot *)reg_a0)->pulse.held_frames;
    if (c == 0xFFFF) goto advance_slot;
    ((CoinSlot *)reg_a0)->pulse.held_frames = c + 1;
    goto advance_slot;
wait_for_release:
    ((CoinSlot *)reg_a0)->pulse.phase = 2;
    goto advance_slot;
check_release:
    if (v != 2) goto advance_slot;
    if (reg_d0.w & 1) goto resume_count;
    ((CoinSlot *)reg_a0)->pulse.phase = 0;
    reg_d1.h[0] = ((CoinSlot *)reg_a0)->pulse.held_frames;
    ((CoinSlot *)reg_a0)->pulse.held_frames = 0;
    if ((s16)reg_d1.h[0] < 3) goto reject_pulse;
    if ((s16)reg_d1.h[0] >= 0x27) goto reject_pulse;
    ((CoinSlot *)reg_a0)->result.status = 0x80;
    goto advance_slot;
reject_pulse:
    ((CoinSlot *)reg_a0)->result.status = 1;
    goto advance_slot;
resume_count:
    ((CoinSlot *)reg_a0)->pulse.phase = 1;
advance_slot:
    if (reg_d0.h[0] & 1) {
        reg_d0.h[0] = (s32)(reg_d0.h[0] & 0xFFFF) >> 1;
        reg_d0.h[0] |= 0x8000;
    } else {
        reg_d0.h[0] = (s32)(reg_d0.h[0] & 0xFFFF) >> 1;
    }
    reg_a0 = (u8 *)g_coin_slot_2;
    count = reg_d7.h[0] - 1;
    reg_d7.h[0] = count;
    if (((s64)((s64)(count & 0xFFFF) << 0x30) >> 0x30) >= 0) goto read_slot;
    reg_d0.w = sd0;
    reg_d1.w = sd1;
    reg_d2.w = sd2;
    reg_d3.w = sd3;
    reg_d4.w = sd4;
    reg_d5.w = sd5;
    reg_d6.w = sd6;
    reg_d7.w = sd7;
    reg_a0 = sa0;
    reg_a1 = sa1;
    reg_a2 = sa2;
    reg_a3 = sa3;
    reg_a4 = sa4;
    reg_a5 = sa5;
    reg_a6 = sa6;
}


void coin_slots_take(void) {
    reg_d1.w = 0;
    if (g_coin_slot_1[0].result.status == 0x80) {
        g_coin_slot_1[0].result.status = 0;
        reg_d1.h[0] |= 1;
    }
    if (g_coin_slot_2[0].result.status == 0x80) {
        g_coin_slot_2[0].result.status = 0;
        reg_d1.h[0] |= 2;
    }
}

void sfx_coin(void);
extern u16 g_coin_port_pressed;
extern u16 g_coin_port_previous;
extern u16 g_coin_port_active_bits;
extern u8 g_coin_meter_frames_left;
extern u8 g_coin_meter_phase;
extern u16 coin_inputs_update_state;

void coin_inputs_update(void) {
    if (g_stage_load_state != 0) return;
    if (g_setting_coin_mode == 0x12) return;
    reg_a0 = (u8 *)&(*(u16 *)&g_arcade_coin_port);
    reg_d0.h[0] = *(u16 *)reg_a0;
    reg_d1.h[0] = g_coin_port_previous;
    g_coin_port_previous = reg_d0.h[0];
    reg_d0.h[0] = ~(s16)reg_d0.h[0];
    g_coin_port_active_bits = reg_d0.h[0];
    reg_d1.h[0] &= reg_d0.h[0];
    reg_d1.h[0] &= 0xE0;
    g_coin_port_pressed = reg_d1.h[0];
    coin_slots_take();
    reg_d1.h[0] |= g_coin_port_pressed;
    if (reg_d1.h[0] & 0x20) {
        sfx_coin();
        reg_a0 = (u8 *)g_p1_coin_balance;
        coin_to_credit();
        return;
    }
    if (reg_d1.w & 1) {
        sfx_coin();
        reg_a0 = (u8 *)g_p1_coin_balance;
        coin_to_credit();
        reg_d0.b[0] = g_setting_coin_mode;
        if (reg_d0.b[0] != 0x12) {
            g_coin_meter_pending_1 += 1;
        }
    }
    if (reg_d1.w & 2) {
        sfx_coin();
        reg_a0 = (u8 *)g_p2_coin_balance;
        reg_d0.b[0] = g_setting_chute_type;
        if (reg_d0.b[0] != 1) {
            reg_a0 = (u8 *)g_p1_coin_balance;
        }
        coin_to_credit();
        reg_d0.b[0] = g_setting_coin_mode;
        if (reg_d0.b[0] != 0x12) {
            g_coin_meter_pending_2 += 1;
        }
    }
    reg_a0 = (u8 *)&coin_inputs_update_state;
    if (g_coin_meter_phase == 0) {
        coin_counter_pulses_take();
        if (cond_flag != 0) {
            reg_d1.b[0] = g_setting_chute_type;
            if (reg_d1.b[0] != 0) {
                *(u16 *)reg_a0 = reg_d0.h[0];
            } else {
                *(u16 *)reg_a0 = 0xF;
            }
            g_coin_meter_frames_left = 6;
            g_coin_meter_phase = 1;
        }
    } else if (g_coin_meter_phase == 1) {
        g_coin_meter_frames_left -= 1;
        if (g_coin_meter_frames_left == 0) {
            *(u16 *)reg_a0 = 0;
            g_coin_meter_frames_left = 6;
            g_coin_meter_phase = 2;
        }
    } else if (g_coin_meter_phase == 2) {
        g_coin_meter_frames_left -= 1;
        if (g_coin_meter_frames_left == 0) {
            g_coin_meter_phase = 0;
        }
    }
}

s32 text_layer_put();

void text_layer_put_hex_digit(void) {
    u32 temp_s0;
    u32 temp_s1;
    u32 temp_s2;
    u32 temp_s3;
    u32 temp_s4;

    temp_s0 = reg_d0.w;
    temp_s1 = reg_d1.w;
    temp_s2 = reg_d2.w;
    temp_s3 = reg_d3.w;
    temp_s4 = reg_d4.w;
    reg_d4.w &= 0xF;
    reg_d5.h[0] = reg_d2.h[0];
    reg_d3.w = 0;
    reg_d2.w = 0;
    if ((s8) reg_d4.b[0] >= 0xA) {
        reg_d4.h[0] += 7;
    }
    reg_d4.h[0] += 0x30;
    reg_tmp4.h[0] = reg_d4.h[0];
    reg_d4.h[0] = reg_d5.h[0];
    reg_d4.h[1] = reg_tmp4.h[0];
    text_layer_put();
    reg_d0.w = temp_s0;
    reg_d1.w = temp_s1;
    reg_d2.w = temp_s2;
    reg_d3.w = temp_s3;
    reg_d4.w = temp_s4;
}

#ifndef DEATH_LABEL
extern char coin_text_free_play[];

void free_play_text_print(void) {
    reg_d0.h[0] = 10;
    reg_d1.h[0] = 3;
    reg_a0 = (u8 *)coin_text_free_play;
    reg_d2.sh[0] = 0;
    text_layer_print();
}
#endif

#ifndef DEATH_LABEL

void free_play_text_print_p1(void) {
    reg_d0.h[0] = 3;
    reg_d1.h[0] = 3;
    free_play_text_print_at();
}
#endif

#ifndef DEATH_LABEL
void free_play_text_print_p2(void) {
    reg_d0.h[0] = 0x11;
    reg_d1.h[0] = 0x3;
    free_play_text_print_at();
}
#endif

#ifndef DEATH_LABEL
void free_play_text_print_at(void) {
    reg_d2.sh[0] = 0;
    reg_a0 = (u8 *)coin_text_free_play;
    text_layer_print();
}
#endif

#ifndef DEATH_LABEL
extern s32 coin_text_coins;

void coins_text_print(void) {
    reg_d0.h[0] = 0xB;
    reg_d1.h[0] = 3;
    reg_a0 = &(*(u8 *)&coin_text_coins);
    reg_d2.h[0] = 0;
    text_layer_print();
    reg_d0.h[0] += 6;
    reg_d4.b[0] = g_p1_coin_balance->coins;
    reg_d4.b[0] += g_p2_coin_balance->coins;
    text_layer_put_hex_digit();
}
#endif

#ifndef DEATH_LABEL
extern s32 coin_text_coins;

void coins_text_print_p1(void) {
    reg_d0.h[0] = 4;
    reg_d1.h[0] = 3;
    reg_a0 = (u8 *)(&coin_text_coins);
    reg_d2.h[0] = 0;
    text_layer_print();
    reg_d0.h[0] += 6;
    reg_d4.b[0] = g_p1_coin_balance->coins;
    text_layer_put_hex_digit();
}
#endif

#ifndef DEATH_LABEL
void coins_text_print_p2(void) {
    reg_d0.h[0] = 0x12;
    reg_d1.h[0] = 3;
    reg_a0 = (u8 *)(&coin_text_coins);
    reg_d2.h[0] = 0;
    text_layer_print();
    reg_d0.h[0] += 6;
    reg_d4.b[0] = g_p2_coin_balance->coins;
    text_layer_put_hex_digit();
}
#endif

#ifndef DEATH_LABEL
extern u8 coin_text_credits_with_coins[];

void credits_with_coins_text_print(void) {
    reg_d0.h[0] = 7;
    reg_d1.h[0] = 3;
    reg_d2.h[0] = 0;
    reg_a0 = (u8 *)coin_text_credits_with_coins;
    text_layer_print();
    reg_d0.h[0] += 0xC;
    reg_d4.b[0] = g_coins_per_credit;
    text_layer_put_hex_digit();
    reg_d0.h[0] -= 2;
    reg_d4.b[0] = g_p1_coin_balance->coins;
    reg_d4.b[0] += g_p2_coin_balance->coins;
    text_layer_put_hex_digit();
    reg_d0.h[0] -= 2;
    reg_d4.b[0] = g_p1_coin_balance->credits;
    text_layer_put_hex_digit();
}
#endif

#ifndef DEATH_LABEL
extern s32 coin_text_credits_short;
extern s32 coin_text_coins_frame;

void credits_with_coins_text_print_p1(void) {
    reg_d0.h[0] = 3;
    reg_d1.h[0] = 4;
    reg_a0 = (u8 *)(&coin_text_credits_short);
    reg_d2.h[0] = 0;
    text_layer_print();
    reg_a0 = (u8 *)(&coin_text_coins_frame);
    reg_d1.h[0] = 3;
    text_layer_print();
    reg_d0.h[0] += 5;
    reg_d4.b[0] = g_coins_per_credit;
    text_layer_put_hex_digit();
    reg_d0.h[0] -= 2;
    reg_d4.b[0] = g_p1_coin_balance->coins;
    text_layer_put_hex_digit();
    reg_d0.h[0] -= 2;
    reg_d4.b[0] = g_p1_coin_balance->credits;
    text_layer_put_hex_digit();
}
#endif

#ifndef DEATH_LABEL
void credits_with_coins_text_print_p2(void) {
    reg_d0.h[0] = 0x11;
    reg_d1.h[0] = 4;
    reg_a0 = (u8 *)(&coin_text_credits_short);
    reg_d2.h[0] = 0;
    text_layer_print();
    reg_a0 = (u8 *)(&coin_text_coins_frame);
    reg_d1.h[0] = 3;
    text_layer_print();
    reg_d0.h[0] += 5;
    reg_d4.b[0] = g_coins_per_credit;
    text_layer_put_hex_digit();
    reg_d0.h[0] -= 2;
    reg_d4.b[0] = g_p2_coin_balance->coins;
    text_layer_put_hex_digit();
    reg_d0.h[0] -= 2;
    reg_d4.b[0] = g_p2_coin_balance->credits;
    text_layer_put_hex_digit();
}
#endif

#ifndef DEATH_LABEL
extern s32 coin_text_credits[];

void credits_text_print(void) {
    reg_d0.h[0] = 0xA;
    reg_d1.h[0] = 3;
    reg_d2.h[0] = 0;
    reg_a0 = (u8 *)coin_text_credits;
    text_layer_print();
    reg_d0.h[0] += 8;
    reg_d4.b[0] = g_p1_coin_balance->credits;
    text_layer_put_hex_digit();
}
#endif

#ifndef DEATH_LABEL
void credits_text_print_p1(void) {
    reg_d0.h[0] = 3;
    reg_a0 = (u8 *)coin_text_credits;
    reg_d1.h[0] = 3;
    reg_d2.h[0] = 0;
    text_layer_print();
    reg_d0.h[0] += 8;
    reg_d4.b[0] = g_p1_coin_balance->credits;
    text_layer_put_hex_digit();
}
#endif

#ifndef DEATH_LABEL
void credits_text_print_p2(void) {
    reg_d0.h[0] = 0x11;
    reg_d1.h[0] = 3;
    reg_d2.h[0] = 0;
    reg_a0 = (u8 *)coin_text_credits;
    text_layer_print();
    reg_d0.h[0] += 8;
    reg_d4.b[0] = g_p2_coin_balance->credits;
    text_layer_put_hex_digit();
}
#endif
