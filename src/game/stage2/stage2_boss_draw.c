#include "common.h"
#include "arcade_gameplay.h"
#include "entity.h"
#include "stage2_boss.h"

void stage2_boss_draw_lower(void);
void stage2_boss_draw_shoulder_cannon(void);
void stage2_boss_draw_shoulder_turret_mount(void);
void stage2_boss_draw_torso(void);
void stage2_boss_draw_side_gun_a(void);
void stage2_boss_draw_side_gun_b(void);
void stage2_boss_draw_turret_2(void);
void stage2_boss_draw_turret_3(void);
void stage2_boss_draw_shoulder_turret_a(void);
void stage2_boss_draw_shoulder_turret_b(void);
void stage2_boss_draw_radome(void);

/* The draw routine of every part of the boss, by part number. */
void (*stage2_boss_draw_routines[])(void) = {
    stage2_boss_draw_lower,
    stage2_boss_draw_shoulder_cannon,
    stage2_boss_draw_shoulder_turret_mount,
    stage2_boss_draw_torso,
    stage2_boss_draw_side_gun_a,
    stage2_boss_draw_side_gun_b,
    stage2_boss_draw_turret_2,
    stage2_boss_draw_turret_3,
    stage2_boss_draw_shoulder_turret_a,
    stage2_boss_draw_shoulder_turret_b,
    stage2_boss_draw_radome,
    (void (*)(void))-1,
};

extern u32 stage2_boss_draw_lower_table[];

void stage2_boss_draw_lower(void) {
    reg_a0 = (u8 *)stage2_boss_draw_lower_table;
    reg_a0 += ENTITY(reg_a6)[1].offset_x.h;
    reg_tmp.h[0] = ENTITY(reg_a6)[1].offset_x.h;
    reg_d2.w = stage2_boss_draw_lower_table[reg_tmp.h[0] >> 2];
    reg_d1.h[1] = ENTITY(reg_a6)[1].y.h;
    reg_d1.h[0] = ENTITY(reg_a6)[1].x.h;
    reg_d1.h[0] += 0xFD00;
    reg_d1.w += 0xEC00F000;
    reg_d3.h[0] = 0x1480;
    reg_d4.h[0] = ENTITY(reg_a6)->attr.h;
    reg_d4.b[0] = STAGE2_PALETTES(reg_a6)->lower;
    sprite_draw_layer2_keep();
}

extern u32 stage2_boss_draw_torso_table[];

void stage2_boss_draw_torso(void) {
    u16 temp_a0;
    u16 temp_a2;

    reg_a0 = (u8 *)stage2_boss_draw_torso_table;
    temp_a2 = ENTITY(reg_a6)->offset_y.h;
    reg_a0 += temp_a2;
    reg_tmp.h[0] = ENTITY(reg_a6)->offset_y.h;
    reg_d2.w = stage2_boss_draw_torso_table[reg_tmp.h[0] >> 2];
    reg_d1.h[1] = ENTITY(reg_a6)->y.h;
    temp_a0 = ENTITY(reg_a6)->x.h;
    reg_d1.h[0] = temp_a0;
    reg_d1.w += 0xEE00FA00;
    reg_d3.h[0] = 0x1230;
    reg_d4.h[0] = ENTITY(reg_a6)->attr.h;
    reg_d4.b[0] = STAGE2_PALETTES(reg_a6)->torso;
    sprite_draw_layer2_keep();
}

extern u32 stage2_boss_draw_shoulder_cannon_table[];

void stage2_boss_draw_shoulder_cannon(void) {
    u16 temp_a2;
    u32 temp_a3;

    reg_a0 = (u8 *)stage2_boss_draw_shoulder_cannon_table;
    reg_a0 += STAGE2_EXTRA(reg_a6)->shoulder_cannon_anim;
    reg_tmp.h[0] = STAGE2_EXTRA(reg_a6)->shoulder_cannon_anim;
    reg_d2.w = stage2_boss_draw_shoulder_cannon_table[reg_tmp.h[0] >> 2];
    reg_d1.h[0] = ENTITY(reg_a6)->y.h;
    reg_d1.h[0] += STAGE2_EXTRA(reg_a6)->recoil_offset;
    temp_a3 = reg_d1.w;
    reg_tmp1.w = temp_a3;
    reg_d1.h[1] = reg_d1.h[0];
    reg_d1.h[0] = reg_tmp1.h[1];
    temp_a2 = ENTITY(reg_a6)->x.h;
    reg_d1.h[0] = temp_a2;
    reg_d1.w += 0x04000000;
    reg_d1.w += 0xEE00ED00;
    reg_d3.h[0] = 0x1298;
    reg_d4.h[0] = ENTITY(reg_a6)->attr.h;
    reg_d4.b[0] = STAGE2_PALETTES(reg_a6)->shoulder_cannon;
    sprite_draw_layer2_keep();
}

extern u32 stage2_boss_draw_shoulder_turret_mount_table[];

void stage2_boss_draw_shoulder_turret_mount(void) {
    u16 temp_a1;
    u16 temp_a3;

    reg_a2 = (u8 *)stage2_boss_draw_shoulder_turret_mount_table;
    temp_a3 = STAGE2_EXTRA(reg_a6)->base_anim;
    reg_a2 += temp_a3;
    reg_tmp.h[0] = STAGE2_EXTRA(reg_a6)->base_anim;
    reg_d2.w = stage2_boss_draw_shoulder_turret_mount_table[reg_tmp.h[0] >> 2];
    reg_d1.h[1] = ENTITY(reg_a6)->y.h;
    temp_a1 = ENTITY(reg_a6)->x.h;
    reg_d1.h[0] = temp_a1;
    reg_d1.w += 0xF6000000;
    reg_d1.w += 0xF400ED00;
    reg_d3.h[0] = 0xC98;
    reg_d4.h[0] = ENTITY(reg_a6)->attr.h;
    reg_d4.b[0] = STAGE2_PALETTES(reg_a6)->base;
    sprite_draw_layer2_keep();
}

extern u32 stage2_boss_draw_side_gun_a_table[];

void stage2_boss_draw_side_gun_a(void) {
    u16 temp_a1;
    u16 temp_a3;
    u32 temp_a2;

    reg_a2 = (u8 *)stage2_boss_draw_side_gun_a_table;
    temp_a3 = ENTITY(reg_a6)[6].offset_y.h;
    reg_a2 += temp_a3;
    reg_tmp.h[0] = ENTITY(reg_a6)[6].offset_y.h;
    reg_d2.w = stage2_boss_draw_side_gun_a_table[reg_tmp.h[0] >> 2];
    reg_d1.h[0] = ENTITY(reg_a6)[6].y.h;
    reg_d1.h[0] += STAGE2_EXTRA(reg_a6)->recoil_offset;
    temp_a2 = reg_d1.w;
    reg_tmp1.w = temp_a2;
    reg_d1.h[1] = reg_d1.h[0];
    reg_d1.h[0] = reg_tmp1.h[1];
    temp_a1 = ENTITY(reg_a6)[6].x.h;
    reg_d1.h[0] = temp_a1;
    reg_d1.w += 0xF600FC00;
    reg_d3.h[0] = 0xA20;
    reg_d4.h[0] = ENTITY(reg_a6)->attr.h;
    reg_d4.b[0] = STAGE2_PALETTES(reg_a6)->right_side_gun;
    sprite_draw_layer2_keep();
}

extern u32 stage2_boss_draw_side_gun_b_table[];

void stage2_boss_draw_side_gun_b(void) {
    u16 temp_a1;
    u16 temp_a3;
    u32 temp_a2;

    reg_a2 = (u8 *)stage2_boss_draw_side_gun_b_table;
    temp_a3 = ENTITY(reg_a6)[7].offset_y.h;
    reg_a2 += temp_a3;
    reg_tmp.h[0] = ENTITY(reg_a6)[7].offset_y.h;
    reg_d2.w = stage2_boss_draw_side_gun_b_table[reg_tmp.h[0] >> 2];
    reg_d1.h[0] = ENTITY(reg_a6)[7].y.h;
    reg_d1.h[0] += STAGE2_EXTRA(reg_a6)->recoil_offset;
    temp_a2 = reg_d1.w;
    reg_tmp1.w = temp_a2;
    reg_d1.h[1] = reg_d1.h[0];
    reg_d1.h[0] = reg_tmp1.h[1];
    temp_a1 = ENTITY(reg_a6)[7].x.h;
    reg_d1.h[0] = temp_a1;
    reg_d1.w += 0xF600FC00;
    reg_d3.h[0] = 0xA20;
    reg_d4.h[0] = ENTITY(reg_a6)->attr.h;
    reg_d4.b[0] = STAGE2_PALETTES(reg_a6)->left_side_gun;
    sprite_draw_layer2_keep();
}

extern u32 stage2_knee_gun_sprites[];

void stage2_boss_draw_turret_2(void) {
    u16 temp_a0;

    reg_d2.w = 0;
    reg_d2.b[0] = ENTITY(reg_a6)[2].move.b.dir;
    reg_a0 = (u8 *)stage2_knee_gun_sprites;
    reg_d2.b[0] += 1;
    reg_d2.h[0] &= 0x3E;
    reg_d2.h[0] += reg_d2.h[0];
    reg_d2.w = stage2_knee_gun_sprites[reg_d2.h[0] >> 2];
    reg_d1.h[1] = ENTITY(reg_a6)[2].y.h;
    temp_a0 = ENTITY(reg_a6)[2].x.h;
    reg_d1.h[0] = temp_a0;
    reg_d1.w += 0xFA00FC00;
    reg_d3.h[0] = 0x620;
    reg_d4.h[0] = ENTITY(reg_a6)->attr.h;
    reg_d4.b[0] = STAGE2_PALETTES(reg_a6)->right_knee_gun;
    sprite_draw_layer2_keep();
}

void stage2_boss_draw_turret_3(void) {
    u16 temp_a0;

    reg_d2.w = 0;
    reg_d2.b[0] = ENTITY(reg_a6)[3].move.b.dir;
    reg_a0 = (u8 *)stage2_knee_gun_sprites;
    reg_d2.b[0] += 1;
    reg_d2.h[0] &= 0x3E;
    reg_d2.h[0] += reg_d2.h[0];
    reg_d2.w = stage2_knee_gun_sprites[reg_d2.h[0] >> 2];
    reg_d1.h[1] = ENTITY(reg_a6)[3].y.h;
    temp_a0 = ENTITY(reg_a6)[3].x.h;
    reg_d1.h[0] = temp_a0;
    reg_d1.w += 0xFA00FC00;
    reg_d3.h[0] = 0x620;
    reg_d4.h[0] = ENTITY(reg_a6)->attr.h;
    reg_d4.b[0] = STAGE2_PALETTES(reg_a6)->left_knee_gun;
    sprite_draw_layer2_keep();
}

extern u32 stage2_shoulder_gun_sprites[];

void stage2_boss_draw_shoulder_turret_a(void) {
    u16 temp_a0;

    reg_d2.w = 0;
    reg_d2.b[0] = ENTITY(reg_a6)[4].move.b.dir;
    reg_a0 = (u8 *)stage2_shoulder_gun_sprites;
    reg_d2.b[0] += 1;
    reg_d2.h[0] &= 0x3E;
    reg_d2.h[0] += reg_d2.h[0];
    reg_d2.w = stage2_shoulder_gun_sprites[reg_d2.h[0] >> 2];
    reg_d1.h[1] = ENTITY(reg_a6)[4].y.h;
    temp_a0 = ENTITY(reg_a6)[4].x.h;
    reg_d1.h[0] = temp_a0;
    reg_d1.w += 0xF600FA00;
    reg_d3.h[0] = 0xA30;
    reg_d4.h[0] = ENTITY(reg_a6)->attr.h;
    reg_d4.b[0] = STAGE2_PALETTES(reg_a6)->right_shoulder_gun;
    sprite_draw_layer2_keep();
}

void stage2_boss_draw_shoulder_turret_b(void) {
    u16 temp_a0;

    reg_d2.w = 0;
    reg_d2.b[0] = ENTITY(reg_a6)[5].move.b.dir;
    reg_a0 = (u8 *)stage2_shoulder_gun_sprites;
    reg_d2.b[0] += 1;
    reg_d2.h[0] &= 0x3E;
    reg_d2.h[0] += reg_d2.h[0];
    reg_d2.w = stage2_shoulder_gun_sprites[reg_d2.h[0] >> 2];
    reg_d1.h[1] = ENTITY(reg_a6)[5].y.h;
    temp_a0 = ENTITY(reg_a6)[5].x.h;
    reg_d1.h[0] = temp_a0;
    reg_d1.w += 0xF600FA00;
    reg_d3.h[0] = 0xA30;
    reg_d4.h[0] = ENTITY(reg_a6)->attr.h;
    reg_d4.b[0] = STAGE2_PALETTES(reg_a6)->left_shoulder_gun;
    sprite_draw_layer2_keep();
}

extern u32 stage2_boss_draw_radome_table[];

void stage2_boss_draw_radome(void) {
    reg_d0.w = 0;
    reg_a0 = (u8 *)stage2_boss_draw_radome_table;
    reg_d0.b[0] = ENTITY(reg_a6)[8].move.b.dir;
    reg_d0.b[0] += 1;
    reg_d0.h[0] &= 0x3E;
    reg_d0.h[0] += reg_d0.h[0];
    reg_d2.w = stage2_boss_draw_radome_table[reg_d0.h[0] >> 2];
    reg_d1.h[1] = ENTITY(reg_a6)[8].y.h;
    reg_d1.h[0] = ENTITY(reg_a6)[8].x.h;
    reg_d1.w += 0xFC00FD00;
    reg_d3.h[0] = 0x418;
    reg_d4.h[0] = ENTITY(reg_a6)->attr.h;
    reg_d4.b[0] = STAGE2_PALETTES(reg_a6)->radome;
    sprite_draw_layer2_keep();
}

u32 stage2_boss_draw_lower_table[8] = {
    0x1AF6, 0x1AF7, 0x1AF8, 0x1AF9, 0x1AFA, 0x1AFB, 0x1AFC, 0x1AFD,
};

u32 stage2_boss_draw_torso_table[12] = {
    0x1ACD, 0x1ACE, 0x1ACF, 0x1AD0, 0x1AD1, 0x1AD2, 0x1AD3, 0x1AD4,
    0x1AD5, 0x0, 0x0, 0x0,
};

u32 stage2_boss_draw_shoulder_cannon_table[16] = {
    0x1B1E, 0x1B1F, 0x1B20, 0x1B21, 0x1B22, 0x1B23, 0x1B24, 0x1B25,
    0x1B26, 0x1B27, 0x1B28, 0x1B29, 0x1B2A, 0x1B2B, 0x1B2C, 0x1B2D,
};

u32 stage2_boss_draw_shoulder_turret_mount_table[16] = {
    0x1B4E, 0x1B4F, 0x1B50, 0x1B51, 0x1B52, 0x1B53, 0x1B54, 0x1B55,
    0x1B54, 0x1B53, 0x1B52, 0x1B51, 0x1B50, 0x1B4F, 0x0, 0x0,
};

u32 stage2_boss_draw_side_gun_b_table[16] = {
    0x1B2E, 0x1B2F, 0x1B30, 0x1B31, 0x1B32, 0x1B33, 0x1B34, 0x1B35,
    0x1B36, 0x1B37, 0x1B38, 0x1B39, 0x1B3A, 0x1B3B, 0x1B3C, 0x1B3D,
};

u32 stage2_boss_draw_side_gun_a_table[16] = {
    0x1B3E, 0x1B3F, 0x1B40, 0x1B41, 0x1B42, 0x1B43, 0x1B44, 0x1B45,
    0x1B46, 0x1B47, 0x1B48, 0x1B49, 0x1B4A, 0x1B4B, 0x1B4C, 0x1B4D,
};

u32 stage2_knee_gun_sprites[32] = {
    0x1AFE, 0x1AFF, 0x1B00, 0x1B01, 0x1B02, 0x1B03, 0x1B04, 0x1B05,
    0x1B06, 0x1B07, 0x1B08, 0x1B09, 0x1B0A, 0x1B0B, 0x1B0C, 0x1B0D,
    0x1B0E, 0x1B0F, 0x1B10, 0x1B11, 0x1B12, 0x1B13, 0x1B14, 0x1B15,
    0x1B16, 0x1B17, 0x1B18, 0x1B19, 0x1B1A, 0x1B1B, 0x1B1C, 0x1B1D,
};

u32 stage2_shoulder_gun_sprites[32] = {
    0x1B56, 0x1B57, 0x1B58, 0x1B59, 0x1B5A, 0x1B5B, 0x1B5C, 0x1B5D,
    0x1B5E, 0x1B5F, 0x1B60, 0x1B61, 0x1B62, 0x1B63, 0x1B64, 0x1B65,
    0x1B66, 0x1B67, 0x1B68, 0x1B69, 0x1B6A, 0x1B6B, 0x1B6C, 0x1B6D,
    0x1B6E, 0x1B6F, 0x1B70, 0x1B71, 0x1B72, 0x1B73, 0x1B74, 0x1B75,
};

u32 stage2_boss_draw_radome_table[32] = {
    0x1AD6, 0x1AD7, 0x1AD8, 0x1AD9, 0x1ADA, 0x1ADB, 0x1ADC, 0x1ADD,
    0x1ADE, 0x1ADF, 0x1AE0, 0x1AE1, 0x1AE2, 0x1AE3, 0x1AE4, 0x1AE5,
    0x1AE6, 0x1AE7, 0x1AE8, 0x1AE9, 0x1AEA, 0x1AEB, 0x1AEC, 0x1AED,
    0x1AEE, 0x1AEF, 0x1AF0, 0x1AF1, 0x1AF2, 0x1AF3, 0x1AF4, 0x1AF5,
};
