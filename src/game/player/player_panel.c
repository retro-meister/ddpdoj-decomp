#include "player_panel.h"
#include "score_cell.h"
#include "arcade_gameplay.h"
#include "palette.h"
#include "player_palette.h"
#include "common.h"
#include "black_label.h"

extern s16 fade_areas_1;
extern u8 g_palette_bank_b[];

void palette_bank_b_load_half(void) {
    s32 d0 = reg_d0.w;
    u8 *a0 = reg_a0;
    u8 *a1 = reg_a1;

    reg_a1 = (u8 *)g_palette_bank_b;
    reg_d0.h[0] <<= 6;
    reg_d0.h[0] += 0x20;
    reg_a1 += reg_d0.h[0];
    reg_d0.w = 7;
    palette_run_copy();
    reg_d0.w = d0;
    fade_areas_1 = 1;
    reg_a0 = a0;
    reg_a1 = a1;
}


void palette_bank_load_for_maximum(void) {
    s32 d0;
    s32 d1;
    u8 *a0;
    u8 *a1;
    u32 tmp;

    d0 = reg_d0.w;
    d1 = reg_d1.w;
    a0 = reg_a0;
    a1 = reg_a1;
    reg_a1 = (u8 *) ((u16 *)g_palette_bank_b);
    reg_d0.h[0] <<= 6;
    reg_a1 += reg_d0.h[0];
loop_1:
    *(u16 *) reg_a1 = *(u16 *) reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    tmp = reg_d1.h[0] - 1;
    reg_d1.h[0] = tmp;
    if (((s64) ((s64) (u16) tmp << 0x30) >> 0x30) >= 0) goto loop_1;
    reg_d0.w = d0;
    fade_areas_1 = 1;
    reg_d1.w = d1;
    reg_a0 = a0;
    reg_a1 = a1;
}

extern s16 fade_areas_3;
extern u8 g_palette_bank_a[];

void palette_bank_a_load(void) {
    u32 temp_s0 = reg_d0.w;
    u8 *temp_s1 = reg_a0;
    u8 *temp_s2 = reg_a1;

    reg_a1 = g_palette_bank_a;
    reg_d0.h[0] <<= 6;
    reg_a1 += reg_d0.h[0];
    reg_d0.w = 0xF;
    palette_run_copy();
    reg_d0.w = temp_s0;
    fade_areas_3 = 1;
    reg_a0 = (u8 *)temp_s1;
    reg_a1 = temp_s2;
}

void palette_bank_a_load_run(void) {
    u32 save_d0;
    u32 save_d1;
    u8 *save_a0;
    u8 *save_a1;

    save_d0 = reg_d0.w;
    save_d1 = reg_d1.w;
    save_a0 = reg_a0;
    save_a1 = reg_a1;
    reg_a1 = (u8 *)g_palette_bank_a;
    reg_d0.h[0] <<= 6;
    reg_a1 += reg_d0.h[0];
    do {
        reg_d0.w = 0xF;
        palette_run_copy();
    } while ((s16)(--reg_d1.h[0]) >= 0);
    reg_d0.w = save_d0;
    fade_areas_3 = 1;
    reg_d1.w = save_d1;
    reg_a0 = save_a0;
    reg_a1 = save_a1;
}

extern u16 g_stage_x4;

void stage_palettes_load(void) {
    u16 slot;

    reg_a2 = (u8 *)&player_palette_table;
    reg_d0.h[0] = g_stage_x4;
    reg_tmp.w = ARCADE_ADDRESS_ENCODE(ARCADE_POINTER_TABLE_AT(StagePaletteEntry **,
        ((PlayerPaletteTable *)reg_a2)->stage_lists, reg_d0.h[0]));
    reg_a2 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
next_palette_list:
    reg_d0.w = arcade_pointer_list_word(*(StagePaletteEntry **)reg_a2);
    reg_a2 += sizeof(StagePaletteEntry *);
    if (reg_d0.w == (u32)-1) return;
    reg_a1 = ARCADE_ADDRESS_DECODE(u8 *, reg_d0.w);
next_palette_slot:
    slot = ((StagePaletteEntry *)reg_a1)->slot;
    if ((s16)slot == -1) goto next_palette_list;
    reg_d0.h[0] = slot;
    reg_tmp.h[1] = ((StagePaletteEntry *)reg_a1)->colors[0];
    reg_tmp.h[0] = ((StagePaletteEntry *)reg_a1)->colors[1];
    reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    sprite_palette_load();
    reg_a1 += sizeof(StagePaletteEntry);
    goto next_palette_slot;
}


void ship_palettes_load(void) {
    u8 *temp_s0;
    u8 *var_s1;
    s32 var_s2;
    s32 var_s3;
    s32 var_s4;
    s32 var_v0;

    temp_s0 = (u8 *)player_palette_table.ship_slots + reg_d0.h[0] * 8;
    var_s1 = (u8 *)player_palette_table.ship_palettes + (((reg_d1.h[0] != 0) + (reg_d0.h[0] * 2)) * (s32)sizeof(player_palette_table.ship_palettes[0]));
    if (reg_d0.h[0] == 0) {
        if (g_p1_ship_palette_override >= 0) {
            var_v0 = g_p1_ship_palette_override * (s32)sizeof(player_palette_table.ship_palettes[0]);
            var_s1 = (u8 *)player_palette_table.ship_palettes + var_v0;
        }
    } else {
        if (g_p2_ship_palette_override >= 0) {
            var_v0 = g_p2_ship_palette_override * (s32)sizeof(player_palette_table.ship_palettes[0]);
            var_s1 = (u8 *)player_palette_table.ship_palettes + var_v0;
        }
    }
    var_s2 = 0;
    var_s3 = 0;
    var_s4 = 0;
    do {
        reg_a0 = *(u8 **)((u8 *)var_s1 + var_s3);
        reg_d0.h[0] = *(u16 *)(temp_s0 + var_s4);
        sprite_palette_load();
        var_s2 += 1;
        var_s3 += sizeof(void *);
        var_s4 += 2;
    } while (var_s2 < 3);
    reg_a0 = *(u8 **)((u8 *)var_s1 + (var_s2 * (s32)sizeof(void *)));
    reg_d0.w = (u32) *(u16 *)(temp_s0 + (var_s2 * 2));
    text_palette_load();
}

typedef struct {
    u16 pending;
    u16 step_offset;
} PlayerPanelRequest;

LAYOUT_ASSERT(sizeof(PlayerPanelRequest) == 4, "player panel request size");

extern PlayerPanelRequest g_player_panel_p2;
extern PlayerPanelRequest g_player_panel_p1;

void player_panel_state_get(void) {
    reg_a4 = (u8 *)(&g_player_panel_p1);
    if (reg_d0.b[0] != 0) {
        reg_a4 = (u8 *)(&g_player_panel_p2);
    }
}

void player_panel_text_clear(void) {
    reg_d1.h[0] = 0;
    reg_d0.h[0] = 0xDC;
    if (reg_d2.b[0] != 0) {
        reg_d0.h[0] = 0xDC;
        reg_d1.h[0] = 0xE00;
    }
    reg_d4.w = 0;
    reg_d2.w = 1;
    reg_d3.w = 0xD;
    deferred_text_clear();
}


void player_panel_step_get(void) {
    u8 *temp_s0;

    temp_s0 = reg_a4;
    player_panel_state_get();
    reg_d0.h[0] = ((PlayerPanelRequest *)reg_a4)->step_offset;
    reg_a4 = temp_s0;
}

void player_panel_show(void) {
    u8 *temp_s0;

    temp_s0 = reg_a4;
    player_panel_state_get();
    ((PlayerPanelRequest *)reg_a4)->pending = 1;
    ((PlayerPanelRequest *)reg_a4)->step_offset = 0;
    reg_a4 = temp_s0;
}

void player_panel_show_unless_step_4(void) {
    u8 *temp_s0;

    temp_s0 = reg_a4;
    player_panel_state_get();
    if (((PlayerPanelRequest *)reg_a4)->step_offset != 4) {
        ((PlayerPanelRequest *)reg_a4)->pending = 1;
        ((PlayerPanelRequest *)reg_a4)->step_offset = 4U;
    }
    reg_a4 = temp_s0;
}

void player_panel_show_step_8(void) {
    u8 *temp_s0;

    temp_s0 = reg_a4;
    player_panel_state_get();
    ((PlayerPanelRequest *)reg_a4)->pending = 1;
    ((PlayerPanelRequest *)reg_a4)->step_offset = 8;
    reg_a4 = temp_s0;
}

extern u8 g_setting_chute_type;
extern u8 g_setting_coin_mode;
extern u16 g_loop;
extern u16 g_stage;

void player_panel_show_by_coin_mode(void) {
    u8 *temp_s0;

    if ((s8)g_setting_coin_mode >= 9) {
        player_panel_show();
        return;
    }
    if (g_setting_chute_type == 1) {
        player_panel_show();
        return;
    }
    if (g_loop != 0 && GAME_RULE(1, g_stage == 4)) {
        player_panel_show_unless_step_4();
        return;
    }
    temp_s0 = reg_a4;
    player_panel_state_get();
    if (((PlayerPanelRequest *)reg_a4)->step_offset != 0xC) {
        ((PlayerPanelRequest *)reg_a4)->pending = 1;
        ((PlayerPanelRequest *)reg_a4)->step_offset = 0xCU;
    }
    reg_a4 = temp_s0;
}


void player_panel_task_begin(void) {
    PLAYER_PANEL_TASK(reg_a5)->initialized = 1;
    PLAYER_PANEL_TASK(reg_a5)->step_initialized = 0;
    PLAYER_PANEL_TASK(reg_a5)->step_offset = 0;
    reg_d0.b[0] = PLAYER_PANEL_TASK(reg_a5)->player;
    player_panel_state_get();
    ((PlayerPanelRequest *)reg_a4)->pending = 0;
    ((PlayerPanelRequest *)reg_a4)->step_offset = 0;
}

typedef void (*PlayerPanelStep)(void);

void player_panel_step_0(void);
void player_panel_step_1(void);
void player_panel_step_2(void);
void player_panel_step_3(void);

PlayerPanelStep player_panel_steps[4] = {
    player_panel_step_0,
    player_panel_step_1,
    player_panel_step_2,
    player_panel_step_3,
};

/* Cells of the panel texts, one per frame: tile in the high word, palette in the low word. */
u32 player_panel_step1_frames[16] = {
    (0x06EF << 16) | 0x16, (0x0707 << 16) | 0x16, (0x071F << 16) | 0x16, (0x0737 << 16) | 0x16,
    (0x074F << 16) | 0x16, (0x0767 << 16) | 0x16, (0x077F << 16) | 0x16, (0x0797 << 16) | 0x16,
    (0x07AF << 16) | 0x16, (0x0797 << 16) | 0x16, (0x077F << 16) | 0x16, (0x0767 << 16) | 0x16,
    (0x074F << 16) | 0x16, (0x0737 << 16) | 0x16, (0x071F << 16) | 0x16, (0x0707 << 16) | 0x16,
};

u32 player_panel_step2_frames_p1[8] = {
    (0x067F << 16) | 0x0E, (0x0686 << 16) | 0x0E, (0x068D << 16) | 0x0E, (0x0694 << 16) | 0x0E,
    (0x069B << 16) | 0x0E, (0x06A2 << 16) | 0x0E, (0x06A9 << 16) | 0x0E, (0x06B0 << 16) | 0x0E,
};

u32 player_panel_step2_frames_p2[8] = {
    (0x06B7 << 16) | 0x10, (0x06BE << 16) | 0x10, (0x06C5 << 16) | 0x10, (0x06CC << 16) | 0x10,
    (0x06D3 << 16) | 0x10, (0x06DA << 16) | 0x10, (0x06E1 << 16) | 0x10, (0x06E8 << 16) | 0x10,
};

u32 player_panel_step3_frames[16] = {
    (0x066B << 16) | 0x0C, (0x066B << 16) | 0x0C, (0x066B << 16) | 0x0C, (0x066B << 16) | 0x0C,
    (0x066B << 16) | 0x0C, (0x066B << 16) | 0x0C, (0x066B << 16) | 0x0C, (0x066B << 16) | 0x0C,
    (0x066B << 16) | 0x0C, (0x066B << 16) | 0x0C, (0x0657 << 16) | 0x0C, (0x0657 << 16) | 0x0C,
    (0x0643 << 16) | 0x0C, (0x0643 << 16) | 0x0C, (0x062F << 16) | 0x0C, (0x062F << 16) | 0x0C,
};


void player_panel_task(void) {
    if (PLAYER_PANEL_TASK(reg_a5)->initialized == 0) {
        player_panel_task_begin();
        return;
    }
    reg_d0.b[0] = PLAYER_PANEL_TASK(reg_a5)->player;
    player_panel_state_get();
    if (((PlayerPanelRequest *)reg_a4)->pending != 0) {
        ((PlayerPanelRequest *)reg_a4)->pending = 0U;
        reg_d0.h[0] = ((PlayerPanelRequest *)reg_a4)->step_offset;
        if (PLAYER_PANEL_TASK(reg_a5)->step_offset != reg_d0.h[0]) {
            PLAYER_PANEL_TASK(reg_a5)->step_initialized = 0;
            PLAYER_PANEL_TASK(reg_a5)->step_offset = (u16) reg_d0.h[0];
        }
    }
    reg_a0 = (u8 *)player_panel_steps;
    reg_a0 += ARCADE_POINTER_OFFSET(PLAYER_PANEL_TASK(reg_a5)->step_offset);
    reg_call_target = *(PlayerPanelStep *)reg_a0;
    reg_call_target();
}


void player_panel_step_0(void) {
    if (PLAYER_PANEL_TASK(reg_a5)->step_initialized == 0) {
        PLAYER_PANEL_TASK(reg_a5)->step_initialized = 1U;
        reg_d2.b[0] = PLAYER_PANEL_TASK(reg_a5)->player;
        player_panel_text_clear();
    }
}

void player_panel_step_1(void) {
    u16 temp_a0;
    u16 temp_a1;

    if (PLAYER_PANEL_TASK(reg_a5)->step_initialized == 0) {
        PLAYER_PANEL_TASK(reg_a5)->step_initialized = 1U;
        reg_d2.b[0] = PLAYER_PANEL_TASK(reg_a5)->player;
        player_panel_text_clear();
        PLAYER_PANEL_TASK(reg_a5)->redraw = 1U;
        PLAYER_PANEL_TASK(reg_a5)->frame_offset = 0U;
        PLAYER_PANEL_TASK(reg_a5)->frame_timer.both = 0x202;
        reg_tmp.w = 0xDC0100;
        PLAYER_PANEL_TASK(reg_a5)->column_offset = (u16) reg_tmp.h[1];
        PLAYER_PANEL_TASK(reg_a5)->row_offset = (u16) reg_tmp.h[0];
        switch (PLAYER_PANEL_TASK(reg_a5)->player) { case 0: break; default:
            reg_tmp.w = 0xDC0F00;
            PLAYER_PANEL_TASK(reg_a5)->column_offset = (u16) reg_tmp.h[1];
            PLAYER_PANEL_TASK(reg_a5)->row_offset = (u16) reg_tmp.h[0];
        }
    }
    PLAYER_PANEL_TASK(reg_a5)->frame_timer.b.countdown -= 1;
    if ((s8) PLAYER_PANEL_TASK(reg_a5)->frame_timer.b.countdown < 0) {
        PLAYER_PANEL_TASK(reg_a5)->frame_timer.b.countdown = PLAYER_PANEL_TASK(reg_a5)->frame_timer.b.interval;
        PLAYER_PANEL_TASK(reg_a5)->redraw = 1U;
        PLAYER_PANEL_TASK(reg_a5)->frame_offset += 4;
        if ((s16) PLAYER_PANEL_TASK(reg_a5)->frame_offset >= 0x40) {
            PLAYER_PANEL_TASK(reg_a5)->frame_offset = 0U;
        }
    }
    if (PLAYER_PANEL_TASK(reg_a5)->redraw != 0) {
        PLAYER_PANEL_TASK(reg_a5)->redraw = 0U;
        reg_a0 = (u8 *)(player_panel_step1_frames);
        temp_a1 = PLAYER_PANEL_TASK(reg_a5)->frame_offset;
        reg_a0 += temp_a1;
        reg_d4.w = *(u32 *)reg_a0;
        reg_d0.h[0] = PLAYER_PANEL_TASK(reg_a5)->column_offset;
        temp_a0 = PLAYER_PANEL_TASK(reg_a5)->row_offset;
        reg_d1.h[0] = temp_a0;
        reg_d2.w = 1;
        reg_d3.w = 0xB;
        deferred_text_put();
    }
}

void player_panel_step_2(void) {
    u16 temp_a0_2;

    if (PLAYER_PANEL_TASK(reg_a5)->step_initialized == 0) {
        PLAYER_PANEL_TASK(reg_a5)->step_initialized = 1U;
        if (PLAYER_PANEL_TASK(reg_a5)->player == 0) {
            p1_score_cells_mark();
        } else {
            p2_score_cells_mark();
        }
        reg_d2.b[0] = PLAYER_PANEL_TASK(reg_a5)->player;
        player_panel_text_clear();
        PLAYER_PANEL_TASK(reg_a5)->redraw = 1U;
        PLAYER_PANEL_TASK(reg_a5)->frame_offset = 0U;
        PLAYER_PANEL_TASK(reg_a5)->frame_timer.both = 0x101;
        reg_tmp.w = 0xDC0100;
        PLAYER_PANEL_TASK(reg_a5)->column_offset = (u16) reg_tmp.h[1];
        PLAYER_PANEL_TASK(reg_a5)->row_offset = (u16) reg_tmp.h[0];
        reg_tmp.w = ARCADE_ADDRESS_ENCODE(player_panel_step2_frames_p1);
        PLAYER_PANEL_TASK(reg_a5)->frames[0] = (u16) reg_tmp.h[1];
        PLAYER_PANEL_TASK(reg_a5)->frames[1] = (u16) reg_tmp.h[0];
        switch (PLAYER_PANEL_TASK(reg_a5)->player) { case 0: break; default:
            reg_tmp.w = 0xDC1200;
            PLAYER_PANEL_TASK(reg_a5)->column_offset = (u16) reg_tmp.h[1];
            PLAYER_PANEL_TASK(reg_a5)->row_offset = (u16) reg_tmp.h[0];
            reg_tmp.w = ARCADE_ADDRESS_ENCODE(player_panel_step2_frames_p2);
            PLAYER_PANEL_TASK(reg_a5)->frames[0] = (u16) reg_tmp.h[1];
            PLAYER_PANEL_TASK(reg_a5)->frames[1] = (u16) reg_tmp.h[0];
        }
    }
    PLAYER_PANEL_TASK(reg_a5)->frame_timer.b.countdown -= 1;
    if ((s8) PLAYER_PANEL_TASK(reg_a5)->frame_timer.b.countdown < 0) {
        PLAYER_PANEL_TASK(reg_a5)->frame_timer.b.countdown = PLAYER_PANEL_TASK(reg_a5)->frame_timer.b.interval;
        PLAYER_PANEL_TASK(reg_a5)->redraw = 1U;
        PLAYER_PANEL_TASK(reg_a5)->frame_offset += 4;
        if ((s16) PLAYER_PANEL_TASK(reg_a5)->frame_offset >= 0x20) {
            PLAYER_PANEL_TASK(reg_a5)->frame_offset = 0U;
        }
    }
    if (PLAYER_PANEL_TASK(reg_a5)->redraw != 0) {
        PLAYER_PANEL_TASK(reg_a5)->redraw = 0U;
        reg_tmp.h[1] = PLAYER_PANEL_TASK(reg_a5)->frames[0];
        reg_tmp.h[0] = PLAYER_PANEL_TASK(reg_a5)->frames[1];
        reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
        temp_a0_2 = PLAYER_PANEL_TASK(reg_a5)->frame_offset;
        reg_a0 += temp_a0_2;
        reg_d4.w = *(u32 *)reg_a0;
        reg_d0.h[0] = PLAYER_PANEL_TASK(reg_a5)->column_offset;
        reg_d1.h[0] = PLAYER_PANEL_TASK(reg_a5)->row_offset;
        reg_d3.w = 6;
        reg_d2.w = 0;
        deferred_text_put();
    }
}


void player_panel_step_3(void) {
    u16 temp_a0;
    u16 temp_a1;

    if (PLAYER_PANEL_TASK(reg_a5)->step_initialized == 0) {
        PLAYER_PANEL_TASK(reg_a5)->step_initialized = 1U;
        reg_d2.b[0] = PLAYER_PANEL_TASK(reg_a5)->player;
        player_panel_text_clear();
        PLAYER_PANEL_TASK(reg_a5)->redraw = 1U;
        PLAYER_PANEL_TASK(reg_a5)->frame_offset = 0U;
        PLAYER_PANEL_TASK(reg_a5)->frame_timer.both = 0x202;
        reg_tmp.w = 0xDC0200;
        PLAYER_PANEL_TASK(reg_a5)->column_offset = (u16) reg_tmp.h[1];
        PLAYER_PANEL_TASK(reg_a5)->row_offset = (u16) reg_tmp.h[0];
        switch (PLAYER_PANEL_TASK(reg_a5)->player) { case 0: break; default:
            reg_tmp.w = 0xDC1000;
            PLAYER_PANEL_TASK(reg_a5)->column_offset = (u16) reg_tmp.h[1];
            PLAYER_PANEL_TASK(reg_a5)->row_offset = (u16) reg_tmp.h[0];
        }
    }
    PLAYER_PANEL_TASK(reg_a5)->frame_timer.b.countdown -= 1;
    if ((s8) PLAYER_PANEL_TASK(reg_a5)->frame_timer.b.countdown < 0) {
        PLAYER_PANEL_TASK(reg_a5)->frame_timer.b.countdown = PLAYER_PANEL_TASK(reg_a5)->frame_timer.b.interval;
        PLAYER_PANEL_TASK(reg_a5)->redraw = 1U;
        PLAYER_PANEL_TASK(reg_a5)->frame_offset += 4;
        if ((s16) PLAYER_PANEL_TASK(reg_a5)->frame_offset >= 0x40) {
            PLAYER_PANEL_TASK(reg_a5)->frame_offset = 0U;
        }
    }
    if (PLAYER_PANEL_TASK(reg_a5)->redraw != 0) {
        PLAYER_PANEL_TASK(reg_a5)->redraw = 0U;
        reg_a0 = (u8 *)(player_panel_step3_frames);
        temp_a1 = PLAYER_PANEL_TASK(reg_a5)->frame_offset;
        reg_a0 += temp_a1;
        reg_d4.w = *(u32 *)reg_a0;
        reg_d0.h[0] = PLAYER_PANEL_TASK(reg_a5)->column_offset;
        temp_a0 = PLAYER_PANEL_TASK(reg_a5)->row_offset;
        reg_d1.h[0] = temp_a0;
        reg_d2.w = 1;
        reg_d3.w = 9;
        deferred_text_put();
    }
}

/* .sbss (the compiler lays these out in reverse) */
PlayerPanelRequest g_player_panel_p1 __attribute__((aligned(4)));
PlayerPanelRequest g_player_panel_p2 __attribute__((aligned(4)));
