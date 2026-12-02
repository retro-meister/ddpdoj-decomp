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

extern BulletPresetTable g_bullet_presets;
extern PackedGameAddress g_bullet_setup_addresses[BULLET_ADDRESS_CAPACITY];

#endif
