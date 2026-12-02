#include "enemy_routines.h"
#include "ground.h"
#include "spare_entities.h"
#include "player.h"
#include "common.h"
#include "entity.h"
#include "enemy_tables.h"
#include "enemy.h"

void stage_enemies_select(void);
void enemies_run(void);
void enemy_start(void);
void spawn_request_alloc();
void enemy_slot_claim(void);
void enemy_remove_entities();

extern u8 g_setting_hitbox_display;
extern u16 g_attract_demo;
extern u8 g_replay_mode;
extern u8 g_simulation_active;

void enemy_hitbox_debug_draw(void) {
#ifndef DEATH_LABEL
    if (g_attract_demo == 0 && g_setting_hitbox_display != 0 && g_simulation_active != 0) {
        if (g_replay_mode == 2) {
            return;
        }
    }
#endif
}

extern u16 g_spawn_request_end;
extern u16 g_enemy_count_second;
extern u16 g_enemy_count;

void enemies_reset(void) {
    s32 i;

    for (i = 0; i < 0xA0; i++) {
        g_enemy_slots.bytes.large[i] = 0;
    }
    for (i = 0; i < 0x280; i++) {
        g_enemy_slots.bytes.spawners[i] = 0;
    }
    for (i = 0; i < 0xF00; i++) {
        g_enemy_slots.bytes.others[i] = 0;
    }
    for (i = 0; i < 0x50; i++) {
        g_enemy_slots.bytes.none[i] = 0;
    }
    for (i = 0; i < (s32)sizeof(g_enemy_entity_pools.bytes.primary); i++) {
        g_enemy_entity_pools.bytes.primary[i] = 0;
    }
    for (i = 0; i < (s32)sizeof(g_enemy_entity_pools.bytes.secondary); i++) {
        g_enemy_entity_pools.bytes.secondary[i] = 0;
    }
    for (i = 0; i < (s32)sizeof(g_enemy_entity_pools.bytes.spare); i++) {
        g_enemy_entity_pools.bytes.spare[i] = 0;
    }
    g_spawn_request_end = 0;
    g_enemy_frame_effects.unread_00 = 0;
    g_enemy_frame_effects.tanks_destroyed = 0;
    g_enemy_frame_effects.tank_explosion_started = 0;
    g_enemy_count_second = 0;
    g_enemy_count = 0;
    g_occupied_enemy_slots = 0;
    for (i = 0; i < (s32)sizeof(g_spawn_requests); i++) {
        ((s8 *)g_spawn_requests)[i] = 0;
    }
    for (i = 0; i < (s32)sizeof(g_spawn_request_spare); i++) {
        ((s8 *)&g_spawn_request_spare)[i] = 0;
    }
    stage_enemies_select();
}

extern u8 g_game_mode;
extern u8 g_simulation_boss_start;
extern u16 g_stage_x4;

void stage_enemies_select(void) {
    reg_a4 = (u8 *)&g_stage_enemy_cursor;
    reg_a0 = (u8 *)g_stage_enemies;
    reg_d0.h[0] = g_stage_x4;
    reg_d0.h[0] += reg_d0.h[0];
    reg_d0.h[0] += reg_d0.h[0];
    if (((g_simulation_active != 0) && (g_simulation_boss_start != 0)) || (g_game_mode == 2)) {
        reg_a0 = (u8 *)g_stage_boss_start_enemies;
    }
    reg_a0 += reg_d0.h[0] * (sizeof(StageEnemies) / 16);
#ifdef DDPDOJ_PC
    const StageEnemies *stage = (const StageEnemies *)reg_a0;
    STORE_ARCADE_ADDRESS(g_stage_enemy_cursor.placements, stage->placements);
    STORE_ARCADE_ADDRESS(g_stage_enemy_cursor.path_offsets, stage->path_offsets);
    STORE_ARCADE_ADDRESS(g_stage_enemy_cursor.paths, stage->paths);
#else
    ((StageEnemyCursor *)reg_a4)->placements[1] = (u16) *(u16 *)reg_a0;
    reg_a0 += 2;
    ((StageEnemyCursor *)reg_a4)->placements[0] = (u16) *(u16 *)reg_a0;
    reg_a0 += 2;
    ((StageEnemyCursor *)reg_a4)->path_offsets[1] = (u16) *(u16 *)reg_a0;
    reg_a0 += 2;
    ((StageEnemyCursor *)reg_a4)->path_offsets[0] = (u16) *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d0.h[0] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d0.h[1] = *(u16 *)reg_a0;
    reg_a0 += 2;
    ((StageEnemyCursor *)reg_a4)->paths[0] = (u16) reg_d0.h[1];
    ((StageEnemyCursor *)reg_a4)->paths[1] = (u16) reg_d0.h[0];
#endif
    g_spawn_request_end = 0;
}


extern u16 g_spawn_request_end;
extern u16 g_scroll_line;

void enemies_start_due(void) {
    u8 *save_a2;
    u8 *save_a3;

    reg_a3 = (u8 *)&g_stage_enemy_cursor;
    reg_tmp.h[1] = ((StageEnemyCursor *)reg_a3)->placements[0];
    reg_tmp.h[0] = ((StageEnemyCursor *)reg_a3)->placements[1];
    reg_a2 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
next_placement:
    reg_d0.h[0] = ((EnemyPlacement *)reg_a2)->line;
    if (reg_d0.h[0] == 0xFFFF) goto placements_done;
    if ((s16) g_scroll_line > (s16) reg_d0.h[0]) goto skip_placement;
    if (g_scroll_line != reg_d0.h[0]) goto placements_done;
    reg_d0.w = 0;
    reg_d0.b[0] = ((EnemyPlacement *)reg_a2)->kind;
    reg_d1.h[1] = *(u16 *) (reg_a2 + 4);
    reg_d1.h[0] = ((EnemyPlacement *)reg_a2)->path;
    reg_d1.w &= 0xFFF000;
    reg_d7.w = 0x10;
    reg_d1.w = (u32) reg_d1.w >> reg_d7.w;
    reg_d7.h[0] = ((EnemyPlacement *)reg_a2)->path;
    reg_d7.h[0] &= 0xFFF;
    reg_tmp.h[1] = ((StageEnemyCursor *)reg_a3)->path_offsets[0];
    reg_tmp.h[0] = ((StageEnemyCursor *)reg_a3)->path_offsets[1];
    reg_a1 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    reg_d7.h[0] += reg_d7.h[0];
    reg_d7.h[0] = (reg_d7.h[0] != 0) ? *(u16 *) (reg_a1 + ((s16) reg_d7.h[0] & ~1)) : *(u16 *) reg_a1;
    reg_tmp.h[1] = ((StageEnemyCursor *)reg_a3)->paths[0];
    reg_tmp.h[0] = ((StageEnemyCursor *)reg_a3)->paths[1];
    reg_a1 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    reg_a1 += reg_d7.h[0];
    enemy_slot_claim();
    if (cond_flag != 0) goto skip_placement;
    ENEMY_STATE(reg_a0)->line_step = *(u16 *)&((EnemyPlacement *)reg_a2)->line_step;
    reg_tmp.w = ARCADE_ADDRESS_ENCODE(reg_a1);
    ENEMY_STATE(reg_a0)->path[0] = reg_tmp.h[1];
    ENEMY_STATE(reg_a0)->path[1] = reg_tmp.h[0];
    save_a2 = reg_a2;
    save_a3 = reg_a3;
    reg_a5 = reg_a0;
    enemy_start();
    reg_a3 = save_a3;
    reg_a2 = save_a2;
skip_placement:
    reg_a2 += sizeof(EnemyPlacement);
    goto next_placement;
placements_done:
    reg_tmp.w = ARCADE_ADDRESS_ENCODE(reg_a2);
    ((StageEnemyCursor *)reg_a3)->placements[0] = (u16) reg_tmp.h[1];
    ((StageEnemyCursor *)reg_a3)->placements[1] = (u16) reg_tmp.h[0];
next_request:
    reg_d6.h[0] = g_spawn_request_end;
    if (g_spawn_request_end != 0) {
        reg_a4 = (u8 *)g_spawn_requests;
        reg_d6.h[0] -= sizeof(EnemyState);
        reg_a4 += reg_d6.h[0];
        reg_d0.h[0] = *(u16 *)(reg_a4 + 2);
        reg_d0.h[0] = (u16) reg_d0.b[0];
        reg_d1.h[0] = ENEMY_STATE(reg_a4)->entity_count;
        enemy_slot_claim();
        if (cond_flag == 0) {
            ENEMY_STATE(reg_a0)->flags = ENEMY_STATE(reg_a4)->flags;
            ENEMY_STATE(reg_a0)->path[0] = ENEMY_STATE(reg_a4)->path[0];
            ENEMY_STATE(reg_a0)->path[1] = ENEMY_STATE(reg_a4)->path[1];
            ENEMY_STATE(reg_a0)->own[0] = ENEMY_STATE(reg_a4)->own[0];
            ENEMY_STATE(reg_a0)->own[1] = ENEMY_STATE(reg_a4)->own[1];
            ENEMY_STATE(reg_a0)->own[2] = ENEMY_STATE(reg_a4)->own[2];
            ENEMY_STATE(reg_a0)->own[3] = ENEMY_STATE(reg_a4)->own[3];
            ENEMY_STATE(reg_a0)->own[4] = ENEMY_STATE(reg_a4)->own[4];
            ENEMY_STATE(reg_a0)->own[5] = ENEMY_STATE(reg_a4)->own[5];
            ENEMY_STATE(reg_a0)->own[6] = ENEMY_STATE(reg_a4)->own[6];
            ENEMY_STATE(reg_a0)->own[7] = ENEMY_STATE(reg_a4)->own[7];
            ENEMY_STATE(reg_a0)->own[8] = ENEMY_STATE(reg_a4)->own[8];
            ENEMY_STATE(reg_a0)->own[9] = ENEMY_STATE(reg_a4)->own[9];
            ENEMY_STATE(reg_a0)->own[10] = ENEMY_STATE(reg_a4)->own[10];
            ENEMY_STATE(reg_a0)->own[11] = ENEMY_STATE(reg_a4)->own[11];
            ENEMY_STATE(reg_a0)->own[12] = ENEMY_STATE(reg_a4)->own[12];
            ENEMY_STATE(reg_a0)->own[13] = ENEMY_STATE(reg_a4)->own[13];
            ENEMY_STATE(reg_a0)->own[14] = ENEMY_STATE(reg_a4)->own[14];
            ENEMY_STATE(reg_a0)->own[15] = ENEMY_STATE(reg_a4)->own[15];
            ENEMY_STATE(reg_a0)->own[16] = ENEMY_STATE(reg_a4)->own[16];
            ENEMY_STATE(reg_a0)->own[17] = ENEMY_STATE(reg_a4)->own[17];
            ENEMY_STATE(reg_a0)->own[18] = ENEMY_STATE(reg_a4)->own[18];
            ENEMY_STATE(reg_a0)->own[19] = ENEMY_STATE(reg_a4)->own[19];
            ENEMY_STATE(reg_a0)->own[20] = ENEMY_STATE(reg_a4)->own[20];
            ENEMY_STATE(reg_a0)->path_speed_y = ENEMY_STATE(reg_a4)->path_speed_y;
            ENEMY_STATE(reg_a0)->path_speed_x = ENEMY_STATE(reg_a4)->path_speed_x;
            ENEMY_STATE(reg_a0)->next_damage_trigger[0] = ENEMY_STATE(reg_a4)->next_damage_trigger[0];
            ENEMY_STATE(reg_a0)->next_damage_trigger[1] = ENEMY_STATE(reg_a4)->next_damage_trigger[1];
            ENEMY_STATE(reg_a0)->start_y = ENEMY_STATE(reg_a4)->start_y;
            ENEMY_STATE(reg_a0)->start_x = ENEMY_STATE(reg_a4)->start_x;
        }
        g_spawn_request_end = reg_d6.h[0];
        if (((u8 *)&g_enemy_slots.slot.none) != reg_a0) {
            reg_a5 = reg_a0;
            enemy_start();
        }
        if (g_spawn_request_end != 0) {
            goto next_request;
        }
    }
}


void enemies_frame(void) {
    u8 *temp_s0 = reg_a5;
    enemies_start_due();
    enemies_run();
    reg_a5 = (u8 *)temp_s0;
}

typedef void (*Fn)();

extern u16 g_enemy_count_second;
extern u16 g_enemy_count;

void enemies_run(void) {
    u32 temp_s0;

    reg_a5 = (u8 *)&g_enemy_slots;
    g_occupied_enemy_slots = 0;
    g_enemy_count = 0;
    reg_d6.h[0] = 0x39;
    g_enemy_count_second = 0;
    do {
        if (*(u16 *)reg_a5 != 0) {
            reg_tmp.h[1] = *(u16 *)(reg_a5 + 6);
            reg_tmp.h[0] = *(u16 *)(reg_a5 + 8);
            reg_d0.h[0] = g_ground_state.scroll_step;
            reg_a6 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
            ENTITY(reg_a6)->x.h -= reg_d0.h[0];
            reg_tmp.h[1] = *(u16 *)(reg_a5 + 0x4C);
            reg_tmp.h[0] = *(u16 *)(reg_a5 + 0x4E);
            reg_a1 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
            reg_call_target = (Fn)reg_a1;
            temp_s0 = reg_d6.w;
            reg_call_target();
            reg_d6.w = temp_s0;
            reg_d0.h[0] = *(u16 *)(reg_a5 + 4);
            reg_d0.h[0] += 1;
            if ((s16) *(u16 *)reg_a5 < 0) {
                g_occupied_enemy_slots += 1;
                reg_d2.b[0] = *(u8 *)(reg_a5 + 0xC);
                if (((s8) reg_d2.b[0] >= 0) && !(reg_d2.w & 0x20)) {
                    g_enemy_count += reg_d0.h[0];
                } else {
                    g_enemy_count_second += reg_d0.h[0];
                }
            }
        }
        reg_a5 += 0x50;
    } while ((s16)(--reg_d6.h[0]) >= 0);
    g_enemy_frame_effects.tank_explosion_started = 0;
    g_enemy_frame_effects.tanks_destroyed = 0;
    g_enemy_frame_effects.unread_00 = 0;
}

s32 active_players_mask();

void enemies_remove_all(u8 *arg1) {
    u8 *var_a1;
    u8 temp_a0;

    var_a1 = (u8 *)(arg1);
    reg_a0 = (u8 *)g_enemy_entity_pools.active.all;
    reg_d3.w = 0x63;
    do {
        temp_a0 = *(u8 *)(reg_a0 + 1);
        if (temp_a0 & 0x20) {
            active_players_mask();
            var_a1 = (u8 *)(reg_a0);
            (*(u8 *)((u8 *)(var_a1) + (1))) |= reg_d0.b[0];
            goto block_4;
        }
        if (temp_a0 & 0x40) {
block_4:
            *(u16 *)(reg_a0 + 0x18) = 0xFFFF;
        }
        reg_a0 += 0x20;
    } while ((s16)(--reg_d3.h[0]) >= 0);
}


s32 enemy_entities_claim(void) {
    u32 count;
    s32 ret;

    ret = 0;
    reg_d1.h[0] = reg_d0.h[0];
    reg_d2.b[0] = *(u8 *)(reg_a5 + 0xC);
    if ((s8)reg_d2.b[0] >= 0) goto block_2;
block_1:
    reg_a6 = (u8 *)g_enemy_entity_pools.active.banks.secondary;
    reg_d2.w = 0x32;
    goto loop_3;
block_2:
    if (reg_d2.w & 0x20) goto block_1;
    reg_a6 = (u8 *)g_enemy_entity_pools.active.all;
    reg_d2.w = 0x64;
loop_3:
    reg_tmp2.w = reg_d2.h[0];
    reg_tmp2.w -= 1;
    reg_d2.h[0] = reg_tmp2.h[0];
    if (reg_tmp2.h[1] != 0) {
        ret = reg_tmp2.h[1] & 0xFFFF;
        goto block_7;
    }
    if (ENTITY(reg_a6)->flags.b[1] != 0) goto block_4;
    reg_a6 += 0x20;
    goto block_5;
block_4:
    reg_a6 += 0x20;
    reg_d1.h[0] = reg_d0.h[0];
    goto loop_3;
block_5:
    count = reg_d1.h[0] - 1;
    reg_d1.h[0] = count;
    if (((s64)((s64)(u16) count << 0x30) >> 0x30) >= 0) goto loop_3;
loop_6:
    reg_a6 -= 0x20;
    ENTITY(reg_a6)->flags.h = 0x8000;
    count = reg_d0.h[0] - 1;
    reg_d0.h[0] = count;
    if (((s64)((s64)(count & 0xFFFF) << 0x30) >> 0x30) >= 0) goto loop_6;
block_7:
    return ret;
}


void enemy_start(void) {
    s8 temp_s0;
    s64 var_a0;

    reg_d7.w = 0;
    reg_d7.b[0] = ENEMY_STATE(reg_a5)->kind;
    var_a0 = 0;
    if ((s16)(reg_d7.h[0]) >= 0x80) {
        var_a0 = 1;
        reg_d7.h[0] -= 0x80;
    }
    temp_s0 = var_a0;
    if (temp_s0 == 0) {
        g_enemy_first_routines[reg_d7.h[0]]();
    } else {
        g_enemy_first_routines_high[reg_d7.h[0]]();
    }
    reg_d0.h[0] = ENEMY_STATE(reg_a5)->entity_count;
    if (enemy_entities_claim() == 0) {
        reg_tmp.w = ARCADE_ADDRESS_ENCODE(reg_a6);
        ENEMY_STATE(reg_a5)->entities[0] = (u16) reg_tmp.h[1];
        ENEMY_STATE(reg_a5)->entities[1] = (u16) reg_tmp.h[0];
        reg_d7.h[0] *= 2;
        if (temp_s0 == 0) {
            reg_tmp.w = ARCADE_ADDRESS_ENCODE(*(Fn *)((u8 *)&g_enemy_routines[0].run + reg_d7.h[0] * sizeof(Fn)));
        } else {
            reg_tmp.w = ARCADE_ADDRESS_ENCODE(*(Fn *)((u8 *)&g_enemy_routines_high[0].run + reg_d7.h[0] * sizeof(Fn)));
        }
        ENEMY_STATE(reg_a5)->routine[0] = (u16) reg_tmp.h[1];
        ENEMY_STATE(reg_a5)->routine[1] = (u16) reg_tmp.h[0];
        reg_a0 = g_player1.bytes;
        reg_d0.w = 0;
        if (ENEMY_STATE(reg_a5)->state.b[0] & 1) {
            reg_a0 = g_player2.bytes;
            reg_d0.w = 1;
        }
        ENEMY_STATE(reg_a5)->target_player = (u8) reg_d0.b[0];
        ENEMY_STATE(reg_a5)->own[20] = 0;
        if (temp_s0 == 0) {
            ((EnemyRoutines *)((u8 *)g_enemy_routines + reg_d7.h[0] * sizeof(Fn)))->start();
        } else {
            ((EnemyRoutines *)((u8 *)g_enemy_routines_high + reg_d7.h[0] * sizeof(Fn)))->start();
        }
        reg_d0.b[0] = ENEMY_STATE(reg_a5)->start_flags;
        if (reg_d0.b[0] & 1) {
            reg_tmp.h[1] = ENEMY_STATE(reg_a5)->entities[0];
            reg_tmp.h[0] = ENEMY_STATE(reg_a5)->entities[1];
            reg_d0.h[0] = g_ground_state.side_x;
            reg_a6 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
            ENTITY(reg_a6)->x.h -= reg_d0.h[0];
        }
        reg_d0.h[0] = ENEMY_STATE(reg_a5)->entity_count;
        reg_d0.h[0] += 1;
        return;
    }
    ENEMY_STATE(reg_a5)->state.h = 0;
}

typedef struct { u32 d2, d1, d0; } SpawnRequestRegisters;
extern SpawnRequestRegisters g_spawn_request_registers PS2_SMALL_BSS;
void enemy_request_start(void) {
    g_spawn_request_registers.d0 = reg_d0.w;
    g_spawn_request_registers.d1 = reg_d1.w;
    g_spawn_request_registers.d2 = reg_d2.sw;
    reg_d1.h[0] = 0x80;
    spawn_request_alloc();
}


void spawn_request_add(void) {
    g_spawn_request_registers.d1 = reg_d1.w;
    g_spawn_request_registers.d0 = reg_d0.w;
    g_spawn_request_registers.d2 = reg_d2.sw;
    *(u16 *)&reg_d1 = 0;
    spawn_request_alloc(reg_d0.w);
}


void enemy_request_start_flags(void) {
    g_spawn_request_registers.d0 = reg_d0.w;
    g_spawn_request_registers.d1 = reg_d1.w;
    g_spawn_request_registers.d2 = reg_d2.w;
    spawn_request_alloc(reg_d0.w);
}


void spawn_request_alloc() {
    reg_d2.h[0] = g_spawn_request_end;
    if (reg_d2.h[0] == sizeof(g_spawn_requests)) goto use_spare_request;
    reg_a0 = (u8 *)g_spawn_requests;
    reg_a0 += reg_d2.h[0];
    *(u16 *) (reg_a0 + 2) = reg_d0.h[0];
    ENEMY_STATE(reg_a0)->entity_count = reg_d1.h[0];
    ENEMY_STATE(reg_a0)->path[0] = 0;
    ENEMY_STATE(reg_a0)->path[1] = 0;
    reg_d2.h[0] += sizeof(EnemyState);
    g_spawn_request_end = reg_d2.h[0];
    reg_d0.w = g_spawn_request_registers.d0;
    reg_d1.w = g_spawn_request_registers.d1;
    reg_d2.w = g_spawn_request_registers.d2;
    return;
use_spare_request:
    reg_a0 = (u8 *)&g_spawn_request_spare;
    reg_d0.w = g_spawn_request_registers.d0;
    reg_d1.w = g_spawn_request_registers.d1;
    reg_d2.w = g_spawn_request_registers.d2;
}



void enemy_slot_claim(void) {
    u32 sd0;
    u32 sd1;
    u32 sd2;
    u32 tmp;

    sd0 = reg_d0.w;
    sd1 = reg_d1.w;
    sd2 = reg_d2.w;
    if (((s16) reg_d0.h[0] >= 0x20) && ((s16) reg_d0.h[0] < 0x24)) {
        reg_a0 = (u8 *)g_enemy_slots.slot.spawners;
        reg_d2.w = 7;
    } else if ((s16) reg_d1.h[0] < 0) {
        reg_a0 = (u8 *)g_enemy_slots.slot.large;
        reg_d2.w = 1;
    } else {
        reg_d3.w = 0;
        reg_a0 = (u8 *)g_enemy_slots.slot.others;
        reg_d2.w = 0x2F;
    }
loop_1:
    if (*(u16 *)(reg_a0 + 0) == 0) {
        reg_d3.h[0] |= 0x8000;
        *(u16 *)(reg_a0 + 0) = reg_d3.h[0];
        *(s16 *)(reg_a0 + 2) = 0;
        *(s16 *)(reg_a0 + 4) = 0;
        *(s16 *)(reg_a0 + 0xA) = 0;
        *(u8 *)(reg_a0 + 0xD) = reg_d0.b[0];
        *(u8 *)(reg_a0 + 0xC) = reg_d1.b[0];
        reg_d0.w = sd0;
        reg_d1.w = sd1;
        reg_d2.w = sd2;
        cond_flag = 0;
        return;
    }
    reg_a0 += 0x50;
    reg_d3.h[0] += 1;
    tmp = reg_d2.h[0] - 1;
    reg_d2.h[0] = tmp;
    if (((s64) ((s64) (tmp & 0xFFFF) << 0x30) >> 0x30) >= 0) {
        goto loop_1;
    }
    reg_d0.w = sd0;
    reg_d1.w = sd1;
    reg_d2.w = sd2;
    reg_a0 = (u8 *)&g_enemy_slots.slot.none;
    cond_flag = 1;
}


void enemy_remove_now(void) {
    u8 *src = reg_a5;

    reg_tmp.h[1] = *(u16 *)(src + 6);
    reg_tmp.h[0] = *(u16 *)(src + 8);
    reg_d0.w = 0;
    reg_a6 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.sw);
    *(u16 *)&reg_d1 = *(u16 *)(src + 4);
    enemy_remove_entities();
}


void enemy_remove(void) {
    void *task = (void *)reg_a5;

    reg_tmp.h[1] = *(u16 *)((u8 *)task + 0x6);
    reg_tmp.h[0] = *(u16 *)((u8 *)task + 0x8);
    reg_d0.w = 1;
    reg_a6 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.sw);
    *(u16 *)&reg_d1 = *(u16 *)((u8 *)task + 0x4);
    enemy_remove_entities(task);
}

void enemy_remove_entities()
{
    do {
        ENTITY(reg_a6)->flags.b[1] = *(u8 *)&reg_d0;
        reg_a6 += 0x20;
    } while ((s16)(--reg_d1.h[0]) >= 0);

    *(u16 *)reg_a5 = 0;
}


void enemy_set_task_state(void)
{
    u32 savedCounter;
    u16 *savedSource;
    u16 *savedDestination;

    savedDestination = ((u16 *)reg_a1);
    savedCounter = reg_d0.w;
    savedSource = ((u16 *)reg_a0);
    (*(u16 **)&reg_a1) = (u16 *)(reg_a5 + 0x16);

    do {
        *(*(u16 **)&reg_a1) = *((u16 *)reg_a0);
        (*(u16 **)&reg_a0)++;
        (*(u16 **)&reg_a1)++;
    } while ((s16)(--reg_d0.h[0]) >= 0);

    reg_d0.w = savedCounter;
    (*(u16 **)&reg_a0) = savedSource;
    (*(u16 **)&reg_a1) = savedDestination;
}



void enemy_init_entities(void) {
    reg_d7.h[0] = *(u16 *)(reg_a5 + 4);
    enemy_init_entities_n();
}

void enemy_init_entities_n(void) {
    reg_a1 = reg_a6;
loop_1:
    *(u16 *) reg_a1 = *(u16 *) reg_a0;
    reg_a0 += 2;
    if (*(s16 *) reg_a1 >= 0) {
        reg_a1 += 2;
        goto next_2;
    }
    reg_a1 += 6;
    *(u16 *) reg_a1 = *(u16 *) reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *) reg_a1 = *(u16 *) reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *) reg_a1 = *(u16 *) reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *) reg_a1 = *(u16 *) reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *) reg_a1 = *(u16 *) reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *) reg_a1 = *(u16 *) reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *) reg_a1 = *(u16 *) reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *) reg_a1 = *(u16 *) reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *) reg_a1 = *(u16 *) reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *) reg_a1 = *(u16 *) reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *) reg_a1 = *(u16 *) reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *) reg_a1 = *(u16 *) reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *) reg_a1 = *(u16 *) reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    if ((s16)(--reg_d7.h[0]) >= 0) {
        goto loop_1;
    }
    return;
next_2:
    reg_a1[-1] |= 0x80;
    reg_a1 += 4;
    *(u16 *) reg_a1 = *(u16 *) reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *) reg_a1 = *(u16 *) reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *) reg_a1 = *(u16 *) reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *) reg_a1 = *(u16 *) reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *) reg_a1 = *(u16 *) reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    reg_d0.w = 0;
    *(u16 *) reg_a1 = reg_d0.h[1];
    reg_a1 += 2;
    *(u16 *) reg_a1 = reg_d0.h[0];
    reg_a1 += 2;
    *(u16 *) reg_a1 = reg_d0.h[1];
    reg_a1 += 2;
    *(u16 *) reg_a1 = reg_d0.h[0];
    reg_a1 += 2;
    *(u16 *) reg_a1 = reg_d0.h[1];
    reg_a1 += 2;
    *(u16 *) reg_a1 = reg_d0.h[0];
    reg_a1 += 2;
    *(u16 *) reg_a1 = *(u16 *) reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    *(u16 *) reg_a1 = *(u16 *) reg_a0;
    reg_a0 += 2;
    reg_a1 += 2;
    if ((s16)(--reg_d7.h[0]) >= 0) {
        goto loop_1;
    }
}

extern void (*g_enemy_path_commands[12])();
extern u16 g_scroll_line_step;
extern s8 enemy_move_end_requested;

void enemy_path_start(void) {
    s8 t;

    enemy_move_end_requested = 0;
    reg_d0.h[1] = ENEMY_STATE(reg_a5)->path[0];
    reg_d0.h[0] = ENEMY_STATE(reg_a5)->path[1];
    if (reg_d0.w == 0) {
        enemy_remove_now();
        return;
    }
    reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_d0.w);
    if (ENEMY_STATE(reg_a5)->flags & ENEMY_FLAG_FROM_SPAWNER) {
        ENTITY(reg_a6)->y.h = ENEMY_STATE(reg_a5)->start_y;
        ENTITY(reg_a6)->x.h = ENEMY_STATE(reg_a5)->start_x;
        reg_d0.h[0] = g_ground_state.side_x;
        ENTITY(reg_a6)->x.h += reg_d0.sh[0];
    } else {
        reg_d0.b[1] = *(s8 *)reg_a0;
        reg_a0 += 1;
        reg_d0.b[0] = *(s8 *)reg_a0;
        reg_a0 += 1;
        ENTITY(reg_a6)->y.h = reg_d0.h[0];
        reg_tmp.b[1] = *(s8 *)reg_a0;
        reg_a0 += 1;
        reg_tmp.b[0] = *(s8 *)reg_a0;
        reg_a0 += 1;
        ENTITY(reg_a6)->x.h = reg_tmp.h[0];
    }
    if ((s32) ENTITY(reg_a6)->x.b[1] >= 0x80) {
        ENTITY(reg_a6)->x.b[1] |= 0x80;
    }
before_first_move:
    t = *(s8 *)reg_a0;
    reg_d1.b[0] = t;
    if (t >= 0) goto first_move;
    reg_a0 += 1;
    if ((s32) reg_d1.b[0] >= 0xC0) {
        ENTITY(reg_a6)->move.sb.speed = *(s8 *)reg_a0;
        reg_a0 += 1;
        goto before_first_move;
    }
    enemy_move_end_requested = 0;
    reg_d1.h[0] &= 0xF;
    g_enemy_path_commands[reg_d1.h[0]]();
    if (enemy_move_end_requested == 0) goto before_first_move;
    return;
first_move:
    reg_tmp.w = ARCADE_ADDRESS_ENCODE(reg_a0);
    ENEMY_STATE(reg_a5)->path[0] = (u16) reg_tmp.h[1];
    ENEMY_STATE(reg_a5)->path[1] = (u16) reg_tmp.h[0];
    ENTITY(reg_a6)->move.b.dir = (u8) reg_d1.b[0];
    reg_d0.h[0] = ENEMY_STATE(reg_a5)->line_step;
    reg_d0.h[0] -= g_scroll_line_step;
    reg_d0.h[0] &= 0x7F;
    reg_tmp.h[0] = reg_d0.h[0];
    reg_d0.h[0] >>= 7;
    reg_d0.h[0] |= ((s16) reg_tmp.h[0] << 9) & 0xFFFF;
    ENTITY(reg_a6)->x.h += reg_d0.h[0];
    ENTITY(reg_a6)->x.h -= 0x800;
    reg_d1.w = 0;
    ENEMY_STATE(reg_a5)->path_frames.h = (u16) reg_d1.h[0];
    ENEMY_STATE(reg_a5)->flags |= ENEMY_FLAG_NEW_STEP;
}

s32 entity_follow_scroll();
s32 entity_velocity();
extern u16 g_enemies_stopped;

void enemy_path_step(void) {
    u8 *p;
    s8 v;
    u8 c;

    enemy_move_end_requested = 0;
    if (g_enemies_stopped != 0) goto enemies_stopped;
    if (ENEMY_STATE(reg_a5)->start_flags & 1) {
        entity_follow_scroll();
    }
    reg_tmp.h[1] = ENEMY_STATE(reg_a5)->path[0];
    reg_tmp.h[0] = ENEMY_STATE(reg_a5)->path[1];
    reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
next_step:
    p = reg_a0;
    reg_a0 = p + 1;
    v = *(s8 *)p;
    reg_d1.b[0] = v;
    if (v < 0) goto not_a_move;
    p = reg_a0;
    reg_a0 = p + 1;
    v = *(s8 *)p;
    reg_d0.b[0] = v;
    if ((v & 0xFF) == 0) goto move_on;
    c = ENEMY_STATE(reg_a5)->path_frames.b[1];
    if (c == reg_d0.b[0]) goto step_done;
    ENEMY_STATE(reg_a5)->path_frames.b[1] = c + 1;
move_on:
    reg_d1.h[0] &= 0x7F;
    ENTITY(reg_a6)->move.b.dir = reg_d1.b[0];
    if ((s32)reg_d1.h[0] >= 0x40) goto stay;
    if (ENEMY_STATE(reg_a5)->flags & ENEMY_FLAG_NEW_STEP) goto new_speed;
    reg_d2.h[0] = ENEMY_STATE(reg_a5)->path_speed_y;
    reg_d3.h[0] = ENEMY_STATE(reg_a5)->path_speed_x;
    ENTITY(reg_a6)->y.h += reg_d2.h[0];
    ENTITY(reg_a6)->x.h += reg_d3.h[0];
    cond_flag = 0;
    return;
new_speed:
    ENEMY_STATE(reg_a5)->flags &= 0xDF;
    entity_velocity();
    ENEMY_STATE(reg_a5)->path_speed_y = reg_d2.h[0];
    ENEMY_STATE(reg_a5)->path_speed_x = reg_d3.h[0];
    cond_flag = 0;
    return;
stay:
    reg_d2.w = 0;
    reg_d3.h[0] = reg_d2.h[0];
    cond_flag = 0;
    return;
step_done:
    ENEMY_STATE(reg_a5)->path_frames.b[1] = 0;
path_advanced:
    reg_tmp.w = ARCADE_ADDRESS_ENCODE(reg_a0);
    ENEMY_STATE(reg_a5)->path[0] = reg_tmp.h[1];
    ENEMY_STATE(reg_a5)->path[1] = reg_tmp.h[0];
    ENEMY_STATE(reg_a5)->flags |= ENEMY_FLAG_NEW_STEP;
    goto next_step;
not_a_move:
    if ((s32)reg_d1.b[0] < 0xC0) goto command;
    ENTITY(reg_a6)->move.sb.speed = *(s8 *)reg_a0;
    reg_a0 += 1;
    goto path_advanced;
command:
    enemy_move_end_requested = 0;
    reg_d1.h[0] &= 0xF;
    g_enemy_path_commands[reg_d1.h[0]]();
    if (enemy_move_end_requested == 0) goto path_advanced;
    cond_flag = 0;
    return;
enemies_stopped:
    cond_flag = 0;
    reg_d2.w = 0;
    reg_d3.w = 0;
}


void enemy_path_loop(void) {
    reg_d0.w = 0;
    reg_d0.b[0] = (u8) *(s8 *)reg_a0;
    reg_a0 += 1;
    reg_d0.h[0] += reg_d0.h[0];
    reg_a0 -= reg_d0.h[0];
}


void enemy_path_draw_layer(void) {
    ENTITY(reg_a6)->misc.sb.draw_layer = *(s8 *)reg_a0;
    reg_a0 += 1;
}


void enemy_path_ground_hits(void)
{
    reg_d0.b[0] = *(s8 *)reg_a0++;
    reg_d0.b[0] -= 1;

    if (reg_d0.b[0] == 0) {
        ENTITY(reg_a6)->flags.b[1] &= 0xDF;
    } else {
        ENTITY(reg_a6)->flags.b[1] |= 0x20;
    }
}


void enemy_path_air_hits(void)
{
    reg_d0.b[0] = *(s8 *)reg_a0;
    reg_a0 += 1;
    reg_d0.b[0] -= 1;

    if (reg_d0.b[0] == 0) {
        *(*(u16 **)&reg_a6) &= 0xDFFE;
    } else {
        *(*(u16 **)&reg_a6) |= 0x2001;
    }
}


void enemy_path_state_23(void) {
    *(s8 *)(reg_a5 + 0x23) = *(s8 *)reg_a0;
    reg_a0 += 1;
}


void enemy_path_poke_state(void) {
    s8 temp_a2;

    reg_d0.h[0] = 0;
    reg_d0.b[0] = (u8) *(s8 *)reg_a0;
    reg_a0 += 1;
    reg_d1.sb[1] = *(s8 *)reg_a0;
    reg_a0 += 1;
    reg_d1.b[0] = (u8) *(s8 *)reg_a0;
    reg_a0 += 1;
    reg_d1.h[0] &= 0xFF0;
    reg_d1.h[0] *= 0x10;
    temp_a2 = *(s8 *)reg_a0;
    reg_a0 += 1;
    reg_d2.sb[1] = temp_a2;
    reg_d2.b[0] = (u8) *(s8 *)reg_a0;
    reg_a0 += 1;
    reg_d2.h[0] &= 0xFF0;
    reg_d2.h[0] >>= 4;
    reg_d1.h[0] += reg_d2.h[0];
    *(u16 *)(reg_a5 + ((s32) reg_d0.h[0] >> 1)) = reg_d1.h[0];
}

void enemy_path_poke_entity(void) {
    s8 temp_a2;

    reg_d0.h[0] = 0;
    reg_d0.b[0] = (u8) *(s8 *)reg_a0;
    reg_a0 += 1;
    reg_d1.sb[1] = *(s8 *)reg_a0;
    reg_a0 += 1;
    reg_d1.b[0] = (u8) *(s8 *)reg_a0;
    reg_a0 += 1;
    reg_d1.h[0] &= 0xFF0;
    reg_d1.h[0] *= 0x10;
    temp_a2 = *(s8 *)reg_a0;
    reg_a0 += 1;
    reg_d2.sb[1] = temp_a2;
    reg_d2.b[0] = (u8) *(s8 *)reg_a0;
    reg_a0 += 1;
    reg_d2.h[0] &= 0xFF0;
    reg_d2.h[0] >>= 4;
    reg_d1.h[0] += reg_d2.h[0];
    *(u16 *)(reg_a6 + ((s32) reg_d0.h[0] >> 1)) = reg_d1.h[0];
}

void enemy_path_state_25(void) {
    *(s8 *)(reg_a5 + 0x25) = *(s8 *)reg_a0;
    reg_a0 += 1;
}

void enemy_path_user(void) {
    ENTITY(reg_a6)->misc.sb.user = *(s8 *)reg_a0;
    reg_a0 += 1;
}

void enemy_path_side_scroll(void) {
    reg_d0.h[0] = g_ground_state.side_x;
    ENTITY(reg_a6)->x.h -= reg_d0.h[0];
    reg_a0 += 1;
}



void enemy_path_end(void) {
    enemy_move_end_requested = 1;
    enemy_remove();
}

void enemy_path_nothing(void) {

}

/* .data */
/* By stage: where the tables of its enemies are. */
StageEnemies g_stage_enemies[5] = {
    { g_stage1_enemy_placements, g_stage1_enemy_path_offsets, g_stage1_enemy_paths },
    { g_stage2_enemy_placements, g_stage2_enemy_path_offsets, g_stage2_enemy_paths },
    { g_stage3_enemy_placements, g_stage3_enemy_path_offsets, g_stage3_enemy_paths },
    { g_stage4_enemy_placements, g_stage4_enemy_path_offsets, g_stage4_enemy_paths },
    { g_stage5_enemy_placements, g_stage5_enemy_path_offsets, g_stage5_enemy_paths },
};

StageEnemies g_stage_boss_start_enemies[5] = {
    { g_stage1_boss_start_placements, g_stage1_enemy_path_offsets, g_stage1_enemy_paths },
    { g_stage2_boss_start_placements, g_stage2_enemy_path_offsets, g_stage2_enemy_paths },
    { g_stage3_boss_start_placements, g_stage3_enemy_path_offsets, g_stage3_enemy_paths },
    { g_stage4_boss_start_placements, g_stage4_enemy_path_offsets, g_stage4_enemy_paths },
    { g_stage5_boss_start_placements, g_stage5_enemy_path_offsets, g_stage5_enemy_paths },
};

/* The routines of the path commands 0x80 to 0x8B (the PATH_ macros of enemy_tables.h). */
void (*g_enemy_path_commands[12])() = {
    enemy_path_loop,
    enemy_path_draw_layer,
    enemy_path_ground_hits,
    enemy_path_air_hits,
    enemy_path_state_23,
    enemy_path_poke_state,
    enemy_path_poke_entity,
    enemy_path_state_25,
    enemy_path_user,
    enemy_path_side_scroll,
    enemy_path_end,
    enemy_path_nothing,
};

/* .sbss (the compiler lays these out in reverse) */
SpawnRequestRegisters g_spawn_request_registers PS2_SMALL_BSS;
