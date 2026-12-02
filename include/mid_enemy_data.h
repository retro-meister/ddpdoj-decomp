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

extern PackedGameAddress entity_draw_by_layer_routines[8];
extern PackedGameAddress entity_keep_by_layer[8];
extern PackedGameAddress entity_zoom_by_layer[8];
extern PackedGameAddress sprite_draw_by_layer_routines[8];
extern PackedGameAddress sprite_keep_by_layer[6];
extern u16 wreck_layer_offsets[8];
extern u16 explosion_layer_offsets[8];
extern u16 raised_explosion_layer_offsets[12];
extern s16 water_flower_bob_heights[2][258];
extern EnemyPalettePair ground_turret_b_stage_colors[8];
extern u16 ground_turret_b_initial_state[12];

#endif
