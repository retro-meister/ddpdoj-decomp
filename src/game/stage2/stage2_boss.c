#include "ground_enemy_data.h"
#include "ground.h"
#include "bullet_pool.h"
#include "black_label.h"
#include "common.h"
#include "fade.h"
#include "entity.h"

void enemy_set_entity_count(s32 id);

void stage2_boss_first(void) {
    enemy_set_entity_count(0xB);
}

s32 boss_slots_init();
s32 boss_phase_start();
s32 boss_part_show_all();
s32 enemy_set_task_state();
s32 enemy_init_entities();
s32 sprite_palette_load();
s32 stage2_boss_damage_none();
s32 stage2_boss_shield_on();
s32 stage2_boss_parts_stop_hits();
extern u8 stage2_boss_enter_flash_at_4[];
extern u8 stage2_boss_enter_flash_at_11[];
extern u8 stage2_boss_enter_flash_at_18[];
extern u8 stage2_boss_enter_flash_at_25[];
extern u8 stage2_boss_enter_flash_at_39[];
extern void (*stage2_boss_anim_routines[])(void);
extern void (*stage2_boss_fire_routines[])(void);
extern void (*stage2_boss_draw_routines[])(void);
extern void (*stage2_boss_mode_routines[])(void);
extern void (*stage2_boss_move_routines[])(void);
typedef struct {
    GroundEntityInit entities[12];
    /* 0x150 */ u16 unused_150[8];
} Stage2BossFormation;

extern Stage2BossFormation stage2_boss_entities;
extern u8 stage2_boss_start_table_2[];
extern s16 g_slowdown_boss_allowed;
extern u16 g_boss_hyper_wait;
extern u8 *g_boss_hp;
extern s32 g_boss_hp_unit;
extern u16 g_loop;

void stage2_boss_start(void) {
    reg_a0 = (u8 *)&stage2_boss_entities;
    enemy_init_entities();
    reg_a0 = (u8 *)stage2_boss_start_table_2;
    reg_d0.h[0] = 2;
    enemy_set_task_state();
    reg_tmp.w = 0x9C001C00;
    ENTITY(reg_a6)->y.h = (u16) reg_tmp.h[1];
    ENTITY(reg_a6)->x.h = (u16) reg_tmp.h[0];
    reg_d0.h[0] = g_ground_state.side_x;
    ENTITY(reg_a6)->x.h -= reg_d0.h[0];
    reg_a0 = (u8 *)stage2_boss_move_routines;
    reg_a1 = (u8 *)stage2_boss_fire_routines;
    reg_a2 = (u8 *)stage2_boss_draw_routines;
    reg_a3 = (u8 *)stage2_boss_anim_routines;
    reg_a4 = (u8 *)stage2_boss_mode_routines;
    g_slowdown_boss_allowed = 0;
    boss_slots_init();
    boss_part_show_all();
    reg_d0.w = 0;
    boss_phase_start();
    reg_d0.h[0] = 0x10;
    reg_a0 = (u8 *)stage2_boss_enter_flash_at_4;
    sprite_palette_load();
    reg_d0.h[0] = 0x11;
    reg_a0 = (u8 *)stage2_boss_enter_flash_at_11;
    sprite_palette_load();
    reg_d0.h[0] = 0x12;
    reg_a0 = (u8 *)stage2_boss_enter_flash_at_18;
    sprite_palette_load();
    reg_d0.h[0] = 0x17;
    reg_a0 = (u8 *)stage2_boss_enter_flash_at_25;
    sprite_palette_load();
    reg_d0.h[0] = 0x13;
    reg_a0 = (u8 *)stage2_boss_enter_flash_at_39;
    sprite_palette_load();
    reg_d0.h[0] = 0x16;
    reg_a0 = (u8 *)palette_white;
    sprite_palette_load();
    if (GAME_RULE(1, 0)) g_boss_hyper_wait = 1;
    g_boss_presence_flags.b[1] |= 1;
    g_boss_hp_unit = 0x322;
    reg_a0 = reg_a5 + 0x16;
    g_boss_presence_flags.b[1] |= 4;
    g_boss_hp = (u8 *)(reg_a0);
    stage2_boss_damage_none();
    stage2_boss_shield_on();
    stage2_boss_parts_stop_hits();
    g_enemy_bullets.saved.control.limit_raised_1 = 1;
    g_enemy_bullets.saved.control.limit_raised_2 = 1;
    if (g_loop != 0) {
        g_enemy_bullets.saved.control.limit_raised_3 = 1;
    }
}

s32 enemy_remove();                           /* extern */
s32 boss_slots_run();                            /* extern */
s32 enemy_hitbox_debug_draw();                            /* extern */
s32 stage2_boss_take_damage();                            /* extern */
s32 stage_clear_to_next_stage();                            /* extern */

void stage2_boss_main(void) {
    stage2_boss_take_damage();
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
    reg_a0 = (u8 *)(((ArcadeSavedAddress)reg_a6) + 0x60);
    enemy_hitbox_debug_draw();
    reg_a0 = (u8 *)(((ArcadeSavedAddress)reg_a6) + 0x80);
    enemy_hitbox_debug_draw();
    reg_a0 = (u8 *)(((ArcadeSavedAddress)reg_a6) + 0xA0);
    enemy_hitbox_debug_draw();
    reg_a0 = (u8 *)(((ArcadeSavedAddress)reg_a6) + 0xC0);
    enemy_hitbox_debug_draw();
    reg_a0 = (u8 *)(((ArcadeSavedAddress)reg_a6) + 0xE0);
    enemy_hitbox_debug_draw();
    reg_a0 = (u8 *)(((ArcadeSavedAddress)reg_a6) + 0x100);
    enemy_hitbox_debug_draw();
}

Stage2BossFormation stage2_boss_entities = {
    {
        {0x8000, 0, 0, 0, 0, 0, 0x1100, 0x0C00, 0x1180, 0x1180, 0x7FFF, 0, 0, 0},
        {0x8000, 0, 0, 0, 0, 0, 0x0C40, 0x0400, 0x0900, 0x0F00, 0x7FFF, 0, 0, 0},
        {0xA000, 0, 0, 0, 0, 0, 0x0300, 0x0300, 0x0280, 0x0280, 0x5000, 0x0020, 0, 0},
        {0xA000, 0, 0, 0, 0, 0, 0x0300, 0x0300, 0x0280, 0x0280, 0x5000, 0x0020, 0, 0},
        {0xA000, 0, 0, 0, 0, 0, 0x0600, 0x0600, 0x0500, 0x0500, 0x5000, 0x0020, 0, 0},
        {0xA000, 0, 0, 0, 0, 0, 0x0600, 0x0600, 0x0500, 0x0500, 0x5000, 0x0020, 0, 0},
        {0xA000, 0, 0, 0, 0, 0, 0x0800, 0x0500, 0x0500, 0x0500, 0x5000, 0, 0, 0},
        {0xA000, 0, 0, 0, 0, 0, 0x0800, 0x0500, 0x0500, 0x0500, 0x5000, 0, 0, 0},
        {0xA000, 0, 0, 0, 0, 0, 0x1400, 0x17C0, 0x1180, 0x1180, 0x7FFF, 0, 0, 0},
        {0x8000, 0x1210, 0x1711, 0x1112, 0x1213, 0x0D11, 0x1300, 0, 0, 0, 0, 0, 0, 0},
        {0x8000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0x8000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    },
};

u8 stage2_boss_start_table_2[8] = {
    0x02, 0x00, 0xC0, 0xBD, 0x30, 0x2A, 0x00, 0x00,
};
