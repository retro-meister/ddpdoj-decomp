#include "ground_enemy_data.h"
#include "bullet_pool.h"
#include "sprite_palette_data.h"
#include "common.h"
#include "black_label.h"
#include "entity.h"

extern void enemy_set_entity_count(s32);

void stage5_boss_first(void) {
    enemy_set_entity_count(MAIN_OR_DEATH_LABEL(0xF, 18));
}

s32 boss_slots_init();
s32 boss_phase_start();
s32 boss_part_show();
s32 enemy_set_task_state();
s32 enemy_init_entities();
s32 sprite_palette_load();
s32 stage5_boss_form1_stop_hits();
extern u16 stage5_boss_palette_slot_12[32];
extern u8 stage5_boss_flash_palettes_a_at_32[];
extern u8 stage5_boss_flash_palettes_a_at_39[];
extern u8 stage5_boss_flash_palettes_a_at_46[];
extern u8 stage5_boss_flash_palettes_b_at_11[];
extern u8 stage5_boss_flash_palettes_b_at_18[];
extern void (*stage5_boss_anim_routines[])(void);
extern void (*stage5_boss_fire_routines[])(void);
extern void (*stage5_boss_fire_loop1_routines[])(void);
extern void (*stage5_boss_draw_routines[])(void);
extern void (*stage5_boss_mode_routines[])(void);
extern void (*stage5_boss_move_routines[])(void);
extern u8 stage5_boss_start_table[];
extern GroundEntityInit stage5_boss_entities[];
extern u32 stage5_boss_start_value;
extern u8 g_game_mode;
extern u16 g_stage5_boss_all_forms;
extern u16 g_loop;

void stage5_boss_start(void) {
    reg_a0 = (u8 *)stage5_boss_entities;
    enemy_init_entities();
    reg_a0 = stage5_boss_start_table;
    reg_d0.h[0] = ((u32) stage5_boss_start_value >> 1) - 1;
    enemy_set_task_state();
    reg_tmp.w = 0x38001C00;
    ENTITY(reg_a6)->y.h = (u16) reg_tmp.h[1];
    ENTITY(reg_a6)->x.h = (u16) reg_tmp.h[0];
    reg_a0 = (u8 *)stage5_boss_move_routines;
    reg_a1 = (u8 *)stage5_boss_fire_routines;
    reg_a2 = (u8 *)stage5_boss_draw_routines;
    reg_a3 = (u8 *)stage5_boss_anim_routines;
    reg_a4 = (u8 *)stage5_boss_mode_routines;
    g_stage5_boss_all_forms = GAME_RULE(g_loop, g_loop || g_black_label_single_loop);
    if (g_game_mode == 2) {
        g_stage5_boss_all_forms = 1;
    }
    if (g_stage5_boss_all_forms == 0) {
        reg_a1 = (u8 *)stage5_boss_fire_loop1_routines;
    }
#ifdef DDPDOJ_BONUS_FEATURES
    if (g_black_label_active && !g_loop && g_black_label_single_loop && g_game_mode != 2) {
        enum { form1_attacks = 5, total_attacks = 14 };
        static void (*single_loop_attacks[total_attacks * 2])(void);
        unsigned int i;
        for (i = 0; i < form1_attacks * 2; ++i)
            single_loop_attacks[i] = stage5_boss_fire_loop1_routines[i];
        for (; i < total_attacks * 2; ++i)
            single_loop_attacks[i] = stage5_boss_fire_routines[i];
        reg_a1 = (u8 *)single_loop_attacks;
    }
#endif
    boss_slots_init();
    reg_d0.w = 0;
    boss_part_show();
    reg_d0.w = 1;
    boss_part_show();
    reg_d0.w = 2;
    boss_part_show();
    reg_d0.w = 5;
    boss_part_show();
    reg_d0.w = 4;
    boss_part_show();
    reg_d0.w = 3;
    boss_part_show();
    reg_d0.w = 8;
    boss_part_show();
    reg_d0.w = 7;
    boss_part_show();
    reg_d0.w = 6;
    boss_part_show();
    reg_d0.w = 9;
    boss_part_show();
    reg_d0.w = 0;
    boss_phase_start();
    reg_d0.h[0] = 0x10;
    reg_a0 = (u8 *)stage5_boss_palette_slot_10;
    sprite_palette_load();
    reg_d0.h[0] = 0x11;
    reg_a0 = (u8 *)stage5_boss_palette_slot_11;
    sprite_palette_load();
    reg_d0.h[0] = 0x12;
    reg_a0 = (u8 *)stage5_boss_palette_slot_12;
    sprite_palette_load();
    reg_d0.h[0] = 0x13;
    reg_a0 = stage5_boss_flash_palettes_a_at_32;
    sprite_palette_load();
    reg_d0.h[0] = 0x14;
    reg_a0 = stage5_boss_flash_palettes_a_at_39;
    sprite_palette_load();
    reg_d0.h[0] = 0x15;
    reg_a0 = stage5_boss_flash_palettes_a_at_46;
    sprite_palette_load();
    reg_d0.h[0] = 0x16;
    reg_a0 = (u8 *)stage5_boss_palette_slot_16;
    sprite_palette_load();
    reg_d0.h[0] = 0x17;
    reg_a0 = stage5_boss_flash_palettes_b_at_11;
    sprite_palette_load();
    reg_d0.h[0] = 0xF;
    reg_a0 = stage5_boss_flash_palettes_b_at_18;
    sprite_palette_load();
    g_enemy_bullets.saved.control.limit_raised_1 = 1;
    g_enemy_bullets.saved.control.limit_raised_2 = 1;
    g_enemy_bullets.saved.control.limit_raised_3 = 1;
    stage5_boss_form1_stop_hits();
}

s32 enemy_remove();                           /* extern */
s32 boss_slots_run();                            /* extern */
s32 enemy_hitbox_debug_draw();                            /* extern */
s32 stage5_boss_form1_take_damage();                            /* extern */
s32 stage_clear_to_next_stage();                            /* extern */

void stage5_boss_main(void) {
    stage5_boss_form1_take_damage();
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
    reg_a0 = (u8 *)(((ArcadeSavedAddress)reg_a6) + 0x1A0);
    enemy_hitbox_debug_draw();
    reg_a0 = (u8 *)(((ArcadeSavedAddress)reg_a6) + 0x140);
    enemy_hitbox_debug_draw();
    reg_a0 = (u8 *)(((ArcadeSavedAddress)reg_a6) + 0x160);
    enemy_hitbox_debug_draw();
    reg_a0 = (u8 *)(((ArcadeSavedAddress)reg_a6) + 0x180);
    enemy_hitbox_debug_draw();
#ifdef DEATH_LABEL
    reg_a0 = (u8 *)(((ArcadeSavedAddress)reg_a6) + 0x200);
    enemy_hitbox_debug_draw();
#endif
}

u8 stage5_boss_start_table[12] = {
    0x03, 0x00, 0x00, 0xF0, 0x70, 0x62, 0x04, 0x00, 0x00, 0xD0, 0x00, 0x00,
};

GroundEntityInit stage5_boss_entities[MAIN_OR_DEATH_LABEL(16, 19)] = {
    {0xA000, 0, 0, 0, 0, 0, 0x1400, 0x2200, 0x0C00, 0x0C00, 0x7FFF, 0x1800, 0, 0},
    {0xA000, -3584, -2560, 0, 0, 0x0E50, 0x0A00, 0x0600, 0x0300, 0x0300, 0x7FFF, 0x0020, 0x0016, 0},
    {0xA000, -3584, -2560, 0, 0, 0x0E50, 0x0A00, 0x0600, 0x0300, 0x0300, 0x7FFF, 0x0020, 0x0016, 0},
    {0xA000, -3584, -2560, 0, 0, 0x0E50, 0x0A00, 0x0600, 0x0300, 0x0300, 0x7FFF, 0x0020, 0x0016, 0},
    {0xA000, -3584, -2560, 0, 0, 0x0E50, 0x0A00, 0x0600, 0x0300, 0x0300, 0x7FFF, 0x0020, 0x0016, 0},
    {0xA000, -3584, -2560, 0, 0, 0x0E50, 0x0A00, 0x0600, 0x0300, 0x0300, 0x7FFF, 0x0020, 0x0016, 0},
    {0xA000, -3584, -2560, 0, 0, 0x0E50, 0x0A00, 0x0600, 0x0300, 0x0300, 0x7FFF, 0x0020, 0x0016, 0},
    {0x8000, 0x1011, 0x1216, 0x1314, 0x1517, 0x0F00, 0, 0, 0, 0, 0, 0, 0, 0},
    {0x8000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0x8000, 0, 0, 0, 0, 0x0020, 0, 0, 0, 0, 0, 0, 0, 0},
    {0x8000, 0, 0, 0, 0, 0, 0x1000, 0x2400, 0x0800, 0x0800, 0x7FFF, 0, 0, 0},
    {0x8000, 0, 0, 0, 0, 0, 0x1400, 0x1000, 0x1A00, 0x1A00, 0x7FFF, 0, 0, 0},
    {0x8000, 0, 0, 0, 0, 0, 0x0600, 0x0800, 0x0500, 0x0500, 0x7FFF, 0, 0, 0},
    {0xA000, 0, 0, 0, 0, 0, 0xDE00, 0x2600, 0x0800, 0x0800, 0x7FFF, 0, 0, 0},
    {0x8000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0x8000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
#ifdef DEATH_LABEL
    {0x8000, 0, 0, 0, 0, 0, 0x0600, 0x0800, 0x0500, 0x0500, 0x7FFF, 0, 0, 0},
    {0x8000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0x8000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
#endif
};

u32 stage5_boss_start_value = 10;
