#include "sprite_palette_data.h"
#include "doll_select.h"
#include "common.h"
#include "player_palette.h"
#include "entity.h"
extern u16 g_loop;

void select_other_side_get(void) {
    reg_d0.w = 0;
    if (reg_d7.sw == 0) {
        reg_d0.w = 1;
    }
}

s32 voice_ok();
s32 player_panel_show_unless_step_4();
s32 select_side_palette_load();

void select_palettes_load_both(void) {
    reg_d0.w = 0;
    select_side_palette_load();
    reg_d0.w = 1;
    select_side_palette_load();
    if (g_loop == 0) {
        voice_ok();
    }
    SHIP_SELECT_PANEL(reg_a6)->departure_frames.sh = 0;
    SHIP_SELECT_PANEL(reg_a6)->ship_position_ready.sh = 0;
    SHIP_SELECT_PANEL(reg_a6)->other_side_revealed.sh = 0;
    SHIP_SELECT_PANEL(reg_a6)->panel_zoom_offset.sh = 0;
    ENTITY(reg_a6)->flags.sb[0] = 7;
    select_other_side_get();
    player_panel_show_unless_step_4();
    if (reg_d7.h[0] != 0) {
        reg_a0 = (u8 *)(reg_a6 + sizeof(ShipSelectPanel));
    } else {
        reg_a0 = (u8 *)(reg_a6 - sizeof(ShipSelectPanel));
    }
    if ((g_loop != 0) || (*(u8 *)(reg_a0 + 1) == 0)) {
        select_other_side_get();
        reg_d0.h[0] += 1;
        reg_d0.h[0] &= 1;
        player_panel_show_unless_step_4();
    }
}

s32 game_ships_start();
s32 ship_select_apply();
s32 music_play_bgm2();
s32 sprite_palette_load();
s32 join_select_object_spawn();
s32 join_select_objects_update();
s32 select_panel_piece_0_draw();
s32 select_panel_piece_1_draw();
s32 select_panel_piece_3_draw();
s32 select_panel_piece_4_draw();
s32 select_panel_piece_5_draw();
s32 select_other_side_piece_draw();
s32 select_panel_piece_9_draw();
extern u16 select_side_draw_table[];
extern s16 g_departure_music_started;
extern s16 g_departure_ships_started;
extern u8 g_pad_vib_enabled;
extern u16 g_pad_vib_power_p2;
extern u16 g_pad_vib_power_p1;
extern u16 g_pad_vib_timer_p2;
extern u16 g_pad_vib_timer_p1;
extern u8 g_pad_vib_state_p2;
extern u8 g_pad_vib_state_p1;


void select_side_draw(void) {
    u8 bits;
    u8 *stack_a0;
    s32 keep_9c;
    s32 keep_98;

    join_select_objects_update();
    if (reg_d7.h[0] == 0) goto next_2;
    reg_a0 = reg_a6 + sizeof(ShipSelectPanel);
    goto next_3;
next_2:
    reg_a0 = reg_a6 - sizeof(ShipSelectPanel);
next_3:
    if (g_loop != 0) goto next_5;
    if (reg_a0[1] == 0) goto next_6;
    if (reg_a0[0] != 7) goto block_100;
    if (SHIP_SELECT_PANEL(reg_a6)->other_side_revealed.h != 0) goto next_6;
    SHIP_SELECT_PANEL(reg_a6)->other_side_revealed.h = 1;
next_5:
    select_other_side_get();
    reg_d0.h[0] += 1;
    reg_d0.h[0] &= 1;
    player_panel_show_unless_step_4();
next_6:
    if ((u16)g_departure_music_started != 0) goto next_7;
    g_departure_music_started = 1;
    music_play_bgm2();
next_7:
    SHIP_SELECT_PANEL(reg_a6)->departure_frames.h += 1;
    if (!((s32) SHIP_SELECT_PANEL(reg_a6)->outer_panel_slide.h < 0x3800)) goto next_11;
    SHIP_SELECT_PANEL(reg_a6)->outer_panel_speed.h += 9;
    reg_d0.h[0] = SHIP_SELECT_PANEL(reg_a6)->outer_panel_speed.h;
    SHIP_SELECT_PANEL(reg_a6)->outer_panel_slide.h += reg_d0.h[0];
next_11:
    if (!((s32) SHIP_SELECT_PANEL(reg_a6)->inner_panel_slide.h < 0x1C00)) goto next_20;
    SHIP_SELECT_PANEL(reg_a6)->inner_panel_speed.h += 4;
    reg_d0.h[0] = SHIP_SELECT_PANEL(reg_a6)->inner_panel_speed.h;
    SHIP_SELECT_PANEL(reg_a6)->inner_panel_slide.h += reg_d0.h[0];
next_20:
    if (!((s32) SHIP_SELECT_PANEL(reg_a6)->center_panel_slide.h < 0x7000)) goto next_30;
    SHIP_SELECT_PANEL(reg_a6)->center_panel_slide.h += 0x200;
next_30:
    if (!((s32) SHIP_SELECT_PANEL(reg_a6)->ship_drop_height.h < 0x14C0)) goto next_31;
    if (!((s32) SHIP_SELECT_PANEL(reg_a6)->door_lead.h < 0x3800)) goto next_31;
    SHIP_SELECT_PANEL(reg_a6)->door_lead.h += 0x33;
next_31:
    if ((s32) SHIP_SELECT_PANEL(reg_a6)->door_lead.h < 0x300) goto next_40;
    if (!((s32) SHIP_SELECT_PANEL(reg_a6)->door_slide.h < 0x7000)) goto next_40;
    SHIP_SELECT_PANEL(reg_a6)->door_slide.h += 0x33;
    bits = reg_a5[0xB];
    if (bits & 1) {
        reg_a5[0xB] = bits | 1;
        goto next_40;
    }
    reg_a5[0xB] = bits | 1;
    stack_a0 = reg_a0;
    reg_a0 = (u8 *)stage_sprite_colors_1a;
    reg_d0.w = 0x1A;
    sprite_palette_load();
    reg_d0.w = 0;
    reg_d1.w = 0;
    reg_d2.w = 0;
    reg_d3.w = 0;
    reg_d4.w = 0;
    reg_d0.b[0] = reg_a5[9];
    reg_d1.b[0] = reg_a5[5];
    reg_d2.b[0] = reg_a5[8];
    reg_d3.b[0] = reg_a5[4];
    keep_9c = g_p1_ship_palette_override;
    keep_98 = g_p2_ship_palette_override;
    ship_select_apply();
    g_p1_ship_palette_override = keep_9c;
    g_p2_ship_palette_override = keep_98;
    join_select_object_spawn();
    reg_a0 = stack_a0;
next_40:
    if (SHIP_SELECT_PANEL(reg_a6)->impact_frames.h == 0) goto next_41;
    SHIP_SELECT_PANEL(reg_a6)->impact_offset.h = 0x40;
    SHIP_SELECT_PANEL(reg_a6)->impact_frames.h -= 1;
    if (SHIP_SELECT_PANEL(reg_a6)->impact_frames.h != 0) goto next_41;
    SHIP_SELECT_PANEL(reg_a6)->impact_offset.h = 0;
next_41:
    if (SHIP_SELECT_PANEL(reg_a6)->ship_drop_height.h == 0) goto next_50;
    SHIP_SELECT_PANEL(reg_a6)->ship_drop_height.h -= 0x26;
    if (SHIP_SELECT_PANEL(reg_a6)->ship_drop_height.h == 0) goto next_42;
    if (0 > (s16) SHIP_SELECT_PANEL(reg_a6)->ship_drop_height.h) goto next_45;
    goto next_50;
next_45:
next_42:
    if (g_pad_vib_enabled == 0) goto next_46;
    if (reg_d7.h[0] == 0) goto next_44;
    g_pad_vib_state_p1 = 1;
    g_pad_vib_power_p1 = 0xA0;
    g_pad_vib_timer_p1 = 0x14;
    goto next_46;
next_44:
    g_pad_vib_state_p2 = 1;
    g_pad_vib_power_p2 = 0xA0;
    g_pad_vib_timer_p2 = 0x14;
next_46:
    SHIP_SELECT_PANEL(reg_a6)->impact_frames.h = 3;
    SHIP_SELECT_PANEL(reg_a6)->ship_drop_height.h = 0;
next_50:
    if ((s32) SHIP_SELECT_PANEL(reg_a6)->departure_frames.h < 0xF0) goto next_60;
    SHIP_SELECT_PANEL(reg_a6)->hide_outer_panel = 1;
    if (!((s32) SHIP_SELECT_PANEL(reg_a6)->launch_speed.h < 0x80)) goto next_51;
    if (!((s32) SHIP_SELECT_PANEL(reg_a6)->launch_displacement.h < 0x1800)) goto next_52;
    SHIP_SELECT_PANEL(reg_a6)->launch_speed.h += 1;
    reg_d0.h[0] = SHIP_SELECT_PANEL(reg_a6)->launch_speed.h;
    SHIP_SELECT_PANEL(reg_a6)->launch_displacement.h += reg_d0.h[0];
    goto next_60;
next_51:
    if (!((s32) SHIP_SELECT_PANEL(reg_a6)->launch_displacement.h < 0x1800)) goto next_52;
    reg_d0.h[0] = SHIP_SELECT_PANEL(reg_a6)->launch_speed.h;
    SHIP_SELECT_PANEL(reg_a6)->launch_displacement.h += reg_d0.h[0];
    goto next_60;
next_52:
    if (SHIP_SELECT_PANEL(reg_a6)->ship_position_ready.h != 0) goto block_end;
    SHIP_SELECT_PANEL(reg_a6)->launch_started.h = 1;
    if (SHIP_SELECT_PANEL(reg_a6)->launch_speed.h == 0) goto next_60;
    reg_d0.h[0] = SHIP_SELECT_PANEL(reg_a6)->launch_speed.h;
    SHIP_SELECT_PANEL(reg_a6)->launch_displacement.h += reg_d0.h[0];
    SHIP_SELECT_PANEL(reg_a6)->launch_speed.h -= 2;
    if (SHIP_SELECT_PANEL(reg_a6)->launch_speed.h == 0) goto next_53;
    if (0 > (s16) SHIP_SELECT_PANEL(reg_a6)->launch_speed.h) goto next_57;
    goto next_60;
next_57:
next_53:
    SHIP_SELECT_PANEL(reg_a6)->launch_speed.h = 0;
    SHIP_SELECT_PANEL(reg_a6)->ship_position_ready.h = 1;
    reg_d0.h[1] = SHIP_SELECT_PANEL(reg_a6)->ship_start_position[0].h;
    reg_d0.h[0] = SHIP_SELECT_PANEL(reg_a6)->ship_start_position[1].h;
    reg_d1.h[1] = SHIP_SELECT_PANEL(reg_a0)->ship_start_position[0].h;
    reg_d1.h[0] = SHIP_SELECT_PANEL(reg_a0)->ship_start_position[1].h;
    if (reg_d7.h[0] != 0) goto next_54;
    reg_tmp.w = reg_d0.w;
    reg_d0.w = reg_d1.w;
    reg_d1.w = reg_tmp.w;
next_54:
    if ((u16)g_departure_ships_started != 0) goto next_60;
    g_departure_ships_started = 1;
    game_ships_start();
    goto next_60;
block_end:
    ENTITY(reg_a6)->flags.b[0] = 8;
    reg_a0[0] = 8;
next_60:
    if ((s32) SHIP_SELECT_PANEL(reg_a6)->departure_frames.h < 0xAA) goto next_700;
    SHIP_SELECT_PANEL(reg_a6)->show_outer_panel.h = 0;
    if (SHIP_SELECT_PANEL(reg_a6)->panel_spread.h == 0x2600) goto next_700;
    SHIP_SELECT_PANEL(reg_a6)->panel_spread.h += 0x80;
    if ((s16) SHIP_SELECT_PANEL(reg_a6)->panel_spread.h < 0x2600) goto next_700;
    SHIP_SELECT_PANEL(reg_a6)->panel_spread.h = 0x2600;
next_700:
    if ((s32) SHIP_SELECT_PANEL(reg_a6)->departure_frames.h <= 0) goto next_80;
    if (SHIP_SELECT_PANEL(reg_a6)->zoom_start_delay.h == 0) goto next_75;
    SHIP_SELECT_PANEL(reg_a6)->zoom_start_delay.h -= 1;
    if (SHIP_SELECT_PANEL(reg_a6)->zoom_start_delay.h != 0) goto next_80;
next_75:
    reg_tmp.b[0] = SHIP_SELECT_PANEL(reg_a6)->zoom_frame_delay.b[1];
    SHIP_SELECT_PANEL(reg_a6)->zoom_frame_delay.b[1] -= 1;
    if ((s32) reg_tmp.b[0] > 0) goto next_80;
    SHIP_SELECT_PANEL(reg_a6)->zoom_frame_delay.b[1] = SHIP_SELECT_PANEL(reg_a6)->zoom_frame_delay.b[0];
    if (SHIP_SELECT_PANEL(reg_a6)->panel_zoom_offset.h == 0x3C) goto next_80;
    SHIP_SELECT_PANEL(reg_a6)->panel_zoom_offset.h += 4;
next_80:
    if ((s32) SHIP_SELECT_PANEL(reg_a6)->departure_frames.h < 0xF0) goto block_100;
    if (!((s32) SHIP_SELECT_PANEL(reg_a6)->trailing_panel_slide.h < 0x3800)) goto next_61;
    reg_a1 = (u8 *) select_side_draw_table;
    reg_d1.h[0] = SHIP_SELECT_PANEL(reg_a6)->trailing_step_offset.h;
    SHIP_SELECT_PANEL(reg_a6)->trailing_step_offset.h += 2;
    reg_d0.h[0] = (reg_d1.h[0] != 0) ? *(u16 *)((u8 *)reg_a1 + ((s16)reg_d1.h[0] & ~1)) : *(u16 *)reg_a1;
    if (reg_d0.h[0] != 0xFFFF) goto next_62;
    SHIP_SELECT_PANEL(reg_a6)->trailing_step_offset.h -= 2;
    reg_d0.h[0] = ((reg_d1.h[0] - 2) != 0) ? *(u16 *)((u8 *)reg_a1 + ((s16)(reg_d1.h[0] - 2) & ~1)) : *(u16 *)reg_a1;
next_62:
    SHIP_SELECT_PANEL(reg_a6)->trailing_panel_slide.h += reg_d0.h[0];
next_61:
    if (!((s32) SHIP_SELECT_PANEL(reg_a6)->trailing_panel_speed.h < 0x1C00)) goto block_100;
    reg_d0.h[0] = (s16) reg_d0.h[0] >> 1;
    SHIP_SELECT_PANEL(reg_a6)->trailing_panel_speed.h += reg_d0.h[0];
block_100:
    bits = reg_a5[2];
    if (bits & 1) {
        reg_a5[2] = bits | 1;
        goto next_110;
    }
    reg_a5[2] = bits | 1;
    select_panel_piece_0_draw();
    select_panel_piece_1_draw();
next_110:
    select_panel_piece_3_draw();
    bits = reg_a5[2];
    if (bits & 2) {
        reg_a5[2] = bits | 2;
        goto next_120;
    }
    reg_a5[2] = bits | 2;
    select_panel_piece_4_draw();
next_120:
    select_panel_piece_5_draw();
    select_other_side_piece_draw();
    select_panel_piece_9_draw();
}

u16 select_side_draw_table[128] = {
    0x0020, 0x0000, 0x0020, 0x0000, 0x0040, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0000, 0x0040, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
    0x0040, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0040,
    0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0040, 0x0000, 0x0000,
    0x0000, 0x0000, 0x0040, 0x0000, 0x0000, 0x0000, 0x0040, 0x0000,
    0x0000, 0x0000, 0x0040, 0x0000, 0x0000, 0x0040, 0x0000, 0x0000,
    0x0040, 0x0040, 0x0000, 0x0040, 0x0000, 0x0040, 0x0040, 0x0000,
    0x0040, 0x0040, 0x0000, 0x0040, 0x0040, 0x0040, 0x0000, 0x0040,
    0x0040, 0x0040, 0x0040, 0x0080, 0x0040, 0x0040, 0x0040, 0x0080,
    0x0040, 0x0040, 0x0040, 0x0080, 0x0040, 0x0040, 0x0080, 0x0040,
    0x0040, 0x0080, 0x0040, 0x0080, 0x0040, 0x0080, 0x0080, 0x0080,
    0x0080, 0x0080, 0x0080, 0x00C0, 0x0080, 0x0080, 0x0080, 0x00C0,
    0x0080, 0x0080, 0x0080, 0x00C0, 0x0080, 0x0080, 0x00C0, 0x0080,
    0x0080, 0x00C0, 0x0080, 0x00C0, 0x0080, 0x00C0, 0x00C0, 0x00C0,
    0x00C0, 0x0100, 0xFFFF, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000,
};
