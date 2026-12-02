#ifndef DDPDOJ_GROUND_ENEMY_DATA_H
#define DDPDOJ_GROUND_ENEMY_DATA_H

#include "layout_check.h"
#include "game_address.h"

typedef struct {
    s8 normal, hit;
} EnemyPalettePair;

typedef struct {
    EnemyPalettePair stage[5];
    /* 0x0A */ u16 unused_0A[7];
} EnemyStagePalettes;

typedef struct {
    u16 flags;
    s16 offset_y;
    s16 offset_x;
    u16 draw;
    u16 sprite;
    u16 look;
    u16 hit_y_plus;
    u16 hit_y_minus;
    u16 hit_x_plus;
    u16 hit_x_minus;
    u16 hp;
    u16 move;
    u16 attr;
    u16 misc;
} GroundEntityInit;

typedef struct {
    GroundEntityInit entities[1];
    u16 unused_1C[2]; /* 0x1C */
} GroundSingleEntityInit;

typedef struct {
    GroundEntityInit entities[2];
    u16 unused_38[4]; /* 0x38 */
} GroundTwoEntityInit;

typedef struct {
    u16 hp;
    s16 offset_y, offset_x;
    u16 draw_layer, flip;
    PackedGameAddress script;
} EnemyDamageThreshold;

typedef struct {
    GroundEntityInit entities[2];
    EnemyDamageThreshold damage[4];
    u16 end_hp;
    /* 0x72 */ u16 unused_72[7];
} LargeTankFormation;
extern LargeTankFormation large_tank_entities;

typedef struct {
    GroundEntityInit entities[2];
    EnemyDamageThreshold damage[2];
    u16 end_hp;
    /* 0x56 */ u16 unused_56[5];
} HatchGunnerFormation;
extern HatchGunnerFormation hatch_gunner_entities;

typedef struct {
    GroundEntityInit entities[17];
    EnemyDamageThreshold damage[1];
    u16 end_hp;
    /* 0x1EC */ u16 unused_1EC[2];
} Stage1MidbossFormation;
extern Stage1MidbossFormation stage1_midboss_entities;

typedef struct {
    u16 hp_high;
    u16 hp_low;
    s16 offset_y;
    s16 offset_x;
    u16 draw_layer;
    u16 flip;
    PackedGameAddress script;
} EnemyLargeDamageTrigger;

typedef struct {
    GroundEntityInit entities[3];
    EnemyLargeDamageTrigger damage[4];
    u16 end_hp;
    /* 0x96 */ u16 unused_96[5];
} Stage2MidbossSetup;

extern Stage2MidbossSetup stage2_midboss_setup;

typedef struct {
    GroundEntityInit entities[7];
    u16 damage_hp;
    s16 damage_y;
    union {
        u32 retail_text_address;
        struct { s16 offset_x; u16 draw_layer; } placement;
    } damage_placement;
    u16 damage_flip;
    PackedGameAddress damage_script;
    u16 end_hp;
    /* 0xD4 */ u16 unused_D4[6];
} Stage3MidbossSetup;

extern Stage3MidbossSetup stage3_midboss_setup;

LAYOUT_ASSERT(sizeof(Stage2MidbossSetup) == 0xA0, "stage two midboss setup size");

typedef struct {
    GroundEntityInit entities[6];
    u16 last_entity_head[10];
    u32 retail_text_address;
    u16 last_entity_tail[2];
    EnemyLargeDamageTrigger damage_animations[4];
    u16 end_hp[2];
    u16 unused_108[4]; /* 0x108 */
} BattleshipSetup;

typedef struct {
    u16 draw;
    u16 sprite;
} GroundSpriteFrame;

typedef struct {
    s16 y;
    s16 x;
} GroundShotOffset;

extern BattleshipSetup battleship_setup;
extern u16 battleship_destruction_sequence[];
extern u16 stage3_gun_a_initial_state[];
extern GroundSingleEntityInit stage3_gun_a_entities;
extern GroundSpriteFrame stage3_gun_barrel_frames[];
extern GroundShotOffset stage3_gun_muzzle_offsets[];
extern u16 stage3_gun_explosions[];
extern u16 stage3_gun_b_initial_state[];
extern GroundSingleEntityInit stage3_gun_b_entities;
extern u16 stage3_gun_c_initial_state[];
extern GroundSingleEntityInit stage3_gun_c_entities;
extern u16 stage3_gun_d_initial_state[];
extern GroundSingleEntityInit stage3_gun_d_entities;
extern u16 stage3_large_gun_initial_state[];
extern GroundSingleEntityInit stage3_large_gun_entities;
extern GroundSpriteFrame stage3_large_gun_frames[];
extern GroundSpriteFrame stage3_large_gun_arm_frames[];
extern u16 stage3_large_gun_explosions[];
extern u16 small_flyer_a_initial_state[];
extern GroundTwoEntityInit small_flyer_a_entities;
extern GroundSpriteFrame small_flyer_direction_frames[];
extern u16 small_flyer_b_initial_state[];
extern GroundTwoEntityInit small_flyer_b_entities;
extern GroundSingleEntityInit flyer_spawner_entities;
extern u16 stage3_cloud_initial_state[];
extern GroundTwoEntityInit stage3_cloud_entities;
extern GroundSpriteFrame stage3_cloud_frames[];
extern u16 stage3_carrier_initial_state[];
extern GroundSingleEntityInit stage3_carrier_entities;
extern u16 battleship_b_initial_state[];
typedef struct {
    u16 flags;
    s16 offset_y, offset_x;
    u16 draw, sprite, look;
    u16 attr, misc;
} EnemyVisualInit;

typedef struct {
    GroundEntityInit body;
    EnemyVisualInit attachment;
    /* 0x2C */ u16 unused_2C[10];
} BattleshipEscortSetup;
extern BattleshipEscortSetup battleship_b_entities;
extern GroundSpriteFrame battleship_b_frames[];
extern PackedGameAddress battleship_b_gun_routines[];
extern u16 battleship_c_initial_state[];
extern GroundEntityInit battleship_c_entities[4];
extern GroundSpriteFrame battleship_c_frames[];
extern u16 battleship_b_destruction_sequence[];
extern GroundShotOffset battleship_c_volley_offsets[];
extern PackedGameAddress battleship_c_gun_routines[];
extern u16 wing_gunner_initial_state[];
extern GroundSingleEntityInit wing_gunner_entities;
extern GroundShotOffset wing_gunner_muzzle_offsets[];
extern PackedGameAddress wing_gunner_early_attacks[];
extern PackedGameAddress wing_gunner_late_attacks[];
extern u16 wing_gunner_explosions[];
extern u16 hover_gunner_initial_state[];
extern GroundSingleEntityInit hover_gunner_entities;
extern GroundShotOffset hover_gunner_muzzle_offsets[];
extern GroundSpriteFrame hover_gunner_turret_even_frames[];
extern GroundSpriteFrame hover_gunner_turret_odd_frames[];
extern GroundSingleEntityInit signal_timer_entities;
extern u16 small_tank_c_stage_palettes[];
extern u16 small_tank_c_initial_state[];
extern GroundSingleEntityInit small_tank_c_entities;

#endif
