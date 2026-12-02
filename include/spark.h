#ifndef DDPDOJ_SPARK_H
#define DDPDOJ_SPARK_H

#include "entity.h"
#include "game_address.h"

typedef struct {
    u16 y, x;
    u16 draw, sprite, look, attributes;
    /* 0x0C */ u16 unused_0C;
    FrameTimer animation_timer;
    u16 frame_offset;
    PackedGameAddress frames;
    FrameTimer delay;
    u16 velocity_y, velocity_x;
    /* 0x1C */ u16 unused_1C;
} SparkMotion;

typedef struct {
    u16 flags;
    u16 update_mode;
    SparkMotion motion;
} Spark;

typedef struct {
    Spark player_slots[2][30];
    u16 active_count;
    u16 sprite_budget;
    /* 0x7FC */ u16 unused_7FC[2];
} SparkPool;

extern SparkPool g_sparks;

#ifdef DDPDOJ_PC
#include <stddef.h>
_Static_assert(sizeof(Spark) == 0x22, "spark slot stride");
_Static_assert(offsetof(SparkPool, active_count) == 0x7F8, "spark count follows both players");
_Static_assert(sizeof(SparkPool) == 0x800, "spark savestate region size");
#endif

#endif
