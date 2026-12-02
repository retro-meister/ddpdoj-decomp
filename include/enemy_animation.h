#ifndef DDPDOJ_ENEMY_ANIMATION_H
#define DDPDOJ_ENEMY_ANIMATION_H

#include "types.h"

typedef struct {
    u16 flags;
    s16 offset_y, offset_x;
    u16 look;
    u16 frame_attributes;
    u16 restart_delay;
    u16 initial_frame_offset;
    /* 0x0E */ u16 unread_0E;
} EnemyAnimationSetup;

typedef struct {
    u16 draw, sprite;
} EnemyAnimationFrame;

typedef void (*EnemyAnimationDraw)(void);

typedef struct {
    EnemyAnimationDraw draw[6];
    EnemyAnimationSetup tank_small;
    /* 0x10 from the first setup */ u16 unread_10[4];
    EnemyAnimationFrame tank_small_frames[4];
    EnemyAnimationSetup tank_medium;
    EnemyAnimationFrame tank_medium_frames[4];
    EnemyAnimationSetup tank_large;
    EnemyAnimationFrame tank_large_frames[8];
    EnemyAnimationSetup midboss_small;
    EnemyAnimationFrame midboss_small_frames[4];
    EnemyAnimationSetup midboss_medium;
    EnemyAnimationFrame midboss_medium_frames[4];
    EnemyAnimationSetup midboss_large;
    EnemyAnimationFrame midboss_large_frames[8];
    EnemyAnimationSetup parent_layer[6];
    u8 *definitions[20];
} EnemyAnimationTables;

extern u16 empty_enemy_animation_definitions[2][2];
extern u16 tank_damage_small_medium[];
extern u16 tank_damage_small_medium_large[];
extern u16 midboss_damage_small_medium_large[];

extern EnemyAnimationTables g_enemy_animation_tables;

/* Script offsets address four-byte PS2 pointer slots. */
#ifdef DDPDOJ_PC
u16 enemy_animation_definition_offset(u16 offset);
u16 enemy_animation_draw_offset(u16 offset);
#else
#define enemy_animation_definition_offset(offset) (offset)
#define enemy_animation_draw_offset(offset) (offset)
#endif

#endif
