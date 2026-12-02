#include "common.h"
#include "entity.h"
#include "sdk/ps2sdk.h"

void boss_slots_step(void);
void boss_flash_update(void);

typedef void (*BossRoutine)(void);

typedef struct {
    Field16 flags;
    /* 0x02 */ u16 routine_data[15];
} BossRoutineSlot;

typedef struct {
    Field16 flags;
    u16 draw_address[2];
    /* 0x06 */ u16 unused_06;
} BossPartDraw;

typedef struct {
    u16 pending;
    u16 requested;
    u32 routine_table;
    u16 entry_offset;
    u16 current;
    u16 running_data[MAIN_OR_DEATH_LABEL(16, 32)];
    u16 pending_data[MAIN_OR_DEATH_LABEL(16, 32)];
    u32 part_draw_table;
} BossMovementSlots;

typedef struct {
    u32 routine_table;
    BossRoutineSlot active[10];
    BossRoutineSlot overflow;
    /* 0x164 */ u32 unused_164;
    s64 attack_table;
} BossAnimationSlots;

typedef struct {
    u16 state;
    u16 attributes;
    u16 position;
    u16 size;
    u16 hold_frames;
} BossFlashDisplay;

typedef struct {
    u32 routine_table;
    BossRoutineSlot active[5];
    BossRoutineSlot overflow;
    BossFlashDisplay flash;
    u16 finished;
} BossPhaseSlots;

typedef struct {
    BossMovementSlots movement;
    BossPartDraw parts[20];
    BossAnimationSlots animations;
    BossRoutineSlot attacks[10];
    BossRoutineSlot attack_overflow;
    BossPhaseSlots phases;
} BossSlotStorage;

extern BossSlotStorage g_boss_slots;

#ifdef DDPDOJ_PC
static BossRoutine *boss_move_table;
static BossRoutine *boss_attack_table;
static BossRoutine *boss_animation_table;
static BossRoutine *boss_phase_table;
static bool boss_has_parts;
#define BOSS_ATTACK_ENABLED (boss_attack_table != NULL)

static inline void boss_bind_routine_tables(void)
{
    boss_move_table = (BossRoutine *)reg_a0;
    boss_attack_table = (BossRoutine *)reg_a1;
    boss_animation_table = (BossRoutine *)reg_a3;
    boss_phase_table = (BossRoutine *)reg_a4;
    boss_has_parts = reg_a2 != NULL;
    if (boss_move_table) {
        g_boss_slots.movement.current = 0xffff;
    }
    if (boss_has_parts) {
        BossRoutine *draw = (BossRoutine *)reg_a2;
        BossPartDraw *part = g_boss_slots.parts;
        for (unsigned i = 0; i < sizeof(g_boss_slots.parts) / sizeof(*part) && draw[i] != (BossRoutine)-1; ++i, ++part) {
            part->flags.h = 0x8000;
            u32 address = ARCADE_ADDRESS_ENCODE(draw[i]);
            part->draw_address[0] = (u16)(address >> 16);
            part->draw_address[1] = (u16)address;
        }
    }
}
#else
#define BOSS_ATTACK_ENABLED (g_boss_slots.animations.attack_table != 0)
#define boss_move_table ((BossRoutine *)g_boss_slots.movement.routine_table)
#define boss_animation_table ((BossRoutine *)g_boss_slots.animations.routine_table)
#define boss_attack_table ((BossRoutine *)g_boss_slots.animations.attack_table)
#define boss_phase_table ((BossRoutine *)g_boss_slots.phases.routine_table)
#define boss_has_parts (g_boss_slots.movement.part_draw_table != 0)

static inline void boss_bind_routine_tables(void)
{
    if (reg_a0 != 0) {
        g_boss_slots.movement.routine_table = (int)reg_a0;
        g_boss_slots.movement.current = 0xFFFF;
    }
    if (reg_a3 != 0) {
        g_boss_slots.animations.routine_table = (int)reg_a3;
    }
    if (reg_a1 != 0) {
        g_boss_slots.animations.attack_table = (s32)reg_a1;
    }
    if (reg_a2 != 0) {
        g_boss_slots.movement.part_draw_table = (u32)reg_a2;
        reg_a6 = (u8 *)g_boss_slots.parts;
copy_part_routine:
        reg_d0.w = *(u32 *)reg_a2;
        reg_a2 += 4;
        if (reg_d0.w != -1U) {
            ((BossPartDraw *)reg_a6)->flags.h = 0x8000;
            ((BossPartDraw *)reg_a6)->draw_address[0] = reg_d0.h[1];
            ((BossPartDraw *)reg_a6)->draw_address[1] = reg_d0.h[0];
            reg_a6 += sizeof(BossPartDraw);
            goto copy_part_routine;
        }
    }
    if (reg_a4 != 0) {
        g_boss_slots.phases.routine_table = (int)reg_a4;
    }
}
#endif

void boss_slots_init(void) {
    u8 *save_a0;
    u8 *save_a1;
    u8 *save_a2;
    u8 *save_a3;
    u8 *save_a4;
    u8 *save_a5;
    u8 *save_a6;
    u32 save_d0;
    u32 save_d1;
    u32 save_d2;
    u32 save_d3;
    u32 save_d4;
    u32 save_d5;
    u32 save_d6;
    u32 save_d7;

    save_d0 = reg_d0.w;
    save_d1 = reg_d1.w;
    save_d2 = reg_d2.w;
    save_d3 = reg_d3.w;
    save_d4 = reg_d4.w;
    save_d5 = reg_d5.w;
    save_d6 = reg_d6.w;
    save_d7 = reg_d7.w;
    save_a0 = reg_a0;
    save_a1 = reg_a1;
    save_a2 = reg_a2;
    save_a3 = reg_a3;
    save_a4 = reg_a4;
    save_a5 = reg_a5;
    save_a6 = reg_a6;
    memset(&g_boss_slots, 0, sizeof(g_boss_slots));
    boss_bind_routine_tables();
    reg_d0.w = save_d0;
    reg_d1.w = save_d1;
    reg_d2.w = save_d2;
    reg_d3.w = save_d3;
    reg_d4.w = save_d4;
    reg_d5.w = save_d5;
    reg_d6.w = save_d6;
    reg_d7.w = save_d7;
    reg_a0 = save_a0;
    reg_a1 = save_a1;
    reg_a2 = save_a2;
    reg_a3 = save_a3;
    reg_a4 = save_a4;
    reg_a5 = save_a5;
    reg_a6 = save_a6;
}


void boss_slots_end(void) {
    g_boss_slots.phases.finished = 1;
}

#pragma push
#pragma opt_propagation off
#pragma divbyzerocheck on
extern u8 g_setting_difficulty;
extern u16 g_rank;

void boss_level_get(void) {
    u8 val = g_setting_difficulty;
    s32 quotient;

    reg_d1.w = 0;
    reg_d0.h[0] = (u16)((s16)reg_d0.h[0] >> 2);
    reg_d2.h[0] = g_rank;
    reg_d1.h[0] = reg_d0.h[0];
    reg_tmp2.w = (u32)(s16)reg_d2.h[0];
    reg_d2.w = reg_tmp2.w;
    quotient = (s16)reg_d2.h[0] / (s16)reg_d1.h[0];
    reg_d1.b[0] = val;
    reg_d1.b[0] -= 1;
    reg_d0.w = 4;
    reg_d2.h[0] = (u16)quotient;
}
#pragma pop

typedef void (*Fn)();


extern u16 g_frame_mod2;
extern u16 g_p2_hyper_active;
extern u16 g_p1_hyper_active;
extern u16 g_enemies_stopped;
extern u16 g_true_last_boss;

void boss_slots_run(void) {
    u32 temp_s0;
    u8 *temp_s1;
    u32 temp_v0;

    cond_flag = 0;
    if (g_boss_slots.phases.finished != 0) {
        cond_flag = 1;
        return;
    }
    if (g_enemies_stopped == 0) {
        boss_slots_step();
        if (!(g_boss_presence_flags.b[1] & 0x40) && (g_boss_presence_flags.b[1] & 0x10)) {
            reg_d0.h[0] = g_p1_hyper_active;
            temp_v0 = reg_d0.h[0] | g_p2_hyper_active;
            reg_d0.h[0] = temp_v0;
            if ((temp_v0 & 0xFFFF) && (0 <= (s16)g_true_last_boss) && (g_frame_mod2 != 0)) {
                boss_slots_step();
            }
        }
    }
    if (boss_has_parts) {
        reg_a4 = (u8 *)g_boss_slots.parts;
        reg_d7.h[0] = 0x13;
        do {
            temp_s1 = (u8 *)(reg_a4);
            if ((0 > (s64)((BossPartDraw *)temp_s1)->flags.sh) && (((BossPartDraw *)temp_s1)->flags.b[0] & 1)) {
                reg_tmp.h[1] = ((BossPartDraw *)temp_s1)->draw_address[0];
                reg_tmp.h[0] = ((BossPartDraw *)temp_s1)->draw_address[1];
                reg_a3 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
                reg_call_target = (Fn)reg_a3;
                temp_s0 = reg_d7.w;
                reg_call_target();
                reg_a4 = temp_s1;
                reg_d7.w = temp_s0;
            }
            reg_a4 += sizeof(BossPartDraw);
        } while ((s16)(--reg_d7.h[0]) >= 0);
    }
    boss_flash_update();
    cond_flag = 0;
}


void boss_slots_step(void) {
    u32 t1;
    u32 t2;
    u32 t3;

    if (boss_phase_table) {
        reg_a4 = (u8 *)(g_boss_slots.phases.active);
        reg_d7.w = 4;
        do {
            reg_d0.h[0] = *(u16 *)reg_a4;
            if (reg_d0.h[0] != 0) {
                reg_d0.h[0] &= 0xFF;
                reg_d0.h[0] *= 8;
                reg_tmp.b[0] = *(u8 *)(reg_a4 + 1);
                *(u8 *)(reg_a4 + 1) |= 1;
                if (reg_tmp.b[0] & 1) {
                    reg_d0.h[0] += 4;
                }
                reg_a0 = (u8 *)boss_phase_table;
                reg_a0 += reg_d0.h[0] * (sizeof(BossRoutine) / 4);
                reg_a0 = (u8 *)*(BossRoutine *)reg_a0;
                reg_call_target = (Fn)(reg_a0);
                t1 = reg_d7.w;
                reg_call_target();
                reg_d7.w = t1;
            }
            reg_a4 += sizeof(BossRoutineSlot);
        } while ((s16)(--reg_d7.h[0]) >= 0);
    }
    if (boss_move_table) {
        if (g_boss_slots.movement.pending != 0) {
            g_boss_slots.movement.pending = 0;
            reg_a0 = (u8 *)g_boss_slots.movement.pending_data;
            g_boss_slots.movement.entry_offset = 0;
            reg_a1 = (u8 *)(g_boss_slots.movement.running_data);
            reg_d0.h[0] = MAIN_OR_DEATH_LABEL(0xF, 0x1F);
            g_boss_slots.movement.current = g_boss_slots.movement.requested;
            do {
                *(u16 *)reg_a1 = (u16) *(u16 *)reg_a0;
                reg_a0 += 2;
                reg_a1 += 2;
            } while ((s16)(--reg_d0.h[0]) >= 0);
        }
        reg_a0 = (u8 *)boss_move_table;
        reg_d0.h[0] = g_boss_slots.movement.current;
        if ((s16)(reg_d0.h[0]) != -1) {
            reg_d0.h[0] *= 8;
            reg_d0.h[0] += g_boss_slots.movement.entry_offset;
            reg_a0 += reg_d0.h[0] * (sizeof(BossRoutine) / 4);
            reg_a0 = (u8 *)*(BossRoutine *)reg_a0;
            reg_a4 = (u8 *)g_boss_slots.movement.running_data;
            reg_call_target = (Fn)(reg_a0);
            reg_call_target();
            if (g_boss_slots.movement.entry_offset == 0) {
                g_boss_slots.movement.entry_offset += 4;
            }
        }
    }
    if (BOSS_ATTACK_ENABLED) {
        reg_a4 = (u8 *)(g_boss_slots.attacks);
        reg_d7.w = 9;
        do {
            reg_d0.h[0] = *(u16 *)reg_a4;
            if (reg_d0.h[0] != 0) {
                reg_d0.h[0] &= 0xFF;
                reg_d0.h[0] *= 8;
                reg_tmp.b[0] = *(u8 *)(reg_a4 + 1);
                *(u8 *)(reg_a4 + 1) |= 1;
                if (reg_tmp.b[0] & 1) {
                    reg_d0.h[0] += 4;
                }
                if (!(*(u8 *)(reg_a4 + 1) & 2)) {
                    reg_a0 = (u8 *)boss_attack_table;
                    reg_a0 += reg_d0.h[0] * (sizeof(BossRoutine) / 4);
                    reg_a0 = (u8 *)*(BossRoutine *)reg_a0;
                    reg_call_target = (Fn)(reg_a0);
                    t2 = reg_d7.w;
                    reg_call_target();
                    reg_d7.w = t2;
                }
            }
            reg_a4 += sizeof(BossRoutineSlot);
        } while ((s16)(--reg_d7.h[0]) >= 0);
    }
    if (boss_animation_table) {
        reg_a4 = (u8 *)(g_boss_slots.animations.active);
        reg_d7.w = 9;
        do {
            reg_d0.h[0] = *(u16 *)reg_a4;
            if (reg_d0.h[0] != 0) {
                reg_d0.h[0] &= 0xFF;
                reg_d0.h[0] *= 8;
                reg_tmp.b[0] = *(u8 *)(reg_a4 + 1);
                *(u8 *)(reg_a4 + 1) |= 1;
                if (reg_tmp.b[0] & 1) {
                    reg_d0.h[0] += 4;
                }
                reg_a0 = (u8 *)boss_animation_table;
                reg_a0 += reg_d0.h[0] * (sizeof(BossRoutine) / 4);
                reg_a0 = (u8 *)*(BossRoutine *)reg_a0;
                reg_call_target = (Fn)(reg_a0);
                t3 = reg_d7.w;
                reg_call_target();
                reg_d7.w = t3;
            }
            reg_a4 += sizeof(BossRoutineSlot);
        } while ((s16)(--reg_d7.h[0]) >= 0);
    }
}


void boss_phase_start(void) {
    s32 d0 = reg_d0.w;
    s32 d1 = reg_d1.w;
    u32 tmp;

    reg_a0 = (u8 *)g_boss_slots.phases.active;
    reg_d1.w = 4;
find_free_phase:
    if (*(s16 *) reg_a0 != 0) goto advance_phase;
    reg_d0.h[0] |= 0x8000;
    *(s16 *) reg_a0 = reg_d0.h[0];
    reg_d1.w = d1;
    reg_d0.w = d0;
    return;
advance_phase:
    reg_a0 += sizeof(BossRoutineSlot);
    tmp = reg_d1.h[0] - 1;
    reg_d1.h[0] = tmp;
    if (((s64) ((s64) (u16) tmp << 0x30) >> 0x30) >= 0) goto find_free_phase;
    reg_a0 = (u8 *) &g_boss_slots.phases.overflow;
    reg_d1.w = d1;
    reg_d0.w = d0;
}

void boss_phase_running(void) {
    u8 *a0;
    s32 d0;
    s32 d1;
    s32 d2;
    u32 tmp;

    d1 = reg_d1.w;
    a0 = reg_a0;
    d0 = reg_d0.w;
    d2 = reg_d2.w;
    reg_a0 = ((u8 *)&g_boss_slots.phases + sizeof(u32));
    reg_d1.w = 5;
find_phase:
    reg_d2.h[0] = *(u16 *) reg_a0;
    if (reg_d2.h[0] == 0) goto advance_phase;
    reg_d2.h[0] &= 0xFF;
    if (reg_d0.h[0] != reg_d2.h[0]) goto advance_phase;
    reg_d0.w = d0;
    reg_d1.w = d1;
    reg_d2.w = d2;
    reg_a0 = a0;
    cond_flag = 1;
    return;
advance_phase:
    reg_a0 += sizeof(BossRoutineSlot);
    tmp = reg_d1.h[0] - 1;
    reg_d1.h[0] = tmp;
    if (((s64) ((s64) (u16) tmp << 0x30) >> 0x30) >= 0) goto find_phase;
    reg_d0.w = d0;
    reg_d1.w = d1;
    reg_d2.w = d2;
    reg_a0 = a0;
    cond_flag = 0;
}

void boss_phase_stop(void) {
    u8 *a0;
    s32 d0;
    s32 d1;
    s32 d2;
    u32 tmp;

    d1 = reg_d1.w;
    a0 = reg_a0;
    d0 = reg_d0.w;
    d2 = reg_d2.w;
    reg_a0 = (u8 *) g_boss_slots.phases.active;
    reg_d1.w = 4;
find_phase_to_stop:
    reg_d2.h[0] = *(u16 *) reg_a0;
    if (reg_d2.h[0] == 0) goto advance_phase;
    reg_d2.h[0] &= 0xFF;
    if (reg_d0.h[0] != reg_d2.h[0]) goto advance_phase;
    *(u16 *) reg_a0 = 0;
advance_phase:
    reg_a0 += sizeof(BossRoutineSlot);
    tmp = reg_d1.h[0] - 1;
    reg_d1.h[0] = tmp;
    if (((s64) ((s64) (u16) tmp << 0x30) >> 0x30) >= 0) goto find_phase_to_stop;
    reg_d0.w = d0;
    reg_d1.w = d1;
    reg_d2.w = d2;
    reg_a0 = a0;
}

void boss_phase_stop_all(void)
{
  s16 *savedAddressRegister;
  u32 savedDataRegister;
  s16 *firstEntry;
  savedDataRegister = reg_d0.w;
  firstEntry = ((s16 *)g_boss_slots.phases.active);
  savedAddressRegister = ((s16 *)reg_a0);
  reg_d0.w = 4;
  if (reg_d0.w && reg_d0.w)
  {
  }
  (*(s16 **)&reg_a0) = firstEntry;
  do
  {
    *(*(s16 **)&reg_a0) = 0;
    (*(s16 **)&reg_a0) += 0x10;
  }
  while (((s16) (--reg_d0.h[0])) >= 0);
  (*(s16 **)&reg_a0) = savedAddressRegister;
  reg_d0.w = savedDataRegister;
}

void boss_movement_stop(void) {
    g_boss_slots.movement.current = 0xFFFF;
}

void boss_movement_current(void) {
    *(u16 *)&reg_d0 = g_boss_slots.movement.current;
}


void boss_movement_start(void) {
    g_boss_slots.movement.pending = 1;
    reg_a0 = (u8 *)g_boss_slots.movement.pending_data;
    g_boss_slots.movement.requested = reg_d0.h[0];
}

void boss_part_show(void) {
    u8 *savedAddress;
    u32 savedData;

    savedData = reg_d0.w;
    savedAddress = reg_a0;
    reg_a0 = (u8 *)g_boss_slots.parts;
    reg_d0.h[0] *= 8;
    reg_a0 += reg_d0.h[0];
    *(s16 *)reg_a0 |= 1;
    reg_a0 = savedAddress;
    reg_d0.w = savedData;
}


void boss_part_show_all(void)
{
    s16 *savedAddress;
    u32 savedData;
    s16 *table;

    savedData = reg_d0.w;
    table = ((s16 *)g_boss_slots.parts);
    savedAddress = ((s16 *)reg_a0);
    (*(s16 **)&reg_a0) = table;
    reg_d0.h[0] = 0x13;

    do {
        s16 flags = *((s16 *)reg_a0);

        if (0 > (s64)flags) {
            *(*(s16 **)&reg_a0) = flags | 1;
        }
        (*(s16 **)&reg_a0) += 4;
    } while ((s16)(--reg_d0.h[0]) >= 0);

    (*(s16 **)&reg_a0) = savedAddress;
    reg_d0.w = savedData;
}

void boss_part_hide_all(void)
{
    s16 *savedAddressRegister;
    u32 savedDataRegister;
    s32 entryFlags;

    savedDataRegister = reg_d0.w;
    savedAddressRegister = ((s16 *)reg_a0);
    (*(s16 **)&reg_a0) = ((s16 *)g_boss_slots.parts);
    reg_d0.h[0] = 0x13;

    do {
        entryFlags = *((s16 *)reg_a0);
        if (0 <= entryFlags) {
            goto nextEntry;
        }
        *(*(s16 **)&reg_a0) = entryFlags & ~1;

    nextEntry:
        (*(s16 **)&reg_a0) += 4;
    } while ((s16)(--reg_d0.h[0]) >= 0);

    (*(s16 **)&reg_a0) = savedAddressRegister;
    reg_d0.w = savedDataRegister;
}

void boss_part_hide(void)
{
  u8 *savedAddress;
  int new_var;
  u32 savedData;
  unsigned int new_var2;
  new_var2 = reg_d0.w;
  savedAddress = reg_a0;
  reg_a0 = (u8 *)g_boss_slots.parts;
  reg_d0.h[0] *= 8;
  new_var = 0;
  reg_a0 += reg_d0.h[new_var];
  *((s16 *) reg_a0) &= ~1;
  reg_a0 = savedAddress;
  reg_d0.w = new_var2;
}


void boss_animation_start(void) {
    u32 t1;
    u32 t2;
    u32 s0;
    u32 saved;
    u32 s2;

    s0 = reg_d0.w;
    saved = reg_d1.w;
    s2 = reg_d2.w;
    reg_a0 = (u8 *)(g_boss_slots.animations.active);
    reg_d1.w = 9;
loop_1:
    reg_d2.h[0] = *(u16 *)reg_a0;
    if (reg_d2.h[0] == 0) {
        goto block_7;
    }
    reg_d2.h[0] &= 0xFF;
    if (reg_d0.h[0] == reg_d2.h[0]) {
        goto block_8;
    }
    reg_a0 += sizeof(BossRoutineSlot);
    t1 = reg_d1.h[0] - 1;
    reg_d1.h[0] = t1;
    if (((s64) ((s64) (t1 & 0xFFFF) << 0x30) >> 0x30) >= 0) {
        goto loop_1;
    }
    reg_a0 = (u8 *)(g_boss_slots.animations.active);
    reg_d1.w = 9;
block_5:
    if ((s16) *(u16 *)reg_a0 != 0) {
        goto block_7;
    }
    reg_d0.h[0] |= 0x8000;
    *(u16 *)reg_a0 = reg_d0.h[0];
    reg_d0.w = s0;
    reg_d1.w = saved;
    reg_d2.w = s2;
    return;
block_7:
    reg_a0 += sizeof(BossRoutineSlot);
    t2 = reg_d1.h[0] - 1;
    reg_d1.h[0] = t2;
    if (((s64) ((s64) (t2 & 0xFFFF) << 0x30) >> 0x30) >= 0) {
        goto block_5;
    }
block_8:
    reg_d0.w = s0;
    reg_d1.w = saved;
    reg_d2.w = s2;
    reg_a0 = (u8 *)(&g_boss_slots.animations.overflow);
    return;
}

void boss_animation_running(void) {
    u8 *a0;
    s32 d0;
    s32 d1;
    s32 d2;
    u32 tmp;

    d1 = reg_d1.w;
    a0 = reg_a0;
    d0 = reg_d0.w;
    d2 = reg_d2.w;
    reg_a0 = (u8 *) g_boss_slots.animations.active;
    reg_d1.w = 9;
find_animation:
    reg_d2.h[0] = *(u16 *) reg_a0;
    if (reg_d2.h[0] == 0) goto advance_animation;
    reg_d2.h[0] &= 0xFF;
    if (reg_d0.h[0] != reg_d2.h[0]) goto advance_animation;
    reg_d0.w = d0;
    reg_d1.w = d1;
    reg_d2.w = d2;
    reg_a0 = a0;
    cond_flag = 1;
    return;
advance_animation:
    reg_a0 += sizeof(BossRoutineSlot);
    tmp = reg_d1.h[0] - 1;
    reg_d1.h[0] = tmp;
    if (((s64) ((s64) (u16) tmp << 0x30) >> 0x30) >= 0) goto find_animation;
    reg_d0.w = d0;
    reg_d1.w = d1;
    reg_d2.w = d2;
    reg_a0 = a0;
    cond_flag = 0;
}

void boss_animation_stop(void) {
    u8 *a0;
    s32 d0;
    s32 d1;
    s32 d2;
    u32 tmp;

    d1 = reg_d1.w;
    a0 = reg_a0;
    d0 = reg_d0.w;
    d2 = reg_d2.w;
    reg_a0 = (u8 *) g_boss_slots.animations.active;
    reg_d1.w = 9;
find_animation_to_stop:
    reg_d2.h[0] = *(u16 *) reg_a0;
    if (reg_d2.h[0] == 0) goto advance_animation;
    reg_d2.h[0] &= 0xFF;
    if (reg_d0.h[0] != reg_d2.h[0]) goto advance_animation;
    *(u16 *) reg_a0 = 0;
advance_animation:
    reg_a0 += sizeof(BossRoutineSlot);
    tmp = reg_d1.h[0] - 1;
    reg_d1.h[0] = tmp;
    if (((s64) ((s64) (u16) tmp << 0x30) >> 0x30) >= 0) goto find_animation_to_stop;
    reg_d0.w = d0;
    reg_d1.w = d1;
    reg_d2.w = d2;
    reg_a0 = a0;
}


void boss_attack_start(void) {
    s32 d0 = reg_d0.w;
    s32 d1 = reg_d1.w;
    u32 tmp;

    reg_a0 = (u8 *)g_boss_slots.attacks;
    reg_d1.w = 9;
find_free_attack:
    if (*(s16 *) reg_a0 != 0) goto advance_attack;
    reg_d0.h[0] |= 0x8000;
    *(s16 *) reg_a0 = reg_d0.h[0];
    reg_d1.w = d1;
    reg_d0.w = d0;
    return;
advance_attack:
    reg_a0 += sizeof(BossRoutineSlot);
    tmp = reg_d1.h[0] - 1;
    reg_d1.h[0] = tmp;
    if (((s64) ((s64) (u16) tmp << 0x30) >> 0x30) >= 0) goto find_free_attack;
    reg_a0 = (u8 *) &g_boss_slots.attack_overflow;
    reg_d1.w = d1;
    reg_d0.w = d0;
}

void boss_attack_running(void) {
    u8 *a0;
    s32 d0;
    s32 d1;
    s32 d2;
    u32 tmp;

    d1 = reg_d1.w;
    a0 = reg_a0;
    d0 = reg_d0.w;
    d2 = reg_d2.w;
    reg_a0 = (u8 *) g_boss_slots.attacks;
    reg_d1.w = 9;
find_attack:
    reg_d2.h[0] = *(u16 *) reg_a0;
    if (reg_d2.h[0] == 0) goto advance_attack;
    reg_d2.h[0] &= 0xFF;
    if (reg_d0.h[0] != reg_d2.h[0]) goto advance_attack;
    reg_d0.w = d0;
    reg_d1.w = d1;
    reg_d2.w = d2;
    reg_a0 = a0;
    cond_flag = 1;
    return;
advance_attack:
    reg_a0 += sizeof(BossRoutineSlot);
    tmp = reg_d1.h[0] - 1;
    reg_d1.h[0] = tmp;
    if (((s64) ((s64) (u16) tmp << 0x30) >> 0x30) >= 0) goto find_attack;
    reg_d0.w = d0;
    reg_d1.w = d1;
    reg_d2.w = d2;
    reg_a0 = a0;
    cond_flag = 0;
}

void boss_attack_stop(void) {
    u8 *a0;
    s32 d0;
    s32 d1;
    s32 d2;
    u32 tmp;

    d1 = reg_d1.w;
    a0 = reg_a0;
    d0 = reg_d0.w;
    d2 = reg_d2.w;
    reg_a0 = (u8 *) g_boss_slots.attacks;
    reg_d1.w = 9;
find_attack_to_stop:
    reg_d2.h[0] = *(u16 *) reg_a0;
    if (reg_d2.h[0] == 0) goto advance_attack;
    reg_d2.h[0] &= 0xFF;
    if (reg_d0.h[0] != reg_d2.h[0]) goto advance_attack;
    *(u16 *) reg_a0 = 0;
advance_attack:
    reg_a0 += sizeof(BossRoutineSlot);
    tmp = reg_d1.h[0] - 1;
    reg_d1.h[0] = tmp;
    if (((s64) ((s64) (u16) tmp << 0x30) >> 0x30) >= 0) goto find_attack_to_stop;
    reg_d0.w = d0;
    reg_d1.w = d1;
    reg_d2.w = d2;
    reg_a0 = a0;
}

void boss_attack_stop_all(void)
{
    s16 *savedAddressRegister;
    u32 savedDataRegister;

    savedDataRegister = reg_d0.w;
    savedAddressRegister = ((s16 *)reg_a0);
    (*(s16 **)&reg_a0) = ((s16 *)g_boss_slots.attacks);
    reg_d0.w = 9;

    do {
        *(*(s16 **)&reg_a0) = 0;
        (*(s16 **)&reg_a0) += 0x10;
    } while ((s16)(--reg_d0.h[0]) >= 0);

    (*(s16 **)&reg_a0) = savedAddressRegister;
    reg_d0.w = savedDataRegister;
}

void boss_flash_start(void) {
    g_boss_slots.phases.flash.attributes = reg_d0.h[0];
    g_boss_slots.phases.flash.state = 1;
    g_boss_slots.phases.flash.position = 0x1C00;
    g_boss_slots.phases.flash.size = 1;
}


void boss_flash_running(void) {
    if (g_boss_slots.phases.flash.state == 0) {
        cond_flag = 0;
        return;
    }
    cond_flag = 1;
}

s32 sprite_draw_with_warning_keep();
void boss_flash_update(void) {
    if (g_boss_slots.phases.flash.state == 0) return;
    if (g_boss_slots.phases.flash.state != 2) goto expand_flash;
    g_boss_slots.phases.flash.hold_frames -= 1;
    if (g_boss_slots.phases.flash.hold_frames != 0) goto expand_flash;
    g_boss_slots.phases.flash.state = 0;
expand_flash:
    if (g_boss_slots.phases.flash.state != 1) goto draw_flash;
    g_boss_slots.phases.flash.size += 0x20;
    g_boss_slots.phases.flash.position -= 0x400;
    if ((s16) g_boss_slots.phases.flash.position >= 0) goto draw_flash;
    g_boss_slots.phases.flash.position = 0;
    g_boss_slots.phases.flash.size = 0xE0;
    g_boss_slots.phases.flash.state = 2;
    g_boss_slots.phases.flash.hold_frames = 1;
draw_flash:
    reg_d1.w = 0;
    reg_d1.h[0] = g_boss_slots.phases.flash.position;
    reg_d3.h[0] = 0x3800;
    reg_d3.h[0] |= g_boss_slots.phases.flash.size;
    reg_d2.w = 0x10AA;
    reg_d4.h[0] = g_boss_slots.phases.flash.attributes;
    sprite_draw_with_warning_keep();
}

BossSlotStorage g_boss_slots __attribute__((aligned(16)));

#include "layout_check.h"
#include "pc_frame_regions.h"

LAYOUT_ASSERT(sizeof(BossRoutineSlot) == 0x20, "boss routine slot stride");
LAYOUT_ASSERT(sizeof(BossPartDraw) == 8, "boss draw slot stride");
LAYOUT_ASSERT(sizeof(BossAnimationSlots) == 0x170, "animation state save region");
LAYOUT_ASSERT(sizeof(BossPhaseSlots) == 0xd0, "phase state save region");
LAYOUT_ASSERT(LAYOUT_OFFSET(BossPhaseSlots, flash) == 0xc4, "boss flash offset");
LAYOUT_ASSERT(sizeof(BossSlotStorage) == MAIN_OR_DEATH_LABEL(0x490, 0x4d0), "boss state clear size");

PC_FRAME_GROUP(pc_boss_regions)
    PC_FRAME_POINTER(boss_move_table)
    PC_FRAME_POINTER(boss_attack_table)
    PC_FRAME_POINTER(boss_animation_table)
    PC_FRAME_POINTER(boss_phase_table)
    PC_FRAME_REGION(boss_has_parts)
    PC_FRAME_REGION(g_boss_slots.animations)
    PC_FRAME_REGION(g_boss_slots.phases)
    PC_FRAME_REGION(g_boss_slots.movement)
    PC_FRAME_REGION(g_boss_slots.parts)
    PC_FRAME_REGION(g_boss_slots.attacks)
    PC_FRAME_REGION(g_boss_slots.attack_overflow)
PC_FRAME_GROUP_END
