#ifndef DDPDOJ_PLAYER_H
#define DDPDOJ_PLAYER_H

#include "entity.h"

/*
 * A player's ship. It starts with the fields every game object has (see Entity), with the pad state where other
 * objects keep their hit points, and goes on with the ship's own state. The ship routines get it in reg_a6.
 */
typedef struct {
    /* 0x00 */ Field16 flags;
    /* 0x02 */ Field16 y;
    /* 0x04 */ Field16 x;
    /* 0x06 */ Field16 offset_y;
    /* 0x08 */ Field16 offset_x;
    /* 0x0A */ Field16 sprite_hi;            /* sprite number, 32 bits, high word first */
    /* 0x0C */ Field16 sprite_lo;
    /* 0x0E */ Field16 size;
    /* 0x10 */ Field16 hit_y_plus;
    /* 0x12 */ Field16 hit_y_minus;
    /* 0x14 */ Field16 hit_x_plus;
    /* 0x16 */ Field16 hit_x_minus;
    /* 0x18 */ union { u16 h; s16 sh; struct { u8 filtered; u8 raw; } b; struct { s8 filtered; s8 raw; } sb; } input;
    /* 0x1A */ union { u16 h; s16 sh; struct { u8 dir; u8 speed; } b; struct { s8 dir; s8 speed; } sb; } move;
    /* 0x1C */ union { u16 h; s16 sh; struct { u8 palette; u8 flip; } b; struct { s8 palette; s8 flip; } sb; } attr;
    /* 0x1E */ Field16 unk_1E;
    /* 0x20 */ Field16 shot_power;           /* 0..4 */
    /* 0x22 */ Field16 laser_power;          /* 0..4 */
    /* 0x24 */ union { u16 h; s16 sh; struct { u8 capacity; u8 count; } b; struct { s8 capacity; s8 count; } sb; } bombs;
    /* 0x26 */ Field16 shield_anim_delay;
    /* 0x28 */ Field16 shield_anim_frame;
    /* 0x2A */ union { u16 h; s16 sh; struct { u8 shots; u8 wait; } b; struct { s8 shots; s8 wait; } sb; } burst;
    /* 0x2C */ union { u16 h; s16 sh; struct { u8 shots; u8 wait; } b; struct { s8 shots; s8 wait; } sb; } burst_reset;
    /* 0x2E */ Field16 gun_flash_count;
    /* 0x30 */ Field16 moved_y;              /* distance moved this frame */
    /* 0x32 */ Field16 moved_x;
    /* 0x34 */ union { u16 h; s16 sh; struct { u8 shots; u8 wait; } b; struct { s8 shots; s8 wait; } sb; } option_burst;
    /* 0x36 */ union { u16 h; s16 sh; struct { u8 shots; u8 wait; } b; struct { s8 shots; s8 wait; } sb; } option_burst_reset;
    /* 0x38 */ union { u16 h; s16 sh; struct { u8 normal; u8 laser_min; } b; struct { s8 normal; s8 laser_min; } sb; } speed;
    /* 0x3A */ union { u16 h; s16 sh; struct { u8 default_palette; u8 shot_sound_wait; } b; struct { s8 default_palette; s8 shot_sound_wait; } sb; } aux;
    /* 0x3C */ Field16 fire_lockout;
    /* 0x3E */ union { u16 h; s16 sh; struct { u8 laser_mode; u8 invincible; } b; struct { s8 laser_mode; s8 invincible; } sb; } state;   /* invincible: frames left, 0xFF: until cleared */
    /* 0x40 */ Field16 bomb_recoil;
    /* 0x42 */ Field16 gun_index;
    /* 0x44 */ Field16 shot_counter;
    /* 0x46 */ Field16 laser_bomb_recoil;
    /* 0x48 */ Field16 exhaust_frame;
    /* 0x4A */ union { u16 h; s16 sh; struct { u8 reset; u8 wait; } b; struct { s8 reset; s8 wait; } sb; } brake;
    /* 0x4C */ Field16 roll_delay;
    /* 0x4E */ Field16 roll_frame;
    /* 0x50 */ Field16 max_text_sprite_hi;
    /* 0x52 */ Field16 max_text_sprite_lo;
    /* 0x54 */ union { u16 h; s16 sh; struct { u8 hyper_palette; u8 shot_palette; } b; struct { s8 hyper_palette; s8 shot_palette; } sb; } weapon;
    /* 0x56 */ union { u16 h; s16 sh; struct { u8 side; u8 palette; } b; struct { s8 side; s8 palette; } sb; } who;   /* side: 0 player 1, 1 player 2 */
    /* 0x58 */ Field16 ship_type;            /* 0: type A, 2: type B */
    /* 0x5A */ Field16 power_style;          /* 2: shot, 4: laser, 6: expert */
    /* 0x5C */ Field16 scroll_offset;
    /* 0x5E */ Field16 laser_recoil;
    /* 0x60 */ Field16 zoom;
} Player;

typedef union {
    struct {
        Player ship;
        /* 0x62 */ u8 other_62[14];
    } record;
    u8 bytes[0x70];
} PlayerShipStorage;

extern PlayerShipStorage g_player1, g_player2;

#define PLAYER(pointer) ((Player *)(pointer))

typedef struct {
    Entity entity;
    u16 frame_address_lo; /* high half in entity.misc */
    /* 0x22 */ u16 other_22;
    Field16 frame_offset;
    u16 appearance_offset;
    /* 0x28 */ Field16 other_28;
    u16 zoom_index;
    u16 velocity_y;
    u16 velocity_x;
} PlayerShotEntity;

enum { PLAYER_SHOTS_PER_SIDE = 36 };
typedef union {
    PlayerShotEntity slots[2][PLAYER_SHOTS_PER_SIDE];
    u8 bytes[2 * PLAYER_SHOTS_PER_SIDE * sizeof(PlayerShotEntity)];
} PlayerShotPool;

extern PlayerShotPool g_player_shots;

typedef struct {
    Entity entity;
    u16 frame_address_lo; /* high half in entity.misc */
    union {
        u16 muzzle_command;
        u16 restart_offset;
        struct { u8 interval, wait; } animation;
    } step;
    u16 frame_offset;
    union {
        u16 muzzle_y_offset;
        u16 restart_offset;
        struct { u8 interval, wait; } sparks;
    } cycle;
    union {
        struct { u16 parts[2], segment[2]; } spawn;
        struct { u16 laser_power, frames[2]; /* 0x2E */ u16 other_2E; } glow;
    } source;
} PlayerLaserEntity;

enum {
    LASER_COLLISION_SLOT = 27,
    LASER_OPTION_SLOT = 28,
    LASER_SPAWNED_PARTS_SLOT = 30,
    PLAYER_LASER_SLOTS = 32
};
typedef union {
    PlayerLaserEntity slots[PLAYER_LASER_SLOTS];
    u8 bytes[PLAYER_LASER_SLOTS * sizeof(PlayerLaserEntity)];
} PlayerLaserPool;

extern PlayerLaserPool g_p1_laser_entities, g_p2_laser_entities;

typedef struct {
    Field16 flags;
    u16 y, x;
    u16 reach, hit_x_plus, hit_x_minus;
    u16 segment_ended;
    u16 damage;
    u16 nearest_y, last_stop_y;
    /* 0x14 */ u16 other_14[2];
    u16 ship_type, power_style_offset;
    u16 base_damage;
    /* 0x1E */ u16 other_1E;
} PlayerLaserBeam;

typedef union {
    PlayerLaserBeam beam;
    u8 bytes[sizeof(PlayerLaserBeam)];
} PlayerLaserBeamState;

extern PlayerLaserBeamState g_p1_laser_beam, g_p2_laser_beam;

typedef struct {
    Entity satellites[2];
    Field16 input;
    u8 animation_interval;
    u8 animation_wait;
    u16 frame_offset;
    u16 sprite_frames[2];
    u8 speed_change_wait;
    /* 0x4B */ u8 other_4B;
    u16 restart_offset;
    /* 0x4E */ Field16 other_4E;
    u16 laser_sprite_offset;
    /* 0x52 */ u16 other_52[2];
    u16 movement_offset;
    u16 shadow_frames[2];
    u16 shadow_sprites[2][2];
} PlayerOptionPair;

typedef union {
    PlayerOptionPair pair;
    u8 bytes[sizeof(PlayerOptionPair)];
} PlayerOptionState;

typedef struct {
    PlayerOptionState active;
    /* 0x64 */ u8 other_64[12];
} PlayerOptionStorage;

extern PlayerOptionStorage g_p1_options, g_p2_options;

typedef struct {
    u16 value;
    /* 0x02 */ u16 other_02;
    union { u32 value_digits; u16 value_digit_words[2]; };
    union { u32 half_digits; u16 half_digit_words[2]; };
    u16 count;
    u16 count_digits;
} MaximumBonus;

typedef struct {
    MaximumBonus p2_maximum;
    MaximumBonus p1_maximum;
    s32 p2_sprites[16];
    s32 p1_sprites[16];
    s32 p2_positions[16];
    s32 p1_positions[16];
} PlayerAfterimageStorage;

extern PlayerAfterimageStorage g_player_afterimages;

#endif
