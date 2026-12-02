#ifndef DDPDOJ_BULLET_PRESET_H
#define DDPDOJ_BULLET_PRESET_H

#include "game_address.h"

#ifdef DEATH_LABEL
enum { BULLET_PRESET_COUNT = 37, BULLET_ADDRESS_CAPACITY = 40 };
#else
enum { BULLET_PRESET_COUNT = 36, BULLET_ADDRESS_CAPACITY = 36 };
#endif

typedef struct {
    u16 use_cancel_sprite;
    u16 flags;
    s16 offset_y, offset_x;
    u16 draw, sprite, look;
    u16 attributes;
    u16 base_speed;
    u16 run_setup;
} BulletSpawnPreset;

typedef struct {
    PackedGameAddress addresses[BULLET_ADDRESS_CAPACITY];
    BulletSpawnPreset presets[BULLET_PRESET_COUNT];
#ifdef DEATH_LABEL
    /* 0x384 */ u16 unused_384[6];
#endif
} BulletPresetTable;

typedef struct {
    u16 draw, sprite;
} BulletSpriteFrame;

typedef struct {
    s16 dx, dy;
    BulletSpriteFrame frame;
    u16 flip;
    /* 0x0A */ u16 unread_0A;
} BulletDirectionStep;

typedef struct {
    u16 frame_list_offset;
    /* 0x02 */ u16 unread_02[3];
} BulletFrameSelection;

typedef struct {
    PackedGameAddress routine;
    /* 0x04 */ u16 unread_04[2];
} BulletOctantTransform;

typedef struct {
    PackedGameAddress small_frame_lists[12];
    BulletSpriteFrame small_frames[9][4];
    BulletFrameSelection direction_selections[32];
    BulletSpriteFrame tall_directions[12];
    PackedGameAddress alternate_frame_lists[12];
    BulletSpriteFrame alternate_frames[8][4];
    BulletSpriteFrame small_directions[12];
    BulletSpriteFrame cycling_frames[8];
    u16 direction_frame_offsets[32];
    u16 direction_flip[32];
    BulletDirectionStep direction_steps[32];
    BulletOctantTransform velocity_octants[8];
} BulletMotionTables;

extern u16 g_bullet_quadrant_offsets[288];
#ifndef DEATH_LABEL
extern s16 g_boss_bullet_slowdown_thresholds[8];
#endif

extern PackedGameAddress g_bullet_move_addresses[BULLET_ADDRESS_CAPACITY];
extern BulletMotionTables g_bullet_motion;
extern BulletPresetTable g_bullet_presets;
extern PackedGameAddress g_bullet_setup_addresses[BULLET_ADDRESS_CAPACITY];

#endif
