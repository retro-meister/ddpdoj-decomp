#ifndef DDPDOJ_SHOT_PLACEMENT_H
#define DDPDOJ_SHOT_PLACEMENT_H

#include "game_address.h"

typedef struct {
    s16 offset_y;
    s16 offset_x;
    PackedGameAddress frames;
} ShotPlacement;

typedef struct {
    u16 flags;
    PackedGameAddress placements;
    ShotPlacement sprite;
    u16 look;
    u16 hit_y_plus;
    u16 hit_y_minus;
    u16 hit_x_plus;
    u16 hit_x_minus;
    u16 hp;
    u16 move;
    u16 attr;
    u16 other_1E; /* 0x1E */
    u16 flight_index;
    u16 unused_22[7]; /* 0x22 */
} WideOptionShot;

extern WideOptionShot wide_option_shots_3[];
extern WideOptionShot wide_option_shots_4[];
extern WideOptionShot wide_option_shots_7[];
extern WideOptionShot wide_option_shots_8[];

extern ShotPlacement wide_option_placements_3_1[];
extern ShotPlacement wide_option_placements_3_2[];
extern ShotPlacement wide_option_placements_3_3[];
extern ShotPlacement wide_option_placements_3_4[];
extern ShotPlacement wide_option_placements_3_5[];
extern ShotPlacement wide_option_placements_4_1[];
extern ShotPlacement wide_option_placements_4_2[];
extern ShotPlacement wide_option_placements_4_3[];
extern ShotPlacement wide_option_placements_4_4[];
extern ShotPlacement wide_option_placements_4_5[];
extern ShotPlacement shot7_placements_1[];
extern ShotPlacement shot7_placements_2[];
extern ShotPlacement shot7_placements_3[];
extern ShotPlacement shot7_placements_4[];
extern ShotPlacement shot7_placements_5[];
extern ShotPlacement shot8_placements_1[];
extern ShotPlacement shot8_placements_2[];
extern ShotPlacement shot8_placements_3[];
extern ShotPlacement shot8_placements_4[];
extern ShotPlacement wide_option_placements_8[];

#endif
