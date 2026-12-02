#ifndef DDPDOJ_MOUNTED_TANK_H
#define DDPDOJ_MOUNTED_TANK_H

#include "ground_enemy_data.h"

typedef struct {
    GroundEntityInit body;
    u16 flags;
    u8 turn_interval, turn_countdown;
    u8 fire_interval, other_21; /* 0x21 */
    u8 burst_shots, burst_left;
    u16 smoke_frame;
    /* 0x26 */ u8 other_26;
    u8 fire_countdown;
    PackedGameAddress draw_body, draw_turret;
    u8 hit_palette, palette;
    s16 mount_y, mount_x;
    /* 0x36 */ u8 other_36;
    u8 turret_dir;
} MountedTankSetup;

typedef struct {
    PackedGameAddress frames[3];
    /* 0x0C */ u16 unused_0C[6];
} MountedTankSmokeChoices;

typedef struct {
    s16 offset_y, offset_x;
    u16 look, attributes;
} MountedTankSmokeSprite;

extern MountedTankSetup mounted_tank_a_setup, mounted_tank_b_setup;
extern EnemyStagePalettes mounted_tank_b_stage_palettes;
extern MountedTankSmokeChoices mounted_tank_smoke_choices;
extern MountedTankSmokeSprite mounted_tank_smoke_sprite;
extern GroundSpriteFrame mounted_tank_smoke_frames[3][4];

#endif
