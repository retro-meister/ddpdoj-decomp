#include "ranking_board.h"
#include "fade.h"
#include "common.h"
#include "entity.h"

#include "arcade_frontend.h"

void ranking_screen_finish(void);
void ranking_title_draw(void);
void ranking_draw_unused(void);
void ranking_header_draw(void);
void ranking_ship_types_draw(void);
void ranking_power_styles_draw(void);
void ranking_column_label_a_draw(void);
void ranking_loops_and_stages_draw(void);
void ranking_column_label_b_draw(void);
void ranking_hits_draw(void);
void ranking_names_draw(void);
void ranking_scores_draw(void);
void ranking_continues_draw(void);


void ranking_screen_time_reset(void) {
    g_ranking_screen.display_frames = 0xF0;
}

s32 fade_in();

void ranking_screen_begin(void) {
    u32 save_d0;
    u32 save_d1;
    u32 save_d2;
    u32 save_d3;
    u32 save_d4;
    u32 save_d5;
    u32 save_d6;
    u32 save_d7;
    u8 *save_a0;
    u8 *save_a1;
    u8 *save_a2;
    u8 *save_a3;
    u8 *save_a4;
    u8 *save_a5;
    u8 *save_a6;

    save_d0 = reg_d0.w;
    save_d1 = reg_d1.w;
    save_d2 = reg_d2.w;
    save_d3 = reg_d3.w;
    save_d4 = reg_d4.w;
    save_d5 = reg_d5.w;
    save_d6 = reg_d6.w;
    save_d7 = reg_d7.w;
    save_a0 = reg_a0;
    save_a1 = reg_a1;
    save_a2 = reg_a2;
    save_a3 = reg_a3;
    save_a4 = reg_a4;
    save_a5 = reg_a5;
    save_a6 = reg_a6;
    music_stop();
    g_ranking_screen.fade_handle = (u16)(g_ranking_screen.entry.halves.unread_00 = 0);
    g_ranking_screen.phase = 0;
    g_ranking_screen.display_frames = 0xF0;
    reg_a0 = (u8 *)&ranking_entry_fade;
    fade_in();
    reg_d1.w = save_d1;
    reg_d2.w = save_d2;
    reg_d3.w = save_d3;
    reg_d4.w = save_d4;
    reg_d5.w = save_d5;
    reg_d6.w = save_d6;
    reg_d7.w = save_d7;
    reg_a0 = save_a0;
    reg_a1 = save_a1;
    reg_a2 = save_a2;
    reg_a3 = save_a3;
    reg_a4 = save_a4;
    reg_a5 = save_a5;
    reg_a6 = save_a6;
    g_ranking_screen.fade_handle = reg_d0.w;
    reg_d0.w = save_d0;
}


extern u8 g_ranking_opened_from_menu;
extern u8 *reg_save2_a6;
extern u8 *reg_save2_a5;
extern u8 *reg_save2_a4;
extern u8 *reg_save2_a3;
extern u8 *reg_save2_a2;
extern u8 *reg_save2_a1;
extern u8 *reg_save2_a0;
extern u32 reg_save2_d7;
extern u32 reg_save2_d6;
extern u32 reg_save2_d5;
extern u32 reg_save2_d4;
extern u32 reg_save2_d3;
extern u32 reg_save2_d2;
extern u32 reg_save2_d1;
extern u32 reg_save2_d0;

void ranking_screen_update(void) {
    reg_save2_d0 = reg_d0.w;
    reg_save2_d1 = reg_d1.w;
    reg_save2_d2 = reg_d2.w;
    reg_save2_d3 = reg_d3.w;
    reg_save2_d4 = reg_d4.w;
    reg_save2_d5 = reg_d5.w;
    reg_save2_d6 = reg_d6.w;
    reg_save2_d7 = reg_d7.w;
    reg_save2_a0 = (u8 *)(reg_a0);
    reg_save2_a1 = reg_a1;
    reg_save2_a2 = reg_a2;
    reg_save2_a3 = reg_a3;
    reg_save2_a4 = reg_a4;
    reg_save2_a5 = reg_a5;
    reg_save2_a6 = reg_a6;
    if (g_ranking_screen.phase == 0) {
        reg_d0.w = g_ranking_screen.fade_handle;
        fade_is_running();
        if (cond_flag == 0) {
            fade_release();
            g_ranking_screen.phase = 1;
        }
    }
    if (g_ranking_opened_from_menu == 0) {
        if (g_ranking_screen.phase == 1) {
            g_ranking_screen.display_frames -= 1;
            if (g_ranking_screen.display_frames == 0) {
                reg_a0 = (u8 *)&ranking_exit_fade;
                fade_to_black();
                g_ranking_screen.fade_handle = reg_d0.w;
                g_ranking_screen.phase = 2;
            }
        }
        if (g_ranking_screen.phase == 2) {
            reg_d0.w = g_ranking_screen.fade_handle;
            fade_is_running();
            if (cond_flag == 0) {
                fade_release();
                ranking_screen_finish();
                return;
            }
        }
        ranking_title_draw();
        ranking_header_draw();
        ranking_ship_types_draw();
        ranking_power_styles_draw();
        ranking_column_label_a_draw();
        ranking_loops_and_stages_draw();
        ranking_column_label_b_draw();
        ranking_hits_draw();
        ranking_names_draw();
        ranking_scores_draw();
        ranking_continues_draw();
        goto finish_update;
    }
finish_update:
    cond_flag = 1;
    reg_d0.w = reg_save2_d0;
    reg_d1.w = reg_save2_d1;
    reg_d2.w = reg_save2_d2;
    reg_d3.w = reg_save2_d3;
    reg_d4.w = reg_save2_d4;
    reg_d5.w = reg_save2_d5;
    reg_d6.w = reg_save2_d6;
    reg_d7.w = reg_save2_d7;
    reg_a0 = (u8 *)reg_save2_a0;
    reg_a1 = (u8 *)reg_save2_a1;
    reg_a2 = (u8 *)reg_save2_a2;
    reg_a3 = (u8 *)reg_save2_a3;
    reg_a4 = (u8 *)reg_save2_a4;
    reg_a5 = (u8 *)reg_save2_a5;
    reg_a6 = (u8 *)reg_save2_a6;
}


void ranking_screen_finish(void) {
    music_stop();
    reg_d0.w = reg_save2_d0;
    reg_d1.w = reg_save2_d1;
    reg_d2.w = reg_save2_d2;
    reg_d3.w = reg_save2_d3;
    reg_d4.w = reg_save2_d4;
    reg_d5.w = reg_save2_d5;
    reg_d6.w = reg_save2_d6;
    reg_d7.w = reg_save2_d7;
    reg_a0 = reg_save2_a0;
    reg_a1 = reg_save2_a1;
    reg_a2 = reg_save2_a2;
    reg_a3 = reg_save2_a3;
    cond_flag = 0;
    reg_a4 = reg_save2_a4;
    reg_a5 = reg_save2_a5;
    reg_a6 = reg_save2_a6;
}

void ranking_screen_draw(void) {
    reg_save2_d0 = reg_d0.w;
    reg_save2_d1 = reg_d1.w;
    reg_save2_d2 = reg_d2.w;
    reg_save2_d3 = reg_d3.w;
    reg_save2_d4 = reg_d4.w;
    reg_save2_d5 = reg_d5.w;
    reg_save2_d6 = reg_d6.w;
    reg_save2_d7 = reg_d7.w;
    reg_save2_a0 = reg_a0;
    reg_save2_a1 = reg_a1;
    reg_save2_a2 = reg_a2;
    reg_save2_a3 = reg_a3;
    reg_save2_a4 = reg_a4;
    reg_save2_a5 = reg_a5;
    reg_save2_a6 = reg_a6;
    ranking_title_draw();
    ranking_header_draw();
    ranking_ship_types_draw();
    ranking_power_styles_draw();
    ranking_column_label_a_draw();
    ranking_loops_and_stages_draw();
    ranking_column_label_b_draw();
    ranking_hits_draw();
    ranking_names_draw();
    ranking_scores_draw();
    ranking_continues_draw();
    reg_d0.w = reg_save2_d0;
    reg_d1.w = reg_save2_d1;
    reg_d2.w = reg_save2_d2;
    reg_d3.w = reg_save2_d3;
    reg_d4.w = reg_save2_d4;
    reg_d5.w = reg_save2_d5;
    reg_d6.w = reg_save2_d6;
    reg_d7.w = reg_save2_d7;
    reg_a0 = (u8 *)reg_save2_a0;
    reg_a1 = (u8 *)reg_save2_a1;
    reg_a2 = (u8 *)reg_save2_a2;
    reg_a3 = (u8 *)reg_save2_a3;
    reg_a4 = (u8 *)reg_save2_a4;
    reg_a5 = (u8 *)reg_save2_a5;
    reg_a6 = (u8 *)reg_save2_a6;
}

void ranking_sprite_draw(void) {
    s32 sprite_draw(s32);
    u32 temp_s0;
    u32 temp_s1;
    u32 temp_s2;
    u32 temp_s3;

    temp_s1 = reg_d2.w;
    temp_s2 = reg_d3.w;
    temp_s3 = reg_d4.w;
    temp_s0 = reg_d1.w;
    reg_d2.w = 0x1458;
    reg_d3.h[0] = 0x38E0;
    reg_d4.h[0] = 7;
    reg_d1.w = 0;
    sprite_draw(0x1458);
    reg_d1.w = temp_s0;
    reg_d2.w = temp_s1;
    reg_d3.w = temp_s2;
    reg_d4.w = temp_s3;
}

extern u16 g_frame_mod2;

void ranking_title_draw(void) {
    s32 sprite_draw();
    reg_d2.w = 0x1458;
    reg_d3.h[0] = 0x38E0;
    reg_d4.h[0] = 7;
    reg_d1.w = 0;
    sprite_draw();
    if (g_ranking_opened_from_menu == 0) {
        ranking_draw_unused();
        reg_d1.w = 0x5F000400;
        reg_d2.w = 0x153A;
        reg_d3.h[0] = 0x8C0;
        reg_d4.h[0] = 6;
        sprite_draw();
        if (g_frame_mod2 != 0) {
            reg_d1.w = 0x63000800;
            reg_d2.w = 0x1547;
            reg_d3.h[0] = 0x4A0;
            reg_d4.h[0] = 5;
            sprite_draw();
        }
    }
    if (g_ranking_opened_from_menu != 0) {
        reg_d1.w = 0x14C00000;
    } else {
        reg_d1.w = 0x05C00000;
    }
    reg_d2.w = 0x153B;
    reg_d3.h[0] = 0x2EE0;
    reg_d4.h[0] = 6;
    sprite_draw();
}

void ranking_draw_unused(void) {
}

extern u32 ranking_header_draw_table[];

void ranking_header_draw(void) {
    if (g_ranking_opened_from_menu != 0) {
        reg_d1.w = 0x628004C0;
    } else {
        reg_d1.w = 0x538004C0;
    }
    reg_d6.w = 0;
    reg_d3.h[0] = 0x610;
    reg_d4.h[0] = 5;
    reg_d7.w = 4;
    do {
        reg_d2.w = ranking_header_draw_table[reg_d6.h[0] >> 2];
        sprite_draw_keep();
        reg_d6.h[0] += 4;
        reg_d1.h[1] -= 0x11C0;
    } while ((s16)(--reg_d7.h[0]) >= 0);
}

extern u16 ranking_ship_types_draw_table[];

void ranking_ship_types_draw(void) {
    u16 idx;

    reg_a6 = (u8 *)g_ranking_ship_types.places;
    reg_a0 = (u8 *)ranking_ship_types_draw_table;
    if (g_ranking_opened_from_menu != 0) {
        reg_d1.w = 0x62000A80;
    } else {
        reg_d1.w = 0x53000A80;
    }
    reg_d7.w = 4;
    do {
        reg_d0.h[0] = *(u16 *)reg_a6;
        reg_a6 += 2;
        reg_d0.h[0] += reg_d0.h[0];
        reg_d0.h[0] += reg_d0.h[0];
        reg_d2.h[1] = (reg_d0.h[0] != 0) ? *(u16 *)((u8 *)reg_a0 + ((s16)reg_d0.h[0] & ~1)) : *(u16 *)reg_a0;
        idx = reg_d0.h[0] & 0xFFFF;
        reg_d2.h[0] = ((idx + 2) != 0) ? *(u16 *)((u8 *)reg_a0 + ((s16)(idx + 2) & ~1)) : *(u16 *)reg_a0;
        reg_d3.h[0] = ((idx + 4) != 0) ? *(u16 *)((u8 *)reg_a0 + ((s16)(idx + 4) & ~1)) : *(u16 *)reg_a0;
        reg_d4.h[0] = ((idx + 6) != 0) ? *(u16 *)((u8 *)reg_a0 + ((s16)(idx + 6) & ~1)) : *(u16 *)reg_a0;
        sprite_draw_keep();
        reg_d1.h[1] -= 0x11C0;
    } while ((s16)(--reg_d7.h[0]) >= 0);
}

extern u32 ranking_power_styles_draw_table[];

void ranking_power_styles_draw(void) {
    u16 temp_a0;

    reg_a6 = (u8 *)(((u16 *)g_ranking_power_styles.places));
    reg_a0 = (u8 *)ranking_power_styles_draw_table;
    if (g_ranking_opened_from_menu != 0) {
        reg_d1.w = 0x5E0009C0;
    } else {
        reg_d1.w = 0x4F0009C0;
    }
    reg_d3.h[0] = 0x220;
    reg_d4.h[0] = 8;
    reg_d7.w = 4;
    do {
        temp_a0 = *(u16 *)reg_a6;
        reg_d0.h[0] = temp_a0;
        reg_a6 += 2;
        reg_d0.h[0] -= 2;
        reg_d0.h[0] += reg_d0.h[0];
        reg_d2.w = *(u32 *)(reg_a0 + reg_d0.h[0]);
        sprite_draw_keep();
        reg_d1.h[1] -= 0x11C0;
    } while ((s16)(--reg_d7.h[0]) >= 0);
}

void ranking_column_label_a_draw(void) {
    if (g_ranking_opened_from_menu != 0) {
        reg_d1.w = 0x5EC01800;
    } else {
        reg_d1.w = 0x4FC01800;
    }
    reg_d2.w = 0x1548;
    reg_d3.h[0] = 0x228;
    reg_d4.h[0] = 5;
    reg_d7.w = 4;
    do {
        sprite_draw_keep();
        reg_d1.h[1] -= 0x11C0;
    } while ((s16)(--reg_d7.h[0]) >= 0);
}

extern u32 ranking_loops_and_stages_draw_table[];

void ranking_loops_and_stages_draw(void) {
    reg_a0 = (u8 *)ranking_loops_and_stages_draw_table;
    reg_a1 = (u8 *)g_ranking_loops.places;
    reg_a2 = (u8 *)g_ranking_stages.places;
    if (g_ranking_opened_from_menu != 0) {
        reg_d1.h[0] = 0x5EC0;
    } else {
        reg_d1.h[0] = 0x4FC0;
    }
    reg_tmp1.w = reg_d1.w;
    reg_d1.h[1] = reg_d1.h[0];
    reg_d1.h[0] = reg_tmp1.h[1];
    reg_d4.h[0] = 5;
    reg_d7.w = 4;
    do {
        reg_d3.h[0] = 0x208;
        reg_d1.h[0] = 0x2400;
        reg_d0.h[0] = *(u16 *)reg_a1;
        reg_a1 += 2;
        if (reg_d0.h[0] != 0) {
            if ((reg_d0.b[0] == 1) && (*(s8 *)reg_a2 == 5)) {
                reg_d1.h[0] = 0x2400;
                reg_a2 += 2;
                reg_d2.w = 0x14BE;
                reg_d3.h[0] = 0x218;
                goto next_2;
            }
            reg_d0.h[0] += reg_d0.h[0];
            reg_d0.h[0] += reg_d0.h[0];
            reg_d2.w = *(u32 *)(reg_a0 + reg_d0.h[0]);
            sprite_draw_keep();
            reg_d1.h[0] += 0x200;
            reg_d2.w = 0x1546;
            sprite_draw_keep();
            reg_d1.h[0] += 0x200;
            goto next_1;
        }
        reg_d1.h[0] = 0x2600;
next_1:
        reg_d0.h[0] = *(u16 *)reg_a2;
        reg_a2 += 2;
        reg_d0.h[0] += reg_d0.h[0];
        reg_d0.h[0] += reg_d0.h[0];
        reg_d2.w = *(u32 *)(reg_a0 + reg_d0.h[0]);
next_2:
        sprite_draw_keep();
        reg_d1.h[1] -= 0x11C0;
    } while ((s16)(--reg_d7.h[0]) >= 0);
}

void ranking_column_label_b_draw(void) {
    if (g_ranking_opened_from_menu != 0) {
        reg_d1.w = 0x66C02BC0;
    } else {
        reg_d1.w = 0x57C02BC0;
    }
    reg_d2.w = 0x14C9;
    reg_d3.h[0] = 0x220;
    reg_d4.h[0] = 8;
    reg_d7.w = 4;
    do {
        sprite_draw_keep();
        reg_d1.h[1] -= 0x11C0;
    } while ((s16)(--reg_d7.h[0]) >= 0);
}

extern u32 ranking_hits_draw_table[];

void ranking_hits_draw(void) {
    u32 tmp;

    reg_a6 = (u8 *)g_ranking_hits.places;
    reg_a0 = (u8 *)ranking_hits_draw_table;
    if (g_ranking_opened_from_menu != 0) {
        reg_d1.h[0] = 0x6380;
    } else {
        reg_d1.h[0] = 0x5480;
    }
    reg_tmp1.w = reg_d1.w;
    reg_d1.h[1] = reg_d1.h[0];
    reg_d1.h[0] = reg_tmp1.h[1];
    reg_d3.h[0] = 0x208;
    reg_d4.h[0] = 8;
    reg_d7.w = 4;
    do {
        reg_d0.h[0] = *(u16 *)reg_a6;
        reg_a6 += 2;
        reg_d1.h[0] = 0x31C0;
        reg_d6.w = 3;
loop_1:
        reg_d2.h[0] = reg_d0.h[0];
        reg_d2.h[0] &= 0xF;
        reg_d2.w = ranking_hits_draw_table[reg_d2.h[0]];
        sprite_draw_keep();
        reg_d1.h[0] -= 0x200;
        reg_d0.h[0] >>= 4;
        if (reg_d0.h[0] != 0) {
            tmp = reg_d6.h[0] - 1;
            reg_d6.h[0] = tmp;
            if (((s64) ((s64) (tmp & 0xFFFF) << 0x30) >> 0x30) >= 0) {
                goto loop_1;
            }
        }
        reg_d1.h[1] -= 0x11C0;
    } while ((s16)(--reg_d7.h[0]) >= 0);
}

extern u32 ranking_names_draw_table[];
extern u32 ranking_names_draw_table_2[];

void ranking_names_draw(void) {
    s32 flag;
    u32 tmp;

    reg_a6 = (u8 *)g_ranking_names.names.words;
    if (g_ranking_opened_from_menu != 0) {
        reg_d1.h[0] = 0x66C0;
    } else {
        reg_d1.h[0] = 0x57C0;
    }
    reg_tmp1.w = reg_d1.w;
    reg_d1.h[1] = reg_d1.h[0];
    reg_d1.h[0] = reg_tmp1.h[1];
    reg_d3.h[0] = 0x410;
    reg_d4.h[0] = 5;
    reg_d7.w = 4;
    reg_a0 = (u8 *)ranking_names_draw_table;
    do {
        reg_d1.h[0] = 0x1680;
        reg_d5.w = 2;
        flag = 0;
loop_1:
        reg_d2.w = *(u32 *)reg_a6;
        reg_a6 += 4;
        if ((u32) reg_d2.w > 0x70U) {
            flag = 1;
        }
        if (flag != 0) {
            reg_d2.w = 0x68;
            *(u32 *)(reg_a6 - 4) = reg_d2.w;
        }
        reg_d2.w = *(u32 *)(reg_a0 + reg_d2.w);
        sprite_draw_keep();
        reg_d1.h[0] += 0x400;
        tmp = reg_d5.h[0] - 1;
        reg_d5.h[0] = tmp;
        if (((s64) ((s64) (tmp & 0xFFFF) << 0x30) >> 0x30) >= 0) {
            goto loop_1;
        }
        reg_a0 = (u8 *)ranking_names_draw_table_2;
        reg_d1.h[1] -= 0x11C0;
    } while ((s16)(--reg_d7.h[0]) >= 0);
}

extern u32 ranking_winner_digit_sprites[];
extern u32 ranking_runner_up_digit_sprites[];

void ranking_scores_draw(void) {
    u32 tmp;

    reg_a1 = (u8 *)g_ranking_scores.places;
    reg_a2 = (u8 *)g_ranking_billions.places;
    reg_a0 = (u8 *)ranking_winner_digit_sprites;
    if (g_ranking_opened_from_menu != 0) {
        reg_d1.h[0] = 0x62C0;
    } else {
        reg_d1.h[0] = 0x53C0;
    }
    reg_tmp1.w = reg_d1.w;
    reg_d1.h[1] = reg_d1.h[0];
    reg_d1.h[0] = reg_tmp1.h[1];
    reg_d3.h[0] = 0x208;
    reg_d4.h[0] = 5;
    reg_d7.w = 4;
    do {
        reg_d1.h[0] = 0x2580;
        reg_d6.w = 7;
        reg_d0.w = *(u32 *)reg_a1;
        reg_a1 += 4;
loop_1:
        reg_d2.h[0] = reg_d0.h[0];
        reg_d2.h[0] &= 0xF;
        reg_d2.h[0] += reg_d2.h[0];
        reg_d2.h[0] += reg_d2.h[0];
        reg_tmp2.w = reg_d2.w;
        reg_d2.w = *(u32 *)(reg_a0 + (u16) reg_tmp2.w);
        sprite_draw_keep();
        reg_d1.h[0] -= 0x200;
        reg_d0.w >>= 4;
        if (reg_d0.w != 0) {
            goto next_1;
        }
        if (*(u16 *)reg_a2 == 0) {
            goto next_2;
        }
next_1:
        tmp = reg_d6.h[0] - 1;
        reg_d6.h[0] = tmp;
        if (((s64) ((s64) (tmp & 0xFFFF) << 0x30) >> 0x30) >= 0) {
            goto loop_1;
        }
        reg_d0.h[0] = *(u16 *)reg_a2;
        reg_a2 += 2;
        if (reg_d0.h[0] != 0) {
            reg_d2.h[0] = reg_d0.h[0];
            reg_d2.h[0] &= 0xF;
            reg_d2.h[0] += reg_d2.h[0];
            reg_d2.h[0] += reg_d2.h[0];
            reg_tmp2.w = reg_d2.w;
            reg_d2.w = *(u32 *)(reg_a0 + (u16) reg_tmp2.w);
            sprite_draw_keep();
        }
next_2:
        reg_a0 = (u8 *)ranking_runner_up_digit_sprites;
        reg_d1.h[1] -= 0x11C0;
    } while ((s16)(--reg_d7.h[0]) >= 0);
}


void ranking_continues_draw(void) {
    u16 temp_a0;

    reg_a6 = (u8 *)(((u16 *)g_ranking_continues.places));
    if (g_ranking_opened_from_menu != 0) {
        reg_d1.w = 0x62C02780;
    } else {
        reg_d1.w = 0x53C02780;
    }
    reg_d3.h[0] = 0x208;
    reg_d4.h[0] = 5;
    reg_d7.w = 4;
    reg_a0 = (u8 *)ranking_winner_digit_sprites;
    do {
        temp_a0 = *(u16 *)reg_a6;
        reg_d2.h[0] = temp_a0;
        reg_a6 += 2;
        reg_d2.h[0] &= 0xF;
        reg_d2.h[0] += reg_d2.h[0];
        reg_d2.h[0] += reg_d2.h[0];
        reg_tmp2.w = reg_d2.w;
        reg_d2.w = *(u32 *)(reg_a0 + (u16) reg_tmp2.w);
        sprite_draw_keep();
        reg_a0 = (u8 *)ranking_runner_up_digit_sprites;
        reg_d1.h[1] -= 0x11C0;
    } while ((s16)(--reg_d7.h[0]) >= 0);
}

u32 ranking_header_draw_table[8] = {
    0x1535, 0x1536, 0x1537, 0x1538, 0x1539, 0, 0, 0,
};

u16 ranking_ship_types_draw_table[16] = {
    0x0000, 0x14BA, 0x0418, 0x0000, 0x0000, 0x14BC, 0x0418, 0x0001,
    0x0000, 0x14BB, 0x0418, 0x0000, 0x0000, 0x14BD, 0x0418, 0x0001,
};

u32 ranking_power_styles_draw_table[4] = {
    0x14CA, 0x14CB, 0x14CC, 0,
};

u32 ranking_loops_and_stages_draw_table[12] = {
    0x153D, 0x153E, 0x153F, 0x1540, 0x1541, 0x1542, 0x1543, 0x1544,
    0x1545, 0, 0, 0,
};

u32 ranking_hits_draw_table[12] = {
    0x14BF, 0x14C0, 0x14C1, 0x14C2, 0x14C3, 0x14C4, 0x14C5, 0x14C6,
    0x14C7, 0x14C8, 0, 0,
};

u32 ranking_names_draw_table[32] = {
    0x1505, 0x1506, 0x1507, 0x1508, 0x1509, 0x150A, 0x150B, 0x150C,
    0x150D, 0x150E, 0x150F, 0x1510, 0x1511, 0x1512, 0x1513, 0x1514,
    0x1515, 0x1516, 0x1517, 0x1518, 0x1519, 0x151A, 0x151B, 0x151C,
    0x151D, 0x151E, 0x151F, 0, 0x1520, 0, 0, 0,
};

u32 ranking_names_draw_table_2[32] = {
    0x14E9, 0x14EA, 0x14EB, 0x14EC, 0x14ED, 0x14EE, 0x14EF, 0x14F0,
    0x14F1, 0x14F2, 0x14F3, 0x14F4, 0x14F5, 0x14F6, 0x14F7, 0x14F8,
    0x14F9, 0x14FA, 0x14FB, 0x14FC, 0x14FD, 0x14FE, 0x14FF, 0x1500,
    0x1501, 0x1502, 0x1503, 0, 0x1504, 0, 0, 0,
};

u32 ranking_winner_digit_sprites[12] = {
    0x152B, 0x152C, 0x152D, 0x152E, 0x152F, 0x1530, 0x1531, 0x1532,
    0x1533, 0x1534, 0, 0,
};

u32 ranking_runner_up_digit_sprites[12] = {
    0x1521, 0x1522, 0x1523, 0x1524, 0x1525, 0x1526, 0x1527, 0x1528,
    0x1529, 0x152A, 0, 0,
};

SevenPaletteFade ranking_entry_fade = {
    7,
    {
        {0x0000, 0x0000, 0x0000, {0x0004, 0x0005}, 0x001F, 0x0002},
        {0x0000, 0x0000, 0x0040, {0x000B, 0x000C}, 0x001F, 0x0002},
        {0x0000, 0x0000, 0x0100, {0x0012, 0x0013}, 0x001F, 0x0002},
        {0x0000, 0x0000, 0x0140, {0x0019, 0x001A}, 0x001F, 0x0002},
        {0x0000, 0x0000, 0x0180, {0x0020, 0x0021}, 0x001F, 0x0002},
        {0x0000, 0x0000, 0x01C0, {0x0027, 0x0028}, 0x001F, 0x0002},
        {0x0000, 0x0000, 0x0200, {0x002E, 0x002F}, 0x001F, 0x0002},
    },
};

RankingExitFade ranking_exit_fade = {
    8,
    {
        {0x0000, 0x0000, 0x001F, 0x0002},
        {0x0000, 0x0040, 0x001F, 0x0002},
        {0x0000, 0x0100, 0x001F, 0x0002},
        {0x0000, 0x0140, 0x001F, 0x0002},
        {0x0000, 0x0180, 0x001F, 0x0002},
        {0x0000, 0x01C0, 0x001F, 0x0002},
        {0x0000, 0x0200, 0x001F, 0x0002},
        {0x0008, 0x0000, 0x001F, 0x0002},
    },
};

/* .sbss (the compiler lays these out in reverse) */
u32 reg_save2_d0;
u32 reg_save2_d1;
u32 reg_save2_d2;
u32 reg_save2_d3;
u32 reg_save2_d4;
u32 reg_save2_d5;
u32 reg_save2_d6;
u32 reg_save2_d7;
u8 *reg_save2_a0;
u8 *reg_save2_a1;
u8 *reg_save2_a2;
u8 *reg_save2_a3;
u8 *reg_save2_a4;
u8 *reg_save2_a5;
u8 *reg_save2_a6;
