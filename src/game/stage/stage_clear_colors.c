#include "common.h"

extern void *stage_clear_color_table_get_table[8];
typedef struct {
    u32 sprite;
    u8 *palette;
} StageClearColor;

struct StageClearArtTable {
    StageClearColor colors[5];
    /* 0x28 */ u16 unused_28[4];
};
extern struct StageClearArtTable stage_clear_backgrounds;

/* Each color has two retail words: the sprite followed by the palette address. */
#define STAGE_COLOR_WORD(index) ((u8 *)&stage_clear_backgrounds + (index) * (sizeof(StageClearColor) / 2))

s32 rng_next_unsigned();
extern s8 stage_clear_color_orders_shuffle_table[];
extern u16 g_game_frame;
extern s8 D_002BB430[];

void stage_clear_color_orders_shuffle(void) {
    reg_d6.w = 0;
    (*(s8 **)&reg_a4) = (s8 *)D_002BB430;
    reg_d7.w = 4;
    do {
choose_unassigned_color:
        rng_next_unsigned();
        (*(s8 **)&reg_a0) = (s8 *)stage_clear_color_orders_shuffle_table;
        reg_d0.h[0] += g_game_frame;
        reg_d0.h[0] &= 0x1F;
        (*(s8 **)&reg_a0) = &(*(s8 **)&reg_a0)[reg_d0.h[0]];
        reg_d0.w = 0;
        reg_d0.b[0] = *((s8 *)reg_a0);
        if ((1 << reg_d0.b[0]) & reg_d6.w) goto choose_unassigned_color;
        reg_d6.w = reg_d6.w | (1 << reg_d0.w);
        ((s8 *)reg_a4)[7] = reg_d0.b[0];
        (*(s8 **)&reg_a4) += 8;
    } while ((s16)(--reg_d7.h[0]) >= 0);
    reg_d7.w = 4;
    (*(s8 **)&reg_a4) = (s8 *)D_002BB430;
    do {
        (*(s8 **)&reg_a3) = ((s8 *)reg_a4);
        (*(s8 **)&reg_a3) += 7;
        reg_d5.b[0] = *((s8 *)reg_a3);
        reg_d6.w = 4;
        do {
            (*(s8 **)&reg_a3) -= 1;
            reg_d5.b[0] -= 1;
            if (0 > (s8) reg_d5.b[0]) {
                reg_d5.b[0] = 4;
            }
            *(*(s8 **)&reg_a3) = reg_d5.b[0];
        } while ((s16)(--reg_d6.h[0]) >= 0);
        (*(s8 **)&reg_a4) += 8;
    } while ((s16)(--reg_d7.h[0]) >= 0);
}

extern u16 g_stage_clear_color_index;
extern s16 g_stage_background_draw_mode;
extern u16 g_stage_colors_remaining;
extern u16 g_stage_zoom_index;
extern u16 g_stage_reveal_phase;
extern u16 g_stage_x4;

typedef union {
    u16 packed;
    struct {
        u8 period;
        u8 remaining;
    } frames;
} StageColorClock;

extern StageColorClock g_stage_color_clock;

void stage_clear_colors_reset(void) {
    g_stage_background_draw_mode = 0;
    g_stage_color_clock.packed = 0x0707;
    g_stage_reveal_phase = 0;
    g_stage_zoom_index = 7;
    g_stage_colors_remaining = 4;
    g_stage_clear_color_index = g_stage_x4;
}

void stage_clear_color_table_get(void)
{
    reg_d0.w = 0;
    reg_a0 = ARCADE_POINTER_TABLE_AT(u8 *, stage_clear_color_table_get_table, g_stage_clear_color_index & ~3);
    reg_a0 += 7;
    reg_a0 -= g_stage_colors_remaining;
    reg_d0.b[0] = (u8)*(s8 *)reg_a0;
}

s32 sprite_palette_load();

void stage_clear_colors_update(void) {
    if (g_stage_reveal_phase == 0) {
        g_stage_reveal_phase = 1;
        stage_clear_color_table_get();
        reg_d0.h[0] *= 2;
        reg_d0.h[0] += 1;
        reg_a0 = *(u8 **)STAGE_COLOR_WORD(reg_d0.h[0]);
        reg_d0.h[0] = 0x17;
        sprite_palette_load();
    }
    if (g_stage_reveal_phase == 1) {
        g_stage_zoom_index -= 1;
        g_stage_color_clock.frames.remaining -= 1;
        if ((s8) g_stage_color_clock.frames.remaining < 0) {
            g_stage_zoom_index = 7;
            g_stage_color_clock.frames.remaining = g_stage_color_clock.frames.period;
            g_stage_colors_remaining -= 1;
            stage_clear_color_table_get();
            reg_d0.h[0] *= 2;
            reg_d0.h[0] += 1;
            reg_a0 = *(u8 **)STAGE_COLOR_WORD(reg_d0.h[0]);
            reg_d0.h[0] = 0x17;
            sprite_palette_load();
            if (g_stage_colors_remaining == 0) {
                g_stage_color_clock.frames.remaining = 0x20;
                g_stage_reveal_phase = 2;
            }
        }
    }
    if (g_stage_reveal_phase == 2) {
        if (g_stage_zoom_index != 0) {
            g_stage_zoom_index -= 1;
        }
        g_stage_color_clock.frames.remaining -= 1;
        if ((s8) g_stage_color_clock.frames.remaining < 0) {
            g_stage_background_draw_mode = 1;
            goto finish_background_reveal;
        }
    }
    cond_flag = 1;
    return;
finish_background_reveal:
    cond_flag = 0;
}

void stage_clear_colors_stop(void) {
    *(u16 *)&g_stage_background_draw_mode = 0xFFFF;
}

s32 sprite_draw_layer1();
s32 sprite_draw_with_bullets_zoom();
extern u32 stage_clear_zoom_levels[];

void stage_clear_colors_apply(void) {
    u32 temp_a3;

    if (g_stage_background_draw_mode != -1) {
        stage_clear_color_table_get();
        reg_d0.h[0] *= 2;
        temp_a3 = *(u32 *)STAGE_COLOR_WORD(reg_d0.h[0]);
        reg_d1.w = 0x38001C00;
        reg_d1.w += 0xC800E400;
        reg_d2.w = temp_a3;
        reg_d3.h[0] = 0x38E0;
        reg_d4.h[0] = 0x17;
        if ((u16) g_stage_background_draw_mode == 0) {
            reg_d6.w = stage_clear_zoom_levels[g_stage_zoom_index];
            sprite_draw_with_bullets_zoom();
            return;
        }
        sprite_draw_layer1();
    }
}

extern u8 D_002BB438[];
extern u8 D_002BB440[];
extern u8 D_002BB448[];
extern u8 D_002BB450[];
extern u8 g_menu_wallpapers_1[];
extern u8 g_menu_wallpapers_3[];
extern u8 g_menu_wallpapers_5[];
extern u8 g_menu_wallpapers_7[];
extern u8 g_menu_wallpapers_9[];

s8 stage_clear_color_orders_shuffle_table[32] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x00, 0x01, 0x02, 0x03, 0x04, 0x00, 0x01, 0x02, 0x03, 0x04, 0x00,
    0x01, 0x02, 0x03, 0x04, 0x00, 0x01, 0x02, 0x03, 0x04, 0x00, 0x01, 0x02, 0x03, 0x04, 0x00, 0x01,
};

void *stage_clear_color_table_get_table[8] = {
    D_002BB430,
    D_002BB438,
    D_002BB440,
    D_002BB448,
    D_002BB450,
    0,
    0,
    0,
};

struct StageClearArtTable stage_clear_backgrounds = {
    {
        { 0x14B5, g_menu_wallpapers_1 },
        { 0x14B6, g_menu_wallpapers_3 },
        { 0x14B7, g_menu_wallpapers_5 },
        { 0x14B8, g_menu_wallpapers_7 },
        { 0x14B9, g_menu_wallpapers_9 },
    },
    { 0, 0, 0, 0 },
};

u32 stage_clear_zoom_levels[8] = {
    0x80008000, 0x90009000, 0xA000A000, 0xB000B000,
    0xC000C000, 0xD000D000, 0xE000E000, 0xF000F000,
};

/* .sbss (the compiler lays these out in reverse) */
u16 g_stage_reveal_phase __attribute__((aligned(4)));
StageColorClock g_stage_color_clock __attribute__((aligned(4)));
u16 g_stage_zoom_index __attribute__((aligned(4)));
u16 g_stage_colors_remaining __attribute__((aligned(4)));
s16 g_stage_background_draw_mode __attribute__((aligned(4)));

/* .bss (the compiler lays these out in reverse) */
u8 D_002BB470[64];
s16 stage_doors_clear_buffer[8];
s8 D_002BB430[48];

#ifdef DDPDOJ_PC
#include "pc_data_alias.h"

PC_DATA_ALIAS(D_002BB438, D_002BB430, 0x8);
PC_DATA_ALIAS(D_002BB440, D_002BB430, 0x10);
PC_DATA_ALIAS(D_002BB448, D_002BB430, 0x18);
PC_DATA_ALIAS(D_002BB450, D_002BB430, 0x20);
PC_DATA_ALIAS(D_002BB458, D_002BB430, 0x28);
PC_DATA_ALIAS(D_002BB45A, D_002BB430, 0x2a);
PC_DATA_ALIAS(D_002BB45C, D_002BB430, 0x2c);
PC_DATA_ALIAS(D_002BB45E, D_002BB430, 0x2e);

#endif

#ifdef DDPDOJ_PC
#include "pc_frame_regions.h"

_Static_assert(offsetof(StageClearColor, palette) == sizeof(StageClearColor) / 2, "stage art palette word");
_Static_assert(sizeof(StageColorClock) == 2, "stage color countdown size");
_Static_assert(offsetof(StageColorClock, frames.remaining) == 1, "stage color countdown offset");

const PcFrameRegion pc_clear_color_regions[] = {
    PC_FRAME_REGION(g_stage_reveal_phase),
    PC_FRAME_REGION(g_stage_color_clock.frames.remaining),
    PC_FRAME_REGION(g_stage_color_clock.frames.period),
    PC_FRAME_REGION(g_stage_zoom_index),
    PC_FRAME_REGION(g_stage_colors_remaining),
    PC_FRAME_REGION(g_stage_background_draw_mode),
    PC_FRAME_REGION(D_002BB470),
    PC_FRAME_REGION(stage_doors_clear_buffer),
    PC_FRAME_REGION(D_002BB430),
    { NULL, 0 },
};
#endif
