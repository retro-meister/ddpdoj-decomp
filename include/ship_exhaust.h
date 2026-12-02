#ifndef DDPDOJ_SHIP_EXHAUST_H
#define DDPDOJ_SHIP_EXHAUST_H

#include "game_address.h"

typedef struct {
    u16 draw;
    u16 sprite;
} ExhaustFrame;

typedef struct {
    s16 y;
    s16 x;
    u16 look;
    /* 0x06 */ u16 unused_06;
} ExhaustPlacement;

extern PackedGameAddress exhaust_placement_by_ship[];
extern PackedGameAddress slow_exhaust_placement_by_ship[];
extern PackedGameAddress selection_exhaust_by_ship[];
extern ExhaustPlacement type_a_exhaust_placement[];
extern ExhaustPlacement type_b_exhaust_placement[];
extern ExhaustPlacement type_a_slow_exhaust_placement[];

#endif
