#ifndef DDPDOJ_CONTINUE_SCREEN_H
#define DDPDOJ_CONTINUE_SCREEN_H

#include "entity.h"
#include "game_address.h"

/* What the continue screen needs to know about one player. The start-up fill puts the addresses in. */
typedef struct {
    /* 0x00 */ u16 other_00;
    /* 0x02 */ u16 other_02;
    /* 0x04 */ PackedGameAddress reset_discount;
    /* 0x08 */ PackedGameAddress held;
    /* 0x0C */ PackedGameAddress pressed;
    /* 0x10 */ PackedGameAddress countdown_digit;
    /* 0x14 */ u16 unused_14[6];
} ContinuePlayer;

typedef struct {
    u16 step;
    u16 initialized;
    u16 player;
    u16 text_y, text_x;
    s8 countdown_digit;
    /* 0x0B */ u8 unused_0B[2];
    u8 last_digit;
    Field16 title_frame_delay;
    u16 title_frame_offset;
    Field16 digit_frame_delay;
    u16 digit_frame_offset;
} ContinuePanel;

typedef struct {
    u16 state;
    u8 wide_panel;
    u8 step;
    union {
        u16 both;
        struct { u8 frames, digit; } timer;
    } countdown;
    u8 player;
    /* 0x07 */ u8 unused_07;
    PackedGameAddress player_data;
    /* 0x0C */ u8 other_0C[8];
    /* 0x14 */ s16 unread_14;
} ContinueTask;

#define CONTINUE_TASK(pointer) ((ContinueTask *)(pointer))
extern ContinuePanel g_continue_panels[2];
extern ContinuePlayer continue_player1;
extern ContinuePlayer continue_player2;

#endif
