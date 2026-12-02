#include "common.h"
#include "test_mode.h"

extern void *test_system_item_texts[8];
typedef void (*ValuePrinter)(void);
extern ValuePrinter test_system_value_printers[8];

s32 input_get_p1_pressed();
void test_system_print_blank_note(void);
s32 sfx_confirm();
s32 sfx_cursor_move();

extern u16 test_system_cursor_rows[];
extern s32 test_system_text_title[];
extern s32 test_system_text_help_select[];
extern s32 test_system_text_help_setting[];
extern u8 test_system_text_coin_mode[];
extern u8 test_system_text_continue[];
extern u8 test_system_text_demo_sound[];
extern u8 test_system_text_chute_type[];
extern u8 test_system_text_exit[];
extern TestSettingLabel test_system_coin_mode_names[];
extern u8 test_system_coin_continue_note[];
extern s32 test_system_blank_note[];
extern TestSettingLabel test_system_off_on_names[];
extern TestSettingLabel test_system_chute_type_names[];

void test_system_cursor_erase(void) {
    reg_d0.w = 3;
    reg_d1.w = 4;
    reg_a0 = (u8 *)test_system_cursor_rows;
    reg_d1.b[0] -= *(u8 *)&g_test_cursor;
    reg_d1.h[0] += reg_d1.h[0];
    reg_d0.h[0] = (reg_d1.h[0] != 0) ? *(u16 *)((u8 *)((u16 *)reg_a0) + ((s16)reg_d1.h[0] & ~1)) : *(u16 *)reg_a0;
    reg_d2.w = -2U;
    test_cursor_put();
}

void test_system_cursor_draw(void) {
    reg_d0.w = 3;
    reg_d1.w = 4;
    reg_a0 = (u8 *)test_system_cursor_rows;
    reg_d1.b[0] -= *(u8 *)&g_test_cursor;
    reg_d1.h[0] += reg_d1.h[0];
    reg_d1.h[0] = (reg_d1.h[0] != 0) ? *(u16 *)((u8 *)((u16 *)reg_a0) + ((s16)reg_d1.h[0] & ~1)) : *(u16 *)reg_a0;
    reg_d2.w = 0;
    test_cursor_put();
}

void test_system_begin(void) {
    layers_clear_all();
    test_palettes_load();
    g_test_cursor = 0;
    g_test_redraw = 1;
    reg_d0.h[0] = 0;
    reg_a0 = (u8 *)test_system_text_title;
    test_print_lines();
    reg_a0 = (u8 *)test_system_text_help_select;
    test_print_lines();
    reg_a0 = (u8 *)test_system_text_help_setting;
    test_print_lines();
    test_system_cursor_draw();
    reg_d0.w = 0;
}

void test_system_print_items(void) {

    reg_a0 = test_system_text_coin_mode;
    reg_d0.h[0] = 0;
    test_print_lines();
    reg_a0 = test_system_text_continue;
    test_print_lines();
    reg_a0 = test_system_text_demo_sound;
    test_print_lines();
    reg_a0 = test_system_text_chute_type;
    test_print_lines();
    reg_a0 = test_system_text_exit;
    test_print_lines();
    reg_d0.w = 0;
    reg_d0.b[0] = (u8) g_test_cursor;
    reg_a0 = test_system_item_texts[reg_d0.h[0]];
    reg_d0.h[0] = 2;
    test_print_lines();
}

void test_system_print_coin_mode(void) {
    reg_a0 = (u8 *)test_system_coin_mode_names;
    reg_d0.w = 0;
    reg_d0.b[0] = g_setting_coin_mode;
    reg_d0.h[0] <<= 5;
    reg_a0 += reg_d0.h[0];
    reg_d0.h[0] = 7;
    reg_d1.h[0] = 0x2A;
    reg_d2.h[0] = reg_d7.h[0];
    test_print_at();
    if (g_setting_coin_mode != 0x11) {
        test_system_print_blank_note();
        return;
    }
    reg_a0 = (u8 *)test_system_coin_continue_note;
    reg_d0.h[0] = 7;
    reg_d1.h[0] = 0x29;
    reg_d2.h[0] = reg_d7.h[0];
    test_print_at();
}

void test_system_print_blank_note(void) {
    reg_a0 = (u8 *)test_system_blank_note;
    reg_d0.h[0] = 7;
    reg_d1.h[0] = 0x29;
    reg_d2.h[0] = reg_d7.h[0];
    test_print_at();
}

void test_system_print_continue(void)
{
    u8 *label;

    reg_d0.w = 0;
    reg_d0.b[0] = g_setting_continue;
    reg_a0 = (u8 *)test_system_off_on_names;
    reg_d0.h[0] <<= 5;
    label = reg_a0 + reg_d0.h[0];
    reg_d0.h[0] = 7;
    reg_d1.h[0] = 0x24;
    reg_d2.h[0] = reg_d7.h[0];
    reg_a0 = label;
    test_print_at();
}

void test_system_print_demo_sound(void)
{
    reg_d0.w = 0;
    reg_d0.b[0] = g_setting_demo_sound;
    reg_d0.h[0] <<= 5;
    reg_a0 = (u8 *)test_system_off_on_names;
    reg_a0 += reg_d0.h[0];
    reg_d0.h[0] = 7;
    reg_d1.h[0] = 0x1E;
    reg_d2.h[0] = reg_d7.h[0];
    test_print_at();
}

void test_system_print_chute_type(void) {
    reg_a0 = (u8 *)test_system_chute_type_names;
    reg_d0.w = 0;
    reg_d0.b[0] = g_setting_chute_type;
    reg_d0.h[0] <<= 5;
    reg_a0 += reg_d0.h[0];
    reg_d0.h[0] = 7;
    reg_d1.h[0] = 0x18;
    reg_d2.h[0] = reg_d7.h[0];
    test_print_at();
}

typedef void (*Fn)();

void test_system_print_values(void) {
    ValuePrinter printer;

    reg_d7.h[0] = 0;
    test_system_print_coin_mode();
    reg_d7.h[0] = 0;
    test_system_print_continue();
    reg_d7.h[0] = 0;
    test_system_print_demo_sound();
    reg_d7.h[0] = 0;
    test_system_print_chute_type();
    reg_d0.w = 0;
    reg_d0.b[0] = (u8) g_test_cursor;
    printer = test_system_value_printers[reg_d0.h[0]];
#ifdef DDPDOJ_PC
    if (printer == (ValuePrinter)-1) {
        reg_d0.w = (u32)-1;
        return;
    }
#endif
    reg_d0.w = ARCADE_ADDRESS_ENCODE(printer);
    if (reg_d0.w != -1U) {
        reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_d0.w);
        reg_d7.h[0] = 2;
        reg_call_target = (Fn)reg_a0;
        reg_call_target();
    }
}
#include "entity.h"
#include "sdk/ps2sdk.h"

void test_system_update(void) {
    s64 selected;
    s64 selected_2;

    input_get_p1_pressed();
    if (reg_d0.w & 1) {
        g_test_redraw = 1;
        sfx_cursor_move();
        test_system_cursor_erase();
        g_test_cursor -= 1;
        if (0 > g_test_cursor) {
            g_test_cursor = 4;
        }
        test_system_cursor_draw();
    }
    input_get_p1_pressed();
    if (reg_d0.w & 2) {
        g_test_redraw = 1;
        sfx_cursor_move();
        test_system_cursor_erase();
        g_test_cursor += 1;
        if (g_test_cursor > 4) {
            g_test_cursor = 0;
        }
        test_system_cursor_draw();
    }
    input_get_p1_pressed();
    if (reg_d0.w & 4) {
        g_test_redraw = 1;
        if (g_test_cursor != 4) {
            sfx_cursor_move();
        }
        if (g_test_cursor == 0) {
            g_setting_coin_mode -= 1;
            if (0 > (s8) g_setting_coin_mode) {
                g_setting_coin_mode = 0x12;
            }
        }
        selected = g_test_cursor;
        if (selected == 1) {
            g_setting_continue -= 1;
            g_setting_continue &= 1;
        }
        if (selected == 2) {
            g_setting_demo_sound -= 1;
            g_setting_demo_sound &= 1;
        }
        if (selected == 3) {
            g_setting_chute_type -= 1;
            if (0 > (s8) g_setting_chute_type) {
                g_setting_chute_type = 2;
            }
        }
    }
    input_get_p1_pressed();
    if (reg_d0.w & 8) {
        g_test_redraw = 1;
        if (g_test_cursor != 4) {
            sfx_cursor_move();
        }
        if (g_test_cursor == 0) {
            g_setting_coin_mode += 1;
            if ((s8) g_setting_coin_mode >= 0x13) {
                g_setting_coin_mode = 0;
            }
        }
        selected_2 = g_test_cursor;
        if (selected_2 == 1) {
            g_setting_continue += 1;
            g_setting_continue &= 1;
        }
        if (selected_2 == 2) {
            g_setting_demo_sound += 1;
            g_setting_demo_sound &= 1;
        }
        if (selected_2 == 3) {
            g_setting_chute_type += 1;
            if ((s8) g_setting_chute_type >= 3) {
                g_setting_chute_type = 0;
            }
        }
    }
    input_get_p1_pressed();
    if ((reg_d0.w & 0x10) && (g_test_cursor == 4)) {
        sfx_confirm();
        reg_d0.w = 0;
        test_screen_request();
    } else if (g_test_redraw != 0) {
        g_test_redraw = 0;
        test_system_print_items();
        test_system_print_values();
    }
    cond_flag = 0;
}

u16 test_system_cursor_rows[8] = {
    0x0014, 0x001A, 0x0020, 0x0026, 0x002C, 0x0000, 0x0000, 0x0000,
};

s32 test_system_text_title[8] = {
    0x53003205, 0x45545359, 0x4F43204D, 0x4749464E, 0x54415255, 0xFF4E4F49, 0x00000000, 0x00000000,
};

u8 test_system_text_coin_mode[16] = {
    0x04, 0x2C, 0x00, 0x31, 0x2E, 0x20, 0x43, 0x4F, 0x49, 0x4E, 0x20, 0x4D, 0x4F, 0x44, 0x45, 0xFF,
};

u8 test_system_text_continue[16] = {
    0x04, 0x26, 0x00, 0x32, 0x2E, 0x20, 0x43, 0x4F, 0x4E, 0x54, 0x49, 0x4E, 0x55, 0x45, 0xFF, 0x00,
};

u8 test_system_text_demo_sound[32] = {
    0x04, 0x20, 0x00, 0x33, 0x2E, 0x20, 0x44, 0x45, 0x4D, 0x4F, 0x20, 0x53, 0x4F, 0x55, 0x4E, 0x44,
    0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

u8 test_system_text_chute_type[24] = {
    0x04, 0x1A, 0x00, 0x34, 0x2E, 0x20, 0x43, 0x48, 0x55, 0x54, 0x45, 0x20, 0x54, 0x59, 0x50, 0x45,
    0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

u8 test_system_text_exit[14] = {
    0x04, 0x14, 0x00, 0x35, 0x2E, 0x20, 0x45, 0x58, 0x49, 0x54, 0xFF, 0x00, 0x00, 0x00,
};

s32 test_system_text_help_select[8] = {
    0x53000801, 0x43454C45, 0x3D202054, 0x20503120, 0x6F205055, 0x4F442072, 0x00FF4E57, 0x00000000,
};

s32 test_system_text_help_setting[8] = {
    0x53000701, 0x49545445, 0x3D20474E, 0x20503120, 0x5446454C, 0x20726F20, 0x48474952, 0x0000FF54,
};

void *test_system_item_texts[8] = {
    test_system_text_coin_mode,
    test_system_text_continue,
    test_system_text_demo_sound,
    test_system_text_chute_type,
    test_system_text_exit,
    0,
    0,
    0,
};

TestSettingLabel test_system_coin_mode_names[19] = {
    {"1 COIN  1 CREDIT               ", 0xFF},
    {"1 COIN  2 CREDITS              ", 0xFF},
    {"1 COIN  3 CREDITS              ", 0xFF},
    {"1 COIN  4 CREDITS              ", 0xFF},
    {"1 COIN  5 CREDITS              ", 0xFF},
    {"1 COIN  6 CREDITS              ", 0xFF},
    {"1 COIN  7 CREDITS              ", 0xFF},
    {"1 COIN  8 CREDITS              ", 0xFF},
    {"1 COIN  9 CREDITS              ", 0xFF},
    {"2 COINS 1 CREDIT               ", 0xFF},
    {"3 COINS 1 CREDIT               ", 0xFF},
    {"4 CONIS 1 CREDIT               ", 0xFF},
    {"5 COINS 1 CREDIT               ", 0xFF},
    {"6 COINS 1 CREDIT               ", 0xFF},
    {"7 COINS 1 CREDIT               ", 0xFF},
    {"8 COINS 1 CREDIT               ", 0xFF},
    {"9 COINS 1 CREDIT               ", 0xFF},
    {"2 COINS START                  ", 0xFF},
    {"FREE PLAY                      ", 0xFF},
};

u8 test_system_coin_continue_note[32] = {
    0x31, 0x20, 0x43, 0x4F, 0x49, 0x4E, 0x20, 0x43, 0x4F, 0x4E, 0x54, 0x49, 0x4E, 0x55, 0x45, 0x20,
    0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0xFF,
};

TestSettingLabel test_system_off_on_names[2] = {
    {"OFF                            ", 0xFF},
    {"ON                             ", 0xFF},
};

TestSettingLabel test_system_chute_type_names[3] = {
    {"2 CHUTES SINGLE                ", 0xFF},
    {"2 CHUTES MULTI                 ", 0xFF},
    {"1 CHUTE  SINGLE                ", 0xFF},
};

s32 test_system_blank_note[8] = {
    0x20202020, 0x20202020, 0x20202020, 0x20202020, 0x20202020, 0x20202020, 0x20202020, 0xFF202020,
};

ValuePrinter test_system_value_printers[8] = {
    test_system_print_coin_mode,
    test_system_print_continue,
    test_system_print_demo_sound,
    test_system_print_chute_type,
    (ValuePrinter)-1,
};
