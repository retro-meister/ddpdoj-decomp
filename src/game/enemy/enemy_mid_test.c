#include "ground_enemy_data.h"
#include "enemy.h"
#include "player.h"
#include "black_label.h"
#include "common.h"
#include "entity.h"
#include "explosion.h"

typedef struct {
    u8 common[0x16];
    /* 0x16 */ u8 other_16;
    u8 entered_screen;
    u8 hit_palette_mask, normal_palette;
    FrameTimer fire_delay;
    FrameTimer burst;
    /* 0x1E */ u8 other_1E[4];
    GroundSpriteFrame shadow;
    Field16 facing;
} MidTestState;

#define MID_TEST(pointer) ((MidTestState *)(pointer))

void enemy_set_entity_count(s32);

void mid_test_count_0(void) {
    enemy_set_entity_count(0);
}


s32 enemy_remove();
s32 enemy_set_task_state();
s32 enemy_init_entities();
s32 enemy_path_start();
s32 direction_to_target_player();
extern u16 mid_test_begin_table[];
extern u16 mid_test_begin_table_2[];
extern GroundSingleEntityInit mid_test_entity_setup;
extern GroundSpriteFrame mid_test_body_direction_frames[];
extern GroundSpriteFrame mid_test_shadow_direction_frames[];
extern u16 g_enemy_signal_2;
extern u16 g_rank_1_16;
extern u16 g_stage_x2;
extern u16 g_stage;
extern s8 enemy_move_end_requested;

void mid_test_begin(void) {
    if ((g_stage == 3) && (g_enemy_signal_2 != 0)) {
        enemy_remove();
        return;
    }
    reg_a0 = (u8 *)&mid_test_entity_setup;
    enemy_init_entities();
    reg_tmp.w = ARCADE_ADDRESS_ENCODE(reg_a0);
    ENEMY_STATE(reg_a5)->next_damage_trigger[0] = (u16) reg_tmp.h[1];
    ENEMY_STATE(reg_a5)->next_damage_trigger[1] = (u16) reg_tmp.h[0];
    reg_a0 = (u8 *)(mid_test_begin_table_2);
    reg_d0.w = 8;
    enemy_set_task_state();
    enemy_path_start();
    if (enemy_move_end_requested == 0) {
        direction_to_target_player();
        if (cond_flag != 0) {
            reg_d1.b[0] = ENTITY(reg_a6)->move.b.dir;
        }
        MID_TEST(reg_a5)->facing.b[0] = (u8) reg_d1.b[0];
        reg_a0 = (u8 *)(mid_test_body_direction_frames);
        reg_d1.h[0] &= 0x3E;
        reg_d1.h[0] += reg_d1.h[0];
        ENTITY(reg_a6)->draw.h = (reg_d1.h[0] != 0) ? *(u16 *)((u8 *)reg_a0 + ((s16)reg_d1.h[0] & ~1)) : *(u16 *)reg_a0;
        ENTITY(reg_a6)->sprite.h = ((reg_d1.h[0] + 2) != 0) ? *(u16 *)((u8 *)reg_a0 + ((s16)(reg_d1.h[0] + 2) & ~1)) : *(u16 *)reg_a0;
        reg_a0 = (u8 *)(mid_test_shadow_direction_frames);
        MID_TEST(reg_a5)->shadow.draw = (reg_d1.h[0] != 0) ? *(u16 *)((u8 *)reg_a0 + ((s16)reg_d1.h[0] & ~1)) : *(u16 *)reg_a0;
        MID_TEST(reg_a5)->shadow.sprite = ((reg_d1.h[0] + 2) != 0) ? *(u16 *)((u8 *)reg_a0 + ((s16)(reg_d1.h[0] + 2) & ~1)) : *(u16 *)reg_a0;
        reg_d0.h[0] = g_rank_1_16;
        reg_d0.b[0] >>= 1;
        MID_TEST(reg_a5)->fire_delay.b.countdown -= reg_d0.b[0];
        reg_d0.h[0] = g_rank_1_16;
        MID_TEST(reg_a5)->fire_delay.b.interval -= reg_d0.b[0];
        reg_a0 = (u8 *)(mid_test_begin_table);
        reg_d0.h[0] = g_stage_x2;
        reg_a0 += reg_d0.h[0];
        MID_TEST(reg_a5)->normal_palette = *(s8 *)reg_a0;
        reg_a0 += 1;
        MID_TEST(reg_a5)->hit_palette_mask = *(s8 *)reg_a0;
        reg_a0 += 1;
    }
}

s32 bullet_fire_fast();
s32 bullet_fire256_double();
s32 explosion_spawn();
s32 enemy_hitbox_debug_draw();
s32 enemy_path_step();
s32 sfx_explosion_ground_small();
s32 entity_draw_layer5();
s32 sprite_draw_layer4();
s32 score_add_no_chain();
s32 score_add();
s32 direction_between();
s32 direction_turn_toward();
s32 direction256_to_target_player();
extern GroundShotOffset mid_test_muzzle_offsets[];
extern u16 g_frame_mod2;
extern s16 *reg_save_atmp;
extern u16 g_enemy_signal_1;
extern u16 g_bullets_blocked;
extern u16 g_enemies_stopped;
extern u16 g_scroll_line;
extern u16 g_damage_blink_counter;
extern u16 g_rank_4_16;
extern u16 g_loop;
extern u16 g_side_scroll_x[];

void mid_test_update(void) {
    u16 swap;
    s16 *t1;
    s16 *t2;
    u16 *t3;
    u16 t4;
    u16 t5;

    enemy_path_step();
    if (enemy_move_end_requested != 0) return;
    {
        reg_d0.h[1] = ENTITY(reg_a6)->y.h;
        reg_d0.h[0] = ENTITY(reg_a6)->x.h;
        reg_tmp1.w = 0;
        reg_tmp.w = 0;
        reg_d0.h[0] += g_side_scroll_x[0];
        reg_tmp1.h[0] = 0xAC00;
        reg_d0.h[0] += 0xE00;
        reg_tmp.h[0] = reg_d0.h[0];
        reg_tmp.w += reg_tmp1.w;
        reg_d0.h[0] += 0x7FFF + 0x2C01;
        if (reg_tmp.h[1] != 0) goto outside_screen;
        reg_tmp1.w = 0;
        reg_tmp1.h[0] = 0x8400;
        reg_tmp.h[0] = reg_d0.h[0];
        reg_d0.h[0] = reg_d0.h[1];
        swap = reg_tmp.h[0];
        reg_d0.h[0] += 0x600;
        reg_tmp.w = 0;
        reg_d0.h[1] = swap;
        reg_tmp.h[0] = reg_d0.h[0];
        reg_tmp.w += reg_tmp1.w;
        reg_d0.h[0] += 0x7FFF + 0x401;
        if (reg_tmp.h[1] == 0) goto mark_visible;
outside_screen:
        if (MID_TEST(reg_a5)->entered_screen == 0) goto check_damage;
        enemy_remove();
        return;
mark_visible:
        MID_TEST(reg_a5)->entered_screen = 1U;
check_damage:
        t2 = (s16 *)(reg_a6);
        reg_d1.w = 0x5C;
        reg_d1.b[0] &= (*(u8 *)((u8 *)(t2) + (1)));
        if (reg_d1.b[0] == 0) {
            reg_d0.b[0] = MID_TEST(reg_a5)->normal_palette;
            if (((s32) (*(u16 *)((u8 *)(t2) + (0x18))) < 0x1C) && (g_damage_blink_counter == 0)) {
                reg_d0.w = 0x19;
            }
            goto update_aim;
        }
        (*(u8 *)((u8 *)(t2) + (1))) &= 0xA3;
        score_add_no_chain();
        t2 = (s16 *)(reg_a6);
        reg_d0.b[0] = (*(u8 *)((u8 *)(t2) + (0x1C)));
        if (reg_d0.b[0] == 0x19) {
            reg_d0.b[0] = MID_TEST(reg_a5)->normal_palette;
        }
        reg_d2.b[0] = MID_TEST(reg_a5)->hit_palette_mask;
        reg_d0.b[0] ^= reg_d2.b[0];
        if ((s16) (*(u16 *)((u8 *)(t2) + (0x18))) >= 0) {
update_aim:
            ENTITY(reg_a6)->attr.b.palette = (u8) reg_d0.b[0];
            if ((g_enemies_stopped == 0) && (g_bullets_blocked == 0)) {
                reg_a0 = (u8 *)(((u16 *)g_player1.bytes));
                reg_a1 = (u8 *)(((u16 *)g_player2.bytes));
                if (ENEMY_STATE(reg_a5)->target_player != 0) {
                    reg_save_atmp = (s16 *)(reg_a1);
                    reg_a1 = (u8 *)(reg_a0);
                    reg_a0 = (u8 *)(reg_save_atmp);
                }
                if (*(s16 *)reg_a0 >= 0) {
                    t1 = (s16 *)(reg_a1);
                    if (*t1 < 0) {
                        reg_a1 = (u8 *)(reg_a0);
                        reg_save_atmp = (s16 *)(t1);
                        reg_a0 = (u8 *)(t1);
                        goto track_player;
                    }
                } else {
track_player:
                    reg_d2.h[0] = *(u16 *)(reg_a0 + 2);
                    reg_d3.h[0] = *(u16 *)(reg_a0 + 4);
                    reg_d0.h[0] = ENTITY(reg_a6)->y.h;
                    reg_d1.h[0] = ENTITY(reg_a6)->x.h;
                    direction_between();
                    reg_d0.h[0] = MID_TEST(reg_a5)->facing.h;
                    direction_turn_toward();
                    MID_TEST(reg_a5)->facing.h = (u16) reg_d1.h[0];
                    reg_a3 = (u8 *)(mid_test_body_direction_frames);
                    reg_d1.h[0] &= 0x3E;
                    reg_d1.h[0] += reg_d1.h[0];
                    ENTITY(reg_a6)->draw.h = (reg_d1.h[0] != 0) ? *(u16 *)((u8 *)reg_a3 + ((s16)reg_d1.h[0] & ~1)) : *(u16 *)reg_a3;
                    ENTITY(reg_a6)->sprite.h = ((reg_d1.h[0] + 2) != 0) ? *(u16 *)((u8 *)reg_a3 + ((s16)(reg_d1.h[0] + 2) & ~1)) : *(u16 *)reg_a3;
                    reg_a3 = (u8 *)(mid_test_shadow_direction_frames);
                    MID_TEST(reg_a5)->shadow.draw = (reg_d1.h[0] != 0) ? *(u16 *)((u8 *)reg_a3 + ((s16)reg_d1.h[0] & ~1)) : *(u16 *)reg_a3;
                    MID_TEST(reg_a5)->shadow.sprite = ((reg_d1.h[0] + 2) != 0) ? *(u16 *)((u8 *)reg_a3 + ((s16)(reg_d1.h[0] + 2) & ~1)) : *(u16 *)reg_a3;
                }
                t2 = (s16 *) ((s16) ENTITY(reg_a6)->y.h < 0x1000);
                if (t2 == 0) {
                    t2 = (s16 *) g_enemy_signal_1;
                    if (t2 != 0) {
                        t5 = g_stage;
                        reg_a4 = (u8 *)(mid_test_muzzle_offsets);
                        reg_d1.h[0] = MID_TEST(reg_a5)->facing.h;
                        reg_d5.h[0] = reg_d1.h[0];
                        reg_d5.h[0] &= 0x3E;
                        reg_d5.h[0] += reg_d5.h[0];
                        reg_a4 += reg_d5.h[0];
                        reg_d3.h[1] = *(u16 *)reg_a4;
                        reg_a4 += 2;
                        t3 = (u16 *)(reg_a4 + 2);
                        reg_d3.h[0] = *(u16 *)reg_a4;
                        reg_a4 = (u8 *)(t3);
                        reg_d0.w = GAME_RULE(0x30007, 0x10007);
                        reg_d4.w = 0;
                        if ((t5 == 3) && ((s32) g_scroll_line >= 0x240)) {
                            reg_d0.w = 0xFFFE0007;
                        }
                        if (g_loop != 0) {
                            reg_d0.w += 0x20000;
                        }
                        reg_d2.h[1] = ENTITY(reg_a6)->y.h;
                        reg_d2.h[0] = ENTITY(reg_a6)->x.h;
                        bullet_fire_fast();
                        MID_TEST(reg_a5)->burst.b.countdown -= 1;
                        t2 = (s16 *)&MID_TEST(reg_a5)->burst.b.countdown;
                        if ((s8) MID_TEST(reg_a5)->burst.b.countdown < 0) {
                            MID_TEST(reg_a5)->burst.b.countdown = (u8) MID_TEST(reg_a5)->burst.b.interval;
                            reg_d0.h[0] = 0x20;
                            reg_d0.h[0] -= g_rank_4_16;
                            reg_d0.h[0] += 8;
                            MID_TEST(reg_a5)->fire_delay.b.countdown = (u8) reg_d0.b[0];
                        }
                    }
                }
            }
            entity_draw_layer5();
            reg_a0 = (u8 *)(reg_a6);
            enemy_hitbox_debug_draw();
            switch (g_frame_mod2) {
            case 0:
                return;
            default:
                break;
            }
            {
                reg_d1.h[0] = ENTITY(reg_a6)->y.h;
                reg_d1.h[0] += 0x7FFF + 0x6E01;
                reg_tmp1.h[0] = reg_d1.h[0];
                reg_d1.h[0] = reg_d1.h[1];
                reg_d1.h[1] = reg_tmp1.h[0];
                reg_d1.h[0] = ENTITY(reg_a6)->x.h;
                reg_d1.h[0] += 0x200;
                reg_d2.h[1] = MID_TEST(reg_a5)->shadow.draw;
                t4 = MID_TEST(reg_a5)->shadow.sprite;
                reg_d2.h[0] = t4;
                reg_d3.h[0] = 0x410;
                reg_d4.h[0] = ENTITY(reg_a6)->attr.h;
                reg_d4.b[0] = 0x18;
                sprite_draw_layer4();
            }
        } else {
            reg_d0.w = 0x11;
            score_add();
            if (g_loop != 0) {
                direction256_to_target_player();
                if (cond_flag == 0) {
                    reg_d0.w = 0x1000C;
                    reg_d2.h[1] = ENTITY(reg_a6)->y.h;
                    reg_d2.h[0] = ENTITY(reg_a6)->x.h;
                    reg_d4.w = 0;
                    reg_d3.w = 0;
                    bullet_fire256_double();
                }
            }
            reg_d0.w = 2;
            explosion_spawn();
            EXPLOSION(reg_a0)->y = (u16) ENTITY(reg_a6)->y.h;
            EXPLOSION(reg_a0)->x = (u16) ENTITY(reg_a6)->x.h;
            reg_d0.b[0] = ENTITY(reg_a6)->move.b.speed;
            reg_d0.b[0] += 8;
            EXPLOSION(reg_a0)->move.b.speed = (u8) reg_d0.b[0];
            reg_d1.b[0] = ENTITY(reg_a6)->move.b.dir;
            reg_d1.b[0] *= 4;
            EXPLOSION(reg_a0)->move.b.dir = (u8) reg_d1.b[0];
            EXPLOSION(reg_a0)->draw_layer = 0x10;
            EXPLOSION(reg_a0)->debris = 0;
            EXPLOSION(reg_a0)->debris_arg = 0;
            sfx_explosion_ground_small();
            enemy_remove();
        }
    }
}
