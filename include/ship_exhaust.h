#ifndef DDPDOJ_SHIP_EXHAUST_H
#define DDPDOJ_SHIP_EXHAUST_H

#include "player_tables.h"

typedef struct {
    u16 draw;
    u16 sprite;
} ExhaustFrame;

typedef struct {
    s16 y;
    s16 x;
    u16 look;
} ExhaustPlacement;

typedef struct {
    PackedGameAddress frames[SHIP_ROLL_COUNT];
    /* 0x44 */ u16 unused_44[2];
    ExhaustPlacement placement;
    /* 0x4E */ u16 other_4E[2];
} SlowExhaustRoll;

typedef struct {
    u16 sprites[3][2];
    /* 0x0C */ u16 unused_0C[2];
} ExhaustSpritePairs;

typedef struct {
    PackedGameAddress type_a[9];
    /* 0x24 */ u16 unused_24[6];
    PackedGameAddress type_b[9];
    /* 0x54 */ u16 unused_54[2];
    ExhaustSpritePairs animations[2][3];
    /* 0xB8 */ u16 unused_B8[4];
} ExhaustBankAnimations;

extern ExhaustBankAnimations exhaust_bank_animations[];

extern PackedGameAddress type_a_exhaust_roll[];
extern ExhaustFrame type_a_exhaust_animation[][2];
extern PackedGameAddress type_b_exhaust_roll[];
extern ExhaustFrame type_b_exhaust_animation[][2];
extern PackedGameAddress type_a_slow_exhaust_roll[];
extern ExhaustFrame type_a_slow_exhaust_animation[][2];
extern SlowExhaustRoll type_b_slow_exhaust_roll;
extern ExhaustFrame type_b_slow_exhaust_animation[][2];

extern PackedGameAddress exhaust_placement_by_ship[];
extern PackedGameAddress slow_exhaust_placement_by_ship[];
extern PackedGameAddress selection_exhaust_by_ship[];
extern ExhaustPlacement type_a_exhaust_placement[];
extern ExhaustPlacement type_b_exhaust_placement[];
extern ExhaustPlacement type_a_slow_exhaust_placement[];

#endif
