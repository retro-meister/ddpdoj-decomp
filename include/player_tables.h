#ifndef DDPDOJ_PLAYER_TABLES_H
#define DDPDOJ_PLAYER_TABLES_H

#include "game_address.h"

typedef struct {
    PackedGameAddress shot, laser;
} WeaponLevelPointers;

typedef struct {
    u16 levels[8];
    WeaponLevelPointers alternate[2];
} LaserLevelsWithAlternates;

extern u16 player_shot_levels_0[8];
extern u16 player_shot_levels_1[8];
extern u16 player_shot_levels_2[8];
extern u16 player_shot_levels_3[8];
extern u16 player_shot_levels_4[8];
extern u16 player_shot_levels_5[8];
extern u16 player_laser_levels_0[8];
extern u16 player_laser_levels_1[8];
extern u16 player_laser_levels_2[8];
extern u16 player_laser_levels_3[8];
extern u16 player_laser_levels_4[8];
extern LaserLevelsWithAlternates player_laser_levels_5;

typedef struct { u8 capacity, count; } ShipBombStock;
typedef struct { u16 speed, direction; } OptionShadowMotion;
extern OptionShadowMotion option_shadow_motion[6];

typedef struct {
    PackedGameAddress frames;
    u16 offset_y, offset_x, look;
    /* 0x0A */ u16 unused_0A[3];
} OptionGlowDisplay;

typedef struct {
    PackedGameAddress by_power[5];
    /* 0x14 */ u16 unused_14[2];
} OptionGlowChoices;

typedef struct {
    OptionGlowChoices choices;
    OptionGlowDisplay displays[5];
    /* 0x68 */ u16 unused_68[4];
} OptionGlowLevels;

typedef struct {
    u16 draw, sprite;
} OptionGlowFrame;

typedef struct {
    s16 offset_y, offset_x;
    u16 draw, sprite, look;
} OptionStartingSprite;

typedef struct {
    OptionStartingSprite first;
    u16 turn_step;
    union {
        u32 retail_text_address;
        struct { u16 other_0C, aim_direction; } words; /* 0x0C */
    } aim;
    PackedGameAddress active_frames;
    u16 move, attributes, misc;
    u16 second_flags;
    OptionStartingSprite second;
    PackedGameAddress reset_frames;
    u16 second_aim;
    /* 0x2C */ u16 other_2C[2];
    u16 second_move, second_attributes, second_misc;
    u16 input, animation_timer, frame_offset;
    PackedGameAddress sprite_frames;
    u16 speed_timer, restart_offset;
    /* 0x44 */ u16 other_44;
    u16 laser_sprite_offset;
    /* 0x48 */ u16 other_48[2];
    u16 movement_offset;
    PackedGameAddress shadow_frames;
    OptionGlowFrame shadow_sprites[2];
    /* 0x5A */ u16 unused_5A[3];
} OptionStartingStyle;

extern OptionStartingStyle option_starting_styles[3];
extern PackedGameAddress option_style_choices[4];

typedef struct {
    OptionGlowFrame frames[3];
    /* 0x0C */ u16 unused_0C[2];
} OptionGlowCycle;

typedef struct {
    u16 flags, offset_y, offset_x;
    u16 reach, hit_x_plus, hit_x_minus;
    u16 segment_ended;
    /* 0x0E */ u16 unused_0E;
} LaserSegmentSpawn;

typedef struct {
    OptionGlowChoices choices;
    OptionGlowDisplay display;
    OptionGlowCycle cycles[4][5];
    LaserSegmentSpawn segments[4][5];
    /* 0x2A8 */ u16 unused_2A8[4];
} HyperOptionGlowData;

extern OptionGlowLevels option_glow_levels[3];
extern HyperOptionGlowData hyper_option_glow;

typedef struct {
    u16 offset_y;
    u16 offset_x;
    u16 draw;
    u16 sprite;
    u16 look;
} LaserImpactFrame;

typedef struct {
    LaserImpactFrame frames[4];
    /* 0x28 */ u16 unused_28[4];
} LaserImpactAnimation;

typedef struct {
    u16 first_frame_offset_hi;
    u16 first_frame_offset_lo;
    PackedGameAddress frames;
} LaserImpactStyle;

typedef struct {
    u16 flags;
    u16 y;
    u16 x;
    LaserImpactFrame display;
    u16 frame_offset;
    PackedGameAddress frames;
    u16 linger_frames;
    u16 restart_offset;
    /* 0x1A */ u16 other_1A;
    u8 palette;
    /* 0x1D */ u8 other_1D[3];
} LaserImpactEntity;

typedef union {
    LaserImpactEntity entity;
    u8 bytes[sizeof(LaserImpactEntity)];
} LaserImpactState;

extern LaserImpactState g_p1_laser_impact;
extern LaserImpactState g_p2_laser_impact;
extern LaserImpactAnimation laser_impact_animations[16];
extern LaserImpactStyle laser_impact_styles[4][5];

typedef struct {
    PackedGameAddress colors;
    u16 destination_bank;
    u16 last_color;
} MaximumPaletteLoad;

extern MaximumPaletteLoad p1_maximum_level_colors[3];
extern MaximumPaletteLoad p2_maximum_level_colors[3];
extern MaximumPaletteLoad maximum_mark_three_color_loads[2];

extern PackedGameAddress player_ship_sprite_tables[];
extern PackedGameAddress player_ship_hitbox_tables[];
extern PackedGameAddress player_ship_shadow_tables[];
extern PackedGameAddress player_exhaust_sprite_tables[];
extern PackedGameAddress player_exhaust_slow_sprite_tables[];

enum { SHIP_LEVEL_ROLL = 8, SHIP_ROLL_COUNT = 17 };

typedef struct {
    u16 sprite_hi;
    u16 sprite_lo;
} ShipRollSprite;

typedef struct {
    u16 hit_x_plus;
    u16 hit_x_minus;
} ShipRollHitbox;

extern ShipRollSprite player_shield_start_sprites[];
extern ShipRollSprite player_shield_sprites_00[];
extern ShipRollSprite player_shield_sprites_01[];
extern ShipRollSprite player_ship_sprites_00[];
extern ShipRollSprite player_ship_sprites_01[];
extern ShipRollHitbox player_ship_hitboxes_00[];
extern ShipRollHitbox player_ship_hitboxes_01[];
extern ShipRollSprite player_ship_shadows_00[];
extern ShipRollSprite player_ship_shadows_01[];

typedef union {
    PackedGameAddress halves;
    s32 replay_word;
} WeaponLevelCursor;

typedef struct {
    WeaponLevelCursor shot;
    WeaponLevelCursor option;
} PlayerWeaponLevels;

extern PlayerWeaponLevels g_p1_weapon_levels[];
extern PlayerWeaponLevels g_p2_weapon_levels[];

typedef struct {
    /* 0x00 */ u16 unused_00[3];
    u16 no_hypers;
    u16 values[25];
} HyperSpeedTable;

extern HyperSpeedTable hyper_speed_steps;
/* The activation code subtracts one even when the total is zero. */
#define HYPER_SPEED_VALUES ((u8 *)&hyper_speed_steps + sizeof(hyper_speed_steps.unused_00) + sizeof(u16))

#ifdef DDPDOJ_BONUS_FEATURES
typedef struct {
    u16 no_hypers;
    u16 values[2][35];
} BlackLabelHyperSpeedTable;
extern BlackLabelHyperSpeedTable black_label_speed_steps;
#define BLACK_LABEL_SPEED_VALUES(loop) ((u8 *)&black_label_speed_steps + sizeof(u16) + (loop) * sizeof(black_label_speed_steps.values[0]))
#endif

typedef struct {
    u16 shot_bomb[2];
    u16 laser_bomb[2];
    u16 option_frames[2][2]; /* sprite number, high word first */
} BombDisplayTable;

#endif
