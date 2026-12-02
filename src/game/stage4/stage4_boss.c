#include "ground_enemy_data.h"
#include "bullet_pool.h"
#include "common.h"
#include "black_label.h"
#include "fade.h"
#include "entity.h"

void enemy_set_entity_count(s32);

void stage4_boss_first(void) {
    enemy_set_entity_count(0xC);
}

s32 boss_slots_init();
s32 boss_phase_start();
s32 enemy_set_task_state();
s32 enemy_init_entities();
s32 sprite_palette_load();
s32 stage4_boss_damage_none();
s32 stage4_boss_shield_on();
s32 stage4_boss_start_none();
s32 slowdown_turn_off();
extern u8 stage4_boss_enter_flash_at_4[];
extern u8 stage4_boss_enter_flash_at_11[];
extern void (*stage4_boss_anim_routines[])(void);
extern void (*stage4_boss_fire_routines[])(void);
extern void (*stage4_boss_draw_routines[])(void);
extern void (*stage4_boss_mode_routines[])(void);
extern void (*stage4_boss_move_routines[])(void);
typedef struct {
    GroundEntityInit entities[13];
    /* 0x16C */ u16 unused_16C[2];
} Stage4BossFormation;

extern Stage4BossFormation stage4_boss_entities;
extern u8 stage4_boss_start_table_2[];
extern u16 g_boss_hyper_wait;
extern u8 *g_boss_hp;
extern s32 g_boss_hp_unit;
extern u16 g_enemy_signal_c;
extern u16 g_enemy_signal_9;
extern u16 g_enemy_signal_8;
extern u16 g_enemy_signal_7;
extern Field16 g_enemy_signal_6;
extern u16 g_enemy_signal_5;
extern u16 g_loop;

void stage4_boss_start(void) {
    reg_a0 = (u8 *)&stage4_boss_entities;
    enemy_init_entities();
    reg_a0 = (u8 *)stage4_boss_start_table_2;
    reg_d0.h[0] = 3;
    enemy_set_task_state();
    reg_tmp.w = 0xC8001C00;
    ENTITY(reg_a6)->y.h = reg_tmp.h[1];
    ENTITY(reg_a6)->x.h = reg_tmp.h[0];
    reg_a0 = (u8 *)stage4_boss_move_routines;
    reg_a1 = (u8 *)stage4_boss_fire_routines;
    reg_a2 = (u8 *)stage4_boss_draw_routines;
    reg_a3 = (u8 *)stage4_boss_anim_routines;
    reg_a4 = (u8 *)stage4_boss_mode_routines;
    boss_slots_init();
    reg_d0.w = 0;
    boss_phase_start();
    reg_d0.h[0] = 0x13;
    reg_a0 = (u8 *)stage4_boss_enter_flash_at_4;
    sprite_palette_load();
    reg_d0.h[0] = 0x14;
    reg_a0 = (u8 *)stage4_boss_enter_flash_at_11;
    sprite_palette_load();
    reg_d0.h[0] = 0x12;
    reg_a0 = (u8 *)palette_white;
    sprite_palette_load();
    g_boss_hyper_wait = 1;
    slowdown_turn_off();
    g_enemy_bullets.saved.control.limit_raised_1 = 1;
    g_enemy_bullets.saved.control.limit_raised_2 = 1;
    if (g_loop != 0) {
        g_enemy_bullets.saved.control.limit_raised_3 = 1;
    }
    g_boss_presence_flags.b[1] |= 1;
    g_boss_presence_flags.b[1] |= 4;
    g_boss_hp_unit = 0x500;
    g_enemy_signal_c = 0;
    g_enemy_signal_6.h = 0;
    g_enemy_signal_7 = 0;
    g_boss_presence_flags.b[0] |= 1;
    reg_a0 = reg_a5;
    g_enemy_signal_8 = 0;
    g_enemy_signal_9 = 0;
    if (GAME_RULE(0, 1)) g_enemy_signal_5 = 0;
    reg_a0 += 0x16;
    g_boss_hp = (u8 *)(reg_a0);
    stage4_boss_damage_none();
    stage4_boss_shield_on();
    stage4_boss_start_none();
}

s32 enemy_remove();                           /* extern */
s32 boss_slots_run();                            /* extern */
s32 enemy_hitbox_debug_draw();                            /* extern */
s32 stage4_boss_damage();                            /* extern */
s32 stage_clear_to_next_stage();                            /* extern */

void stage4_boss_main(void) {
    boss_slots_run();
    if (cond_flag != 0) {
        stage_clear_to_next_stage();
        enemy_remove();
        return;
    }
    stage4_boss_damage();
    reg_a0 = (u8 *)(((ArcadeSavedAddress)reg_a6) + 0x20);
    enemy_hitbox_debug_draw();
    reg_a0 = (u8 *)(((ArcadeSavedAddress)reg_a6) + 0x40);
    enemy_hitbox_debug_draw();
    reg_a0 = (u8 *)(((ArcadeSavedAddress)reg_a6) + 0x60);
    enemy_hitbox_debug_draw();
    reg_a0 = (u8 *)(((ArcadeSavedAddress)reg_a6) + 0x80);
    enemy_hitbox_debug_draw();
    reg_a0 = (u8 *)(((ArcadeSavedAddress)reg_a6) + 0xA0);
    enemy_hitbox_debug_draw();
}

Stage4BossFormation stage4_boss_entities = {
    {
        {0x8000, 0, 0, 0, 0, 0, 0x1000, 0x0F00, 0x1000, 0x1000, 0x7FFF, 0x1000, 0, 0},
        {0x8000, 0, 0, 0, 0, 0, 0x1000, 0x0F00, 0x1000, 0x1000, 0x7FFF, 0x1000, 0, 0},
        {0x8000, 0, 0, 0, 0, 0, 0x1400, 0x0E00, 0x0700, 0x0700, 0x7FFF, 0x1000, 0, 0},
        {0x8000, 0, 0, 0, 0, 0, 0x0300, 0x1200, 0x1180, 0x1180, 0x7FFF, 0x1000, 0, 0},
        {0x8000, 0, 0, 0, 0, 0, 0x0D00, 0x0F00, 0x0500, 0x0400, 0x7FFF, 0x1000, 0, 0},
        {0x8000, 0, 0, 0, 0, 0, 0x0D00, 0x0F00, 0x0400, 0x0500, 0x7FFF, 0x1000, 0, 0},
        {0x8000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x7FFF, 0x1000, 0, 0},
        {0x8000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x7FFF, 0x1000, 0, 0},
        {0x8000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x7FFF, 0x1020, 0, 0},
        {0x8000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0x8000, 0x1314, 0x1515, 0x1514, 0x1313, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0x8000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0x8000, -1, 0x1414, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    },
};

u8 stage4_boss_start_table_2[8] = {
    0x04, 0x00, 0x00, 0x60, 0x20, 0x1C, 0x20, 0x1C,
};
