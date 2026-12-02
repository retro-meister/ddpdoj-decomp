#ifndef DDPDOJ_MID_ENEMY_DATA_H
#define DDPDOJ_MID_ENEMY_DATA_H

#include "ground_enemy_data.h"

typedef struct {
    u16 hp;
    s16 offset_y, offset_x;
    u16 draw_layer;
    u16 flip;
    PackedGameAddress script;
} EnemyDamageTrigger;

typedef struct {
    s8 normal, hit;
} EnemyPalettePair;

typedef struct {
    EnemyPalettePair stage[5];
    /* 0x0A */ u16 unused_0A[7];
} EnemyStagePalettes;

typedef struct {
    GroundEntityInit entities[2];
    EnemyDamageTrigger damage[4];
    u16 end_hp;
    /* 0x72 */ u16 unused_72[3];
} MidFlyerASetup;

extern MidFlyerASetup mid_flyer_a_damage_setup;
extern EnemyStagePalettes mid_flyer_b_stage_palettes;

typedef struct {
    GroundEntityInit entities[2];
    EnemyDamageTrigger damage[4];
    u16 end_hp;
    /* 0x72 */ u16 unused_72[7];
} MidFlyerBSetup;

extern MidFlyerBSetup mid_flyer_b_damage_setup;

typedef struct {
    GroundEntityInit entities[2];
    EnemyDamageTrigger damage[2];
    u16 end_hp;
    /* 0x56 */ u16 unused_56[1];
} MidFlyerCSetup;

extern MidFlyerCSetup mid_flyer_c_damage_setup;
extern EnemyStagePalettes mid_flyer_d_stage_palettes;

typedef struct {
    GroundEntityInit entities[2];
    EnemyDamageTrigger damage[3];
    u16 end_hp;
    /* 0x64 */ u16 unused_64[6];
} MidFlyerDSetup;

extern MidFlyerDSetup mid_flyer_d_damage_setup;

typedef struct {
    GroundEntityInit entities[2];
    EnemyDamageTrigger damage[4];
    u16 end_hp;
    /* 0x72 */ u16 unused_72[7];
} MidTankVerticalSetup;

extern MidTankVerticalSetup mid_tank_vertical_damage_setup;

typedef struct {
    GroundEntityInit entities[2];
    EnemyDamageTrigger damage[3];
    u16 end_hp;
    /* 0x64 */ u16 unused_64[2];
} CarrierSetup;

extern CarrierSetup carrier_damage_setup;
extern EnemyStagePalettes bomb_carrier_stage_palettes;

typedef struct {
    GroundEntityInit entities[2];
    EnemyDamageTrigger damage[3];
    u16 end_hp;
    /* 0x64 */ u16 unused_64[6];
} MidTankHorizontalSetup;

extern MidTankHorizontalSetup mid_tank_horizontal_damage_setup;

typedef struct {
    GroundEntityInit entities[1];
    EnemyDamageTrigger damage[3];
    u16 end_hp;
    /* 0x48 */ u16 unused_48[4];
} MidTankHorizontalBSetup;

extern MidTankHorizontalBSetup mid_tank_horizontal_b_damage_setup;

extern GroundSpriteFrame mid_flyer_b_frames[6];
extern EnemyStagePalettes mid_flyer_c_stage_palettes;
extern GroundSpriteFrame vertical_tank_turret_frames[4];
extern GroundSpriteFrame horizontal_tank_turret_frames[4];
extern GroundSpriteFrame water_flower_direction_frames[32];

#ifdef DDPDOJ_PC
_Static_assert(sizeof(EnemyDamageTrigger) == 14, "enemy damage trigger stride");
_Static_assert(sizeof(EnemyPalettePair) == 2, "normal and hit palettes");
#endif

#endif
