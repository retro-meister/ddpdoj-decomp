#ifndef DDPDOJ_DOLL_SELECT_H
#define DDPDOJ_DOLL_SELECT_H

#include "entity.h"
#include "game_address.h"

/* Input callbacks and text placement for one side of a selection screen. */
typedef struct {
    /* 0x00 */ u16 other_00;
    /* 0x02 */ u16 held[2];          /* input routines; the start-up fill puts their addresses here */
    /* 0x06 */ u16 pressed[2];
    /* 0x0A */ u16 text_x;
    /* 0x0C */ u16 text_y;
    /* 0x0E */ u16 unused_0E;
} SelectPlayerLayout;

typedef struct {
    Entity entity;
    /* 0x20 */ Field16 panel_x;
    /* 0x22 */ Field16 panel_draw;
    /* 0x24 */ Field16 panel_sprite;
    /* 0x26 */ Field16 alternate_panel_x;
    /* 0x28 */ Field16 restart_caption;
    /* 0x2A */ Field16 caption_timer;
    /* 0x2C */ Field16 caption_active;
    /* 0x2E */ Field16 countdown_bcd;
    u8 countdown_divider;
    u8 countdown_expired;
    /* 0x32 */ Field16 departure_frames;
    u8 hide_outer_panel;
    /* 0x35 */ u8 unread_35;
    /* 0x36 */ Field16 outer_panel_slide;
    /* 0x38 */ Field16 inner_panel_slide;
    /* 0x3A */ Field16 outer_panel_speed;
    /* 0x3C */ Field16 inner_panel_speed;
    /* 0x3E */ Field16 center_panel_slide;
    /* 0x40 */ Field16 ship_drop_height;
    /* 0x42 */ Field16 impact_frames;
    /* 0x44 */ Field16 impact_offset;
    /* 0x46 */ Field16 door_slide;
    /* 0x48 */ Field16 door_lead;
    /* 0x4A */ Field16 launch_displacement;
    /* 0x4C */ Field16 launch_speed;
    /* 0x4E */ Field16 trailing_panel_slide;
    /* 0x50 */ Field16 trailing_panel_speed;
    /* 0x52 */ Field16 trailing_step_offset;
    /* 0x54 */ Field16 launch_started;
    /* 0x56 */ Field16 ship_start_position[2];
    /* 0x5A */ Field16 ship_position_ready;
    /* 0x5C */ Field16 caption_page_offset;
    /* 0x5E */ Field16 other_side_revealed;
    /* 0x60 */ Field16 panel_zoom_offset;
    /* 0x62 */ Field16 panel_spread;
    /* 0x64 */ Field16 show_outer_panel;
    /* 0x66 */ Field16 detail_frame_offset;
    /* 0x68 */ Field16 unread_68;
    /* 0x6A */ Field16 zoom_frame_delay;
    /* 0x6C */ Field16 zoom_start_delay;
    /* 0x6E */ Field16 unused_6E;
} ShipSelectPanel;

#define SHIP_SELECT_PANEL(pointer) ((ShipSelectPanel *)(pointer))
extern ShipSelectPanel g_ship_select_state[2];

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

typedef struct {
    u16 prompt_y, prompt_x;
    PackedGameAddress held, pressed;
    PackedGameAddress spend_credit;
    PackedGameAddress choice;
    u16 cursor_palette;
    u16 ship_label_palettes[2];
    /* 0x1A */ u16 unused_1A[3];
} JoinSelectSide;

typedef struct {
    u16 state;
    /* 0x02 */ u8 other_02;
    u8 step;
    /* 0x04 */ u8 other_04[2];
    u8 player;
    /* 0x07 */ u8 other_07;
    PackedGameAddress side;
    /* 0x0C */ u8 unread_0C;
    u8 selection_step;
    u8 doll, ship;
    /* 0x10 */ u16 other_10;
    Field16 selection_timer;
    /* 0x14 */ s16 unread_14;
} JoinSelectTask;

#define JOIN_SELECT_TASK(pointer) ((JoinSelectTask *)(pointer))

void join_select_ship_get(void);
void join_select_doll_taken_check(void);
void join_select_doll_next_free(void);

extern JoinSelectSide join_select_p1_table, join_select_p2_table;

extern JoinChoice g_p1_join_choice;
extern JoinChoice g_p2_join_choice;
extern u16 join_ship_types[];
extern u16 join_doll_types[];

#endif
