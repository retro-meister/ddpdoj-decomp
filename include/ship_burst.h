#ifndef DDPDOJ_SHIP_BURST_H
#define DDPDOJ_SHIP_BURST_H

#include "game_address.h"

/* The drawing interpreter reads each command high halfword first. */
typedef struct {
    u16 high;
    u16 low;
} ShipBurstCommand;

enum { SHIP_BURST_POSITION = 0, SHIP_BURST_WALLS = 1, SHIP_BURST_SET_X = 2 };

typedef struct {
    ShipBurstCommand command;
    s16 y_offset;
    s16 x_offset;
    u16 look;
} ShipBurstPosition;

typedef struct {
    ShipBurstCommand sprite;
    ShipBurstCommand end;
} ShipBurstFrame;

typedef struct {
    ShipBurstPosition position;
    ShipBurstFrame draw;
} ShipBurstPlacedFrame;

typedef struct {
    ShipBurstCommand sprite;
    ShipBurstCommand draw_walls;
    ShipBurstCommand wall_sprite;
    ShipBurstCommand end;
} ShipBurstWallFrame;

typedef struct {
    ShipBurstPosition position;
    ShipBurstWallFrame draw;
} ShipBurstPlacedWallFrame;

typedef struct {
    ShipBurstPosition position;
    ShipBurstCommand set_x;
    u16 x;
    ShipBurstFrame draw;
} ShipBurstCenteredFrame;

typedef struct {
    PackedGameAddress frames[38];
    PackedGameAddress end;
    /* 0x9C */ u16 unused_9C[2];
} ShipBurstSequence;

extern ShipBurstSequence ship_burst_sequence;
extern ShipBurstPlacedFrame ship_burst_flash_start[];
extern ShipBurstFrame ship_burst_flash[];
extern ShipBurstPlacedFrame ship_burst_expansion_start[];
extern ShipBurstFrame ship_burst_expansion[];
extern ShipBurstPlacedFrame ship_burst_flare_start[];
extern ShipBurstFrame ship_burst_flare[];
extern ShipBurstPlacedWallFrame ship_burst_wall_start[];
extern ShipBurstWallFrame ship_burst_wall[];
extern ShipBurstCenteredFrame ship_burst_center_start[];
extern ShipBurstFrame ship_burst_center[];

#endif
