#include "ground_enemy_data.h"
#include "common.h"
#include "entity.h"
#include "pickup_effect.h"

extern void *pickup_spawn_sources[8];

void item_update_taken(void);

s32 item_release();
s32 sprite_draw_with_items();
s32 entity_velocity();

void item_update_one(void) {
    u16 temp_a0;
    u16 temp_a0_2;
    u32 temp_a1;

    if (COLLECTED_PICKUP(reg_a6)->flags.b[0] & 0x80) {
        item_update_taken();
        return;
    }
    reg_tmp.h[1] = COLLECTED_PICKUP(reg_a6)->animation[0];
    reg_tmp.h[0] = COLLECTED_PICKUP(reg_a6)->animation[1];
    reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    reg_d1.h[1] = COLLECTED_PICKUP(reg_a6)->y;
    reg_d1.h[0] = COLLECTED_PICKUP(reg_a6)->x;
    temp_a0 = *(u16 *)reg_a0;
    temp_a1 = reg_d1.w;
    reg_a0 += 2;
    reg_tmp1.h[1] = temp_a0;
    reg_tmp1.h[0] = *(u16 *)reg_a0;
    reg_d1.w = temp_a1 + (s32) reg_tmp1.w;
    reg_a0 += 2;
    temp_a0_2 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d3.h[0] = temp_a0_2;
    reg_a0 += 2;
    reg_a0 += COLLECTED_PICKUP(reg_a6)->frame_offset;
    reg_d2.h[1] = ((PickupEffectFrame *)reg_a0)->draw;
    reg_d2.h[0] = ((PickupEffectFrame *)reg_a0)->sprite;
    reg_d4.h[0] = 0x1D;
    sprite_draw_with_items();
    if (COLLECTED_PICKUP(reg_a6)->drift_down != 0) {
        COLLECTED_PICKUP(reg_a6)->y += 0x20;
    } else {
        entity_velocity();
    }
    COLLECTED_PICKUP(reg_a6)->frames_left -= 1;
    if (COLLECTED_PICKUP(reg_a6)->frames_left == 0) {
        COLLECTED_PICKUP(reg_a6)->frames_left = (u8) COLLECTED_PICKUP(reg_a6)->frame_period;
        COLLECTED_PICKUP(reg_a6)->drift_down = 0U;
        COLLECTED_PICKUP(reg_a6)->frame_offset += sizeof(PickupEffectFrame);
        if ((s16) COLLECTED_PICKUP(reg_a6)->frame_offset >= (s32)sizeof(((PickupCollectionAnimation *)0)->frames)) {
            item_release();
        }
    }
}

void item_update_taken(void) {
    u16 temp_a0;
    u16 temp_a0_2;
    u32 temp_a1;

    reg_tmp.h[1] = COLLECTED_PICKUP(reg_a6)->animation[0];
    reg_tmp.h[0] = COLLECTED_PICKUP(reg_a6)->animation[1];
    reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    reg_d1.h[1] = COLLECTED_PICKUP(reg_a6)->y;
    reg_d1.h[0] = COLLECTED_PICKUP(reg_a6)->x;
    temp_a0 = *(u16 *)reg_a0;
    temp_a1 = reg_d1.w;
    reg_a0 += 2;
    reg_tmp1.h[1] = temp_a0;
    reg_tmp1.h[0] = *(u16 *)reg_a0;
    reg_d1.w = temp_a1 + (s32) reg_tmp1.w;
    reg_a0 += 2;
    temp_a0_2 = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d3.h[0] = temp_a0_2;
    reg_a0 += 2;
    reg_a0 += COLLECTED_PICKUP(reg_a6)->frame_offset;
    reg_d2.h[1] = ((PickupEffectFrame *)reg_a0)->draw;
    reg_d2.h[0] = ((PickupEffectFrame *)reg_a0)->sprite;
    reg_d4.h[0] = 0x1D;
    sprite_draw_with_items();
    if (COLLECTED_PICKUP(reg_a6)->drift_down != 0) {
        COLLECTED_PICKUP(reg_a6)->y += 0x20;
    } else {
        entity_velocity();
    }
    COLLECTED_PICKUP(reg_a6)->frames_left -= 1;
    if (COLLECTED_PICKUP(reg_a6)->frames_left == 0) {
        COLLECTED_PICKUP(reg_a6)->frames_left = (u8) COLLECTED_PICKUP(reg_a6)->frame_period;
        COLLECTED_PICKUP(reg_a6)->drift_down = 0U;
        COLLECTED_PICKUP(reg_a6)->frame_offset += sizeof(PickupEffectFrame);
        if ((s16) COLLECTED_PICKUP(reg_a6)->frame_offset >= (s32)sizeof(((PickupBonusAnimation *)0)->frames)) {
            item_release();
        }
    }
}

extern u16 g_item_count;


void item_init(void) {
    u32 save_d0;
    u32 save_d1;

    save_d0 = reg_d0.w;
    save_d1 = reg_d1.w;
    reg_d1.h[0] = reg_d0.h[0];
    reg_d1.h[0] |= 0x8000;
    reg_a2 = ARCADE_POINTER_TABLE_AT(u8 *, pickup_spawn_sources, reg_d0.h[0] & ~3);
    *(u16 *)reg_a0 = reg_d1.h[0];
    reg_a0 += 2;
    *(u16 *)reg_a0 = ENTITY(reg_a6)->y.h;
    reg_a0 += 2;
    *(u16 *)reg_a0 = ENTITY(reg_a6)->x.h;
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
    reg_a2 += 2;
    reg_a0 += 2;
    *(u16 *)reg_a0 = *(u16 *)reg_a2;
    reg_a2 += 2;
    reg_a0 += 2;
    *(u16 *)reg_a0 = *(u16 *)reg_a2;
    reg_a2 += 2;
    reg_a0 += 2;
    *(u16 *)reg_a0 = *(u16 *)reg_a2;
    reg_d0.w = save_d0;
    reg_d1.w = save_d1;
    cond_flag = 0;
    reg_a2 += 2;
    reg_a0 += 2;
    g_item_count += 1;
}

extern u16 g_item_test_cursor;

void item_init_at_y(void) {
    reg_a2 = (u8 *)pickup_spawn_sources;
    reg_d1.h[0] = reg_d0.h[0];
    reg_a2 = ARCADE_POINTER_TABLE_AT(u8 *, pickup_spawn_sources, reg_d0.h[0] & ~3);
    reg_d1.h[0] |= 0x8000;
    *(u16 *)reg_a0 = reg_d1.h[0];
    reg_a0 += 2;
    *(u16 *)reg_a0 = reg_d6.h[0];
    reg_a0 += 2;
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
    *(u16 *)reg_a0 = 0xFFFF;
    reg_a0 += 2;
    reg_a2 += 2;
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
    reg_a2 += 2;
    reg_a0 += 2;
    *(u16 *)reg_a0 = *(u16 *)reg_a2;
    reg_a2 += 2;
    reg_a0 += 2;
    *(u16 *)reg_a0 = *(u16 *)reg_a2;
    reg_a2 += 2;
    reg_a0 += 2;
    *(u16 *)reg_a0 = (u16) g_item_test_cursor;
    reg_a0 += 2;
    g_item_count += 1;
    g_item_test_cursor += 0xC;
    if (g_item_test_cursor == 0x9C) {
        g_item_test_cursor = 0;
    } else if (g_item_test_cursor == 0xA2) {
        g_item_test_cursor = 6;
    }
}

void enemy_set_entity_count(s32 mode);

void item_test_count_0(void) {
    enemy_set_entity_count(0);
}

s32 enemy_set_task_state();                            /* extern */
s32 enemy_init_entities();                            /* extern */
extern GroundSingleEntityInit item_test_begin_table;
extern s32 item_test_begin_table_2;

void item_test_begin(void) {
    reg_a0 = (u8 *)&item_test_begin_table;
    enemy_init_entities();
    reg_a0 = (u8 *)(&item_test_begin_table_2);
    reg_d0.w = 1;
    enemy_set_task_state();
    reg_tmp.w = 0x38001C00;
    ENTITY(reg_a6)->y.h = (u16) reg_tmp.h[1];
    ENTITY(reg_a6)->x.h = (u16) reg_tmp.h[0];
}

s32 debug_number_get();                            /* extern */
s32 input_get_p2_pressed();                            /* extern */
s32 item_spawn();                            /* extern */
s32 entity_draw();                            /* extern */
s32 entity_move_by_p2_stick();                            /* extern */

void item_test_update(void) {
    s64 temp_v0_2;
    u16 temp_v0;

    entity_move_by_p2_stick();
    temp_v0 = *(u16 *)(reg_a5 + 0x18);
    if (temp_v0 != 0) {
        *(u16 *)(reg_a5 + 0x18) = (u16) (temp_v0 - 1);
    } else {
        input_get_p2_pressed();
        if (reg_d0.w & 0x40) {
            debug_number_get();
            temp_v0_2 = (s64) ((s64) reg_d0.h[0] << 0x30) >> 0x30;
            if ((temp_v0_2 < 5) && (temp_v0_2 >= 0)) {
                reg_d0.h[0] *= 4;
                item_spawn();
            }
        }
    }
    entity_draw();
}

/* Copied into the entity beginning at offset_y (0x06). */
typedef struct {
    s16 offset_y;
    s16 offset_x;
    u16 draw;
    u16 sprite;
    u16 look;
    u16 hit_y_plus;
    u16 hit_y_minus;
    u16 hit_x_plus;
    u16 hit_x_minus;
    u16 hp;
    u16 move;
    u16 attr;
    u16 misc;
    /* 0x1A */ u16 unused_1A[3];
} PickupSpawnTemplate;

#ifdef DDPDOJ_PC
_Static_assert(sizeof(PickupSpawnTemplate) == 0x20, "pickup template stride");
_Static_assert(offsetof(PickupSpawnTemplate, unused_1A) ==
               sizeof(Entity) - offsetof(Entity, offset_y), "pickup template copy length");
#endif

extern PickupSpawnTemplate pickup_spawn_templates[];
extern u8 released_pickup_source[];
extern u8 idle_pickup_source[];

/* The last two item handlers release the slot or return immediately. */
void *pickup_spawn_sources[8] = {
    &pickup_spawn_templates[0], &pickup_spawn_templates[1],
    &pickup_spawn_templates[2], &pickup_spawn_templates[3],
    &pickup_spawn_templates[5], &pickup_spawn_templates[4],
    released_pickup_source, idle_pickup_source,
};

PickupSpawnTemplate pickup_spawn_templates[6] = {
    /* Power-up */     { -0x400, -0x300, 0, 0, 0x418, 0x600, 0x600, 0x500, 0x500 },
    /* Max power-up */ { -0x400, -0x400, 0, 0, 0x420, 0x600, 0x600, 0x700, 0x700 },
    /* Bomb */         { -0x400, -0x300, 0, 0, 0x418, 0x600, 0x600, 0x500, 0x500 },
    /* P1 hyper */     { -0x400, -0x300, 0, 0,     0, 0x600, 0x600, 0x500, 0x500 },
    /* P2 hyper */     { -0x400, -0x300, 0, 0,     0, 0x600, 0x600, 0x500, 0x500 },
    /* Extend */       { -0x400, -0x400, 0, 0, 0x420, 0x600, 0x600, 0x500, 0x500 },
};
