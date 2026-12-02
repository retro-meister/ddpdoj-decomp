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
#include "pc_arcade_address.h"

static inline u16 enemy_animation_definition_offset(u16 offset)
{
    unsigned index = offset / 4;
    if (offset % 4 || index >= sizeof(g_enemy_animation_tables.definitions) / sizeof(u8 *) ||
        !g_enemy_animation_tables.definitions[index]) {
        pc_arcade_address_invalid(offset);
    }
    return offset;
}

static inline u16 enemy_animation_draw_offset(u16 offset)
{
    if (offset % 4 || offset / 4 >= sizeof(g_enemy_animation_tables.draw) / sizeof(g_enemy_animation_tables.draw[0])) {
        pc_arcade_address_invalid(offset);
    }
    return offset;
}
#else
#define enemy_animation_definition_offset(offset) (offset)
#define enemy_animation_draw_offset(offset) (offset)
#endif

#endif
