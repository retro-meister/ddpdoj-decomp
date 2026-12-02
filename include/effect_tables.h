#ifndef DDPDOJ_EFFECT_TABLES_H
#define DDPDOJ_EFFECT_TABLES_H

#include "game_address.h"
#include "entity.h"

typedef struct {
    Entity entity;
    Field16 direction;
    u16 draw_delay, layer_offset;
    Field16 initial_speed;
    /* 0x28 */ u16 other_28[12];
} DebrisSlot;

typedef struct {
    u16 active_count;
    /* 0x02 */ u16 unused_02[7];
} DebrisCounts;

typedef struct {
    DebrisSlot slots[20];
    DebrisCounts counts;
} DebrisPool;

extern DebrisPool g_debris_pool;

#ifdef DDPDOJ_PC
_Static_assert(sizeof(DebrisSlot) == 0x40, "debris slot stride");
_Static_assert(sizeof(DebrisPool) == 0x510, "debris pool savestate size");
#endif

typedef void (*EffectRoutine)(void);

typedef struct {
    u16 offset_y, offset_x, look;
    PackedGameAddress frames;
    u16 direction, lifetime, last_frame_offset;
} DebrisSpawnParameters;

typedef struct {
    struct { u16 draw, sprite; } frames[32];
    DebrisSpawnParameters spawn;
} DebrisAnimation;

#ifdef DDPDOJ_PC
_Static_assert(sizeof(DebrisAnimation) == 0x90, "debris animation and spawn parameters");
#endif

extern DebrisAnimation debris_pattern_0;
extern DebrisAnimation debris_pattern_1;
extern DebrisAnimation debris_pattern_2;
extern DebrisAnimation debris_pattern_3;
extern DebrisAnimation debris_pattern_4;

extern EffectRoutine debris_draw_layers[8];
extern u16 debris_direction_offsets[288];
extern EffectRoutine debris_motion_initializers[8];
extern PackedGameAddress debris_random_frames[4];
extern DebrisSpawnParameters *debris_spawn_parameters[8];
#endif
