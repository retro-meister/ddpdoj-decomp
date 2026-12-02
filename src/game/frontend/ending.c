#include "fade.h"
#include "player_tables.h"
#include "spare_entities.h"
#include "common.h"
#include "black_label.h"
#include "enemy.h"
#include "ending_data.h"
#include "player.h"
#include "task.h"
#include "entity.h"
#include "sdk/ps2sdk.h"

#include "arcade_frontend.h"

#define ENDING_STATE ((EndingSequence *)reg_a6)

void ending_text_script_event(void);
void ending_task_reset(void);

void p1_hyper_state_clear_for_ending(void);
void p2_hyper_state_clear_for_ending(void);
void hyper_ready_displays_reset(void);
void p1_hyper_end(void);
void p2_hyper_end(void);
extern ShipBombStock power_style_bomb_stock[];
extern u16 g_p2_loop2_extend_ok;
extern u16 g_p1_loop2_extend_ok;
extern u16 g_p2_bombs_used;
extern u16 g_p1_bombs_used;
extern u16 g_p2_death_count;
extern u16 g_p1_death_count;
extern u8 g_game_mode;
extern u8 g_setting_loop_count;
extern u16 g_boss_hyper_wait;
extern u16 g_p2_hyper_active;
extern u16 g_p1_hyper_active;
extern u16 g_p2_score_digits;
extern u16 g_p1_score_digits;
extern u16 g_p1_lives;
extern u16 g_loop;
extern u16 g_two_player_seen;
extern u16 g_bee_value_step;

void ending_second_loop_check(void) {
    if (g_setting_loop_count != 0) goto block_1;
    if (g_game_mode == 1) goto block_1;
#ifdef DEATH_LABEL
    if (g_game_mode == 2) goto block_1;
#endif
    if (g_loop != 0) goto block_1;
#ifdef DDPDOJ_BONUS_FEATURES
    if (g_black_label_active) {
        extern u16 g_p1_hyper_total, g_p2_hyper_total;
        if (g_black_label_single_loop) goto block_1;
        g_p1_hyper_total = g_p2_hyper_total = 0;
    }
#endif
    if (g_p1_hyper_active != 0) {
        p1_hyper_end();
        p1_hyper_state_clear_for_ending();
    }
    if (g_p2_hyper_active != 0) {
        p2_hyper_end();
        p2_hyper_state_clear_for_ending();
    }
    if (GAME_RULE(1, 0)) hyper_ready_displays_reset();
    g_boss_hyper_wait = 0;
    if (g_two_player_seen == 3) goto block_1;
    reg_a0 = &(*(u8 *)&g_p1_loop2_extend_ok);
    reg_d0.h[0] = g_bee_value_step;
    reg_a1 = g_player1.bytes;
    reg_d1.h[0] = g_p1_bombs_used;
    reg_d2.h[0] = g_p1_score_digits;
    reg_d3.h[0] = g_p1_death_count;
    if (0 > (s16)g_p1_lives) {
        reg_a0 = &(*(u8 *)&g_p2_loop2_extend_ok);
        reg_d1.h[0] = g_p2_bombs_used;
        reg_a1 = g_player2.bytes;
        reg_d2.h[0] = g_p2_score_digits;
        reg_d3.h[0] = g_p2_death_count;
    }
    if (reg_d2.h[0] != 0) goto block_1;
    if (reg_d3.h[0] == 0 || reg_d1.h[0] == 0) {
        *(s16 *)(reg_a0 + 0) = 1;
    }
    if ((s32)reg_d0.h[0] < 0xC && (s32)reg_d3.h[0] > 2 && (s32)reg_d1.h[0] > 3) {
    block_1:
        cond_flag = 0;
        return;
    }
#ifdef DDPDOJ_BONUS_FEATURES
    if (g_black_label_active) {
        cond_flag = 1;
        return;
    }
#endif
    reg_d0.h[0] = *(u16 *)(reg_a1 + 0x5A);
    reg_a0 = (u8 *)power_style_bomb_stock;
    reg_d0.h[0] -= 2;
    reg_a0 += reg_d0.h[0];
    *(u8 *)(reg_a1 + 0x25) = *(u8 *)(reg_a0 + 1);
    *(u8 *)(reg_a1 + 0x24) = *(u8 *)(reg_a0 + 0);
    cond_flag = 1;
    reg_a0 += 2;
}

s32 stage_load_step();
s32 disc_notice_begin();
s32 disc_notice_end();
extern u8 g_stage_load_state;
extern s16 g_loaded_stage;
extern u16 g_stage;
extern s8 g_cd_async_state;
extern s8 g_cd_async_busy;

void ending_finish(void) {
    u16 temp_a0;

    temp_a0 = g_ending.sequence.finish_phase;
    if (temp_a0 != 0) {
        if (temp_a0 == 1) {
            switch (g_ending.sequence.loop_choice) { case 0: break; default:
                g_ending.sequence.finish_phase = 0;
                ending_task_reset();
                return;
            }
            g_cd_async_busy = 1;
            g_ending.sequence.finish_phase = 2;
            g_stage_load_state = 0;
            g_cd_async_state = 0;
            disc_notice_begin(temp_a0);
            goto check_stage_load;
        }
check_stage_load:
        if (g_ending.sequence.finish_phase == 2) {
            g_stage = 0;
            stage_load_step(g_ending.sequence.finish_phase);
            if (g_loaded_stage == g_stage) {
                g_loop = 1;
                g_ending.sequence.finish_phase = 0;
                disc_notice_end(g_loaded_stage);
                reg_d0.h[0] = 0x11;
                task_start();
                task_stop_self();
            }
        }
    } else {
        ENDING_STATE->player_index += 1;
        reg_d0.h[0] = ENDING_STATE->player_index;
        if (ENDING_STATE->player_count != reg_d0.h[0]) {
            ending_task_reset();
            return;
        }
        reg_d0.h[0] = TASK_CREDITS;
        task_start();
        task_stop_self();
    }
}


void picture_change_reset(void) {
    g_ending.sequence.picture_phase = 0;
    g_ending.sequence.requested_picture = 0;
    g_ending.sequence.palette_group = 0;
    g_ending.sequence.picture_fade = 0;
}

#ifndef DEATH_LABEL

void picture_change_request(void) {
    if (g_ending.sequence.picture_phase == 0) {
        g_ending.sequence.picture_phase = 1;
        g_ending.sequence.requested_picture = reg_d0.h[0];
        g_ending.sequence.palette_group = reg_d1.h[0];
    }
}
#endif

#ifndef DEATH_LABEL
s32 fade_in();
extern EndingPictureBlackFade *picture_change_update_table[];

void picture_change_update(void) {
    if (g_ending.sequence.picture_phase == 0) goto picture_update_done;
    if (g_ending.sequence.picture_phase != 1) goto wait_for_black;
    if (g_ending.sequence.picture == 0) goto select_picture;
    reg_a0 = (u8 *)picture_change_update_table;
    reg_d0.h[0] = g_ending.sequence.palette_group;
    reg_d0.h[0] += reg_d0.h[0];
    reg_d0.h[0] += reg_d0.h[0];
    reg_a0 += ENDING_POINTER_OFFSET(reg_d0.h[0]);
    reg_a0 = *(u8 **)reg_a0;
    fade_to_black();
    g_ending.sequence.picture_fade = reg_d0.w;
    g_ending.sequence.picture_phase = 2;
wait_for_black:
    if (g_ending.sequence.picture_phase != 2) goto start_picture_fade;
    reg_d0.w = g_ending.sequence.picture_fade;
    fade_is_running();
    if (cond_flag != 0) goto start_picture_fade;
    fade_release();
select_picture:
    g_ending.sequence.picture = g_ending.sequence.requested_picture;
    g_ending.sequence.picture_phase = 3;
    if (g_ending.sequence.picture != 0) goto start_picture_fade;
    g_ending.sequence.picture_phase = 0;
start_picture_fade:
    if (g_ending.sequence.picture_phase != 3) goto wait_for_picture;
    reg_a0 = (u8 *)ending_picture_fades.groups;
    reg_d0.h[0] = g_ending.sequence.palette_group;
    reg_d0.h[0] += reg_d0.h[0];
    reg_d0.h[0] += reg_d0.h[0];
    reg_a0 += ENDING_POINTER_OFFSET(reg_d0.h[0]);
    reg_a0 = *(u8 **)reg_a0;
    fade_in();
    g_ending.sequence.picture_fade = reg_d0.w;
    g_ending.sequence.picture_phase = 4;
wait_for_picture:
    if (g_ending.sequence.picture_phase != 4) goto picture_update_done;
    reg_d0.w = g_ending.sequence.picture_fade;
    fade_is_running();
    if (cond_flag != 0) goto picture_update_done;
    fade_release();
    g_ending.sequence.picture_phase = 0;
picture_update_done:
    return;
}
#endif

extern Reg32 reg_d0;

void ending_mode_set(void) {
    reg_a6 = (u8 *)&g_ending.sequence;
    ENDING_STATE->mode = reg_d0.h[0];
    ENDING_STATE->phase = 0;
}

extern u8 ending_fade_in_table_at_4[];

void ending_text_lines_clear(void) {
    reg_a3 = (u8 *)g_enemy_entity_pools.spare.ending_glyphs;
    reg_d7.h[0] = 0xC7;
    do {
        ((EndingGlyph *)reg_a3)->sprite_high = 0;
        ((EndingGlyph *)reg_a3)->sprite_low = 0;
        ((EndingGlyph *)reg_a3)->position_high = 0;
        ((EndingGlyph *)reg_a3)->position_low = 0;
        reg_a3 += sizeof(EndingGlyph);
    } while ((s16)(--reg_d7.h[0]) >= 0);
    g_ending.sequence.text_offset = 0;
    reg_a0 = ending_fade_in_table_at_4;
    g_ending.sequence.glyph_delay.pair = 0;
    reg_d0.h[0] = 0;
    g_ending.sequence.pause_frames = 0;
    g_ending.sequence.text_fade = 0;
    g_ending.sequence.glyph_position.w = 0;
    sprite_palette_load();
}

#ifndef DEATH_LABEL

#ifdef DDPDOJ_BONUS_FEATURES
static u16 ending_glyph_priority[200];
void sprite_draw_layer2_keep(void);
void sprite_draw_layer3_keep(void);
#endif

void ending_text_lines_draw(void) {
    reg_a3 = (u8 *)g_enemy_entity_pools.spare.ending_glyphs;
    reg_d7.h[0] = 0xC7;
    do {
        reg_d2.h[1] = ((EndingGlyph *)reg_a3)->sprite_high;
        reg_d2.h[0] = ((EndingGlyph *)reg_a3)->sprite_low;
        if (reg_d2.w != 0) {
            reg_d1.h[1] = ((EndingGlyph *)reg_a3)->position_high;
            reg_d1.h[0] = ((EndingGlyph *)reg_a3)->position_low;
            reg_d3.h[0] = 0x410;
            reg_d4.h[0] = 0;
#ifdef DDPDOJ_BONUS_FEATURES
            if (g_black_label_active) {
                if (ending_glyph_priority[reg_d7.h[0]]) sprite_draw_layer2_keep();
                else sprite_draw_layer3_keep();
            } else
#endif
            sprite_draw_keep();
        }
        reg_a3 += sizeof(EndingGlyph);
    } while ((s16)(--reg_d7.h[0]) >= 0);
}
#endif

#ifndef DEATH_LABEL
void ending_text_lines_place(void) {
    u32 tmp;

    reg_a3 = (u8 *)g_enemy_entity_pools.spare.ending_glyphs;
    reg_d7.h[0] = 0xC7;
find_free_glyph:
    reg_tmp.h[1] = ((EndingGlyph *)reg_a3)->sprite_high;
    reg_tmp.h[0] = ((EndingGlyph *)reg_a3)->sprite_low;
    if (reg_tmp.w != 0) goto advance_glyph;
    ((EndingGlyph *)reg_a3)->sprite_high = reg_d0.h[1];
    ((EndingGlyph *)reg_a3)->sprite_low = reg_d0.h[0];
    ((EndingGlyph *)reg_a3)->position_high = reg_d1.h[1];
    ((EndingGlyph *)reg_a3)->position_low = reg_d1.h[0];
#ifdef DDPDOJ_BONUS_FEATURES
    if (g_black_label_active) ending_glyph_priority[reg_d7.h[0]] = reg_d2.h[0];
#endif
    goto placement_done;
advance_glyph:
    reg_a3 += sizeof(EndingGlyph);
    tmp = reg_d7.h[0] - 1;
    reg_d7.h[0] = tmp;
    if (((s64) ((s64) (u16) tmp << 0x30) >> 0x30) >= 0) goto find_free_glyph;
placement_done:
    return;
}
#endif

#ifndef DEATH_LABEL
extern u32 ending_text_script_step_table[];

void ending_text_script_step(void) {
    reg_a2 = reg_a0;
    reg_a2 += g_ending.sequence.text_offset;
    reg_d0.h[0] = *(u16 *) reg_a2;
    reg_a2 += 2;
    if (0 > (s16) reg_d0.h[0]) {
        ending_text_script_event();
        return;
    }
    g_ending.sequence.glyph_delay.frames.remaining -= 1;
    if (0 > (s8) g_ending.sequence.glyph_delay.frames.remaining) goto place_next_glyph;
    cond_flag = 1;
    return;
place_next_glyph:
    g_ending.sequence.glyph_delay.frames.remaining = g_ending.sequence.glyph_delay.frames.interval;
    reg_a1 = (u8 *) ending_text_script_step_table;
    reg_d0.h[0] += reg_d0.h[0];
    reg_d0.h[0] += reg_d0.h[0];
    reg_a1 += reg_d0.h[0];
    reg_d0.w = *(u32 *) reg_a1;
    reg_d1.w = g_ending.sequence.glyph_position.w;
#ifdef DDPDOJ_BONUS_FEATURES
    if (g_black_label_active) reg_d2.w = 0;
#endif
    ending_text_lines_place();
    cond_flag = 1;
    g_ending.sequence.glyph_position.h[0] += 0x400;
    g_ending.sequence.text_offset += 2;
}
#endif

#ifndef DEATH_LABEL

void ending_text_script_event(void) {
    if (reg_d0.h[0] == 0x8000) {
        g_ending.sequence.glyph_delay.pair = *(u16 *)reg_a2;
#ifdef DDPDOJ_BONUS_FEATURES
        {
            extern u8 *ending_mode_doll_a_table_4[];
            if (g_black_label_active && reg_a0 == ending_mode_doll_a_table_4[0]) {
                u16 delay = *(u16 *)reg_a2;
                g_ending.sequence.glyph_delay.pair = delay == 0x4004 ? 0x4002 : (delay & 0xfefe) >> 1;
            }
        }
#endif
        reg_a2 += 2;
        g_ending.sequence.text_offset += 4;
        ending_text_script_step();
    } else if (reg_d0.h[0] == 0x8001) {
        reg_tmp.h[1] = *(u16 *)reg_a2;
        reg_a2 += 2;
        reg_tmp.h[0] = *(u16 *)reg_a2;
        reg_a2 += 2;
        g_ending.sequence.text_offset += 6;
        g_ending.sequence.glyph_position.w = reg_tmp.w;
        ending_text_script_step();
    } else if (reg_d0.h[0] == 0x8002) {
        reg_d1.h[0] = g_ending.sequence.pause_frames;
        if (*(u16 *)reg_a2 == reg_d1.h[0]) {
            g_ending.sequence.pause_frames = 0;
            g_ending.sequence.text_offset += 4;
            ending_text_script_step();
            return;
        }
        g_ending.sequence.pause_frames += 1;
        cond_flag = 1;
    } else if (reg_d0.h[0] == 0x8003) {
        reg_d0.w = g_ending.sequence.text_fade;
        if (reg_d0.w == 0) {
            reg_d0.h[0] = *(u16 *)reg_a2;
            reg_a0 = (u8 *)ending_common.fades;
            reg_d0.h[0] += reg_d0.h[0];
            reg_d0.h[0] += reg_d0.h[0];
            reg_a0 += ENDING_POINTER_OFFSET(reg_d0.h[0]);
            reg_a0 = *(u8 **)reg_a0;
            fade_to_black();
            g_ending.sequence.text_fade = reg_d0.w;
            cond_flag = 1;
            return;
        }
        fade_is_running();
        if (cond_flag != 0) {
            cond_flag = 1;
            return;
        }
        fade_release();
        g_ending.sequence.text_fade = 0;
        g_ending.sequence.text_offset += 4;
        ending_text_script_step();
    } else if (reg_d0.h[0] == 0x8005) {
        reg_d0.h[0] = *(u16 *)reg_a2;
        reg_d1.h[0] = *(u16 *)(reg_a2 + 2);
        picture_change_request();
        g_ending.sequence.text_offset += 6;
        ending_text_script_step();
    } else {
        cond_flag = 0;
    }
}
#endif

s32 layers_clear_all();
s32 sound_stop_effects();
s32 sound_stop_loops();
extern s16 g_ending_started;

void ending_task_begin(void) {
    *(s8 *)(reg_a5 + 3) = 1;
    g_ending_started = 1;
    reg_a0 = (u8 *)&g_ending.sequence;
    memset(&g_ending.sequence, 0, sizeof(EndingSequence));
    reg_a6 = (u8 *)&g_ending.sequence;
    reg_d0.w = 0;
    if (0 > g_player1.record.ship.flags.sh) {
        reg_d0.h[0] += 1;
    }
    if (0 > g_player2.record.ship.flags.sh) {
        reg_d0.h[0] += 1;
    }
    ENDING_STATE->player_count = (u16) reg_d0.h[0];
    g_ending.sequence.picture_delay.pair = 0x101;
    g_ending.sequence.picture_frame = 0;
    layers_clear_all();
    music_stop();
    sound_stop_effects();
    sound_stop_loops();
    ending_task_reset();
    ending_second_loop_check();
    if (cond_flag != 0) {
        reg_d0.w = 4;
        ending_mode_set();
    }
}

extern u16 g_p2_power_style;
extern u16 g_p1_power_style;

void ending_task_reset(void) {
    *(s8 *)(reg_a5 + 3) = 1;
    ending_text_lines_clear();
    picture_change_reset();
    reg_d0.w = 0;
    ending_mode_set();
    g_ending.sequence.picture = 0;
    reg_a6 = (u8 *)&g_ending.sequence;
    if (ENDING_STATE->player_count != 1) goto select_player_in_order;
    reg_d0.h[0] = g_p1_power_style;
    if (0 > g_player1.record.ship.flags.sb[1]) goto select_doll;
    reg_d0.h[0] = g_p2_power_style;
    goto select_doll;
select_player_in_order:
    reg_d0.h[0] = g_p1_power_style;
    if (ENDING_STATE->player_index == 0) goto select_doll;
    reg_d0.h[0] = g_p2_power_style;
select_doll:
    if (reg_d0.h[0] == 2) {
        ENDING_STATE->doll = 0U;
    }
    if (reg_d0.h[0] == 4) {
        ENDING_STATE->doll = 1U;
    }
    if (reg_d0.h[0] == 6) {
        ENDING_STATE->doll = 2U;
    }
    if (ENDING_STATE->player_index != 0) {
        reg_d0.w = 0;
        reg_d0.h[0] = ENDING_STATE->doll;
        reg_d0.h[0] += 1;
        ending_mode_set();
    }
}

typedef void (*Fn)();

#ifdef DEATH_LABEL
void intro_text_update(void);
#endif
extern u32 ending_task_table[];
extern void (*ending_task_table_2[])(void);
extern u8 g_replay_file_finalized;
extern u8 g_stage_jump_state;

void ending_task(void) {
    u8 mode;

    mode = *(u8 *)(reg_a5 + 3);
    if (mode == 0) {
        g_replay_file_finalized = 0;
        g_stage_jump_state = 0xFF;
        ending_task_begin();
        return;
    }
    if (mode == 2) {
        ending_finish();
        return;
    }
    reg_a6 = (u8 *)&g_ending.sequence;
#ifdef DEATH_LABEL
    intro_text_update();
#else
    reg_d0.h[0] = ENDING_STATE->mode;
    ending_task_table_2[reg_d0.h[0]]();
    ending_text_lines_draw();
    picture_change_update();
    reg_d0.h[0] = g_ending.sequence.picture;
    if (reg_d0.h[0] != 0) {
        reg_d0.h[0] += reg_d0.h[0];
        reg_a0 = (u8 *)(ending_task_table);
        reg_d0.h[0] += reg_d0.h[0];
        reg_a0 += reg_d0.h[0];
        reg_d2.w = *(u32 *)reg_a0;
        reg_d1.w = 0x38000000;
        reg_d3.h[0] = 0x1CE0;
        reg_d4.h[0] = 1;
        reg_d4.h[0] += g_ending.sequence.picture_frame;
        GAME_RULE((void)sprite_draw_keep(), sprite_draw_layer3_keep());
        g_ending.sequence.picture_delay.frames.remaining -= 1;
        if (0 > (s8) g_ending.sequence.picture_delay.frames.remaining) {
            g_ending.sequence.picture_delay.frames.remaining = g_ending.sequence.picture_delay.frames.interval;
            g_ending.sequence.picture_frame += 1;
            g_ending.sequence.picture_frame &= 1;
        }
    }
#endif
}

#ifndef DEATH_LABEL
s32 text_layer_clear();
s32 music_play_bgm11();


void ending_mode_common(void) {
    u16 temp_a0;

    text_layer_clear();
    if (ENDING_STATE->phase == 0) {
        ENDING_STATE->phase = 1U;
        ending_text_lines_clear();
        ENDING_STATE->page_offset = 0U;
        music_play_bgm11();
    }
    if (ENDING_STATE->phase == 1) {
        reg_a0 = (u8 *)ending_common.dolls;
        reg_d0.h[0] = ENDING_STATE->doll;
        reg_d0.h[0] += reg_d0.h[0];
        reg_d0.h[0] += reg_d0.h[0];
        reg_a0 += ENDING_POINTER_OFFSET(reg_d0.h[0]);
        reg_a0 = *(u8 **)reg_a0;
        temp_a0 = ENDING_STATE->page_offset;
        reg_a0 += ENDING_POINTER_OFFSET(temp_a0);
        reg_d0.w = ENDING_PAGE_WORD(reg_a0);
        if (reg_d0.w == -1U) {
            reg_d0.h[0] = ENDING_STATE->doll;
            reg_d0.h[0] += 1;
            ending_mode_set();
            return;
        }
        reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_d0.w);
        ending_text_script_step();
        if (cond_flag == 0) {
            ENDING_STATE->page_offset += 4;
            ending_text_lines_clear();
        }
    }
}
#endif

#ifndef DEATH_LABEL
s32 sfx_confirm();
s32 sfx_cursor_move();
s32 sprite_draw_layer5_keep();
extern u32 ending_mode_doll_a_table[];
extern u32 ending_mode_doll_a_table_2[];
extern u16 settings_notice_fade_palettes_at_18[32];
extern u32 ending_mode_doll_a_table_3;
extern u8 *ending_mode_doll_a_table_4[2];
void input_get_p1_pressed();
void input_get_p2_pressed();
#ifndef DDPDOJ_PC
extern u32 reg_call_target_as_u32;
#endif


void ending_mode_doll_a(void) {
    if (ENDING_STATE->phase != 0) goto check_text_phase;
    ENDING_STATE->phase = 1;
    ending_text_lines_clear();
    ENDING_STATE->page_offset = 0;
    g_ending.sequence.finish_phase = 1;
    g_ending.sequence.loop_choice = 1;
    g_ending.sequence.choice_frames = 0x258;
    reg_a0 = (u8 *) ((u32 *)settings_notice_fade_palettes_at_18);
    reg_d0.h[0] = 3;
    sprite_palette_load();
check_text_phase:
    if (ENDING_STATE->phase != 1) goto check_choice_phase;
    reg_a0 = (u8 *) &ending_mode_doll_a_table_4;
    reg_a0 += ENDING_POINTER_OFFSET(ENDING_STATE->page_offset);
    reg_d0.w = ENDING_PAGE_WORD(reg_a0);
    if (reg_d0.w != -1U) goto advance_dialogue;
    ENDING_STATE->phase = 2;
    reg_tmp.w = ARCADE_ADDRESS_ENCODE((void *) input_get_p1_pressed);
    ENDING_STATE->read_pressed[0] = reg_tmp.h[1];
    ENDING_STATE->read_pressed[1] = reg_tmp.h[0];
    if (0 > g_player1.record.ship.flags.sh) goto check_choice_phase;
    reg_tmp.w = ARCADE_ADDRESS_ENCODE((void *) input_get_p2_pressed);
    ENDING_STATE->read_pressed[0] = reg_tmp.h[1];
    ENDING_STATE->read_pressed[1] = reg_tmp.h[0];
    goto check_choice_phase;
advance_dialogue:
    reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_d0.w);
    ending_text_script_step();
    if (cond_flag != 0) goto check_choice_phase;
    ENDING_STATE->page_offset += 4;
check_choice_phase:
    if (ENDING_STATE->phase != 2) goto check_fade_phase;
    reg_tmp.h[1] = ENDING_STATE->read_pressed[0];
    reg_tmp.h[0] = ENDING_STATE->read_pressed[1];
#ifdef DDPDOJ_PC
    ARCADE_ADDRESS_DECODE(Fn, reg_tmp.w)();
#else
    reg_call_target_as_u32 = reg_tmp.w;
    ((Fn) reg_call_target_as_u32)();
#endif
    if (!(reg_d0.h[0] & 4)) goto check_second_direction;
    g_ending.sequence.loop_choice += 1;
    sfx_cursor_move();
check_second_direction:
    reg_tmp.h[1] = ENDING_STATE->read_pressed[0];
    reg_tmp.h[0] = ENDING_STATE->read_pressed[1];
#ifdef DDPDOJ_PC
    ARCADE_ADDRESS_DECODE(Fn, reg_tmp.w)();
#else
    reg_call_target_as_u32 = reg_tmp.w;
    ((Fn) reg_call_target_as_u32)();
#endif
    if (!(reg_d0.h[0] & 8)) goto check_confirmation;
    g_ending.sequence.loop_choice += 1;
    sfx_cursor_move();
check_confirmation:
    g_ending.sequence.loop_choice &= 1;
    reg_tmp.h[1] = ENDING_STATE->read_pressed[0];
    reg_tmp.h[0] = ENDING_STATE->read_pressed[1];
#ifdef DDPDOJ_PC
    ARCADE_ADDRESS_DECODE(Fn, reg_tmp.w)();
#else
    reg_call_target_as_u32 = reg_tmp.w;
    ((Fn) reg_call_target_as_u32)();
#endif
    reg_d0.h[0] &= 0x70;
    if (reg_d0.h[0] == 0) goto tick_choice_timer;
confirm_choice:
    sfx_confirm();
    reg_a0 = (u8 *) ending_mode_doll_a_table;
    fade_to_black();
    ENDING_STATE->choice_fade[0] = reg_d0.h[1];
    ENDING_STATE->choice_fade[1] = reg_d0.h[0];
    ENDING_STATE->phase = 3;
    goto check_fade_phase;
tick_choice_timer:
    g_ending.sequence.choice_frames -= 1;
    if (g_ending.sequence.choice_frames == 0) goto confirm_choice;
check_fade_phase:
    if (ENDING_STATE->phase != 3) goto draw_choice;
    reg_d0.h[1] = ENDING_STATE->choice_fade[0];
    reg_d0.h[0] = ENDING_STATE->choice_fade[1];
    fade_is_running();
    if (cond_flag != 0) goto draw_choice;
    fade_release();
    *(s8 *)(reg_a5 + 3) = 2;
draw_choice:
    if ((s16) ENDING_STATE->phase < 2) goto choice_done;
    reg_a0 = (u8 *) &ending_mode_doll_a_table_3;
    reg_d0.h[0] = g_ending.sequence.loop_choice;
    reg_d0.h[0] += reg_d0.h[0];
    reg_d0.h[0] += reg_d0.h[0];
    reg_d1.h[1] = (reg_d0.h[0] != 0) ? *(u16 *)((u8 *)reg_a0 + ((s16)reg_d0.h[0] & ~1)) : *(u16 *)reg_a0;
    reg_d1.h[0] = (((u16) reg_d0.h[0] + 2) != 0) ? *(u16 *)((u8 *)reg_a0 + ((s16)((u16) reg_d0.h[0] + 2) & ~1)) : *(u16 *)reg_a0;
    reg_d2.w = 0xE8;
    reg_d3.h[0] = 0x210;
    reg_d4.h[0] = 3;
    sprite_draw_layer5_keep();
    reg_d1.h[0] += 0x1000;
    reg_d4.h[0] |= 0x40;
    sprite_draw_layer5_keep();
    reg_d0.w = 0;
    reg_d0.h[0] = g_ending.sequence.choice_frames;
    reg_d0.w /= 0x3C;
    reg_a0 = (u8 *) ending_mode_doll_a_table_2;
    reg_d0.h[0] += reg_d0.h[0];
    reg_d0.h[0] += reg_d0.h[0];
    reg_d2.h[1] = (reg_d0.h[0] != 0) ? *(u16 *)((u8 *)reg_a0 + ((s16)reg_d0.h[0] & ~1)) : *(u16 *)reg_a0;
    reg_d2.h[0] = (((u16) reg_d0.h[0] + 2) != 0) ? *(u16 *)((u8 *)reg_a0 + ((s16)((u16) reg_d0.h[0] + 2) & ~1)) : *(u16 *)reg_a0;
    reg_d1.w = 0x5E001C00;
    reg_d3.h[0] = 0x210;
    reg_d4.h[0] = 3;
    sprite_draw_layer5_keep();
choice_done:
    return;
}
#endif

#ifndef DEATH_LABEL
void ending_mode_doll_b(void) {
    u16 temp_a1;

    if (ENDING_STATE->phase == 0) {
        ENDING_STATE->phase = 1U;
        ending_text_lines_clear();
        ENDING_STATE->page_offset = 0U;
    }
    if (ENDING_STATE->phase == 1) {
        reg_a0 = (u8 *)ending_doll_b.pages;
        temp_a1 = ENDING_STATE->page_offset;
        reg_a0 += ENDING_POINTER_OFFSET(temp_a1);
        reg_d0.w = ENDING_PAGE_WORD(reg_a0);
        if (reg_d0.w == -1U) {
            *(s8 *)(reg_a5 + 3) = 2;
            return;
        }
        reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_d0.w);
        ending_text_script_step();
        if (cond_flag == 0) {
            ENDING_STATE->page_offset += 4;
            ending_text_lines_clear();
        }
    }
}
#endif

#ifndef DEATH_LABEL
void ending_mode_doll_c(void) {
    u16 temp_a1;

    if (ENDING_STATE->phase == 0) {
        ENDING_STATE->phase = 1U;
        ending_text_lines_clear();
        ENDING_STATE->page_offset = 0U;
    }
    if (ENDING_STATE->phase == 1) {
        reg_a0 = (u8 *)ending_doll_c.pages;
        temp_a1 = ENDING_STATE->page_offset;
        reg_a0 += ENDING_POINTER_OFFSET(temp_a1);
        reg_d0.w = ENDING_PAGE_WORD(reg_a0);
        if (reg_d0.w == -1U) {
            *(s8 *)(reg_a5 + 3) = 2;
            return;
        }
        reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_d0.w);
        ending_text_script_step();
        if (cond_flag == 0) {
            ENDING_STATE->page_offset += 4;
            ending_text_lines_clear();
        }
    }
}
#endif

#ifndef DEATH_LABEL
extern u8 *ending_mode_second_loop_message_table[];

void ending_mode_second_loop_message(void) {
    u16 temp_a1;

    if (ENDING_STATE->phase == 0) {
        ENDING_STATE->phase = 1U;
        ending_text_lines_clear();
        ENDING_STATE->page_offset = 0U;
    }
    if (ENDING_STATE->phase == 1) {
        reg_a0 = (u8 *)(ending_mode_second_loop_message_table);
        temp_a1 = ENDING_STATE->page_offset;
        reg_a0 += ENDING_POINTER_OFFSET(temp_a1);
        reg_d0.w = ENDING_PAGE_WORD(reg_a0);
        if (reg_d0.w == -1U) {
            *(s8 *)(reg_a5 + 3) = 2;
            return;
        }
        reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_d0.w);
        ending_text_script_step();
        if (cond_flag == 0) {
            ENDING_STATE->page_offset += 4;
            ending_text_lines_clear();
        }
    }
}
#endif

EndingStorage g_ending;

#ifdef DDPDOJ_PC
_Static_assert(sizeof(EndingGlyph) == 8, "ending glyph stride");
_Static_assert(sizeof(EndingSequence) == 0x44, "ending reset span");
_Static_assert(offsetof(EndingSequence, text_offset) == 0x1c, "text script offset");
_Static_assert(offsetof(EndingSequence, picture_frame) == 0x40, "picture frame offset");
_Static_assert(sizeof(EndingStorage) == 0x50, "ending storage size");
#endif
