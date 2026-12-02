#include "palette.h"
#include "layout_check.h"
#include "common.h"
#include "black_label.h"
#include "continue_screen.h"
#include "task.h"

#include "arcade_frontend.h"

void continue_panel_step_countdown();
void continue_panel_step_erase_small();
void continue_panel_step_countdown_wide();
void continue_panel_step_erase_wide();


void (*continue_step_routines[8])(void) = {
    0,
    continue_panel_step_countdown,
    continue_panel_step_erase_small,
    continue_panel_step_countdown_wide,
    continue_panel_step_erase_wide,
    0,
    0,
    0,
};

char continue_text_continue[16] = " CONTINUE     ";

char continue_text_blank[16] = "              ";

u32 continue_title_frames[20] = {
    0xF8F001A, 0x102F001A, 0x107F001A, 0x10CF001A, 0x111F001A, 0x116F001A, 0x11BF001A, 0x120F001A,
    0x125F001A, 0x12AF001A, 0x12FF001A, 0x134F001A, 0x139F001A, 0x13EF001A, 0x143F001A, 0x148F001A,
    0x14DF001A, 0x152F001A, 0x0000, 0x0000,
};

/* The frames of each countdown digit, behind the table that points at them. */
typedef struct {
    /* 0x00 */ u32 *sets[10];
    /* 0x28 */ u32 frames[10][4];
} ContinueDigitFrames;

ContinueDigitFrames continue_digit_frames = {
    {
        continue_digit_frames.frames[0],
        continue_digit_frames.frames[1],
        continue_digit_frames.frames[2],
        continue_digit_frames.frames[3],
        continue_digit_frames.frames[4],
        continue_digit_frames.frames[5],
        continue_digit_frames.frames[6],
        continue_digit_frames.frames[7],
        continue_digit_frames.frames[8],
        continue_digit_frames.frames[9],
    },
    {
        { 0xBCF001A, 0xBD3001A, 0xBD7001A },
        { 0xC2F001A, 0xC33001A, 0xC37001A },
        { 0xC8F001A, 0xC93001A, 0xC97001A },
        { 0xCEF001A, 0xCF3001A, 0xCF7001A },
        { 0xD4F001A, 0xD53001A, 0xD57001A },
        { 0xDAF001A, 0xDB3001A, 0xDB7001A },
        { 0xE0F001A, 0xE13001A, 0xE17001A },
        { 0xE6F001A, 0xE73001A, 0xE77001A },
        { 0xECF001A, 0xED3001A, 0xED7001A },
        { 0xF2F001A, 0xF33001A, 0xF37001A },
    },
};

ContinuePlayer continue_player1 = { 0x36, 1, { 2, 3 }, { 4, 5 }, { 6, 7 }, { 8, 9 } };
ContinuePlayer continue_player2 = { 0x36, 0xF, { 2, 3 }, { 4, 5 }, { 6, 7 }, { 8, 9 } };

void bomb_palette_load(void);
void continue_panel_small_text_erase(void);
void continue_panel_step_done(void);
void continue_task_close_panel(void);

void player_slot_request_destroyed(void) {
    *(u16 *)&reg_d1 = 1;
    player_slot_request();
}

void player_slot_request_bomb_display(void) {
    *(u16 *)&reg_d1 = 9;
    player_slot_request();
}

extern u16 bomb_palette_load_first_table[];


void bomb_palette_load_first(void) {
    reg_a0 = (u8 *)bomb_palette_load_first_table;
    bomb_palette_load();
}

extern u16 bomb_palette_load_second_table[];


void bomb_palette_load_second(void) {
    reg_a0 = (u8 *)bomb_palette_load_second_table;
    bomb_palette_load();
}


void bomb_palette_load(void) {
    *(u16 *)&reg_d0 = 6;
    sprite_palette_load();
}

extern u16 continue_palette[];

void continue_panels_clear(void) {
    s32 var_a0;
    u8 *temp_a1;

    var_a0 = 0;
    do {
        temp_a1 = (u8 *)g_continue_panels + var_a0;
        (*(s8 *)((u8 *)(temp_a1) + (0))) = 0;
        var_a0 += 8;
        (*(s8 *)((u8 *)(temp_a1) + (1))) = 0;
        (*(s8 *)((u8 *)(temp_a1) + (2))) = 0;
        (*(s8 *)((u8 *)(temp_a1) + (3))) = 0;
        (*(s8 *)((u8 *)(temp_a1) + (4))) = 0;
        (*(s8 *)((u8 *)(temp_a1) + (5))) = 0;
        (*(s8 *)((u8 *)(temp_a1) + (6))) = 0;
        (*(s8 *)((u8 *)(temp_a1) + (7))) = 0;
    } while (var_a0 < 0x24);
    if (var_a0 < 0x2C) {
        do {
            *((u8 *)g_continue_panels + var_a0) = 0;
            var_a0 += 1;
        } while (var_a0 < 0x2C);
    }
    reg_a0 = (u8 *)continue_palette;
    reg_d0.h[0] = 0xD;
    text_palette_load();
}


void continue_panel_step_set(void) {
    u32 s_d0;
    u32 s_d1;
    u32 s_d2;
    u32 s_d3;
    u32 s_d4;
    u32 s_d5;
    u32 s_d6;
    u32 s_d7;
    u8 *s_a0;
    u8 *s_a1;
    u8 *s_a2;
    u8 *s_a3;
    u8 *s_a4;
    u8 *s_a5;
    u8 *s_a6;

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
    reg_a4 = (u8 *)g_continue_panels;
    if (reg_d1.h[0] == 0) {
        goto panel_selected;
    }
    reg_a4 = (u8 *)&g_continue_panels[1];
panel_selected:
    if (((ContinuePanel *)reg_a4)->step == reg_d0.h[0]) {
        goto restore_registers;
    }
    ((ContinuePanel *)reg_a4)->step = reg_d0.h[0];
    ((ContinuePanel *)reg_a4)->initialized = 0;
    ((ContinuePanel *)reg_a4)->player = reg_d1.h[0];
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

void continue_panel_close(void) {
    u32 s_d0;
    u32 s_d1;
    u32 s_d2;
    u32 s_d3;
    u32 s_d4;
    u32 s_d5;
    u32 s_d6;
    u32 s_d7;
    u8 *s_a0;
    u8 *s_a1;
    u8 *s_a2;
    u8 *s_a3;
    u8 *s_a4;
    u8 *s_a5;
    u8 *s_a6;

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
    reg_a4 = (u8 *)g_continue_panels;
    if (reg_d1.h[0] == 0) {
        goto check_panel_step;
    }
    if (g_continue_panels[0].step == 3) {
        goto erase_wide_panel;
    }
    reg_a4 = (u8 *)&g_continue_panels[1];
check_panel_step:
    if ((reg_d0.h[0] = ((ContinuePanel *)reg_a4)->step) == 0) {
        goto restore_registers;
    }
    reg_d2.h[0] = 2;
    if (reg_d0.h[0] == 1) {
        goto set_erase_step;
    }
erase_wide_panel:
    reg_d2.h[0] = 4;
set_erase_step:
    ((ContinuePanel *)reg_a4)->step = reg_d2.h[0];
    ((ContinuePanel *)reg_a4)->initialized = 0;
    ((ContinuePanel *)reg_a4)->player = reg_d1.h[0];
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

typedef void (*Fn)();


void continue_panels_update(u16 *arg0) {
    u16 *var_a0;
    u16 temp_v1_2;

    var_a0 = (u16 *)(arg0);
    reg_a4 = (u8 *)g_continue_panels;
    reg_d7.w = 1;
    do {
        temp_v1_2 = ((ContinuePanel *)reg_a4)->step;
        reg_d0.h[0] = temp_v1_2;
        if (temp_v1_2 != 0) {
            continue_step_routines[reg_d0.h[0]]();
        }
        var_a0 = (u16 *)(reg_a4 + sizeof(ContinuePanel));
        reg_a4 = (u8 *)(var_a0);
    } while ((s16)(--reg_d7.h[0]) >= 0);
}


s32 deferred_text_clear();
s32 text_layer_put_hex_digit();
s32 sfx_countdown();
#ifdef DEATH_LABEL
extern u8 credit_label_p1[];
extern u8 credit_label_p2[];
extern u16 g_p2_continue_count;
extern u16 g_p1_continue_count;
#endif

void continue_panel_step_countdown(void) {
    u16 temp_a0;

    stage_clear_running_check();
    if (cond_flag != 0) {
        continue_panel_small_text_erase();
        return;
    }
    if (((ContinuePanel *)reg_a4)->initialized == 0) {
        reg_d0.h[0] = 1;
        reg_d1.h[0] = 0x33;
        reg_a0 = (u8 *)continue_text_blank;
        reg_d2.h[0] = 2;
        text_layer_print();
        reg_d0.h[0] = 0xF;
        reg_d1.h[0] = 0x33;
        reg_a0 = (u8 *)continue_text_blank;
        reg_d2.h[0] = 2;
        text_layer_print();
        reg_d0.h[0] = 1;
        reg_d1.h[0] = 0x32;
        reg_a0 = (u8 *)continue_text_blank;
        reg_d2.h[0] = 2;
        text_layer_print();
        reg_d0.h[0] = 0xF;
        reg_d1.h[0] = 0x32;
        reg_a0 = (u8 *)continue_text_blank;
        reg_d2.h[0] = 2;
        text_layer_print();
        ((ContinuePanel *)reg_a4)->initialized = 1U;
        ((ContinuePanel *)reg_a4)->last_digit = 0U;
        reg_d0.h[0] = 0x8C;
        reg_d1.h[0] = 0x400;
        reg_d2.w = 3;
        reg_d3.w = 0x13;
        deferred_text_clear();
        reg_d0.h[0] = 0x74;
        reg_d1.h[0] = 0xC00;
        reg_d2.w = 7;
        reg_d3.w = 3;
        deferred_text_clear();
        reg_d0.h[0] = 1;
        reg_d1.h[0] = 0x33;
        if (((ContinuePanel *)reg_a4)->player != 0) {
            reg_d1.h[0] = 0x33;
            reg_d0.h[0] = 0xF;
        }
        ((ContinuePanel *)reg_a4)->text_y = (u16) reg_d1.h[0];
        ((ContinuePanel *)reg_a4)->text_x = (u16) reg_d0.h[0];
    }
    reg_d1.h[0] = ((ContinuePanel *)reg_a4)->text_y;
    temp_a0 = ((ContinuePanel *)reg_a4)->text_x;
    reg_d0.h[0] = temp_a0;
    reg_a0 = (u8 *)continue_text_continue;
    reg_d2.h[0] = 2;
    text_layer_print();
    reg_d4.w = 0;
    reg_d4.b[0] = (u8) ((ContinuePanel *)reg_a4)->countdown_digit;
    if (((ContinuePanel *)reg_a4)->last_digit != reg_d4.b[0]) {
        ((ContinuePanel *)reg_a4)->last_digit = (u8) reg_d4.b[0];
        sfx_countdown();
    }
    reg_d4.w = 0;
    reg_d4.b[0] = (u8) ((ContinuePanel *)reg_a4)->countdown_digit;
    reg_d0.h[0] = ((ContinuePanel *)reg_a4)->text_x;
    reg_d0.h[0] += 0xA;
    reg_d1.h[0] = ((ContinuePanel *)reg_a4)->text_y;
    reg_d2.h[0] = 2;
    text_layer_put_hex_digit();
#ifdef DEATH_LABEL
    if (((ContinuePanel *)reg_a4)->player == 0) {
        reg_d0.h[0] = 1;
        reg_d1.h[0] = 0x32;
        reg_a0 = (u8 *)credit_label_p1;
        reg_d2.h[0] = 2;
        text_layer_print();
        reg_d0.h[0] = 1;
        reg_d4.w = 0;
        reg_d1.h[0] = 0x32;
        reg_d2.h[0] = 2;
        reg_d4.h[0] = g_p1_continue_count;
        reg_d0.h[0] += 0xA;
        text_layer_put_hex_digit();
    } else {
        reg_d0.h[0] = 0xF;
        reg_d1.h[0] = 0x32;
        reg_a0 = (u8 *)credit_label_p2;
        reg_d2.h[0] = 2;
        text_layer_print();
        reg_d0.h[0] = 0xF;
        reg_d4.w = 0;
        reg_d1.h[0] = 0x32;
        reg_d2.h[0] = 2;
        reg_d4.h[0] = g_p2_continue_count;
        reg_d0.h[0] += 0xA;
        text_layer_put_hex_digit();
    }
#endif
}


void continue_panel_step_erase_small(void) {
    if (((ContinuePanel *)reg_a4)->initialized != 0) {
        continue_panel_step_done();
        return;
    }
    ((ContinuePanel *)reg_a4)->initialized = 1U;
    continue_panel_small_text_erase();
}


void continue_panel_small_text_erase() {
    reg_d0.h[0] = 1;
    reg_d1.h[0] = 0x33;
    if (((ContinuePanel *)reg_a4)->player != 0) {
        reg_d1.h[0] = 0x33;
        reg_d0.h[0] = 0xF;
    }
    ((ContinuePanel *)reg_a4)->text_y = (u16) reg_d1.h[0];
    ((ContinuePanel *)reg_a4)->text_x = (u16) reg_d0.h[0];
    reg_a0 = (u8 *)continue_text_blank;
    reg_d2.h[0] = 2;
    text_layer_print();
    continue_panel_step_done();
    if (((ContinuePanel *)reg_a4)->player == 0) {
        reg_d0.h[0] = 1;
        reg_d1.h[0] = 0x32;
        reg_a0 = (u8 *)continue_text_blank;
        reg_d2.h[0] = 2;
        text_layer_print();
        return;
    }
    reg_d0.h[0] = 0xF;
    reg_d1.h[0] = 0x32;
    reg_a0 = (u8 *)continue_text_blank;
    reg_d2.h[0] = 2;
    text_layer_print();
}


void continue_panel_step_done(void) {
    *(*(s16 **)&reg_a4) = 0;
}

s32 deferred_text_put();
s32 deferred_text_put_sheet();
#ifdef DEATH_LABEL
s32 text_layer_put_hex_digit();
extern u8 credit_label_p1[];
extern u8 credit_label_p2[];
extern u16 g_p2_continue_count;
extern u16 g_p1_continue_count;
#endif

void continue_panel_step_countdown_wide(void) {
    s32 temp_a3;
    u32 temp_a2;
    u32 temp_a3_2;
    u8 temp_a0;

    if (((ContinuePanel *)reg_a4)->initialized == 0) {
        ((ContinuePanel *)reg_a4)->initialized = 1U;
        ((ContinuePanel *)reg_a4)->last_digit = 0U;
        ((ContinuePanel *)reg_a4)->title_frame_offset = 0U;
        ((ContinuePanel *)reg_a4)->title_frame_delay.h = 3;
        ((ContinuePanel *)reg_a4)->digit_frame_offset = 0U;
        ((ContinuePanel *)reg_a4)->digit_frame_delay.h = 1;
        reg_d0.h[0] = 1;
        reg_d1.h[0] = 0x33;
        reg_a0 = (u8 *)continue_text_blank;
        reg_d2.h[0] = 2;
        text_layer_print();
        reg_d0.h[0] = 0xF;
        reg_d1.h[0] = 0x33;
        reg_a0 = (u8 *)continue_text_blank;
        reg_d2.h[0] = 2;
        text_layer_print();
        g_continue_panels[1].step = 0;
    }
#ifdef DEATH_LABEL
    reg_d0.h[0] = 1;
    reg_d1.h[0] = 0x32;
    reg_a0 = (u8 *)credit_label_p1;
    reg_d2.h[0] = 2;
    text_layer_print();
    reg_d0.h[0] = 1;
    reg_d4.w = 0;
    reg_d1.h[0] = 0x32;
    reg_d2.h[0] = 2;
    reg_d4.h[0] = g_p1_continue_count;
    reg_d0.h[0] += 0xA;
    text_layer_put_hex_digit();
    reg_d0.h[0] = 0xF;
    reg_d1.h[0] = 0x32;
    reg_a0 = (u8 *)credit_label_p2;
    reg_d2.h[0] = 2;
    text_layer_print();
    reg_d0.h[0] = 0xF;
    reg_d4.w = 0;
    reg_d1.h[0] = 0x32;
    reg_d2.h[0] = 2;
    reg_d4.h[0] = g_p2_continue_count;
    reg_d0.h[0] += 0xA;
    text_layer_put_hex_digit();
#endif
    ((ContinuePanel *)reg_a4)->title_frame_delay.b[1] -= 1;
    if ((s8) ((ContinuePanel *)reg_a4)->title_frame_delay.b[1] < 0) {
        ((ContinuePanel *)reg_a4)->title_frame_delay.b[1] = ((ContinuePanel *)reg_a4)->title_frame_delay.b[0];
        reg_tmp.h[0] = ((ContinuePanel *)reg_a4)->title_frame_offset;
        temp_a3 = reg_tmp.h[0] & ~3;
        temp_a2 = *(u32 *)((u8 *)continue_title_frames + temp_a3);
        reg_d4.w = temp_a2;
        reg_d0.h[0] = 0x8C;
        reg_d1.h[0] = 0x400;
        reg_d2.w = 3;
        reg_d3.w = 0x13;
        deferred_text_put();
        ((ContinuePanel *)reg_a4)->title_frame_offset += 4;
        if (((ContinuePanel *)reg_a4)->title_frame_offset == 0x44) {
            ((ContinuePanel *)reg_a4)->title_frame_offset = 0U;
        }
    }
    reg_d4.w = 0;
    reg_d4.b[0] = (u8) ((ContinuePanel *)reg_a4)->countdown_digit;
    reg_a0 = (u8 *)continue_digit_frames.sets[reg_d4.h[0]];
    reg_a0 += ((ContinuePanel *)reg_a4)->digit_frame_offset;
    temp_a3_2 = *(u32 *)reg_a0;
    reg_d4.w = temp_a3_2;
    reg_d0.h[0] = 0x74;
    reg_d1.h[0] = 0xC00;
    reg_d2.w = 7;
    reg_d3.w = 3;
    reg_d5.h[0] = 0xC;
    deferred_text_put_sheet();
    ((ContinuePanel *)reg_a4)->digit_frame_delay.b[1] -= 1;
    if ((s8) ((ContinuePanel *)reg_a4)->digit_frame_delay.b[1] < 0) {
        ((ContinuePanel *)reg_a4)->digit_frame_delay.b[1] = ((ContinuePanel *)reg_a4)->digit_frame_delay.b[0];
        ((ContinuePanel *)reg_a4)->digit_frame_offset += 4;
        if ((s16) ((ContinuePanel *)reg_a4)->digit_frame_offset >= 0xC) {
            ((ContinuePanel *)reg_a4)->digit_frame_offset = 0U;
        }
    }
    reg_d4.w = 0;
    reg_d4.b[0] = (u8) ((ContinuePanel *)reg_a4)->countdown_digit;
    temp_a0 = ((ContinuePanel *)reg_a4)->last_digit;
    if (temp_a0 != reg_d4.b[0]) {
        ((ContinuePanel *)reg_a4)->last_digit = (u8) reg_d4.b[0];
        sfx_countdown();
    }
}

void continue_panel_step_erase_wide() {
    if (((ContinuePanel *)reg_a4)->initialized == 0) {
        ((ContinuePanel *)reg_a4)->initialized = 1U;
        reg_d0.h[0] = 0x8C;
        reg_d1.h[0] = 0x400;
        reg_d2.w = 3;
        reg_d3.w = 0x13;
        deferred_text_clear();
        reg_d0.h[0] = 0x74;
        reg_d1.h[0] = 0xC00;
        reg_d2.w = 7;
        reg_d3.w = 3;
        deferred_text_clear();
        reg_d0.h[0] = 1;
        reg_d1.h[0] = 0x32;
        reg_a0 = (u8 *)continue_text_blank;
        reg_d2.h[0] = 2;
        text_layer_print();
        reg_d0.h[0] = 0xF;
        reg_d1.h[0] = 0x32;
        reg_a0 = (u8 *)continue_text_blank;
        reg_d2.h[0] = 2;
        text_layer_print();
    }
    ((ContinuePanel *)reg_a4)->step = 0;
}


LAYOUT_ASSERT(LAYOUT_OFFSET(ContinueTask, player_data) == 8, "continue task player address");
LAYOUT_ASSERT(LAYOUT_OFFSET(ContinueTask, unread_14) == 0x14, "continue task initialization field");

void continue_count_store(void)
{
    CONTINUE_TASK(reg_a5)->countdown.both = 0x93C;
    reg_tmp.h[1] = ((ContinuePlayer *)reg_a4)->countdown_digit[0];
    reg_tmp.h[0] = ((ContinuePlayer *)reg_a4)->countdown_digit[1];
    reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    reg_d0.b[0] = CONTINUE_TASK(reg_a5)->countdown.timer.digit;
    *reg_a0 = reg_d0.b[0];
}

s32 hud_p1_caption_clear_shifted();
s32 hud_p2_caption_clear_shifted();

void continue_task_begin() {
    CONTINUE_TASK(reg_a5)->step = 1;
    reg_a4 = (u8 *)&continue_player1;
    if (CONTINUE_TASK(reg_a5)->player != 0) {
        reg_a4 = (u8 *)&continue_player2;
    }
    reg_tmp.w = ARCADE_ADDRESS_ENCODE(reg_a4);
    CONTINUE_TASK(reg_a5)->player_data[0] = (u16) reg_tmp.h[1];
    CONTINUE_TASK(reg_a5)->player_data[1] = (u16) reg_tmp.h[0];
    CONTINUE_TASK(reg_a5)->unread_14 = 1;
    reg_d0.b[0] = CONTINUE_TASK(reg_a5)->player;
    player_panel_show();
    if (CONTINUE_TASK(reg_a5)->player == 0) {
        hud_p1_caption_clear_shifted();
    } else {
        hud_p2_caption_clear_shifted();
    }
    continue_count_store();
}


void continue_task_finish(void) {
    CONTINUE_TASK(reg_a5)->step = 2;
    continue_count_store();
    continue_task_close_panel();
}


void continue_task_close_panel(void) {
    reg_d1.w = 0;
    reg_d1.b[0] = CONTINUE_TASK(reg_a5)->player;
    continue_panel_close();
    task_stop_self();
}

s32 fades_reset();                            /* extern */
s32 sound_stop_effects();                            /* extern */
extern u16 g_loop;
extern u16 g_stage;
extern u8 g_game_over_after_continue;

void continue_to_game_over(void) {
    music_stop();
    sound_stop_effects();
    fades_reset();
    task_reset_all();
    reg_d0.h[0] = TASK_GAME_OVER;
    task_start();
    if (g_loop != 1) {
        if ((s32) 0 < g_stage) {
            goto block_3;
        }
    } else {
block_3:
        g_game_over_after_continue = 1;
    }
}

s32 bee_counts_reset();
s32 credit_display_changed_check();
s32 enemies_stop();
s32 game_both_players_out_check();
extern u8 g_setting_continue;
extern u8 g_simulation_active;

void continue_task(void) {
#ifdef DDPDOJ_PC
    /* A reused task slot has no valid player address until its first update. */
    if (CONTINUE_TASK(reg_a5)->step != 0)
#endif
    {
        reg_tmp.h[1] = CONTINUE_TASK(reg_a5)->player_data[0];
        reg_tmp.h[0] = CONTINUE_TASK(reg_a5)->player_data[1];
        reg_a4 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    }
    if (CONTINUE_TASK(reg_a5)->step == 0) {
        continue_task_begin();
        return;
    }
    if (CONTINUE_TASK(reg_a5)->step == 2) {
        continue_task_close_panel();
        return;
    }
    if (CONTINUE_TASK(reg_a5)->step == 3) {
        continue_task_finish();
        return;
    }
    if (CONTINUE_TASK(reg_a5)->step == 4) {
        continue_to_game_over();
        return;
    }
    if (g_loop != 0 && GAME_RULE(1, g_stage == 4)) {
        goto continue_expired;
    }
    if (g_setting_continue == 0) {
        goto continue_expired;
    }
    if (g_simulation_active != 0) {
        goto continue_expired;
    }
    game_both_players_out_check();
    if (cond_flag == 0) {
        goto check_small_panel;
    }
    if (CONTINUE_TASK(reg_a5)->wide_panel != 0) {
        goto show_wide_panel;
    }
    CONTINUE_TASK(reg_a5)->wide_panel = 1;
    bee_counts_reset();
    continue_count_store();
show_wide_panel:
    reg_d0.w = 3;
    reg_d1.w = 0;
    continue_panel_step_set();
    enemies_stop();
    goto poll_continue_input;
check_small_panel:
    if (CONTINUE_TASK(reg_a5)->wide_panel == 0) {
        goto show_small_panel;
    }
    CONTINUE_TASK(reg_a5)->wide_panel = 0;
    reg_d1.w = 0;
    reg_d1.b[0] = CONTINUE_TASK(reg_a5)->player;
    continue_panel_close();
    continue_count_store();
show_small_panel:
    reg_d0.w = 1;
    reg_d1.w = 0;
    reg_d1.b[0] = CONTINUE_TASK(reg_a5)->player;
    continue_panel_step_set();
poll_continue_input:
    stage_clear_running_check();
    if (cond_flag != 0) {
        return;
    }
    reg_tmp.h[1] = ((ContinuePlayer *)reg_a4)->pressed[0];
    reg_tmp.h[0] = ((ContinuePlayer *)reg_a4)->pressed[1];
    reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    reg_call_target = (Fn)reg_a0;
    reg_call_target();
    if (((reg_d0.h[0] &= 0x70) & 0xFFFF) == 0) {
        goto tick_countdown;
    }
    game_both_players_out_check();
    if (cond_flag == 0) {
        goto advance_countdown;
    }
    reg_d0.w = 0;
    reg_d0.b[0] = CONTINUE_TASK(reg_a5)->player;
    reg_d1.h[0] = 8;
    player_slot_request();
    goto tick_countdown;
advance_countdown:
    CONTINUE_TASK(reg_a5)->countdown.timer.frames = 0;
tick_countdown:
    CONTINUE_TASK(reg_a5)->countdown.timer.frames -= 1;
    if ((s8) CONTINUE_TASK(reg_a5)->countdown.timer.frames >= 0) {
        goto refresh_credits;
    }
    CONTINUE_TASK(reg_a5)->countdown.timer.frames = 60;
    CONTINUE_TASK(reg_a5)->countdown.timer.digit -= 1;
    if ((s8) CONTINUE_TASK(reg_a5)->countdown.timer.digit >= 0) {
        goto refresh_credits;
    }
continue_expired:
    reg_tmp.h[1] = ((ContinuePlayer *)reg_a4)->reset_discount[0];
    reg_tmp.h[0] = ((ContinuePlayer *)reg_a4)->reset_discount[1];
    reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    reg_call_target = (Fn)reg_a0;
    reg_call_target();
    if (g_simulation_active != 0) {
        goto start_game_over;
    }
    if (GAME_RULE(g_loop != 0, 0)) {
        goto start_game_over;
    }
    game_both_players_out_check();
    if (cond_flag == 0) {
        goto finish_player_continue;
    }
start_game_over:
    CONTINUE_TASK(reg_a5)->step = 4;
    continue_to_game_over();
    return;
finish_player_continue:
    CONTINUE_TASK(reg_a5)->step = 3;
    continue_task_finish();
    return;
refresh_credits:
    reg_d0.w = 0;
    reg_d0.b[0] = CONTINUE_TASK(reg_a5)->player;
    credit_display_changed_check();
    if (cond_flag == 0) {
        goto select_digit_panel;
    }
    continue_count_store();
select_digit_panel:
    game_both_players_out_check();
    if (cond_flag == 0) {
        goto store_player_digit;
    }
    reg_d0.b[0] = CONTINUE_TASK(reg_a5)->countdown.timer.digit;
    g_continue_panels[0].countdown_digit = reg_d0.b[0];
    return;
store_player_digit:
    reg_tmp.h[1] = ((ContinuePlayer *)reg_a4)->countdown_digit[0];
    reg_tmp.h[0] = ((ContinuePlayer *)reg_a4)->countdown_digit[1];
    reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    reg_d0.b[0] = CONTINUE_TASK(reg_a5)->countdown.timer.digit;
    *reg_a0 = reg_d0.b[0];
}

ContinuePanel g_continue_panels[2];

LAYOUT_ASSERT(sizeof(ContinuePanel) == 0x16, "continue panel stride");
LAYOUT_ASSERT(LAYOUT_OFFSET(ContinuePanel, countdown_digit) == 0xa, "continue digit address");
