#ifndef DDPDOJ_STAGE5_BOSS_H
#define DDPDOJ_STAGE5_BOSS_H

#include "types.h"
#include "entity.h"
#include "enemy.h"
#include "ground_enemy_data.h"

typedef struct {
    GroundShotOffset mounts[6];
    /* 0x18 */ u8 unused_18[8];
} Stage5ArmGunMounts;

typedef struct {
    s16 y;
    s16 x;
    s16 speed_adjust;
    s16 direction_adjust;
} Stage5HornShot;

typedef struct {
    Stage5HornShot left;
    Stage5HornShot right;
} Stage5HornPair;

#ifdef DDPDOJ_PC
_Static_assert(sizeof(Stage5HornPair) == 0x10, "stage 5 horn muzzle stride");
#endif

extern PackedGameAddress stage5_horn_round_patterns[4];
extern Stage5HornPair stage5_horn_spread_10[5];
extern Stage5HornPair stage5_horn_spread_12[5];
extern Stage5HornPair stage5_horn_spread_14[5];
extern Stage5HornPair stage5_horn_spread_16[5];

/* The stage 5 boss's own part of the enemy state block (reg_a5). */
typedef struct {
    /* 0x00 */ u8 common[0x16];
    /* 0x16 */ u16 hp[2];         /* high word first */
    /* 0x1A */ u16 time_left;
    /* 0x1C */ u16 hp_scratch[2];
} Stage5BossState;

#define STAGE5_BOSS(pointer) ((Stage5BossState *)(pointer))

/* Two bytes of a boss slot that are set together as one word: a reload value and its countdown. */
typedef union {
    u16 h;
    s16 sh;
    struct { u8 reload; u8 count; } t;
} SlotTimer;

/* Entities 7 to 9, 14 and 15 of the boss are not drawn. They hold its palettes, its damage flags and other values. */
typedef struct {
    /* 0x00 */ u8 unused_00[6];
    /* 0x06 */ u8 chest;
    /* 0x07 */ u8 head;
    /* 0x08 */ u8 arm_guns;
    /* 0x09 */ u8 belly;
    /* 0x0A */ u8 wings_opening;
    /* 0x0B */ u8 exhaust;
    /* 0x0C */ u8 form3_body;
    /* 0x0D */ u8 wings;
    /* 0x0E */ u8 unused_0E;
    /* 0x0F */ u8 barrier;
    /* 0x10 */ u8 unused_10[0x10];
} Stage5BossPalettes;

typedef struct {
    /* 0x00 */ u8 unused_00[6];
    /* 0x06 */ u16 stopped;
    /* 0x08 */ u16 shielded;
    /* 0x0A */ u16 hit_by;
    /* 0x0C */ u8 rage;
    /* 0x0D */ u8 form1_second_phase;
    /* 0x0E */ u8 unused_0E;
    /* 0x0F */ u8 form;
    /* 0x10 */ u8 unused_10;
    /* 0x11 */ u8 form3_second_phase;
    /* 0x12 */ u8 unused_12[0xE];
} Stage5BossDamage;

typedef struct {
    /* 0x00 */ u8 unused_00[6];
    /* 0x06 */ u16 head_anim;
    /* 0x08 */ u16 belly_anim;
    /* 0x0A */ u16 exhaust_anim;
    /* 0x0C */ u16 wings_anim;
    /* 0x0E */ u16 tail_direction;
    /* 0x10 */ u8 head_direction;
    /* 0x11 */ u8 tail_track_stop;
    /* 0x12 */ u16 form3_body_anim;
    /* 0x14 */ u16 arm_guns_target_y;
    /* 0x16 */ u16 arm_guns_target_x;
    /* 0x18 */ u16 barrier_anim;
    /* 0x1A */ u16 barrier_time;
    /* 0x1C */ u8 belly_direction;
    /* 0x1D */ u8 arm_guns_b_turn;
    /* 0x1E */ u16 horn_speed_add;
} Stage5BossExtra;

/* What the boss adds to or takes from the values of its attacks. */
typedef struct {
    /* 0x00 */ u8 unused_00[6];
    /* 0x06 */ u8 unused_06;
    /* 0x07 */ u8 arm_guns_rounds_add;
    /* 0x08 */ u8 arm_guns_round_interval_sub;
    /* 0x09 */ u8 arm_guns_shot_interval_sub;
    /* 0x0A */ u16 arm_guns_speed_add;
    /* 0x0C */ u8 unused_0C;
    /* 0x0D */ u8 mouth_burst_add;
    /* 0x0E */ u16 mouth_speed_add;
    /* 0x10 */ u16 mouth_speed2_add;
    /* 0x12 */ Field16 arm_guns_b_rounds_add;
    /* 0x14 */ u16 arm_guns_b_speed2_add;
    /* 0x16 */ u8 horn_round_interval_sub;
    /* 0x17 */ u8 horn_rounds_add;
    /* 0x18 */ u16 arm_guns_speed2_add;
    /* 0x1A */ u8 unused_1A;
    /* 0x1B */ u8 form2_mouth_burst_add;
    /* 0x1C */ u16 form2_mouth_speed_add;
    /* 0x1E */ u16 form2_mouth_speed2_add;
} Stage5BossAdjust;

typedef struct {
    /* 0x00 */ u8 unused_00[6];
    /* 0x06 */ u8 black_label_horn_interval_sub;
    /* 0x07 */ u8 jet_burst_add;
    /* 0x08 */ u16 jet_speed_add;
    union {
        /* 0x0A */ u16 rage_bullet_offset;
        struct {
            /* 0x0A */ u8 unused_0A;
            /* 0x0B */ u8 form2_horn_round_interval_sub;
        } horn;
    } pattern;
    /* 0x0C */ u16 form2_horn_speed_add;
    /* 0x0E */ u8 form3_d_rounds_add;
    /* 0x0F */ u8 stinger_burst_add;
    /* 0x10 */ u8 form3_b_burst_add;
    /* 0x11 */ u8 form3_b_turn;
    /* 0x12 */ u16 form3_b_speed_add;
    /* 0x14 */ u16 form3_b_speed2_add;
    /* 0x16 */ u8 unused_16;
    /* 0x17 */ u8 form3_a_burst_add;
    /* 0x18 */ u16 form3_a_speed_add;
    /* 0x1A */ u16 arms_y_shift;
    /* 0x1C */ u8 rage_turn_interval;
    /* 0x1D */ u8 rage_turn_flag;
    /* 0x1E */ u16 rage_rounds;
} Stage5BossAdjustB;

#define STAGE5_PALETTES(pointer) (&((Stage5BossPalettes *)(pointer))[7])
#define STAGE5_DAMAGE(pointer) (&((Stage5BossDamage *)(pointer))[8])
#define STAGE5_EXTRA(pointer) (&((Stage5BossExtra *)(pointer))[9])
#define STAGE5_ADJUST(pointer) (&((Stage5BossAdjust *)(pointer))[14])
#define STAGE5_ADJUST_B(pointer) (&((Stage5BossAdjustB *)(pointer))[15])

/* A bullet speed and the bullet kind fired with it. */
typedef struct {
    /* 0x00 */ u16 speed;
    /* 0x02 */ u16 bullet;
} Shot;

/*
 * The attack part of the boss slot (reg_a4), one record per attack. `shot` counts down to the next shot, `burst`
 * the shots of a burst and `rounds` the bursts.
 */
typedef struct {
    /* 0x00 */ s16 running;
    /* 0x02 */ SlotTimer shot;
    /* 0x04 */ SlotTimer burst;
    /* 0x06 */ SlotTimer rounds;
    /* 0x08 */ u8 round_interval;
    /* 0x09 */ u8 shot_interval;
    /* 0x0A */ Shot shots;
    /* 0x0E */ u16 speed_reset;
    /* 0x10 */ SlotTimer shot_interval_down;
    /* 0x12 */ SlotTimer round_interval_down;
    /* 0x14 */ SlotTimer speed_up;
    /* 0x16 */ SlotTimer rounds_up;
    /* 0x18 */ u16 unused_18;
    /* 0x1A */ u8 scatter_left_middle;
    /* 0x1B */ u8 scatter_left_top;
    /* 0x1C */ u8 scatter_right_top;
    /* 0x1D */ u8 scatter_left_bottom;
    /* 0x1E */ u8 scatter_right_bottom;
    /* 0x1F */ u8 scatter_right_middle;
} ArmGuns;

typedef struct {
    /* 0x00 */ s16 running;
    /* 0x02 */ SlotTimer shot;
    /* 0x04 */ SlotTimer burst;
    /* 0x06 */ u8 unused_06;
    /* 0x07 */ u8 shot_interval;
    /* 0x08 */ u8 fixed_direction_right;
    /* 0x09 */ u8 fixed_direction_left;
    /* 0x0A */ Shot aimed;
    /* 0x0E */ Shot fixed[3];
    /* 0x1A */ SlotTimer burst_up;
    /* 0x1C */ SlotTimer speed_up;
    /* 0x1E */ u8 fixed_turn_right;
    /* 0x1F */ u8 fixed_turn_left;
} Mouth;

typedef struct {
    /* 0x00 */ s16 running;
    /* 0x02 */ SlotTimer shot;
    /* 0x04 */ SlotTimer burst;
    /* 0x06 */ SlotTimer rounds;
    /* 0x08 */ u8 round_interval;
    /* 0x09 */ u8 shot_interval;
    /* 0x0A */ Shot shots;
    /* 0x0E */ Shot aimed;
    /* 0x12 */ u8 unused_12;
    /* 0x13 */ u8 turn;
    /* 0x14 */ u8 direction_left_middle;
    /* 0x15 */ u8 direction_left_top;
    /* 0x16 */ u8 direction_right_top;
    /* 0x17 */ u8 direction_left_bottom;
    /* 0x18 */ u8 direction_right_bottom;
    /* 0x19 */ u8 direction_right_middle;
} ArmGunsB;

typedef struct {
    /* 0x00 */ s16 running;
    /* 0x02 */ SlotTimer shot;
    /* 0x04 */ SlotTimer burst;
    /* 0x06 */ SlotTimer rounds;
    /* 0x08 */ u8 round_interval;
    /* 0x09 */ u8 shot_interval;
    /* 0x0A */ Shot shots;
    /* 0x0E */ u16 muzzle;
    /* 0x10 */ u8 unused_10;
    /* 0x11 */ u8 burst_reset;
    /* 0x12 */ u16 speed_reset;
    /* 0x14 */ u8 unused_14;
    /* 0x15 */ u8 direction_shift;
} Horn;

typedef struct {
    /* 0x00 */ SlotTimer shot;
    /* 0x02 */ SlotTimer burst;
    /* 0x04 */ SlotTimer rounds;
    /* 0x06 */ u8 round_interval;
    /* 0x07 */ u8 shot_interval;
    /* 0x08 */ Shot shots;
    /* 0x0C */ Shot aimed;
    /* 0x10 */ u8 direction;
    /* 0x11 */ u8 turn;
} Form1RageSettings;

typedef struct {
    s16 running;
    Form1RageSettings settings;
} Form1Rage;

typedef struct {
    /* 0x00 */ SlotTimer shot;
    /* 0x02 */ SlotTimer burst;
    /* 0x04 */ u8 unused_04;
    /* 0x05 */ u8 shot_interval;
    /* 0x06 */ Shot aimed;
    /* 0x0A */ Shot fixed;
    /* 0x0E */ u8 fixed_turn;
    /* 0x0F */ u8 fixed_direction;
} Form2MouthSettings;

typedef struct {
    s16 running;
    Form2MouthSettings settings;
} Form2Mouth;

typedef Form2Mouth Stinger;

typedef struct {
    /* 0x00 */ SlotTimer shot;
    /* 0x02 */ SlotTimer burst;
    /* 0x04 */ u8 round_interval;
    /* 0x05 */ u8 shot_interval;
    /* 0x06 */ u16 speed;
    /* 0x08 */ u16 side_bullet;
    /* 0x0A */ u16 middle_bullet;
    /* 0x0C */ u16 muzzle;
} JetSettings;

typedef struct {
    s16 running;
    JetSettings settings;
} Jet;

typedef struct {
    /* 0x00 */ s16 running;
    /* 0x02 */ SlotTimer shot;
    /* 0x04 */ SlotTimer burst;
    /* 0x06 */ SlotTimer rounds;
    /* 0x08 */ u8 round_interval;
    /* 0x09 */ u8 shot_interval;
    /* 0x0A */ Shot large;
    /* 0x0E */ Shot small;
    /* 0x12 */ u16 muzzle;
} Form2Horn;

typedef struct {
    /* 0x00 */ s16 running;
    /* 0x02 */ SlotTimer shot;
    /* 0x04 */ SlotTimer burst;
    /* 0x06 */ u8 round_interval;
    /* 0x07 */ u8 shot_interval;
    /* 0x08 */ u16 speed;
    /* 0x0A */ u16 side_bullet;
    /* 0x0C */ u16 middle_bullet;
    /* 0x0E */ u8 turn;
    /* 0x0F */ u8 direction;
} Form3A;

typedef struct {
    /* 0x00 */ SlotTimer shot;
    /* 0x02 */ SlotTimer burst;
    /* 0x04 */ u8 unused_04;
    /* 0x05 */ u8 shot_interval;
    /* 0x06 */ Shot shots;
    /* 0x0A */ Shot child;
    /* 0x0E */ u8 direction;
    /* 0x0F */ u8 turn;
} Form3BSettings;

typedef struct {
    s16 running;
    Form3BSettings settings;
} Form3B;

typedef struct {
    /* 0x00 */ SlotTimer shot;
    /* 0x02 */ SlotTimer burst;
    /* 0x04 */ u8 track_direction;
    /* 0x05 */ u8 shot_interval;
    /* 0x06 */ Shot shots;
} Form3CSettings;

typedef struct {
    s16 running;
    Form3CSettings settings;
    /* 0x0C */ SlotTimer shot_pause;
} Form3C;

typedef struct {
    /* 0x00 */ SlotTimer shot;
    /* 0x02 */ SlotTimer burst;
    /* 0x04 */ SlotTimer rounds;
    /* 0x06 */ u8 round_interval;
    /* 0x07 */ u8 shot_interval;
    /* 0x08 */ Shot shots;
    /* 0x0C */ u8 turn;
    /* 0x0D */ u8 direction;
    /* 0x0E */ SlotTimer spin_timer;
    /* 0x10 */ u16 spin_step;
    /* 0x12 */ SlotTimer accel_timer;
    /* 0x14 */ u16 accel_step;
    /* 0x16 */ u16 vector_speed;
    /* 0x18 */ u8 unused_18;
    /* 0x19 */ u8 track_direction;
    /* 0x1A */ u16 spin_step_add;
} Form3DSettings;

typedef struct {
    s16 running;
    Form3DSettings settings;
} Form3D;

typedef struct {
    /* 0x00 */ SlotTimer shot[3];
    /* 0x06 */ SlotTimer burst;
    /* 0x08 */ Shot volley[3];
    /* 0x14 */ struct { u8 turn; u8 direction; } aim[3];
    /* 0x1A */ u16 until_second;
    /* 0x1C */ u16 until_third;
} Form3RageSettings;

typedef struct {
    s16 running;
    Form3RageSettings settings;
} Form3Rage;

typedef struct {
    JetSettings settings;
    /* 0x0E */ u8 unused_0E[2];
} JetPreset;

extern JetPreset stage5_jet_preset;
extern u32 stage5_jet_preset_size;

extern Form2MouthSettings stage5_stinger_preset;
extern u32 stage5_stinger_preset_size;

extern Form3BSettings stage5_splitting_shot_preset;
extern u32 stage5_splitting_shot_preset_size;

typedef struct {
    Form3CSettings settings;
    /* 0x0A */ u8 unused_0A[6];
} Form3CPreset;

extern Form3CPreset stage5_mirrored_fans_preset;
extern u32 stage5_mirrored_fans_preset_size;

typedef struct {
    Form3DSettings settings;
    /* 0x1C */ u8 unused_1C[4];
} Form3DPreset;

extern Form3DPreset stage5_accelerating_spiral_preset;
extern u32 stage5_accelerating_spiral_preset_size;

typedef struct {
    Form3RageSettings settings;
    /* 0x1E */ u8 unused_1E[2];
} Form3RagePreset;

extern Form3RagePreset stage5_three_volleys_preset;
extern u32 stage5_three_volleys_preset_size;

typedef struct {
    Form1RageSettings settings;
    /* 0x12 */ u8 unused_12[14];
} Form1RagePreset;

extern Form1RagePreset stage5_loop1_rage_preset;
extern u32 stage5_loop1_rage_preset_size;

#ifdef DDPDOJ_PC
_Static_assert(sizeof(JetSettings) == 14, "stage 5 jet preset size");
_Static_assert(sizeof(Form2MouthSettings) == 16, "stage 5 stinger preset size");
_Static_assert(sizeof(Form3BSettings) == 16, "stage 5 splitting shot preset size");
_Static_assert(sizeof(Form3CSettings) == 10, "stage 5 mirrored fans preset size");
_Static_assert(sizeof(Form3DSettings) == 28, "stage 5 accelerating spiral preset size");
_Static_assert(sizeof(Form3RageSettings) == 30, "stage 5 three volleys preset size");
_Static_assert(sizeof(Form1RageSettings) == 18, "stage 5 loop1 rage preset size");
#endif

#define ARM_GUNS(pointer) ((ArmGuns *)(pointer))
#define MOUTH(pointer) ((Mouth *)(pointer))
#define ARM_GUNS_B(pointer) ((ArmGunsB *)(pointer))
#define HORN(pointer) ((Horn *)(pointer))
#define FORM1_RAGE(pointer) (&((Form1Rage *)(pointer))->settings)
#define FORM2_MOUTH(pointer) (&((Form2Mouth *)(pointer))->settings)
#define JET(pointer) (&((Jet *)(pointer))->settings)
#define FORM2_HORN(pointer) ((Form2Horn *)(pointer))
#define STINGER(pointer) (&((Stinger *)(pointer))->settings)
#define FORM3_A(pointer) ((Form3A *)(pointer))
#define FORM3_B(pointer) (&((Form3B *)(pointer))->settings)
#define FORM3_C(pointer) (&((Form3C *)(pointer))->settings)
#define FORM3_D(pointer) (&((Form3D *)(pointer))->settings)
#define FORM3_RAGE(pointer) (&((Form3Rage *)(pointer))->settings)

#endif
