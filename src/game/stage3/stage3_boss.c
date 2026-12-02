#include "ground_enemy_data.h"
#include "bullet_pool.h"
#include "black_label.h"
#include "common.h"
#include "fade.h"
#include "entity.h"

void enemy_set_entity_count(s32 id);

void stage3_boss_first(void) {
    enemy_set_entity_count(9);
}

s32 boss_slots_init();
s32 boss_phase_start();
s32 boss_part_show();
s32 enemy_set_task_state();
s32 enemy_init_entities();
s32 sprite_palette_load();
s32 stage3_boss_parts_flags_init();
extern u8 stage3_boss_enter_flash_at_4[];
extern u8 stage3_boss_enter_flash_at_11[];
extern u8 stage3_boss_enter_flash_at_18[];
extern u8 stage3_boss_start_table[];
extern u8 stage3_boss_start_table_2[];
extern void (*stage3_boss_anim_routines[])(void);
extern void (*stage3_boss_fire_routines[])(void);
extern void (*stage3_boss_draw_routines[])(void);
extern void (*stage3_boss_mode_routines[])(void);
extern void (*stage3_boss_move_routines[])(void);
typedef struct {
    GroundEntityInit entities[10];
    /* 0x118 */ u16 unused_118[4];
} Stage3BossFormation;

extern Stage3BossFormation stage3_boss_entities;
extern u8 stage3_boss_start_table_4[];
extern u16 g_boss_hyper_wait;
extern u8 *g_boss_hp;
extern s32 g_boss_hp_unit;
extern u16 g_loop;

void stage3_boss_start(void) {
    reg_a0 = (u8 *)&stage3_boss_entities;
    enemy_init_entities();
    reg_a0 = (u8 *)stage3_boss_start_table_4;
    reg_d0.h[0] = 2;
    enemy_set_task_state();
    reg_tmp.w = 0x38001C00;
    ENTITY(reg_a6)->y.h = (u16) reg_tmp.h[1];
    ENTITY(reg_a6)->x.h = (u16) reg_tmp.h[0];
    reg_a0 = (u8 *)stage3_boss_move_routines;
    reg_a1 = (u8 *)stage3_boss_fire_routines;
    reg_a2 = (u8 *)stage3_boss_draw_routines;
    reg_a3 = (u8 *)stage3_boss_anim_routines;
    reg_a4 = (u8 *)stage3_boss_mode_routines;
    boss_slots_init();
    reg_d0.w = 9;
    boss_part_show();
    reg_d0.w = 0;
    boss_phase_start();
    reg_d0.h[0] = 0x10;
    reg_a0 = (u8 *)stage3_boss_enter_flash_at_4;
    sprite_palette_load();
    reg_d0.h[0] = 0x11;
    reg_a0 = (u8 *)stage3_boss_enter_flash_at_11;
    sprite_palette_load();
    reg_d0.h[0] = 0x12;
    reg_a0 = (u8 *)stage3_boss_enter_flash_at_18;
    sprite_palette_load();
    reg_d0.h[0] = 0x13;
    reg_a0 = (u8 *)stage3_boss_start_table;
    sprite_palette_load();
    reg_d0.h[0] = 0x14;
    reg_a0 = (u8 *)stage3_boss_start_table_2;
    sprite_palette_load();
    reg_d0.h[0] = 0xA;
    reg_a0 = (u8 *)palette_white;
    sprite_palette_load();
    if (GAME_RULE(1, 0)) g_boss_hyper_wait = 1;
    g_boss_presence_flags.b[1] |= 1;
    g_boss_hp_unit = 0x4A0;
    g_boss_presence_flags.b[1] |= 4;
    g_boss_presence_flags.b[0] |= 1;
    reg_a0 = reg_a5 + 0x16;
    g_boss_hp = (u8 *)(reg_a0);
    stage3_boss_parts_flags_init();
    g_enemy_bullets.saved.control.limit_raised_1 = 1;
    g_enemy_bullets.saved.control.limit_raised_2 = 1;
    if (g_loop != 0) {
        g_enemy_bullets.saved.control.limit_raised_3 = 1;
    }
}

s32 enemy_remove();                           /* extern */
s32 boss_slots_run();                            /* extern */
s32 enemy_hitbox_debug_draw();                            /* extern */
s32 stage3_boss_take_damage();                            /* extern */
s32 stage_clear_to_next_stage();                            /* extern */

void stage3_boss_main(void) {
    stage3_boss_take_damage();
    boss_slots_run();
    if (cond_flag != 0) {
        stage_clear_to_next_stage();
        enemy_remove();
        return;
    }
    reg_a0 = (u8 *)(((ArcadeSavedAddress)reg_a6));
    enemy_hitbox_debug_draw();
    reg_a0 = (u8 *)(((ArcadeSavedAddress)reg_a6) + 0x20);
    enemy_hitbox_debug_draw();
    reg_a0 = (u8 *)(((ArcadeSavedAddress)reg_a6) + 0x40);
    enemy_hitbox_debug_draw();
    reg_a0 = (u8 *)(((ArcadeSavedAddress)reg_a6) + 0xC0);
    enemy_hitbox_debug_draw();
    reg_a0 = (u8 *)(((ArcadeSavedAddress)reg_a6) + 0xE0);
    enemy_hitbox_debug_draw();
}

Stage3BossFormation stage3_boss_entities = {
    {
        {0xA000, 0, 0, 0, 0, 0, 0x1400, 0x1800, 0x1000, 0x1000, 0x7FFF, 0x1000, 0, 0},
        {0xA000, 0, 0, 0, 0, 0, 0xFC00, 0x1600, 0x0800, 0x0100, 0x7FFF, 0, 0, 0},
        {0xA000, 0, 0, 0, 0, 0, 0xFC00, 0x1600, 0x0100, 0x0800, 0x7FFF, 0, 0, 0},
        {0x8000, 0x1011, 0x1211, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0x8000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0x8000, 0, 0, 0, 0, 0, 0x0020, 0x0020, 0, 0, 0, 0, 0, 0},
        {0xA000, 0, 0, 0, 0, 0, 0x1600, 0x0A00, 0x0800, 0x0700, 0x7FFF, 0, 0, 0},
        {0xA000, 0, 0, 0, 0, 0, 0x1600, 0x0A00, 0x0700, 0x0800, 0x7FFF, 0, 0, 0},
        {0x8000, 0, 0, 0, 0, 0, 0, 0, 0x7000, 0, 0, 0, 0, 0},
        {0x8000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    },
};

u8 stage3_boss_start_table_4[8] = {
    0x04, 0x00, 0x00, 0x0C, 0x40, 0x38, 0x00, 0x00,
};
