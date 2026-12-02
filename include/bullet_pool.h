#ifndef DDPDOJ_BULLET_POOL_H
#define DDPDOJ_BULLET_POOL_H

#include "entity.h"

typedef struct {
    Entity entity;
    Field16 velocity_x;
    u16 motion_case[2];
    /* 0x26 */ u16 other_26[13];
} EnemyBulletSlot;

typedef struct {
    u16 alive, motion_phase;
    u16 cancel_frames, cancel_kind;
    u16 limit_raised_1, limit_raised_2;
    u16 limit_raised_3, clear_request;
} EnemyBulletControls;

typedef struct {
#ifdef DEATH_LABEL
    EnemyBulletSlot slots[1050];
#else
    EnemyBulletSlot slots[210];
#endif
    EnemyBulletControls control;
} SavedEnemyBullets;

typedef struct {
    SavedEnemyBullets saved;
    u8 *sprite_cursor;
    u8 unused_cursor_tail[16 - sizeof(u8 *)];
} EnemyBulletPool;

extern EnemyBulletPool g_enemy_bullets;

#ifdef DDPDOJ_PC
#include <stddef.h>
_Static_assert(sizeof(EnemyBulletSlot) == 0x40, "enemy bullet stride");
_Static_assert(sizeof(EnemyBulletControls) == 0x10, "bullet control region size");
#ifdef DEATH_LABEL
_Static_assert(offsetof(EnemyBulletPool, sprite_cursor) == 0x10690, "Death Label bullet savestate region");
#else
_Static_assert(offsetof(EnemyBulletPool, sprite_cursor) == 0x3490, "Main bullet savestate region");
#endif
#endif

#endif
