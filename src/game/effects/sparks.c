#include "player_bomb.h"
#include "spark.h"
#include "common.h"
#include "sprite_queue.h" /* Queue offsets depend on DEATH_LABEL. */
#include "player.h"

typedef void (*SparkVelocityRoutine)(void);
extern SparkVelocityRoutine spark_velocity_routines[8];
extern void *spark_setups_shot[256];
#include "entity.h"
#include "sdk/ps2sdk.h"

void sparks_spawn_limited(void);
void sparks_spawn_in_slots(void);
void spark_init(void);
void spark_random_dir64(void);
void spark_random_dir256(void);


s32 input_get_p1_pressed();
s32 sfx_confirm();
s32 sfx_cursor_move();
s32 test_screen_request();
s32 test_system_cursor_erase();
s32 test_system_cursor_draw();
s32 test_system_print_items();
s32 test_system_print_values();
extern s8 g_test_redraw;
extern s8 g_test_cursor;
extern u8 g_setting_chute_type;
extern u8 g_setting_demo_sound;
extern u8 g_setting_continue;
extern u8 g_setting_coin_mode;



void sparks_clear(void) {
    memset(&g_sparks, 0, sizeof(g_sparks) - sizeof(g_sparks.unused_7FC));
}


void spark_release_at_2(void) {
    *(u16 *)((u8 *)reg_a6 - 2) = 0;
    g_sparks.active_count -= 1;
}


void spark_release_at_4(void) {
    *(u16 *)((u8 *)((void *)reg_a6) - 4) = 0;
    g_sparks.active_count -= 1;
}

void spark_release_at_8(void) {
    *(u16 *)(reg_a6 - 8) = 0;
    g_sparks.active_count -= 1;
}

extern u8 *g_spark_sprite_queue_start;
extern u16 g_sprite_sparks_used;

void sparks_sprite_count_store(void) {
    reg_a4 = (u8 *)(ArcadeSavedAddress)(reg_a4 - g_spark_sprite_queue_start);
    reg_tmp.sw = (s32)(ArcadeSavedAddress)reg_a4;
    g_sprite_sparks_used = reg_tmp.h[0];
}


void spark_spawn_refuse(void) {
    (*(u8 *)&cond_flag) = 1;
}

extern u32 reg_save4_d7;
extern u32 reg_save4_d6;
extern u32 reg_save4_d5;
extern u32 reg_save4_d4;
extern u32 reg_save4_d3;
extern u32 reg_save4_d2;
extern u32 reg_save4_d1;
extern u32 reg_save4_d0;
extern u8 *reg_save4_a6;
extern u8 *reg_save4_a5;
extern u8 *reg_save4_a4;
extern u8 *reg_save4_a3;
extern u8 *reg_save4_a2;
extern u8 *reg_save4_a1;
extern u8 *reg_save4_a0;
extern u16 g_loop;

void sparks_spawn_for_shot(void) {
    if (g_loop != 0) {
        spark_spawn_refuse();
        return;
    }
    reg_save4_d0 = reg_d0.w;
    reg_save4_d1 = reg_d1.w;
    reg_save4_d2 = reg_d2.w;
    reg_save4_d3 = reg_d3.w;
    reg_save4_d4 = reg_d4.w;
    reg_save4_d5 = reg_d5.w;
    reg_save4_d6 = reg_d6.w;
    reg_save4_d7 = reg_d7.w;
    reg_save4_a0 = reg_a0;
    reg_save4_a1 = reg_a1;
    reg_save4_a2 = reg_a2;
    reg_save4_a3 = reg_a3;
    reg_save4_a4 = reg_a4;
    reg_save4_a5 = reg_a5;
    reg_save4_a6 = reg_a6;
    *(u8 *)&rng_cursor += 1;
    reg_d5.h[0] = rng_cursor;
    reg_d1.w = 0;
    reg_a2 = spark_setups_shot[reg_d5.h[0]];
    reg_a0 = (u8 *)g_sparks.player_slots[0];
    if (g_player1.bytes == reg_a4) {
        sparks_spawn_limited();
        return;
    }
    reg_a0 = (u8 *)g_sparks.player_slots[1];
    sparks_spawn_limited();
}

extern u8 spark_setup_laser[];
extern void *reg_save4_a6_as_void_p;

void sparks_spawn_for_laser(void) {
    reg_save4_d0 = reg_d0.w;
    reg_save4_d1 = reg_d1.w;
    reg_save4_d2 = reg_d2.w;
    reg_save4_d3 = reg_d3.w;
    reg_save4_d4 = reg_d4.w;
    reg_save4_d5 = reg_d5.w;
    reg_save4_d6 = reg_d6.w;
    reg_save4_d7 = reg_d7.w;
    reg_save4_a0 = reg_a0;
    reg_save4_a1 = reg_a1;
    reg_save4_a2 = reg_a2;
    reg_save4_a3 = reg_a3;
    reg_save4_a4 = reg_a4;
    reg_save4_a5 = reg_a5;
    reg_save4_a6 = reg_a6;
    reg_d7.w = 0;
    reg_d1.w = 1;
    reg_a2 = (u8 *)spark_setup_laser;
    reg_a0 = (u8 *)g_sparks.player_slots[0];
    reg_d0.w = 0;
    if (ENTITY(reg_a6)->move.h != 0) {
        sparks_spawn_limited();
        return;
    }
    reg_d7.w = 1;
    reg_a0 = (u8 *)g_sparks.player_slots[1];
    sparks_spawn_limited();
}

void sparks_spawn_for_laser_first_half(void) {
    reg_save4_d0 = reg_d0.w;
    reg_save4_d1 = reg_d1.w;
    reg_save4_d2 = reg_d2.w;
    reg_save4_d3 = reg_d3.w;
    reg_save4_d4 = reg_d4.w;
    reg_save4_d5 = reg_d5.w;
    reg_save4_d6 = reg_d6.w;
    reg_save4_d7 = reg_d7.w;
    reg_save4_a0 = reg_a0;
    reg_save4_a1 = reg_a1;
    reg_save4_a2 = reg_a2;
    reg_save4_a3 = reg_a3;
    reg_save4_a4 = reg_a4;
    reg_save4_a5 = reg_a5;
    reg_save4_a6 = reg_a6;
    reg_a2 = (u8 *)spark_setup_laser;
    reg_a0 = (u8 *)g_sparks.player_slots[0];
    reg_d1.w = 0;
    reg_d0.w = 0;
    reg_d7.w = 0;
    sparks_spawn_limited();
}

void sparks_spawn_for_laser_second_half(void) {
    reg_save4_d0 = reg_d0.w;
    reg_save4_d1 = reg_d1.w;
    reg_save4_d2 = reg_d2.w;
    reg_save4_d3 = reg_d3.w;
    reg_save4_d4 = reg_d4.w;
    reg_save4_d5 = reg_d5.w;
    reg_save4_d6 = reg_d6.w;
    reg_save4_d7 = reg_d7.w;
    reg_save4_a0 = reg_a0;
    reg_save4_a1 = reg_a1;
    reg_save4_a2 = reg_a2;
    reg_save4_a3 = reg_a3;
    reg_save4_a4 = reg_a4;
    reg_save4_a5 = reg_a5;
    reg_save4_a6 = reg_a6;
    reg_a2 = (u8 *)spark_setup_laser;
    reg_a0 = (u8 *)g_sparks.player_slots[1];
    reg_d7.w = 1;
    reg_d1.w = 0;
    reg_d0.w = 0;
    sparks_spawn_limited();
}

s32 rng_next_0_to_2();
struct SparkBombSetup {
    u16 parameters[12];
    const void *variants[3];
    u16 padding[6];
};
extern struct SparkBombSetup spark_setup_bomb_2;

void sparks_spawn_for_bomb(void) {

    reg_save4_d0 = reg_d0.w;
    reg_save4_d1 = reg_d1.w;
    reg_save4_d2 = reg_d2.w;
    reg_save4_d3 = reg_d3.w;
    reg_save4_d4 = reg_d4.w;
    reg_save4_d5 = reg_d5.w;
    reg_save4_d6 = reg_d6.w;
    reg_save4_d7 = reg_d7.w;
    reg_save4_a0 = (u8 *)(reg_a0);
    reg_save4_a1 = reg_a1;
    reg_save4_a2 = reg_a2;
    reg_save4_a3 = reg_a3;
    reg_save4_a4 = reg_a4;
    reg_save4_a5 = reg_a5;
    reg_save4_a6 = reg_a6;
    reg_d1.w = 0;
    rng_next_0_to_2();
    reg_a2 = (u8 *)spark_setup_bomb_2.variants[reg_d0.h[0]];
    reg_d7.h[0] = 0xFFFF;
    reg_a0 = (u8 *)g_sparks.player_slots[0];
    reg_d0.w = 0;
    if (!(g_bomb_entities.slots[0].entity.flags.b[0] & 0x80)) {
        sparks_spawn_limited();
        return;
    }
    reg_a0 = (u8 *)g_sparks.player_slots[1];
    sparks_spawn_limited();
}

extern u16 g_two_player_game;

void sparks_spawn_limited(void) {
    reg_d2.w = 0x1D;
    if (g_two_player_game != 0) {
        sparks_spawn_in_slots();
        return;
    }
    reg_d2.w = 0xE;
    sparks_spawn_in_slots();
}


void sparks_spawn_in_slots(void) {
    u32 t;

find_empty_slot:
    if (*(u16 *)reg_a0 == 0) goto initialize_spark;
    reg_a0 += sizeof(Spark);
    t = reg_d2.h[0] - 1;
    reg_d2.h[0] = t;
    if (((s64) ((s64) (t & 0xFFFF) << 0x30) >> 0x30) >= 0) goto find_empty_slot;
    cond_flag = 1;
    reg_d0.w = reg_save4_d0;
    reg_d1.w = reg_save4_d1;
    reg_d2.w = reg_save4_d2;
    reg_d3.w = reg_save4_d3;
    reg_d4.w = reg_save4_d4;
    reg_d5.w = reg_save4_d5;
    reg_d6.w = reg_save4_d6;
    reg_d7.w = reg_save4_d7;
    reg_a0 = (u8 *)((u16 *)reg_save4_a0);
    reg_a1 = reg_save4_a1;
    reg_a2 = reg_save4_a2;
    reg_a3 = reg_save4_a3;
    reg_a4 = reg_save4_a4;
    reg_a5 = reg_save4_a5;
    reg_a6 = reg_save4_a6;
    return;
initialize_spark:
    spark_init();
    reg_tmp.h[0] = reg_d1.h[0];
    reg_d1.h[0] -= 1;
    if (reg_tmp.h[0] == 0) goto finish_spawn;
    t = reg_d2.h[0] - 1;
    reg_d2.h[0] = t;
    if (((s64) ((s64) (t & 0xFFFF) << 0x30) >> 0x30) >= 0) goto find_empty_slot;
finish_spawn:
    cond_flag = 0;
    reg_d0.w = reg_save4_d0;
    reg_d1.w = reg_save4_d1;
    reg_d2.w = reg_save4_d2;
    reg_d3.w = reg_save4_d3;
    reg_d4.w = reg_save4_d4;
    reg_d5.w = reg_save4_d5;
    reg_d6.w = reg_save4_d6;
    reg_d7.w = reg_save4_d7;
    reg_a0 = (u8 *)((u16 *)reg_save4_a0);
    reg_a1 = reg_save4_a1;
    reg_a2 = reg_save4_a2;
    reg_a3 = reg_save4_a3;
    reg_a4 = reg_save4_a4;
    reg_a5 = reg_save4_a5;
    reg_a6 = reg_save4_a6;
}

extern u16 g_frame_mod8;
extern u16 g_frame_mod2;
extern u8 *g_spark_sprite_queue_start;

#define W(o) (*(u16 *)(reg_a6 + (o)))
#define LOOKUP(d) (((d) != 0) ? *(u16 *)(reg_a0 + ((s16)(d) & ~1)) : *(u16 *)reg_a0)

void sparks_update(void) {
    reg_d0.w = 0;
    g_sparks.sprite_budget = 0xD0;
    g_sparks.sprite_budget -= reg_d0.h[0];
    if (0 > (s16) g_sparks.sprite_budget) {
        g_sparks.sprite_budget = 0;
    }
    reg_d7.h[0] = g_sparks.active_count;
    if (reg_d7.h[0] == 0) return;
    reg_d7.h[0] -= 1;
    reg_d6.h[0] = g_frame_mod8;
    reg_d6.h[0] = -reg_d6.sh[0];
    reg_tmp.w = reg_d6.w;
    reg_d6.h[1] = reg_tmp.h[0];
    reg_d6.h[0] = g_frame_mod2;
    reg_d5.h[0] = 0x7000;
    reg_tmp.w = reg_d5.w;
    reg_d5.h[1] = reg_tmp.h[0];
    reg_d5.h[0] = g_sparks.sprite_budget;
    reg_d4.w = 6;
    reg_d3.w = 0x07FF03FF;
    reg_d2.w = 0x80008000;
    reg_d1.w = 0x1A;
    reg_a6 = (u8 *)g_sparks.player_slots[0];
    reg_a4 = (u8 *)SPRITE_QUEUE_BASE(sparks);
    g_spark_sprite_queue_start = reg_a4;
    goto read_slot;
skip_empty_slot:
    reg_a6 += 0x20;
read_slot:
    reg_d0.h[0] = W(0);
    reg_a6 += 2;
    if (reg_d0.h[0] == 0) goto skip_empty_slot;
    if (reg_d5.h[0] == 0) goto release_after_flags;
    reg_d5.h[0] -= 1;
    reg_d0.h[0] = W(0);
    reg_a6 += 2;
    switch (reg_d0.h[0]) {
    default:
    release_after_flags:
        spark_release_at_2();
        reg_a6 += 0x20;
        if ((s16)(--reg_d7.h[0]) >= 0) goto read_slot;
        sparks_sprite_count_store();
        return;
    case 0:
    tick_animation:
        ((SparkMotion *)reg_a6)->animation_timer.b.countdown -= 1;
        if (0 > (s8) ((SparkMotion *)reg_a6)->animation_timer.b.countdown) goto reload_animation;
        goto move_spark;
    reload_animation:
        ((SparkMotion *)reg_a6)->animation_timer.b.countdown = ((SparkMotion *)reg_a6)->animation_timer.b.interval;
        goto tick_animationnim;
    tick_double_delay:
        ((SparkMotion *)reg_a6)->delay.b.countdown -= 1;
        if (0 > (s8) ((SparkMotion *)reg_a6)->delay.b.countdown) goto reload_double_delay;
        goto tick_animation;
    reload_double_delay:
        ((SparkMotion *)reg_a6)->delay.b.countdown = ((SparkMotion *)reg_a6)->delay.b.interval;
    case 4:
        ((SparkMotion *)reg_a6)->delay.b.countdown -= 1;
        if (0 > (s8) ((SparkMotion *)reg_a6)->delay.b.countdown) goto reload_delay;
        goto tick_animation;
    reload_delay:
        ((SparkMotion *)reg_a6)->delay.b.countdown = ((SparkMotion *)reg_a6)->delay.b.interval;
    case 8:
    tick_animationnim:
        reg_d0.h[0] = ((SparkMotion *)reg_a6)->frame_offset;
        reg_tmp.h[0] = ((SparkMotion *)reg_a6)->frame_offset;
        ((SparkMotion *)reg_a6)->frame_offset -= 4;
        if (reg_tmp.h[0] < 4) goto release_after_mode;
        reg_tmp.h[1] = ((SparkMotion *)reg_a6)->frames[0];
        reg_tmp.h[0] = ((SparkMotion *)reg_a6)->frames[1];
        reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
        ((SparkMotion *)reg_a6)->draw = LOOKUP(reg_d0.h[0]);
        ((SparkMotion *)reg_a6)->sprite = LOOKUP(reg_d0.h[0] + 2);
    move_spark:
        reg_d0.h[1] = ((SparkMotion *)reg_a6)->velocity_y;
        reg_d0.h[0] = ((SparkMotion *)reg_a6)->velocity_x;
        reg_tmp.h[1] = ((SparkMotion *)reg_a6)->y;
        reg_tmp.h[0] = ((SparkMotion *)reg_a6)->x;
        reg_d0.w += reg_tmp.w;
        ((SparkMotion *)reg_a6)->y = reg_d0.h[1];
        reg_a6 += 2;
        W(0) = reg_d0.h[0];
        reg_a6 += 2;
        if (0 > reg_d6.sh[0]) goto emit_sprite;
        if (!(reg_d5.w > reg_d0.w)) goto release_after_position;
    emit_sprite:
        reg_d0.w = reg_d0.sw >> reg_d4.w;
        reg_d0.w &= reg_d3.w;
        reg_d0.w |= reg_d2.w;
        *(u16 *)reg_a4 = reg_d0.h[1];
        reg_a4 += 2;
        *(u16 *)reg_a4 = reg_d0.h[0];
        reg_a4 += 2;
        *(u16 *)reg_a4 = W(0);
        reg_a6 += 2;
        reg_a4 += 2;
        *(u16 *)reg_a4 = W(0);
        reg_a6 += 2;
        reg_a4 += 2;
        *(u16 *)reg_a4 = W(0);
        reg_a6 += 2;
        reg_a4 += 2;
        *(u16 *)reg_a4 = W(0);
        reg_a4 += 2;
        reg_a6 += 0x14;
        if ((s16)(--reg_d7.h[0]) >= 0) goto read_slot;
        sparks_sprite_count_store();
        return;
    case 12:
        goto tick_double_delay;
    }
release_after_mode:
    spark_release_at_4();
    reg_a6 += 0x1E;
    if ((s16)(--reg_d7.h[0]) >= 0) goto read_slot;
    sparks_sprite_count_store();
    return;
release_after_position:
    spark_release_at_8();
    reg_a6 += 0x1A;
    if ((s16)(--reg_d7.h[0]) >= 0) goto read_slot;
    sparks_sprite_count_store();
}

s32 rng_next_bit_d5();
extern u8 *spark_setup_start;

void spark_init(void) {
    u16 *temp_a2;
    u16 *temp_a3;
    u32 temp_a0;
    u32 temp_a0_2;
    u32 temp_a1;

    spark_setup_start = reg_a2;
    reg_d3.h[0] = reg_d0.h[0];
    reg_d3.h[0] |= 0x8000;
    *(u16 *)reg_a0 = reg_d3.h[0];
    reg_a0 += 2;
    *(u16 *)reg_a0 = *(u16 *)reg_a2;
    reg_a2 += 2;
    reg_a0 += 2;
    reg_d3.h[0] = ENTITY(reg_a6)->y.h;
    temp_a0 = reg_d3.h[0] + *(u16 *)reg_a2;
    reg_a2 += 2;
    reg_d3.h[0] = temp_a0;
    *(u16 *)reg_a0 = reg_d3.h[0];
    reg_a0 += 2;
    reg_d3.h[0] = ENTITY(reg_a6)->x.h;
    temp_a0_2 = *(u16 *)reg_a2;
    temp_a1 = reg_d3.h[0];
    reg_d3.h[0] = temp_a1 + temp_a0_2;
    reg_a2 += 2;
    *(u16 *)reg_a0 = reg_d3.h[0];
    reg_a0 += 2;
    reg_a0 += 4;
    *(u16 *)reg_a0 = *(u16 *)reg_a2;
    reg_a2 += 2;
    reg_a0 += 2;
    reg_d3.h[0] = *(u16 *)reg_a2;
    reg_a2 += 2;
    if (0 > (s16) reg_d3.h[0]) {
        reg_d3.w = 0;
        reg_d3.b[0] = ENTITY(reg_a6)->attr.b.palette;
    }
    rng_next_bit_d5();
    if (reg_d5.h[0] == 0) {
        reg_d3.h[0] |= 0x2000;
    }
    *(u16 *)reg_a0 = reg_d3.h[0];
    reg_a0 += 2;
    reg_a2 += 2;
    reg_a0 += 2;
    *(u16 *)reg_a0 = *(u16 *)reg_a2;
    reg_a2 += 2;
    reg_a0 += 2;
    *(u16 *)reg_a0 = *(u16 *)reg_a2;
    reg_a2 += 2;
    reg_a0 += 2;
    *(u16 *)reg_a0 = *(u16 *)reg_a2;
    reg_a2 += 2;
    reg_a0 += 2;
    *(u16 *)reg_a0 = *(u16 *)reg_a2;
    reg_a2 += 2;
    reg_a0 += 2;
    *(u16 *)reg_a0 = *(u16 *)reg_a2;
    temp_a3 = (u16 *)(reg_a2 + 2);
    temp_a2 = (u16 *)(reg_a0 + 2);
    reg_a2 = (u8 *)(temp_a3);
    reg_a0 = (u8 *)(temp_a2);
    g_sparks.active_count += 1;
    /* The selector is a byte offset in a table of four-byte PS2 addresses. */
    (*(SparkVelocityRoutine *)((u8 *)spark_velocity_routines +
        (reg_d0.h[0] & ~3) * (sizeof(spark_velocity_routines[0]) / 4)))();
}

s32 rng_next_masked();
s32 rng_next_unsigned();
s32 velocity_from_direction();
extern u16 spark_spans_by_laser_power[];

void spark_velocity_spread(void) {
    u32 temp_a0;
    u32 temp_s0;
    u32 temp_s1;
    u32 temp_s2;
    u32 temp_s3;

    temp_s1 = reg_d0.w;
    temp_s2 = reg_d1.w;
    temp_s3 = reg_d2.w;
    reg_d3.w = 0x18;
    rng_next_unsigned();
    if (0 > reg_d0.sb[0]) {
        reg_d3.w = 0x28;
    }
    spark_random_dir64();
    reg_d1.b[0] += reg_d3.b[0];
    reg_d1.b[0] &= 0x3F;
    rng_next_masked();
    temp_s0 = reg_d1.w;
    reg_d0.b[0] += 4;
    velocity_from_direction();
    *(u16 *)reg_a0 = (u16) reg_d2.h[0];
    reg_a0 += 2;
    *(u16 *)reg_a0 = (u16) reg_d3.h[0];
    reg_a0 += 2;
    temp_a0 = (*(u16 *)((u8 *)(reg_a0) + (-0x1C)));
    (*(u16 *)((u8 *)(reg_a0) + (-0x1C))) = (u16) (temp_a0 + reg_d2.h[0]);
    reg_d0.h[0] = 0xC0;
    if (0 <= (s16)(reg_d7.h[0])) {
        if (reg_d7.h[0] & 0xFFFF) {
            reg_d1.h[0] = g_player2.record.ship.laser_power.h;
        } else {
            reg_d1.h[0] = g_player1.record.ship.laser_power.h;
        }
        reg_a2 = (u8 *)(spark_spans_by_laser_power);
        reg_a2 += reg_d1.h[0];
        reg_d0.h[0] = *(u16 *)reg_a2;
    } else {
        reg_d3.h[0] = 2;
        if (g_bomb_entities.slots[0].entity.flags.b[0] & 0x80) {
            reg_d3.h[0] = 3;
        }
        (*(u8 *)((u8 *)(reg_a0) + (-0x12))) = (u8) reg_d3.b[0];
    }
    reg_d1.w = temp_s0;
    velocity_from_direction();
    (*(u16 *)((u8 *)(reg_a0) + (-0x1A))) += reg_d3.h[0];
    reg_d0.w = temp_s1;
    reg_d1.w = temp_s2;
    reg_d2.w = temp_s3;
    reg_a0 += 2;
    reg_a2 = spark_setup_start;
}


void spark_velocity_none(void) {
    reg_a0 += 6;
}


void spark_velocity_random64(void) {
    u32 save_d0;
    u32 save_d1;
    u32 save_d2;

    save_d0 = reg_d0.w;
    save_d1 = reg_d1.w;
    save_d2 = reg_d2.w;
    rng_next_masked();
    reg_d0.h[0] += 8;
    if ((s32) reg_d0.h[0] >= 0x24) {
        reg_d0.w = 0x24;
    }
    spark_random_dir64();
    reg_d1.h[0] &= 0x3F;
    velocity_from_direction();
    *(u16 *)reg_a0 = (u16) reg_d2.h[0];
    reg_a0 += 2;
    *(u16 *)reg_a0 = (u16) reg_d3.h[0];
    reg_a0 += 2;
    reg_d2.h[0] = (s16) reg_d2.h[0] * 4;
    reg_d3.h[0] += reg_d3.h[0];
    reg_d3.h[0] += reg_d3.h[0];
    reg_a0 += 2;
    (*(u16 *)((u8 *)(reg_a0) + (-0x1E))) += reg_d2.h[0];
    (*(u16 *)((u8 *)(reg_a0) + (-0x1C))) += reg_d3.h[0];
    reg_d0.w = save_d0;
    reg_d1.w = save_d1;
    reg_d2.w = save_d2;
    reg_a2 = spark_setup_start;
}

s32 velocity_from_dir256();

void spark_velocity_random256(void) {
    u32 save_d0;
    u32 save_d1;
    u32 save_d2;

    save_d0 = reg_d0.w;
    save_d1 = reg_d1.w;
    save_d2 = reg_d2.w;
    rng_next_masked();
    reg_d0.h[0] += 8;
    if ((s32) reg_d0.h[0] >= 0x24) {
        reg_d0.w = 0x24;
    }
    spark_random_dir256();
    velocity_from_dir256();
    *(u16 *)reg_a0 = (u16) reg_d2.h[0];
    reg_a0 += 2;
    *(u16 *)reg_a0 = (u16) reg_d3.h[0];
    reg_a0 += 2;
    reg_d2.h[0] = (s16) reg_d2.h[0] * 4;
    reg_d3.h[0] += reg_d3.h[0];
    reg_d3.h[0] += reg_d3.h[0];
    reg_a0 += 2;
    (*(u16 *)((u8 *)(reg_a0) + (-0x1E))) += reg_d2.h[0];
    (*(u16 *)((u8 *)(reg_a0) + (-0x1C))) += reg_d3.h[0];
    reg_d0.w = save_d0;
    reg_d1.w = save_d1;
    reg_d2.w = save_d2;
    reg_a2 = spark_setup_start;
}

void spark_velocity_forward64(void) {
    u32 save_d0;
    u32 save_d1;
    u32 save_d2;

    save_d0 = reg_d0.w;
    save_d1 = reg_d1.w;
    save_d2 = reg_d2.w;
    rng_next_masked();
    reg_d0.h[0] += 8;
    if ((s32) reg_d0.h[0] >= 0x24) {
        reg_d0.w = 0x24;
    }
    spark_random_dir64();
    reg_d1.b[0] += ENTITY(reg_a6)->move.b.dir;
    reg_d1.h[0] &= 0x3F;
    velocity_from_direction();
    *(u16 *)reg_a0 = (u16) reg_d2.h[0];
    reg_a0 += 2;
    *(u16 *)reg_a0 = (u16) reg_d3.h[0];
    reg_a0 += 2;
    reg_d2.h[0] = (s16) reg_d2.h[0] * 4;
    reg_d3.h[0] += reg_d3.h[0];
    reg_d3.h[0] += reg_d3.h[0];
    reg_a0 += 2;
    (*(u16 *)((u8 *)(reg_a0) + (-0x1E))) += reg_d2.h[0];
    (*(u16 *)((u8 *)(reg_a0) + (-0x1C))) += reg_d3.h[0];
    reg_d0.w = save_d0;
    reg_d1.w = save_d1;
    reg_d2.w = save_d2;
    reg_a2 = spark_setup_start;
}

void spark_velocity_forward256(void) {
    u32 save_d0;
    u32 save_d1;
    u32 save_d2;

    save_d0 = reg_d0.w;
    save_d1 = reg_d1.w;
    save_d2 = reg_d2.w;
    rng_next_masked();
    reg_d0.b[0] += 8;
    if ((s32) reg_d0.b[0] >= 0x24) {
        reg_d0.w = 0x24;
    }
    spark_random_dir256();
    reg_d1.b[0] += ENTITY(reg_a6)->move.b.dir;
    velocity_from_dir256();
    *(u16 *)reg_a0 = (u16) reg_d2.h[0];
    reg_a0 += 2;
    *(u16 *)reg_a0 = (u16) reg_d3.h[0];
    reg_a0 += 2;
    reg_d2.h[0] = (s16) reg_d2.h[0] * 4;
    reg_d3.h[0] += reg_d3.h[0];
    reg_d3.h[0] += reg_d3.h[0];
    reg_a0 += 2;
    (*(u16 *)((u8 *)(reg_a0) + (-0x1E))) += reg_d2.h[0];
    (*(u16 *)((u8 *)(reg_a0) + (-0x1C))) += reg_d3.h[0];
    reg_d0.w = save_d0;
    reg_d1.w = save_d1;
    reg_d2.w = save_d2;
    reg_a2 = spark_setup_start;
}

void spark_velocity_sideways64(void) {
    u32 save_d0;
    u32 save_d1;
    u32 save_d2;

    save_d0 = reg_d0.w;
    save_d1 = reg_d1.w;
    save_d2 = reg_d2.w;
    rng_next_masked();
    reg_d0.h[0] += 8;
    if ((s32) reg_d0.h[0] >= 0x24) {
        reg_d0.w = 0x24;
    }
    spark_random_dir64();
    reg_d1.b[0] = ENTITY(reg_a6)->move.b.dir;
    reg_d1.b[0] += 0x20;
    reg_d1.h[0] &= 0x3F;
    velocity_from_direction();
    *(u16 *)reg_a0 = (u16) reg_d2.h[0];
    reg_a0 += 2;
    *(u16 *)reg_a0 = (u16) reg_d3.h[0];
    reg_a0 += 2;
    reg_d2.h[0] = (s16) reg_d2.h[0] * 4;
    reg_d3.h[0] += reg_d3.h[0];
    reg_d3.h[0] += reg_d3.h[0];
    reg_a0 += 2;
    (*(u16 *)((u8 *)(reg_a0) + (-0x1E))) += reg_d2.h[0];
    (*(u16 *)((u8 *)(reg_a0) + (-0x1C))) += reg_d3.h[0];
    reg_d0.w = save_d0;
    reg_d1.w = save_d1;
    reg_d2.w = save_d2;
    reg_a2 = spark_setup_start;
}

void spark_velocity_backward256(void) {
    u32 save_d0;
    u32 save_d1;
    u32 save_d2;

    save_d0 = reg_d0.w;
    save_d1 = reg_d1.w;
    save_d2 = reg_d2.w;
    rng_next_masked();
    reg_d0.h[0] += 8;
    if ((s32) reg_d0.h[0] >= 0x24) {
        reg_d0.w = 0x24;
    }
    spark_random_dir256();
    reg_d1.b[0] += ENTITY(reg_a6)->move.b.dir;
    reg_d1.b[0] += 0x80;
    velocity_from_dir256();
    *(u16 *)reg_a0 = (u16) reg_d2.h[0];
    reg_a0 += 2;
    *(u16 *)reg_a0 = (u16) reg_d3.h[0];
    reg_a0 += 2;
    reg_d2.h[0] = (s16) reg_d2.h[0] * 4;
    reg_d3.h[0] += reg_d3.h[0];
    reg_d3.h[0] += reg_d3.h[0];
    reg_a0 += 2;
    (*(u16 *)((u8 *)(reg_a0) + (-0x1E))) += reg_d2.h[0];
    (*(u16 *)((u8 *)(reg_a0) + (-0x1C))) += reg_d3.h[0];
    reg_d0.w = save_d0;
    reg_d1.w = save_d1;
    reg_d2.w = save_d2;
    reg_a2 = spark_setup_start;
}

extern s8 spark_random_dirs64[];

void spark_random_dir64(void)
{
    u32 cursor = *(u8 *)&rng_cursor;

    reg_d1.w = 0x3F;
    reg_a2 = (u8 *)spark_random_dirs64;
    *(u8 *)&rng_cursor = cursor + 1U;
    reg_d1.h[0] &= rng_cursor;
    reg_a2 += reg_d1.h[0];
    reg_d1.b[0] = (u8)*(s8 *)reg_a2;
}

extern s8 spark_random_dirs256[];

void spark_random_dir256(void)
{
    u32 cursor = *(u8 *)&rng_cursor;
    s8 *table;
    u32 mask;

    reg_d1.w = 0x3F;
    table = spark_random_dirs256;
    mask = reg_d1.h[0];
    reg_a2 = (u8 *)table;
    *(u8 *)&rng_cursor = (u8)(cursor + 1U);
    reg_d1.h[0] = (u16)(mask & (u32)rng_cursor);
    reg_a2 += reg_d1.h[0];
    reg_d1.b[0] = (u8)*(s8 *)reg_a2;
}

extern u16 spark_setup_bomb_0[16];
extern u16 spark_setup_bomb_1[16];
extern u16 spark_setup_shot_14[16];
extern u16 spark_setup_shot_11[16];
extern u16 spark_setup_shot_07[16];
extern u16 spark_setup_shot_10[16];
extern u16 spark_setup_shot_12[16];
extern u16 spark_setup_shot_04[16];
extern u16 spark_setup_shot_00[16];
extern u16 spark_setup_shot_13[16];
extern u16 spark_setup_shot_06[16];
extern u16 spark_setup_shot_03[16];
extern u16 spark_setup_shot_08[16];
extern u16 spark_setup_shot_01[16];
extern u16 spark_setup_shot_05[16];
extern u16 spark_setup_shot_09[16];
extern u16 spark_setup_shot_02[16];
void entity_draw_layer1();
void entity_draw_layer2();
void entity_draw_layer3();
void entity_draw_layer4();
void entity_draw_layer5();
extern u16 wreck_setup_0[16];
extern u16 wreck_setup_1[16];
extern u16 wreck_setup_2[16];
extern u16 wreck_setup_3[16];
extern u8 wreck_setups_4[];
extern u8 wreck_setups_5[];
extern u8 wreck_setups_6[];
extern u8 wreck_setups_7[];

SparkVelocityRoutine spark_velocity_routines[8] = {
    spark_velocity_spread,
    spark_velocity_none,
    spark_velocity_random64,
    spark_velocity_random256,
    spark_velocity_forward64,
    spark_velocity_forward256,
    spark_velocity_sideways64,
    spark_velocity_backward256,
};

u16 spark_spans_by_laser_power[8] = {
    0x0020, 0x0040, 0x0060, 0x0080, 0x00B0, 0x0000, 0x0000, 0x0000,
};

u16 spark_setup_bomb_0[16] = {
    0x0000, 0xFC00, 0xFD00, 0x0418, 0x0006, 0x0606, 0x0002, 0x001C,
    0x0008, 0x0009, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};

u16 spark_setup_bomb_1[16] = {
    0x0000, 0xFC00, 0xFD00, 0x0418, 0x0006, 0x0606, 0x0002, 0x001C,
    0x0008, 0x0009, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};

struct SparkBombSetup spark_setup_bomb_2 = {
    { 0x0000, 0xFC00, 0xFD00, 0x0418, 0x0006, 0x0606, 0x0002, 0x001C, 0x0008, 0x0009, 0x0000, 0x0000 },
    { spark_setup_bomb_0, spark_setup_bomb_1, &spark_setup_bomb_2 },
    { 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000 },
};

u16 spark_frames_small_0[16] = {
    0x0000, 0x09D7, 0x0000, 0x09D6, 0x0000, 0x09D5, 0x0000, 0x09D4,
    0x0000, 0x09D3, 0x0000, 0x09D2, 0x0000, 0x09D1, 0x0000, 0x09D0,
};

u16 spark_frames_small_1[16] = {
    0x0000, 0x09DF, 0x0000, 0x09DE, 0x0000, 0x09DD, 0x0000, 0x09DC,
    0x0000, 0x09DB, 0x0000, 0x09DA, 0x0000, 0x09D9, 0x0000, 0x09D8,
};

u16 spark_frames_small_2[16] = {
    0x0000, 0x09E7, 0x0000, 0x09E6, 0x0000, 0x09E5, 0x0000, 0x09E4,
    0x0000, 0x09E3, 0x0000, 0x09E2, 0x0000, 0x09E1, 0x0000, 0x09E0,
};

u8 spark_setup_laser[32] = {
    0x04, 0x00, 0x00, 0xFE, 0x00, 0xFF, 0x08, 0x02, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x8C, 0x00,
    0x08, 0x00, 0x09, 0x00, 0x06, 0x0E, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

u16 spark_frames_long_0[72] = {
    0x0000, 0x1403, 0x0000, 0x1402, 0x0000, 0x1401, 0x0000, 0x1400,
    0x0000, 0x13FF, 0x0000, 0x13FE, 0x0000, 0x13FD, 0x0000, 0x13FC,
    0x0000, 0x13FB, 0x0000, 0x13FA, 0x0000, 0x13F9, 0x0000, 0x13F8,
    0x0000, 0x13F7, 0x0000, 0x13F6, 0x0000, 0x13F5, 0x0000, 0x13F4,
    0x0000, 0x13F3, 0x0000, 0x13F2, 0x0000, 0x13F1, 0x0000, 0x13F0,
    0x0000, 0x13EF, 0x0000, 0x13EE, 0x0000, 0x13ED, 0x0000, 0x13EC,
    0x0000, 0x13EB, 0x0000, 0x13EA, 0x0000, 0x13E9, 0x0000, 0x13E8,
    0x0000, 0x13E7, 0x0000, 0x13E6, 0x0000, 0x13E5, 0x0000, 0x13E4,
    0x0000, 0x13E3, 0x0000, 0x13E2, 0x0000, 0x13E1, 0x0000, 0x13E0,
};

u16 spark_frames_long_1[72] = {
    0x0000, 0x144B, 0x0000, 0x144A, 0x0000, 0x1449, 0x0000, 0x1448,
    0x0000, 0x1447, 0x0000, 0x1446, 0x0000, 0x1445, 0x0000, 0x1444,
    0x0000, 0x1443, 0x0000, 0x1442, 0x0000, 0x1441, 0x0000, 0x1440,
    0x0000, 0x143F, 0x0000, 0x143E, 0x0000, 0x143D, 0x0000, 0x143C,
    0x0000, 0x143B, 0x0000, 0x143A, 0x0000, 0x1439, 0x0000, 0x1438,
    0x0000, 0x1437, 0x0000, 0x1436, 0x0000, 0x1435, 0x0000, 0x1434,
    0x0000, 0x1433, 0x0000, 0x1432, 0x0000, 0x1431, 0x0000, 0x1430,
    0x0000, 0x142F, 0x0000, 0x142E, 0x0000, 0x142D, 0x0000, 0x142C,
    0x0000, 0x142B, 0x0000, 0x142A, 0x0000, 0x1429, 0x0000, 0x1428,
};

u16 spark_setup_shot_00[16] = {
    0x000C, 0xFE00, 0xFF00, 0x0208, 0x001E, 0x1E1D, 0x0000, 0x008C,
    0x0008, 0x0009, 0x0E06, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};

u16 spark_setup_shot_01[16] = {
    0x000C, 0xFE00, 0xFF00, 0x0208, 0x001E, 0x1E1D, 0x0000, 0x0080,
    0x0008, 0x0009, 0x0E06, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};

u16 spark_setup_shot_02[16] = {
    0x000C, 0xFE00, 0xFF00, 0x0208, 0x001E, 0x1E1D, 0x0000, 0x0074,
    0x0008, 0x0009, 0x0E06, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};

u16 spark_setup_shot_03[16] = {
    0x000C, 0xFE00, 0xFF00, 0x0208, 0x001E, 0x1E1D, 0x0000, 0x0068,
    0x0008, 0x0009, 0x0E06, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};

u16 spark_setup_shot_04[16] = {
    0x000C, 0xFE00, 0xFF00, 0x0208, 0x001E, 0x1E1D, 0x0000, 0x005C,
    0x0008, 0x0009, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};

u16 spark_setup_shot_05[16] = {
    0x000C, 0xFE00, 0xFF00, 0x0208, 0x001E, 0x1E1D, 0x0000, 0x0050,
    0x0008, 0x0009, 0x0E06, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};

u16 spark_setup_shot_06[16] = {
    0x000C, 0xFE00, 0xFF00, 0x0208, 0x001E, 0x1E1D, 0x0000, 0x0044,
    0x0008, 0x0009, 0x0E06, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};

u16 spark_setup_shot_07[16] = {
    0x000C, 0xFE00, 0xFF00, 0x0208, 0x001E, 0x1E1D, 0x0000, 0x0038,
    0x0008, 0x0009, 0x0E06, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};

u16 spark_setup_shot_08[16] = {
    0x000C, 0xFE00, 0xFF00, 0x0208, 0x001E, 0x1E1D, 0x0000, 0x002C,
    0x0008, 0x0009, 0x0E06, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};

u16 spark_setup_shot_09[16] = {
    0x000C, 0xFE00, 0xFF00, 0x0208, 0x001E, 0x1E1D, 0x0000, 0x0020,
    0x0008, 0x0009, 0x0E06, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};

u16 spark_setup_shot_10[16] = {
    0x000C, 0xFE00, 0xFF00, 0x0208, 0x001E, 0x1E1D, 0x0000, 0x008C,
    0x0008, 0x0009, 0x0E06, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};

u16 spark_setup_shot_11[16] = {
    0x000C, 0xFE00, 0xFF00, 0x0208, 0x001E, 0x1E1D, 0x0000, 0x0074,
    0x0008, 0x0009, 0x0E06, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};

u16 spark_setup_shot_12[16] = {
    0x000C, 0xFE00, 0xFF00, 0x0208, 0x001E, 0x1E1D, 0x0000, 0x0050,
    0x0008, 0x0009, 0x0E06, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};

u16 spark_setup_shot_13[16] = {
    0x000C, 0xFE00, 0xFF00, 0x0208, 0x001E, 0x1E1D, 0x0000, 0x002C,
    0x0008, 0x0009, 0x0E06, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};

u16 spark_setup_shot_14[16] = {
    0x000C, 0xFE00, 0xFF00, 0x0208, 0x001E, 0x1E1D, 0x0000, 0x0020,
    0x0008, 0x0009, 0x0E06, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};

void *spark_setups_shot[256] = {
    spark_setup_shot_14,
    spark_setup_shot_11,
    spark_setup_shot_07,
    spark_setup_shot_10,
    spark_setup_shot_12,
    spark_setup_shot_04,
    spark_setup_shot_07,
    spark_setup_shot_00,
    spark_setup_shot_13,
    spark_setup_shot_06,
    spark_setup_shot_03,
    spark_setup_shot_08,
    spark_setup_shot_10,
    spark_setup_shot_01,
    spark_setup_shot_11,
    spark_setup_shot_05,
    spark_setup_shot_01,
    spark_setup_shot_09,
    spark_setup_shot_03,
    spark_setup_shot_11,
    spark_setup_shot_05,
    spark_setup_shot_11,
    spark_setup_shot_14,
    spark_setup_shot_07,
    spark_setup_shot_07,
    spark_setup_shot_00,
    spark_setup_shot_06,
    spark_setup_shot_02,
    spark_setup_shot_05,
    spark_setup_shot_10,
    spark_setup_shot_13,
    spark_setup_shot_13,
    spark_setup_shot_07,
    spark_setup_shot_06,
    spark_setup_shot_00,
    spark_setup_shot_12,
    spark_setup_shot_07,
    spark_setup_shot_01,
    spark_setup_shot_11,
    spark_setup_shot_03,
    spark_setup_shot_08,
    spark_setup_shot_11,
    spark_setup_shot_07,
    spark_setup_shot_10,
    spark_setup_shot_02,
    spark_setup_shot_05,
    spark_setup_shot_07,
    spark_setup_shot_10,
    spark_setup_shot_11,
    spark_setup_shot_01,
    spark_setup_shot_11,
    spark_setup_shot_00,
    spark_setup_shot_03,
    spark_setup_shot_10,
    spark_setup_shot_01,
    spark_setup_shot_09,
    spark_setup_shot_13,
    spark_setup_shot_02,
    spark_setup_shot_10,
    spark_setup_shot_07,
    spark_setup_shot_03,
    spark_setup_shot_02,
    spark_setup_shot_09,
    spark_setup_shot_14,
    spark_setup_shot_12,
    spark_setup_shot_04,
    spark_setup_shot_00,
    spark_setup_shot_09,
    spark_setup_shot_08,
    spark_setup_shot_05,
    spark_setup_shot_03,
    spark_setup_shot_08,
    spark_setup_shot_04,
    spark_setup_shot_01,
    spark_setup_shot_13,
    spark_setup_shot_12,
    spark_setup_shot_05,
    spark_setup_shot_08,
    spark_setup_shot_06,
    spark_setup_shot_11,
    spark_setup_shot_10,
    spark_setup_shot_06,
    spark_setup_shot_04,
    spark_setup_shot_02,
    spark_setup_shot_05,
    spark_setup_shot_02,
    spark_setup_shot_10,
    spark_setup_shot_07,
    spark_setup_shot_04,
    spark_setup_shot_04,
    spark_setup_shot_03,
    spark_setup_shot_10,
    spark_setup_shot_05,
    spark_setup_shot_13,
    spark_setup_shot_07,
    spark_setup_shot_12,
    spark_setup_shot_09,
    spark_setup_shot_04,
    spark_setup_shot_07,
    spark_setup_shot_13,
    spark_setup_shot_13,
    spark_setup_shot_02,
    spark_setup_shot_00,
    spark_setup_shot_08,
    spark_setup_shot_09,
    spark_setup_shot_04,
    spark_setup_shot_06,
    spark_setup_shot_04,
    spark_setup_shot_07,
    spark_setup_shot_13,
    spark_setup_shot_00,
    spark_setup_shot_00,
    spark_setup_shot_13,
    spark_setup_shot_12,
    spark_setup_shot_14,
    spark_setup_shot_06,
    spark_setup_shot_06,
    spark_setup_shot_08,
    spark_setup_shot_06,
    spark_setup_shot_13,
    spark_setup_shot_06,
    spark_setup_shot_01,
    spark_setup_shot_12,
    spark_setup_shot_09,
    spark_setup_shot_08,
    spark_setup_shot_00,
    spark_setup_shot_11,
    spark_setup_shot_02,
    spark_setup_shot_09,
    spark_setup_shot_10,
    spark_setup_shot_02,
    spark_setup_shot_04,
    spark_setup_shot_11,
    spark_setup_shot_09,
    spark_setup_shot_14,
    spark_setup_shot_12,
    spark_setup_shot_14,
    spark_setup_shot_05,
    spark_setup_shot_10,
    spark_setup_shot_07,
    spark_setup_shot_01,
    spark_setup_shot_05,
    spark_setup_shot_07,
    spark_setup_shot_07,
    spark_setup_shot_07,
    spark_setup_shot_07,
    spark_setup_shot_03,
    spark_setup_shot_14,
    spark_setup_shot_08,
    spark_setup_shot_12,
    spark_setup_shot_11,
    spark_setup_shot_07,
    spark_setup_shot_10,
    spark_setup_shot_09,
    spark_setup_shot_04,
    spark_setup_shot_07,
    spark_setup_shot_01,
    spark_setup_shot_07,
    spark_setup_shot_08,
    spark_setup_shot_13,
    spark_setup_shot_03,
    spark_setup_shot_14,
    spark_setup_shot_01,
    spark_setup_shot_08,
    spark_setup_shot_12,
    spark_setup_shot_11,
    spark_setup_shot_06,
    spark_setup_shot_03,
    spark_setup_shot_09,
    spark_setup_shot_14,
    spark_setup_shot_14,
    spark_setup_shot_07,
    spark_setup_shot_06,
    spark_setup_shot_12,
    spark_setup_shot_07,
    spark_setup_shot_07,
    spark_setup_shot_14,
    spark_setup_shot_11,
    spark_setup_shot_05,
    spark_setup_shot_04,
    spark_setup_shot_04,
    spark_setup_shot_14,
    spark_setup_shot_09,
    spark_setup_shot_05,
    spark_setup_shot_08,
    spark_setup_shot_14,
    spark_setup_shot_00,
    spark_setup_shot_07,
    spark_setup_shot_08,
    spark_setup_shot_08,
    spark_setup_shot_06,
    spark_setup_shot_10,
    spark_setup_shot_07,
    spark_setup_shot_02,
    spark_setup_shot_07,
    spark_setup_shot_07,
    spark_setup_shot_09,
    spark_setup_shot_03,
    spark_setup_shot_13,
    spark_setup_shot_03,
    spark_setup_shot_02,
    spark_setup_shot_06,
    spark_setup_shot_13,
    spark_setup_shot_05,
    spark_setup_shot_07,
    spark_setup_shot_06,
    spark_setup_shot_07,
    spark_setup_shot_00,
    spark_setup_shot_07,
    spark_setup_shot_09,
    spark_setup_shot_12,
    spark_setup_shot_05,
    spark_setup_shot_13,
    spark_setup_shot_12,
    spark_setup_shot_00,
    spark_setup_shot_08,
    spark_setup_shot_00,
    spark_setup_shot_12,
    spark_setup_shot_03,
    spark_setup_shot_03,
    spark_setup_shot_03,
    spark_setup_shot_01,
    spark_setup_shot_10,
    spark_setup_shot_12,
    spark_setup_shot_00,
    spark_setup_shot_11,
    spark_setup_shot_00,
    spark_setup_shot_04,
    spark_setup_shot_01,
    spark_setup_shot_01,
    spark_setup_shot_08,
    spark_setup_shot_02,
    spark_setup_shot_05,
    spark_setup_shot_01,
    spark_setup_shot_02,
    spark_setup_shot_04,
    spark_setup_shot_14,
    spark_setup_shot_01,
    spark_setup_shot_02,
    spark_setup_shot_03,
    spark_setup_shot_13,
    spark_setup_shot_12,
    spark_setup_shot_02,
    spark_setup_shot_09,
    spark_setup_shot_10,
    spark_setup_shot_14,
    spark_setup_shot_11,
    spark_setup_shot_05,
    spark_setup_shot_00,
    spark_setup_shot_07,
    spark_setup_shot_06,
    spark_setup_shot_09,
    spark_setup_shot_14,
    spark_setup_shot_01,
    spark_setup_shot_04,
    spark_setup_shot_02,
};

s8 spark_random_dirs64[64] = {
    0xFE, 0x01, 0xFB, 0xFD, 0x03, 0xFC, 0x02, 0xFD, 0x02, 0xFA, 0x05, 0x03, 0xFF, 0x04, 0xFB, 0xFF,
    0x05, 0x02, 0xFD, 0xFF, 0x04, 0xFE, 0x00, 0xFE, 0x03, 0xFE, 0x04, 0xFB, 0x00, 0x01, 0xFF, 0x06,
    0xFD, 0x01, 0xFE, 0xFA, 0x04, 0xFE, 0x00, 0xFB, 0xFD, 0x04, 0x05, 0xFC, 0x00, 0xFF, 0x02, 0x06,
    0xFE, 0x01, 0x04, 0x05, 0x03, 0xFC, 0xFF, 0xFE, 0x02, 0xFF, 0x02, 0xFD, 0x02, 0x04, 0xFB, 0xFF,
};

s8 spark_random_dirs256[64] = {
    0xF8, 0x04, 0xEC, 0xF4, 0x0C, 0xF0, 0x08, 0xF4, 0x08, 0xE8, 0x14, 0x0C, 0xFC, 0x10, 0xEC, 0xFC,
    0x14, 0x08, 0xF4, 0xFC, 0x10, 0xF8, 0x00, 0xF8, 0x0C, 0xF8, 0x10, 0xEC, 0x00, 0x04, 0xFC, 0x18,
    0xF4, 0x04, 0xF8, 0xE8, 0x10, 0xF8, 0x00, 0xEC, 0xF4, 0x10, 0x14, 0xF0, 0x00, 0xFC, 0x08, 0x18,
    0xF8, 0x04, 0x10, 0x14, 0x0C, 0xF0, 0xFC, 0xF8, 0x08, 0xFC, 0x08, 0xF4, 0x08, 0x10, 0xEC, 0xFC,
};

void (*wreck_draw_routines[8])() = {
    entity_draw_layer1,
    entity_draw_layer2,
    entity_draw_layer3,
    entity_draw_layer4,
    entity_draw_layer5,
    0,
    0,
    0,
};

u16 wreck_frames_00[8] = {
    0x0000, 0x1317, 0x0000, 0x1316, 0x0000, 0x1315, 0x0000, 0x1314,
};

u16 wreck_frames_01[8] = {
    0x0000, 0x131B, 0x0000, 0x131A, 0x0000, 0x1319, 0x0000, 0x1318,
};

u16 wreck_frames_02[8] = {
    0x0000, 0x131F, 0x0000, 0x131E, 0x0000, 0x131D, 0x0000, 0x131C,
};

u16 wreck_frames_03[8] = {
    0x0000, 0x130B, 0x0000, 0x130A, 0x0000, 0x1309, 0x0000, 0x1308,
};

u16 wreck_frames_04[8] = {
    0x0000, 0x130F, 0x0000, 0x130E, 0x0000, 0x130D, 0x0000, 0x130C,
};

u16 wreck_frames_05[8] = {
    0x0000, 0x130F, 0x0000, 0x130E, 0x0000, 0x130D, 0x0000, 0x130C,
};

u16 wreck_frames_06[8] = {
    0x0000, 0x12FF, 0x0000, 0x12FE, 0x0000, 0x12FD, 0x0000, 0x12FC,
};

u16 wreck_frames_07[8] = {
    0x0000, 0x1303, 0x0000, 0x1302, 0x0000, 0x1301, 0x0000, 0x1300,
};

u16 wreck_frames_08[8] = {
    0x0000, 0x1307, 0x0000, 0x1306, 0x0000, 0x1305, 0x0000, 0x1304,
};

u16 wreck_frames_09[8] = {
    0x0000, 0x12F3, 0x0000, 0x12F2, 0x0000, 0x12F1, 0x0000, 0x12F0,
};

u16 wreck_frames_10[8] = {
    0x0000, 0x12F7, 0x0000, 0x12F6, 0x0000, 0x12F5, 0x0000, 0x12F4,
};

u16 wreck_frames_11[8] = {
    0x0000, 0x12FB, 0x0000, 0x12FA, 0x0000, 0x12F9, 0x0000, 0x12F8,
};

u16 wreck_setup_0[16] = {
    0x8000, 0xFE00, 0xFE00, 0x0210, 0x0001, 0x000C, 0xFC00, 0x0000,
    0x0008, 0x0009, 0x000A, 0x000B, 0x000C, 0x000D, 0x0000, 0x0000,
};

u16 wreck_setup_1[16] = {
    0x8004, 0xFA00, 0xFC00, 0x0620, 0x0001, 0x000C, 0xF400, 0x0000,
    0x0008, 0x0009, 0x000A, 0x000B, 0x000C, 0x000D, 0x0000, 0x0000,
};

u16 wreck_setup_2[16] = {
    0x8008, 0xF800, 0xFA00, 0x0830, 0x0002, 0x000C, 0xF000, 0x0000,
    0x0008, 0x0009, 0x000A, 0x000B, 0x000C, 0x000D, 0x0000, 0x0000,
};

u16 wreck_setup_3[16] = {
    0x800C, 0xF400, 0xF700, 0x0C48, 0x0002, 0x000C, 0xE800, 0x0000,
    0x0008, 0x0009, 0x000A, 0x000B, 0x000C, 0x000D, 0x0000, 0x0000,
};

void *wreck_setups[8] = {
    wreck_setup_0,
    wreck_setup_1,
    wreck_setup_2,
    wreck_setup_3,
    wreck_setups_4,
    wreck_setups_5,
    wreck_setups_6,
    wreck_setups_7,
};

/* .bss (the compiler lays these out in reverse) */
SparkPool g_sparks;

/* .sbss (the compiler lays these out in reverse) */
u8 *g_spark_sprite_queue_start;
u8 *reg_save4_a0;
u8 *reg_save4_a1;
u8 *reg_save4_a2;
u8 *reg_save4_a3;
u8 *reg_save4_a4;
u8 *reg_save4_a5;
u8 *reg_save4_a6;
u32 reg_save4_d0;
u32 reg_save4_d1;
u32 reg_save4_d2;
u32 reg_save4_d3;
u32 reg_save4_d4;
u32 reg_save4_d5;
u32 reg_save4_d6;
u32 reg_save4_d7;
u8 *spark_setup_start;


#ifdef DDPDOJ_PC
void spark_and_wreck_frame_addresses_init(void) {
    u16 *const shot_setups[] = {
        spark_setup_shot_00, spark_setup_shot_01, spark_setup_shot_02, spark_setup_shot_03, spark_setup_shot_04,
        spark_setup_shot_05, spark_setup_shot_06, spark_setup_shot_07, spark_setup_shot_08, spark_setup_shot_09,
        spark_setup_shot_10, spark_setup_shot_11, spark_setup_shot_12, spark_setup_shot_13, spark_setup_shot_14,
    };
    for (unsigned i = 0; i < sizeof(shot_setups) / sizeof(shot_setups[0]); ++i) {
        STORE_ARCADE_ADDRESS_DIRECT(shot_setups[i] + 8, spark_frames_long_1);
    }
    STORE_ARCADE_ADDRESS_DIRECT(spark_setup_bomb_0 + 8, spark_frames_small_0);
    STORE_ARCADE_ADDRESS_DIRECT(spark_setup_bomb_1 + 8, spark_frames_small_1);
    STORE_ARCADE_ADDRESS_DIRECT(spark_setup_bomb_2.parameters + 8, spark_frames_small_2);
    STORE_ARCADE_ADDRESS_DIRECT((u16 *)spark_setup_laser + 8, spark_frames_long_0);

    u16 *const frames[][3] = {
        { wreck_frames_00, wreck_frames_01, wreck_frames_02 },
        { wreck_frames_03, wreck_frames_04, wreck_frames_05 },
        { wreck_frames_06, wreck_frames_07, wreck_frames_08 },
        { wreck_frames_09, wreck_frames_10, wreck_frames_11 },
    };
    for (unsigned setup = 0; setup < sizeof(frames) / sizeof(frames[0]); ++setup) {
        u16 *parameters = wreck_setups[setup];
        for (unsigned variant = 0; variant < 3; ++variant) {
            STORE_ARCADE_ADDRESS_DIRECT(parameters + 8 + variant * 2, frames[setup][variant]);
        }
    }
}
#endif
