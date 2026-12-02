#include "common.h"
#include "arcade_gameplay.h"
#include "entity.h"
#include "stage3_boss.h"

void stage3_boss_legs_draw(void);
void stage3_boss_body_draw(void);
void stage3_boss_bar_left_draw(void);
void stage3_boss_bar_right_draw(void);
void stage3_boss_lid_left_draw(void);
void stage3_boss_lid_right_draw(void);
void stage3_boss_turret_left_draw(void);
void stage3_boss_turret_right_draw(void);
void stage3_boss_six_gun_draw(void);
void stage3_boss_entrance_draw(void);

/* The draw routine of every part of the boss, by part number. */
void (*stage3_boss_draw_routines[])(void) = {
    stage3_boss_legs_draw,
    stage3_boss_body_draw,
    stage3_boss_bar_left_draw,
    stage3_boss_bar_right_draw,
    stage3_boss_lid_left_draw,
    stage3_boss_lid_right_draw,
    stage3_boss_turret_left_draw,
    stage3_boss_turret_right_draw,
    stage3_boss_six_gun_draw,
    stage3_boss_entrance_draw,
    (void (*)(void))-1,
};

extern u32 stage3_boss_legs_draw_table[];

void stage3_boss_legs_draw(void) {
    u16 temp_a1;
    u16 temp_a3;

    reg_a0 = (u8 *)stage3_boss_legs_draw_table;
    temp_a3 = STAGE3_EXTRA(reg_a6)->legs_anim;
    reg_a0 += temp_a3;
    reg_tmp.h[0] = STAGE3_EXTRA(reg_a6)->legs_anim;
    reg_d2.w = stage3_boss_legs_draw_table[reg_tmp.h[0] >> 2];
    reg_d1.h[1] = ENTITY(reg_a6)->y.h;
    temp_a1 = ENTITY(reg_a6)->x.h;
    reg_d1.h[0] = temp_a1;
    reg_d1.w += 0xE4400000;
    reg_d1.w += 0xEC00E800;
    reg_d3.h[0] = 0x14C0;
    reg_d4.h[0] = ENTITY(reg_a6)->attr.h;
    reg_d4.b[0] = STAGE3_PALETTES(reg_a6)->legs;
    sprite_draw_layer2_keep();
}


void stage3_boss_body_draw(void)
{
    u8 *object = reg_a6;

    reg_d2.w = 0x1BFA;
    reg_d1.h[1] = *(u16 *)(object + 0x02);
    reg_d1.h[0] = *(u16 *)(object + 0x04);
    reg_d1.w = reg_d1.w + 0xDE00EC00U;
    reg_d3.h[0] = 0x22A0;
    reg_d4.h[0] = *(u16 *)(object + 0x1C);
    *(u8 *)&reg_d4 = object[0x67];
    sprite_draw_layer2_keep();
}

extern u32 stage3_boss_bar_sprites[];

void stage3_boss_bar_left_draw(void) {
    reg_a0 = (u8 *)stage3_boss_bar_sprites;
    reg_a0 += STAGE3_EXTRA(reg_a6)->left_drone_anim;
    reg_tmp.h[0] = STAGE3_EXTRA(reg_a6)->left_drone_anim;
    reg_d2.w = stage3_boss_bar_sprites[reg_tmp.h[0] >> 2];
    reg_d1.h[1] = ENTITY(reg_a6)->y.h;
    reg_d1.h[0] = ENTITY(reg_a6)->x.h;
    reg_d1.h[1] += 0x4C0;
    reg_d1.h[0] += 0xF600;
    reg_d1.w += 0xF000FC00;
    reg_d3.h[0] = 0x1020;
    reg_d4.w = 0;
    reg_d4.b[0] = STAGE3_PALETTES(reg_a6)->drone;
    sprite_draw_layer2_keep();
}

void stage3_boss_bar_right_draw(void) {
    reg_a0 = (u8 *)stage3_boss_bar_sprites;
    reg_a0 += STAGE3_EXTRA(reg_a6)->right_drone_anim;
    reg_tmp.h[0] = STAGE3_EXTRA(reg_a6)->right_drone_anim;
    reg_d2.w = stage3_boss_bar_sprites[reg_tmp.h[0] >> 2];
    reg_d1.h[1] = ENTITY(reg_a6)->y.h;
    reg_d1.h[0] = ENTITY(reg_a6)->x.h;
    reg_d1.h[1] += 0x4C0;
    reg_d1.h[0] += 0xA00;
    reg_d1.w += 0xF000FC00;
    reg_d3.h[0] = 0x1020;
    reg_d4.h[0] = 0x4000;
    reg_d4.b[0] = STAGE3_PALETTES(reg_a6)->drone;
    sprite_draw_layer2_keep();
}

extern u32 stage3_boss_lid_left_draw_table[];

void stage3_boss_lid_left_draw(void) {
    u16 temp_a0;
    u16 temp_a2;

    reg_a0 = (u8 *)stage3_boss_lid_left_draw_table;
    temp_a2 = STAGE3_EXTRA(reg_a6)->lid_anim;
    reg_a0 += temp_a2;
    reg_tmp.h[0] = STAGE3_EXTRA(reg_a6)->lid_anim;
    reg_d2.w = stage3_boss_lid_left_draw_table[reg_tmp.h[0] >> 2];
    reg_d1.h[1] = ENTITY(reg_a6)[1].y.h;
    temp_a0 = ENTITY(reg_a6)[1].x.h;
    reg_d1.h[0] = temp_a0;
    reg_d1.w += 0xE400F700;
    reg_d3.h[0] = 0x1C48;
    reg_d4.w = 0;
    reg_d4.b[0] = STAGE3_PALETTES(reg_a6)->lid;
    sprite_draw_layer2_keep();
}

extern u32 stage3_boss_lid_right_draw_table[];

void stage3_boss_lid_right_draw(void) {
    u16 temp_a0;
    u16 temp_a2;

    reg_a0 = (u8 *)stage3_boss_lid_right_draw_table;
    temp_a2 = STAGE3_EXTRA(reg_a6)->lid_anim;
    reg_a0 += temp_a2;
    reg_tmp.h[0] = STAGE3_EXTRA(reg_a6)->lid_anim;
    reg_d2.w = stage3_boss_lid_right_draw_table[reg_tmp.h[0] >> 2];
    reg_d1.h[1] = ENTITY(reg_a6)[2].y.h;
    temp_a0 = ENTITY(reg_a6)[2].x.h;
    reg_d1.h[0] = temp_a0;
    reg_d1.w += 0xE400F700;
    reg_d3.h[0] = 0x1C48;
    reg_d4.w = 0;
    reg_d4.b[0] = STAGE3_PALETTES(reg_a6)->lid;
    sprite_draw_layer2_keep();
}

extern u32 stage3_boss_six_gun_draw_table[];

void stage3_boss_six_gun_draw(void) {
    reg_a0 = (u8 *)stage3_boss_six_gun_draw_table;
    reg_a0 += *(u16 *) (reg_a6 + 0xA8);
    reg_tmp.h[0] = *(u16 *) (reg_a6 + 0xA8);
    reg_d2.w = stage3_boss_six_gun_draw_table[reg_tmp.h[0] >> 2];
    reg_d1.h[1] = ENTITY(reg_a6)->y.h;
    reg_d1.h[0] = ENTITY(reg_a6)->x.h;
    reg_d1.w += 0xF6400000;
    reg_d1.w += 0xF600F400;
    reg_d3.h[0] = 0xA60;
    reg_d4.w = 0;
    reg_d4.b[0] = STAGE3_PALETTES(reg_a6)->lid;
    sprite_draw_layer2_keep();
}

extern u16 g_direction_sprites_c[];

void stage3_boss_turret_left_draw(void) {
    u16 temp_a0;
    reg_d2.h[0] = STAGE3_EXTRA(reg_a6)->left_turret_direction;
    reg_a0 = (u8 *)(g_direction_sprites_c);
    reg_d2.h[0] &= 0x3E;
    reg_d2.h[0] += reg_d2.h[0];
    reg_tmp2.h[1] = (reg_d2.h[0] != 0) ? *(u16 *)((u8 *)reg_a0 + ((s16)reg_d2.h[0] & ~1)) : *(u16 *)reg_a0;
    reg_tmp2.h[0] = (((reg_d2.h[0] & 0xFFFF) + 2) != 0) ? *(u16 *)((u8 *)reg_a0 + ((s16)((reg_d2.h[0] & 0xFFFF) + 2) & ~1)) : *(u16 *)reg_a0;
    reg_d2.w = reg_tmp2.w;
    reg_d1.h[0] = ENTITY(reg_a6)[1].y.h;
    reg_d1.h[0] += 0xD00;
    reg_tmp1.w = reg_d1.w;
    reg_d1.h[1] = reg_d1.h[0];
    reg_d1.h[0] = reg_tmp1.h[1];
    temp_a0 = ENTITY(reg_a6)[1].x.h;
    reg_d1.h[0] = temp_a0;
    reg_d3.h[0] = 0x418;
    reg_d4.w = 0;
    reg_d1.h[0] += 0x7FFF + 0x7D81;
    reg_d4.b[0] = STAGE3_PALETTES(reg_a6)->lid;
    sprite_draw_layer2_keep();
}

void stage3_boss_turret_right_draw(void) {
    u16 temp_a0;
    reg_d2.h[0] = STAGE3_EXTRA(reg_a6)->right_turret_direction;
    reg_a0 = (u8 *)(g_direction_sprites_c);
    reg_d2.h[0] &= 0x3E;
    reg_d2.h[0] += reg_d2.h[0];
    reg_tmp2.h[1] = (reg_d2.h[0] != 0) ? *(u16 *)((u8 *)reg_a0 + ((s16)reg_d2.h[0] & ~1)) : *(u16 *)reg_a0;
    reg_tmp2.h[0] = (((reg_d2.h[0] & 0xFFFF) + 2) != 0) ? *(u16 *)((u8 *)reg_a0 + ((s16)((reg_d2.h[0] & 0xFFFF) + 2) & ~1)) : *(u16 *)reg_a0;
    reg_d2.w = reg_tmp2.w;
    reg_d1.h[0] = ENTITY(reg_a6)[2].y.h;
    reg_d1.h[0] += 0xD00;
    reg_tmp1.w = reg_d1.w;
    reg_d1.h[1] = reg_d1.h[0];
    reg_d1.h[0] = reg_tmp1.h[1];
    temp_a0 = ENTITY(reg_a6)[2].x.h;
    reg_d1.h[0] = temp_a0;
    reg_d3.h[0] = 0x418;
    reg_d4.w = 0;
    reg_d1.h[0] += 0x7FFF + 0x7C81;
    reg_d4.b[0] = STAGE3_PALETTES(reg_a6)->lid;
    sprite_draw_layer2_keep();
}

extern u16 stage3_boss_entrance_draw_table[];

void stage3_boss_entrance_draw(void) {
    reg_a0 = (u8 *)stage3_boss_entrance_draw_table;
    reg_a0 += STAGE3_EXTRA(reg_a6)->start_anim;
    reg_d2.h[1] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d2.h[0] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d1.h[1] = ENTITY(reg_a6)->y.h;
    reg_d1.h[0] = ENTITY(reg_a6)->x.h;
    reg_d1.w += 0xF7000000;
    reg_tmp1.h[1] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_tmp1.h[0] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d1.w += reg_tmp1.w;
    reg_d3.h[0] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d4.h[0] = *(u16 *)reg_a0;
    reg_a0 += 2;
    sprite_draw_layer2_keep();
}

u32 stage3_boss_legs_draw_table[16] = {
    0x1C0B, 0x1C0C, 0x1C0D, 0x1C0E, 0x1C0F, 0x1C10, 0x1C11, 0x1C12,
    0x1C13, 0x1C14, 0x1C15, 0x1C16, 0x1C17, 0x1C18, 0x1C19, 0x1C1A,
};

u32 stage3_boss_bar_sprites[8] = {
    0x1C23, 0x1C24, 0x1C25, 0x1C26, 0x1C27, 0x1C28, 0x1C29, 0x1C2A,
};

u32 stage3_boss_lid_left_draw_table[8] = {
    0x1BFB, 0x1BFC, 0x1BFD, 0x1BFE, 0x1BFF, 0x1C00, 0x1C01, 0x1C02,
};

u32 stage3_boss_lid_right_draw_table[8] = {
    0x1C0A, 0x1C09, 0x1C08, 0x1C07, 0x1C06, 0x1C05, 0x1C04, 0x1C03,
};

u32 stage3_boss_six_gun_draw_table[8] = {
    0x1C1B, 0x1C1C, 0x1C1D, 0x1C1E, 0x1C1F, 0x1C20, 0x1C21, 0x0,
};

u16 stage3_boss_entrance_draw_table[240] = {
    0x0000, 0x1C3A, 0xE200, 0xEE00, 0x1E90, 0x0013, 0x0000, 0x1C3B,
    0xE200, 0xEE00, 0x1E90, 0x0013, 0x0000, 0x1C3C, 0xE200, 0xEE00,
    0x1E90, 0x0013, 0x0000, 0x1C3D, 0xE200, 0xEE00, 0x1E90, 0x0013,
    0x0000, 0x1C3E, 0xE200, 0xEE00, 0x1E90, 0x0013, 0x0000, 0x1C3F,
    0xE200, 0xEE00, 0x1E90, 0x0013, 0x0000, 0x1C40, 0xE200, 0xEE00,
    0x1E90, 0x0013, 0x0000, 0x1C41, 0xE200, 0xEE00, 0x1E90, 0x0013,
    0x0000, 0x1C42, 0xE200, 0xEE00, 0x1E90, 0x0013, 0x0000, 0x1C43,
    0xE200, 0xEE00, 0x1E90, 0x0013, 0x0000, 0x1C44, 0xE200, 0xEE00,
    0x1E90, 0x0013, 0x0000, 0x1C45, 0xE200, 0xEE00, 0x1E90, 0x0013,
    0x0000, 0x1C46, 0xE200, 0xEE00, 0x1E90, 0x0013, 0x0000, 0x1C47,
    0xE200, 0xEE00, 0x1E90, 0x0013, 0x0000, 0x1C48, 0xE200, 0xEE00,
    0x1E90, 0x0013, 0x0000, 0x1C49, 0xE200, 0xEE00, 0x1E90, 0x0013,
    0x0000, 0x1C4A, 0xDC00, 0xEE00, 0x2490, 0x0013, 0x0000, 0x1C4B,
    0xDC00, 0xEE00, 0x2490, 0x0013, 0x0000, 0x1C4C, 0xDC00, 0xEE00,
    0x2490, 0x0013, 0x0000, 0x1C4D, 0xDC00, 0xEE00, 0x2490, 0x0013,
    0x0000, 0x1C4E, 0xDC00, 0xEE00, 0x2490, 0x0013, 0x0000, 0x1C4F,
    0xDC00, 0xEE00, 0x2490, 0x0013, 0x0000, 0x1C50, 0xDC00, 0xEE00,
    0x2490, 0x0013, 0x0000, 0x1C51, 0xDC00, 0xEE00, 0x2490, 0x0013,
    0x0000, 0x1C52, 0xDC00, 0xEE00, 0x2490, 0x0013, 0x0000, 0x1C53,
    0xDC00, 0xEE00, 0x2490, 0x0013, 0x0000, 0x1C54, 0xDC00, 0xEE00,
    0x2490, 0x0013, 0x0000, 0x1C55, 0xDC00, 0xEE00, 0x2490, 0x0013,
    0x0000, 0x1C56, 0xDC00, 0xEE00, 0x2490, 0x0013, 0x0000, 0x1C57,
    0xDC00, 0xEE00, 0x2490, 0x0013, 0x0000, 0x1C58, 0xDC00, 0xEE00,
    0x2490, 0x0013, 0x0000, 0x1C59, 0xDC00, 0xEE00, 0x2490, 0x0013,
    0x0000, 0x1C5A, 0xD800, 0xE900, 0x28B8, 0x0014, 0x0000, 0x1C5B,
    0xD800, 0xE900, 0x28B8, 0x0014, 0x0000, 0x1C5C, 0xD800, 0xE900,
    0x28B8, 0x0014, 0x0000, 0x1C5D, 0xD800, 0xE900, 0x28B8, 0x0014,
    0x0000, 0x1C5E, 0xD800, 0xE900, 0x28B8, 0x0014, 0x0000, 0x1C5F,
    0xD800, 0xE900, 0x28B8, 0x0014, 0x0000, 0x1C60, 0xD800, 0xE900,
    0x28B8, 0x0014, 0x0000, 0x1C61, 0xD800, 0xE900, 0x28B8, 0x0014,
};
