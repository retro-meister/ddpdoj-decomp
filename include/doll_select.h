#ifndef DDPDOJ_DOLL_SELECT_H
#define DDPDOJ_DOLL_SELECT_H

#include "types.h"

/* Input callbacks and text placement for one side of a selection screen. */
typedef struct {
    /* 0x00 */ u16 other_00;
    /* 0x02 */ u16 held[2];          /* input routines; the start-up fill puts their addresses here */
    /* 0x06 */ u16 pressed[2];
    /* 0x0A */ u16 text_x;
    /* 0x0C */ u16 text_y;
    /* 0x0E */ u16 unused_0E;
} SelectPlayerLayout;

extern SelectPlayerLayout ship_select_sides[2];
extern u16 ship_select_opening_palettes[5][32];
extern u16 ship_select_preview_palettes[9][32];
extern u16 ship_select_panel_palettes[8][32];

extern SelectPlayerLayout doll_select_p1;
extern SelectPlayerLayout doll_select_p2;
extern char doll_select_blank[16];
extern u16 doll_select_values[4];
extern u16 doll_select_order_p1[4];
extern u16 doll_select_order_p2[4];

typedef struct {
    u8 doll;
    u8 ship;
    u8 unused_02[14]; /* 0x02 */
} JoinChoice;

extern JoinChoice g_p1_join_choice;
extern JoinChoice g_p2_join_choice;
extern u16 join_ship_types[];
extern u16 join_doll_types[];

#endif
