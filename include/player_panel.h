#ifndef DDPDOJ_PLAYER_PANEL_H
#define DDPDOJ_PLAYER_PANEL_H

#include "entity.h"
#include "game_address.h"
#include "layout_check.h"

typedef struct {
    /* 0x00 */ u16 state;
    /* 0x02 */ u8 step_initialized;
    /* 0x03 */ u8 initialized;
    /* 0x04 */ u16 step_offset;
    /* 0x06 */ u8 player;
    /* 0x07 */ u8 redraw;
    /* 0x08 */ u16 column_offset;
    /* 0x0A */ u16 row_offset;
    /* 0x0C */ u16 frame_offset;
    /* 0x0E */ FrameTimer frame_timer;
    /* 0x10 */ PackedGameAddress frames;
} PlayerPanelTask;

#define PLAYER_PANEL_TASK(pointer) ((PlayerPanelTask *)(pointer))

LAYOUT_ASSERT(LAYOUT_OFFSET(PlayerPanelTask, player) == 6, "player panel side");
LAYOUT_ASSERT(LAYOUT_OFFSET(PlayerPanelTask, frame_timer) == 0x0E, "player panel animation timer");
LAYOUT_ASSERT(LAYOUT_OFFSET(PlayerPanelTask, frames) == 0x10, "player panel frame table");
LAYOUT_ASSERT(sizeof(PlayerPanelTask) == 0x14, "player panel task prefix");

#endif
