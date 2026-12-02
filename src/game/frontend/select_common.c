#include "doll_select.h"
#include "ship_exhaust.h"
#include "common.h"
#include "doll_captions.h"
#include "black_label.h"
#include "entity.h"

void select_piece_move(void);
void select_panel_piece_7_draw(void);
void select_other_side_piece_pick(void);
void select_panel_piece_8_draw(void);
void select_side_palette_step_entry(void);
void select_side_palette_load(void);
void select_side_palette_step(void);

s32 sprite_draw_keep();

void select_panel_piece_0_draw(void) {
    if (SHIP_SELECT_PANEL(reg_a6)->show_outer_panel.h == 0) goto block_rts;
    if (SHIP_SELECT_PANEL(reg_a6)->hide_outer_panel != 0) goto block_rts;
    reg_d1.w = 0x34010D00;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] += SHIP_SELECT_PANEL(reg_a6)->door_slide.h;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d2.w = 0xACE;
    reg_d3.h[0] = 0xC78;
    reg_d4.h[0] = 0x13;
    sprite_draw_keep();
    reg_d1.w = 0x21410D00;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] -= SHIP_SELECT_PANEL(reg_a6)->door_slide.h;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d2.w = 0xACF;
    sprite_draw_keep();
    reg_d1.w = 0x21810E00;
    reg_d1.h[0] -= SHIP_SELECT_PANEL(reg_a6)->door_lead.h;
    reg_d2.w = 0xADB;
    reg_d3.h[0] = 0x1650;
    reg_d4.h[0] = 0x14;
    sprite_draw_keep();
    reg_d1.h[0] = 0x1640;
    reg_d1.h[0] += SHIP_SELECT_PANEL(reg_a6)->door_lead.h;
    reg_d2.w = 0xADC;
    sprite_draw_keep();
block_rts:
    return;
}

s32 sprite_draw_layer1_zoom_keep();
typedef struct { u16 high, low; } PanelZoom;

extern PanelZoom select_panel_growing_zoom[];

void select_panel_piece_1_draw(void) {
    reg_d1.w = 0x48010000;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] += (SHIP_SELECT_PANEL(reg_a6)->panel_spread.h);
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d2.w = 0xAD0;
    reg_d3.h[0] = 0x14E0;
    reg_d4.h[0] = 0x10;
    reg_d1.w = 0xFE810000;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] -= (SHIP_SELECT_PANEL(reg_a6)->panel_spread.h);
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d2.w = 0xAD1;
    reg_d1.w = 0x10000;
    reg_d1.h[0] -= (SHIP_SELECT_PANEL(reg_a6)->panel_spread.h);
    reg_d2.w = 0xAD2;
    reg_d3.h[0] = 0x3840;
    reg_d1.w = 0x12800;
    reg_d1.h[0] += (SHIP_SELECT_PANEL(reg_a6)->panel_spread.h);
    reg_d2.w = 0xAD3;
    reg_a4 = (u8 *)select_panel_growing_zoom;
    reg_a4 += SHIP_SELECT_PANEL(reg_a6)->panel_zoom_offset.h;
    reg_d6.h[1] = ((PanelZoom *)reg_a4)->high;
    reg_d6.h[0] = ((PanelZoom *)reg_a4)->low;
    reg_d1.w = 0x48010000;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] += (SHIP_SELECT_PANEL(reg_a6)->trailing_panel_slide.h);
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d0.h[0] = (SHIP_SELECT_PANEL(reg_a6)->trailing_panel_speed.h);
    reg_d1.h[0] -= reg_d0.h[0];
    reg_d1.h[0] -= reg_d0.h[0];
    reg_d2.w = 0xAD0;
    reg_d3.h[0] = 0x14E0;
    reg_d4.h[0] = 0x10;
    sprite_draw_layer1_zoom_keep();
    reg_d1.w = 0xFE810000;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] -= (SHIP_SELECT_PANEL(reg_a6)->trailing_panel_slide.h);
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d0.h[0] = (SHIP_SELECT_PANEL(reg_a6)->trailing_panel_speed.h);
    reg_d1.h[0] += reg_d0.h[0];
    reg_d1.h[0] += reg_d0.h[0];
    reg_d2.w = 0xAD1;
    sprite_draw_layer1_zoom_keep();
    reg_d1.w = 0x10000;
    reg_d1.h[0] -= (SHIP_SELECT_PANEL(reg_a6)->trailing_panel_speed.h);
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d0.h[0] = (SHIP_SELECT_PANEL(reg_a6)->trailing_panel_slide.h);
    reg_d1.h[0] -= reg_d0.h[0];
    reg_d1.h[0] -= reg_d0.h[0];
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d2.w = 0xAD2;
    reg_d3.h[0] = 0x3840;
    sprite_draw_layer1_zoom_keep();
    reg_d1.w = 0x12800;
    reg_d1.h[0] += (SHIP_SELECT_PANEL(reg_a6)->trailing_panel_speed.h);
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d0.h[0] = (SHIP_SELECT_PANEL(reg_a6)->trailing_panel_slide.h);
    reg_d1.h[0] += reg_d0.h[0];
    reg_d1.h[0] += reg_d0.h[0];
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d2.w = 0xAD3;
    sprite_draw_layer1_zoom_keep();
    reg_d1.w = 0x48010000;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] += (SHIP_SELECT_PANEL(reg_a6)->trailing_panel_slide.h);
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d0.h[0] = (SHIP_SELECT_PANEL(reg_a6)->trailing_panel_speed.h);
    reg_d0.h[0] <<= 2;
    reg_d1.h[0] -= reg_d0.h[0];
    reg_d2.w = 0xAD0;
    reg_d3.h[0] = 0x14E0;
    reg_d4.h[0] = 0x10;
    reg_d1.w = 0xFE810000;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] -= (SHIP_SELECT_PANEL(reg_a6)->trailing_panel_slide.h);
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d0.h[0] = (SHIP_SELECT_PANEL(reg_a6)->trailing_panel_speed.h);
    reg_d0.h[0] <<= 2;
    reg_d1.h[0] += reg_d0.h[0];
    reg_d2.w = 0xAD1;
    reg_d1.w = 0x10000;
    reg_d1.h[0] -= (SHIP_SELECT_PANEL(reg_a6)->trailing_panel_speed.h);
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d0.h[0] = (SHIP_SELECT_PANEL(reg_a6)->trailing_panel_slide.h);
    reg_d0.h[0] <<= 2;
    reg_d1.h[0] -= reg_d0.h[0];
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d2.w = 0xAD2;
    reg_d3.h[0] = 0x3840;
    reg_d1.w = 0x12800;
    reg_d1.h[0] += (SHIP_SELECT_PANEL(reg_a6)->trailing_panel_speed.h);
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d0.h[0] = (SHIP_SELECT_PANEL(reg_a6)->trailing_panel_slide.h);
    reg_d0.h[0] <<= 2;
    reg_d1.h[0] += reg_d0.h[0];
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d2.w = 0xAD3;
    reg_d1.w = 0x48010000;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] += (SHIP_SELECT_PANEL(reg_a6)->trailing_panel_slide.h);
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d0.h[0] = (SHIP_SELECT_PANEL(reg_a6)->trailing_panel_speed.h);
    reg_d0.h[0] = (s16) reg_d0.h[0] >> 1;
    reg_d1.h[0] -= reg_d0.h[0];
    reg_d2.w = 0xAD0;
    reg_d3.h[0] = 0x14E0;
    reg_d4.h[0] = 0x10;
    reg_d1.w = 0xFE810000;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] -= (SHIP_SELECT_PANEL(reg_a6)->trailing_panel_slide.h);
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] -= (SHIP_SELECT_PANEL(reg_a6)->trailing_panel_speed.h);
    reg_d2.w = 0xAD1;
    reg_d1.w = 0x10000;
    reg_d1.h[0] -= (SHIP_SELECT_PANEL(reg_a6)->trailing_panel_speed.h);
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] += (SHIP_SELECT_PANEL(reg_a6)->trailing_panel_slide.h);
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d2.w = 0xAD2;
    reg_d3.h[0] = 0x3840;
    reg_d1.w = 0x12800;
    reg_d1.h[0] += (SHIP_SELECT_PANEL(reg_a6)->trailing_panel_speed.h);
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] -= (SHIP_SELECT_PANEL(reg_a6)->trailing_panel_slide.h);
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d2.w = 0xAD3;
}

extern u16 g_frame_mod4;
extern u16 g_frame_mod2;

void select_panel_piece_2_draw(void) {
    u32 i;

    if (SHIP_SELECT_PANEL(reg_a6)->launch_started.h == 0) goto block_rts;
    if (g_frame_mod2 == 0) goto block_rts;
    reg_a0 = (u8 *)selection_exhaust_by_ship;
    reg_a1 = (u8 *)exhaust_placement_by_ship;
    i = reg_d5.h[0];
    reg_tmp.h[1] = (i != 0) ? *(u16 *)(reg_a0 + ((s16) i & ~1)) : *(u16 *)reg_a0;
    reg_tmp.h[0] = (((u16) i + 2) != 0) ? *(u16 *)(reg_a0 + ((s16) ((u16) i + 2) & ~1)) : *(u16 *)reg_a0;
    reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    reg_d0.h[0] = g_frame_mod4;
    reg_d0.h[0] *= 2;
    reg_d0.h[0] &= 4;
    reg_d2.h[1] = (reg_d0.h[0] != 0) ? *(u16 *)(reg_a0 + ((s16) reg_d0.h[0] & ~1)) : *(u16 *)reg_a0;
    reg_d2.h[0] = (((u16) reg_d0.h[0] + 2) != 0) ? *(u16 *)(reg_a0 + ((s16) ((u16) reg_d0.h[0] + 2) & ~1)) : *(u16 *)reg_a0;
    reg_tmp.h[1] = (i != 0) ? *(u16 *)(reg_a1 + ((s16) i & ~1)) : *(u16 *)reg_a1;
    reg_tmp.h[0] = (((u16) i + 2) != 0) ? *(u16 *)(reg_a1 + ((s16) ((u16) i + 2) & ~1)) : *(u16 *)reg_a1;
    reg_a1 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] -= 0xFA00;
    reg_d1.h[0] += *(u16 *)reg_a1;
    reg_a1 += 2;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] -= 0xFC00;
    reg_d1.h[0] += *(u16 *)reg_a1;
    reg_a1 += 2;
    reg_d3.h[0] = *(u16 *)reg_a1;
    reg_a1 += 2;
    reg_d4.h[0] = 0x1A;
    sprite_draw_keep();
block_rts:
    return;
}

extern PanelZoom select_panel_shrinking_zoom[];
extern u8 select_panel_piece_3_draw_table_2[];

void select_panel_piece_3_draw(void) {
    if (reg_d7.h[0] == 0) goto block_2p;
    reg_d1.w = 0x37800D40;
    reg_d1.h[0] -= SHIP_SELECT_PANEL(reg_a6)->ship_drop_height.h;
    reg_d1.h[0] -= SHIP_SELECT_PANEL(reg_a6)->impact_offset.h;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] += 0xFE80;
    reg_d1.h[0] -= SHIP_SELECT_PANEL(reg_a6)->launch_displacement.h;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] += 0x780;
    SHIP_SELECT_PANEL(reg_a6)->ship_start_position[0].h = reg_d1.h[1];
    SHIP_SELECT_PANEL(reg_a6)->ship_start_position[1].h = reg_d1.h[0];
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] += 0xFA00;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] += 0xFC00;
    reg_d5.h[0] = ENTITY(reg_a6)->y.h;
    reg_d5.h[0] += reg_d5.h[0];
    reg_d5.h[0] += reg_d5.h[0];
    reg_a0 = (u8 *)select_panel_piece_3_draw_table_2;
    reg_d2.h[1] = (reg_d5.h[0] != 0) ? *(u16 *)((u8 *)reg_a0 + ((s16)reg_d5.h[0] & ~1)) : *(u16 *)reg_a0;
    reg_d2.h[0] = (((u16) reg_d5.h[0] + 2) != 0) ? *(u16 *)((u8 *)reg_a0 + ((s16)((u16) reg_d5.h[0] + 2) & ~1)) : *(u16 *)reg_a0;
    reg_d3.h[0] = 0x620;
    reg_d4.h[0] = 0;
    reg_a0 = (u8 *)select_panel_shrinking_zoom;
    reg_a0 += SHIP_SELECT_PANEL(reg_a6)->panel_zoom_offset.h;
    reg_d6.h[1] = ((PanelZoom *)reg_a0)->high;
    reg_d6.h[0] = ((PanelZoom *)reg_a0)->low;
    sprite_draw_layer1_zoom_keep();
    select_panel_piece_2_draw();
    reg_d1.w = 0x21810040;
    reg_d1.h[0] -= SHIP_SELECT_PANEL(reg_a6)->ship_drop_height.h;
    reg_d1.h[0] -= SHIP_SELECT_PANEL(reg_a6)->impact_offset.h;
    reg_d1.h[0] -= SHIP_SELECT_PANEL(reg_a6)->trailing_panel_speed.h;
    reg_d1.h[0] -= SHIP_SELECT_PANEL(reg_a6)->trailing_panel_speed.h;
    reg_d2.w = 0xACD;
    reg_d3.h[0] = 0x1668;
    reg_d4.h[0] = 0x11;
    reg_a0 = (u8 *)select_panel_growing_zoom;
    reg_a0 += SHIP_SELECT_PANEL(reg_a6)->panel_zoom_offset.h;
    reg_d6.h[1] = ((PanelZoom *)reg_a0)->high;
    reg_d6.h[0] = ((PanelZoom *)reg_a0)->low;
    sprite_draw_layer1_zoom_keep();
    return;
block_2p:
    reg_d1.w = 0x37802A80;
    reg_d1.h[0] += SHIP_SELECT_PANEL(reg_a6)->ship_drop_height.h;
    reg_d1.h[0] += SHIP_SELECT_PANEL(reg_a6)->impact_offset.h;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] += 0xFE80;
    reg_d1.h[0] -= SHIP_SELECT_PANEL(reg_a6)->launch_displacement.h;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] += 0xF880;
    SHIP_SELECT_PANEL(reg_a6)->ship_start_position[0].h = reg_d1.h[1];
    SHIP_SELECT_PANEL(reg_a6)->ship_start_position[1].h = reg_d1.h[0];
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] += 0xFA00;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] += 0xFC00;
    reg_d5.h[0] = ENTITY(reg_a6)->y.h;
    reg_d5.h[0] += reg_d5.h[0];
    reg_d5.h[0] += reg_d5.h[0];
    reg_a0 = (u8 *)select_panel_piece_3_draw_table_2;
    reg_d2.h[1] = (reg_d5.h[0] != 0) ? *(u16 *)((u8 *)reg_a0 + ((s16)reg_d5.h[0] & ~1)) : *(u16 *)reg_a0;
    reg_d2.h[0] = (((u16) reg_d5.h[0] + 2) != 0) ? *(u16 *)((u8 *)reg_a0 + ((s16)((u16) reg_d5.h[0] + 2) & ~1)) : *(u16 *)reg_a0;
    reg_d3.h[0] = 0x620;
    reg_d4.h[0] = 1;
    reg_a0 = (u8 *)select_panel_shrinking_zoom;
    reg_a0 += SHIP_SELECT_PANEL(reg_a6)->panel_zoom_offset.h;
    reg_d6.h[1] = ((PanelZoom *)reg_a0)->high;
    reg_d6.h[0] = ((PanelZoom *)reg_a0)->low;
    sprite_draw_layer1_zoom_keep();
    select_panel_piece_2_draw();
    reg_d1.w = 0x21811D80;
    reg_d1.h[0] += SHIP_SELECT_PANEL(reg_a6)->ship_drop_height.h;
    reg_d1.h[0] += SHIP_SELECT_PANEL(reg_a6)->impact_offset.h;
    reg_d1.h[0] += SHIP_SELECT_PANEL(reg_a6)->trailing_panel_speed.h;
    reg_d1.h[0] += SHIP_SELECT_PANEL(reg_a6)->trailing_panel_speed.h;
    reg_d2.w = 0xACD;
    reg_d3.h[0] = 0x1668;
    reg_d4.h[0] = 0x11;
    reg_d4.h[0] |= 0x40;
    reg_a0 = (u8 *)select_panel_growing_zoom;
    reg_a0 += SHIP_SELECT_PANEL(reg_a6)->panel_zoom_offset.h;
    reg_d6.h[1] = ((PanelZoom *)reg_a0)->high;
    reg_d6.h[0] = ((PanelZoom *)reg_a0)->low;
    sprite_draw_layer1_zoom_keep();
}

void select_panel_piece_4_draw(void) {
    reg_d1.w = 0x38001C00;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] += 0xC800;
    reg_d1.h[0] += SHIP_SELECT_PANEL(reg_a6)->center_panel_slide.h;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] += 0xE400;
    reg_d2.w = 0xACC;
    reg_d3.h[0] = 0x38E0;
    reg_d4.h[0] = 0x15;
    sprite_draw_keep();
    reg_d2.w = 0xACC;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] -= SHIP_SELECT_PANEL(reg_a6)->center_panel_slide.h;
    reg_d1.h[0] -= SHIP_SELECT_PANEL(reg_a6)->center_panel_slide.h;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d4.h[0] |= 0x6000;
    sprite_draw_keep();
}


s32 sprite_draw_layer5_keep();
s32 player_panel_step_get();
extern u8 select_side_begin_table[];
extern u8 select_side_begin_table_2[];
extern u8 g_ship_select_pulse_finished;
extern u8 g_setting_start_round;

void select_side_begin(void) {
    u8 *save_a0;
    u8 *save_a1;
    u8 *save_a2;
    u8 *save_a3;
    u8 *save_a4;
    u8 *save_a5;
    u32 save_d0;
    u32 save_d7;
    u16 temp_a0;
    u8 *temp_s5;

    reg_a0 = (u8 *)select_side_begin_table;
    if (reg_d7.h[0] != 0) {
        reg_a0 = (u8 *)select_side_begin_table_2;
    }
    if ((g_setting_start_round != 0) || (g_ship_select_pulse_finished != 0) || (reg_d0.h[0] = reg_d7.h[0], reg_d0.h[0] += 1, reg_d0.h[0] &= 1, player_panel_step_get(), (reg_d0.h[0] == 4)) || (temp_s5 = reg_a6, ((*(u8 *)((u8 *)(temp_s5) + (1))) != 0))) {
        reg_d0.h[0] = reg_d7.h[0];
        reg_d0.h[0] += 1;
        reg_d0.h[0] &= 1;
        select_side_palette_load();
        return;
    }
    save_d7 = reg_d7.w;
    save_a0 = reg_a0;
    save_a1 = reg_a1;
    save_a2 = reg_a2;
    save_a3 = reg_a3;
    save_a4 = reg_a4;
    save_a5 = reg_a5;
    reg_d0.w = 0;
    select_side_palette_step_entry();
    reg_d7.w = save_d7;
    reg_a0 = save_a0;
    reg_a1 = save_a1;
    reg_a2 = save_a2;
    reg_a3 = save_a3;
    reg_a4 = save_a4;
    reg_a5 = save_a5;
    reg_a6 = temp_s5;
    if (cond_flag == 0) {
        save_d0 = reg_d0.w;
        reg_d0.h[0] = reg_d7.h[0];
        reg_d0.h[0] += 1;
        reg_d0.h[0] &= 1;
        select_side_palette_load();
        reg_d0.w = save_d0;
        reg_d1.h[1] = *(u16 *)reg_a0;
        reg_a0 += 2;
        reg_d1.h[0] = *(u16 *)reg_a0;
        reg_a0 += 2;
        reg_tmp.w = reg_d1.w;
        reg_a0 += reg_d0.h[0];
        reg_d1.h[1] = reg_tmp.h[0];
        reg_d1.h[0] = reg_tmp.h[1];
        reg_d1.h[0] += 0x7FFF + 0x7A01;
        reg_tmp.w = reg_d1.w;
        reg_d1.h[1] = reg_tmp.h[0];
        reg_d1.h[0] = reg_tmp.h[1];
        reg_d1.h[0] += 0x7FFF + 0x6C01;
        reg_d2.h[1] = *(u16 *)reg_a0;
        temp_a0 = *(u16 *)(reg_a0 + 2);
        reg_d2.h[0] = temp_a0;
        reg_d3.h[0] = 0x6A0;
        reg_d4.h[0] = 0xB;
        sprite_draw_layer5_keep();
    }
}

extern u8 select_panel_piece_5_draw_table[];
extern u8 select_panel_piece_5_draw_table_2[];
extern u8 select_panel_piece_5_draw_table_3[];
extern u8 select_panel_piece_5_draw_table_4[];
extern u16 g_game_frame;
extern u16 g_loop;

void select_panel_piece_5_draw(void) {
    u16 temp_a0_2;
    u16 temp_a0_3;
    u16 temp_a0_4;
    u16 temp_a0_5;
    u16 temp_a0_6;
    u16 temp_a0_7;
    u8 temp_a0;

    reg_a0 = select_panel_piece_5_draw_table_2;
    reg_a1 = select_panel_piece_5_draw_table_4;
    reg_d6.h[0] = SHIP_SELECT_PANEL(reg_a6)->outer_panel_slide.h;
    reg_d6.h[0] *= 0xFFFF;
    if (reg_d7.h[0] != 0) {
        reg_a0 = select_panel_piece_5_draw_table;
        reg_a1 = select_panel_piece_5_draw_table_3;
        reg_d6.h[0] = SHIP_SELECT_PANEL(reg_a6)->outer_panel_slide.h;
    }
    SHIP_SELECT_PANEL(reg_a6)->caption_active.sh = 0;
    if (ENTITY(reg_a6)->flags.b[0] == 1) {
        if (ENTITY(reg_a6)->y.h != 0) {
            reg_d0.h[0] = ENTITY(reg_a6)->hit_x_plus.h;
            if (*(u16 *)reg_a1 == reg_d0.h[0]) {
                SHIP_SELECT_PANEL(reg_a6)->caption_active.sh = 1;
            } else {
                reg_a2 = reg_a6 + 0x10;
                reg_d1.h[0] = *(u16 *)(reg_a1 + 2);
                reg_d5.h[0] = *(u16 *)reg_a1;
                select_piece_move();
            }
            goto block_11;
        }
        ENTITY(reg_a6)->hit_y_plus.sh = 0x60;
        ENTITY(reg_a6)->hit_y_minus.sh = 0xC00;
        reg_d0.h[0] = ENTITY(reg_a6)->hit_x_plus.h;
        reg_d1.h[0] = *(u16 *)(reg_a1 + 4);
        if (reg_d7.h[0] == 0) {
            reg_tmp.w = reg_d0.w;
            reg_d0.w = reg_d1.w;
            reg_d1.w = reg_tmp.w;
        }
        if ((s16) reg_d1.h[0] < (s16) reg_d0.h[0]) {
            reg_d1.h[0] = *(u16 *)(reg_a1 + 6);
            ENTITY(reg_a6)->hit_x_plus.h += reg_d1.h[0];
block_11:
            reg_d1.h[0] = *(u16 *)(reg_a1 + 8);
            reg_d1.h[0] += 0xE600 & 0xFFFF;
            reg_tmp.w = reg_d1.w;
            reg_d1.h[1] = reg_tmp.h[0];
            reg_d1.h[0] = reg_tmp.h[1];
            reg_d1.h[0] = ENTITY(reg_a6)->hit_x_plus.h;
            reg_d1.h[0] += 0x7FFF + 0x6601;
            reg_d2.h[1] = *(u16 *)reg_a0;
            reg_d2.h[0] = *(u16 *)(reg_a0 + 2);
            reg_d3.h[0] = 0x1AD0;
            reg_d4.h[0] = *(u16 *)(reg_a1 + 0xA);
            sprite_draw_keep();
            reg_d1.h[0] = *(u16 *)(reg_a1 + 8);
            reg_d1.h[0] += 0x7FFF + 0x7A01;
            reg_d1.h[0] += *(u16 *)(reg_a1 + 0x12);
            reg_tmp.w = reg_d1.w;
            reg_d1.h[1] = reg_tmp.h[0];
            reg_d1.h[0] = reg_tmp.h[1];
            reg_d1.h[0] = ENTITY(reg_a6)->hit_x_plus.h;
            reg_d1.h[0] += 0x7FFF + 0x7001;
            reg_d1.h[0] += *(u16 *)(reg_a1 + 0x14);
            reg_d2.w = 3;
            reg_d2.h[0] &= g_game_frame;
            reg_tmp.h[1] = *(u16 *)(reg_a0 + 0x14);
            reg_tmp.h[0] = *(u16 *)(reg_a0 + 0x16);
            reg_d2.w += reg_tmp.w;
            reg_d3.h[0] = 0x680;
            reg_d4.h[0] = *(u16 *)(reg_a1 + 0xE);
            sprite_draw_keep();
        }
        if (ENTITY(reg_a6)->y.h == 0) {
            reg_d0.h[0] = ENTITY(reg_a6)->look.h;
            if (*(u16 *)reg_a1 == reg_d0.h[0]) {
                SHIP_SELECT_PANEL(reg_a6)->caption_active.sh = 1;
            } else {
                reg_a2 = reg_a6 + 0xA;
                reg_d1.h[0] = *(u16 *)(reg_a1 + 2);
                reg_d5.h[0] = *(u16 *)reg_a1;
                select_piece_move();
            }
            goto block_20;
        }
        ENTITY(reg_a6)->draw.sh = 0x60;
        ENTITY(reg_a6)->sprite.sh = 0xC00;
        reg_d0.h[0] = ENTITY(reg_a6)->look.h;
        reg_d1.h[0] = *(u16 *)(reg_a1 + 4);
        if (reg_d7.h[0] == 0) {
            reg_tmp.w = reg_d0.w;
            reg_d0.w = reg_d1.w;
            reg_d1.w = reg_tmp.w;
        }
        if ((s16) reg_d1.h[0] < (s16) reg_d0.h[0]) {
            reg_d1.h[0] = *(u16 *)(reg_a1 + 6);
            ENTITY(reg_a6)->look.h += reg_d1.h[0];
block_20:
            reg_d1.h[0] = *(u16 *)(reg_a1 + 8);
            reg_d1.h[0] += 0xE600 & 0xFFFF;
            reg_tmp.w = reg_d1.w;
            reg_d1.h[1] = reg_tmp.h[0];
            reg_d1.h[0] = reg_tmp.h[1];
            reg_d1.h[0] = ENTITY(reg_a6)->look.h;
            reg_d1.h[0] += 0x7FFF + 0x6601;
            reg_d2.h[1] = *(u16 *)(reg_a0 + 4);
            reg_d2.h[0] = *(u16 *)(reg_a0 + 6);
            reg_d3.h[0] = 0x1AD0;
            reg_d4.h[0] = *(u16 *)(reg_a1 + 0xC);
            sprite_draw_keep();
            reg_d1.h[0] = *(u16 *)(reg_a1 + 8);
            reg_d1.h[0] += 0x7FFF + 0x7C01;
            reg_d1.h[0] += *(u16 *)(reg_a1 + 0x16);
            reg_tmp.w = reg_d1.w;
            reg_d1.h[1] = reg_tmp.h[0];
            reg_d1.h[0] = reg_tmp.h[1];
            reg_d1.h[0] = ENTITY(reg_a6)->look.h;
            reg_d1.h[0] += 0x7FFF + 0x7001;
            reg_d1.h[0] += *(u16 *)(reg_a1 + 0x18);
            reg_d2.w = 3;
            reg_d2.h[0] &= g_game_frame;
            reg_tmp.h[1] = *(u16 *)(reg_a0 + 0x18);
            reg_tmp.h[0] = *(u16 *)(reg_a0 + 0x1A);
            reg_d2.w += reg_tmp.w;
            reg_d3.h[0] = 0x480;
            reg_d4.h[0] = *(u16 *)(reg_a1 + 0x10);
            sprite_draw_keep();
        }
    }
    temp_a0 = ENTITY(reg_a6)->flags.b[0];
    if ((temp_a0 == 4) || (temp_a0 == 7)) {
        if (ENTITY(reg_a6)->x.h == 2) {
            reg_d0.h[0] = SHIP_SELECT_PANEL(reg_a6)->alternate_panel_x.h;
            temp_a0_2 = *(u16 *)reg_a1;
            if (temp_a0_2 == reg_d0.h[0]) {
                SHIP_SELECT_PANEL(reg_a6)->caption_active.sh = 1;
            } else {
                reg_a2 = reg_a6 + 0x22;
                reg_d1.h[0] = *(u16 *)(reg_a1 + 2);
                reg_d5.h[0] = *(u16 *)reg_a1;
                select_piece_move();
            }
            goto block_31;
        }
        SHIP_SELECT_PANEL(reg_a6)->panel_draw.sh = 0x60;
        SHIP_SELECT_PANEL(reg_a6)->panel_sprite.sh = 0xC00;
        reg_d0.h[0] = SHIP_SELECT_PANEL(reg_a6)->alternate_panel_x.h;
        reg_d1.h[0] = *(u16 *)(reg_a1 + 4);
        if (reg_d7.h[0] == 0) {
            reg_tmp.w = reg_d0.w;
            reg_d0.w = reg_d1.w;
            reg_d1.w = reg_tmp.w;
        }
        if ((s16) reg_d1.h[0] < (s16) reg_d0.h[0]) {
            reg_d1.h[0] = *(u16 *)(reg_a1 + 6);
            SHIP_SELECT_PANEL(reg_a6)->alternate_panel_x.h += reg_d1.h[0];
block_31:
            if (g_loop == 0) {
                reg_d1.h[0] = *(u16 *)(reg_a1 + 8);
                reg_d1.h[0] += 0xE600 & 0xFFFF;
                reg_d1.h[0] += reg_d6.h[0];
                reg_tmp.w = reg_d1.w;
                reg_d1.h[1] = reg_tmp.h[0];
                reg_d1.h[0] = reg_tmp.h[1];
                reg_d1.h[0] = SHIP_SELECT_PANEL(reg_a6)->alternate_panel_x.h;
                reg_d1.h[0] += 0x7FFF + 0x6601;
                reg_d2.h[1] = *(u16 *)(reg_a0 + 8);
                temp_a0_3 = *(u16 *)(reg_a0 + 0xA);
                reg_d2.h[0] = temp_a0_3;
                reg_d3.h[0] = 0x1AD0;
                reg_d4.h[0] = 0x1B;
                sprite_draw_keep();
            }
        }
        if (ENTITY(reg_a6)->x.h == 1) {
            reg_d0.h[0] = SHIP_SELECT_PANEL(reg_a6)->panel_x.h;
            temp_a0_4 = *(u16 *)reg_a1;
            if (temp_a0_4 == reg_d0.h[0]) {
                SHIP_SELECT_PANEL(reg_a6)->caption_active.sh = 1;
            } else {
                reg_a2 = reg_a6 + 0x1C;
                reg_d1.h[0] = *(u16 *)(reg_a1 + 2);
                reg_d5.h[0] = *(u16 *)reg_a1;
                select_piece_move();
            }
            goto block_41;
        }
        ENTITY(reg_a6)->attr.sh = 0x60;
        ENTITY(reg_a6)->misc.sh = 0xC00;
        reg_d0.h[0] = SHIP_SELECT_PANEL(reg_a6)->panel_x.h;
        reg_d1.h[0] = *(u16 *)(reg_a1 + 4);
        if (reg_d7.h[0] == 0) {
            reg_tmp.w = reg_d0.w;
            reg_d0.w = reg_d1.w;
            reg_d1.w = reg_tmp.w;
        }
        if ((s16) reg_d1.h[0] < (s16) reg_d0.h[0]) {
            reg_d1.h[0] = *(u16 *)(reg_a1 + 6);
            SHIP_SELECT_PANEL(reg_a6)->panel_x.h += reg_d1.h[0];
block_41:
            if (g_loop == 0) {
                reg_d1.h[0] = *(u16 *)(reg_a1 + 8);
                reg_d1.h[0] += 0xE600 & 0xFFFF;
                reg_d1.h[0] += reg_d6.h[0];
                reg_tmp.w = reg_d1.w;
                reg_d1.h[1] = reg_tmp.h[0];
                reg_d1.h[0] = reg_tmp.h[1];
                reg_d1.h[0] = SHIP_SELECT_PANEL(reg_a6)->panel_x.h;
                reg_d1.h[0] += 0x7FFF + 0x6601;
                reg_d2.h[1] = *(u16 *)(reg_a0 + 0xC);
                temp_a0_5 = *(u16 *)(reg_a0 + 0xE);
                reg_d2.h[0] = temp_a0_5;
                reg_d3.h[0] = 0x1AD0;
                reg_d4.h[0] = 0x19;
                sprite_draw_keep();
            }
        }
        if (ENTITY(reg_a6)->x.h == 0) {
            reg_d0.h[0] = ENTITY(reg_a6)->move.h;
            temp_a0_6 = *(u16 *)reg_a1;
            if (temp_a0_6 == reg_d0.h[0]) {
                SHIP_SELECT_PANEL(reg_a6)->caption_active.sh = 1;
            } else {
                reg_a2 = reg_a6 + 0x16;
                reg_d1.h[0] = *(u16 *)(reg_a1 + 2);
                reg_d5.h[0] = *(u16 *)reg_a1;
                select_piece_move();
            }
            goto block_51;
        }
        ENTITY(reg_a6)->hit_x_minus.sh = 0x60;
        ENTITY(reg_a6)->hp.sh = 0xC00;
        reg_d0.h[0] = ENTITY(reg_a6)->move.h;
        reg_d1.h[0] = *(u16 *)(reg_a1 + 4);
        if (reg_d7.h[0] == 0) {
            reg_tmp.w = reg_d0.w;
            reg_d0.w = reg_d1.w;
            reg_d1.w = reg_tmp.w;
        }
        if ((s16) reg_d1.h[0] < (s16) reg_d0.h[0]) {
            reg_d1.h[0] = *(u16 *)(reg_a1 + 6);
            ENTITY(reg_a6)->move.h += reg_d1.h[0];
block_51:
            if (g_loop == 0) {
                reg_d1.h[0] = *(u16 *)(reg_a1 + 8);
                reg_d1.h[0] += 0xE600 & 0xFFFF;
                reg_d1.h[0] += reg_d6.h[0];
                reg_tmp.w = reg_d1.w;
                reg_d1.h[1] = reg_tmp.h[0];
                reg_d1.h[0] = reg_tmp.h[1];
                reg_d1.h[0] = ENTITY(reg_a6)->move.h;
                reg_d1.h[0] += 0x7FFF + 0x6601;
                reg_d2.h[1] = *(u16 *)(reg_a0 + 0x10);
                temp_a0_7 = *(u16 *)(reg_a0 + 0x12);
                reg_d2.h[0] = temp_a0_7;
                reg_d3.h[0] = 0x1AD0;
                reg_d4.h[0] = 0x18;
                sprite_draw_keep();
            }
        }
    }
}

s32 velocity_from_direction();

void select_piece_move(void) {
    reg_d0.h[0] = *(u16 *)reg_a2;
    velocity_from_direction();
    *(u16 *)(reg_a2 + 4) += reg_d3.h[0];
    reg_d2.h[0] = reg_d5.h[0];
    reg_d0.h[0] = *(u16 *)(reg_a2 + 4);
    reg_d0.h[0] -= reg_d2.h[0];
    if (0 > (s16)(reg_d0.h[0])) {
        reg_d0.h[0] *= 0xFFFF;
    }
    if ((s32) *(u16 *)(reg_a2 + 2) > (s32) reg_d0.h[0]) {
        *(u16 *)reg_a2 >>= 1;
        *(u16 *)(reg_a2 + 2) >>= 1;
        if ((s16) *(u16 *)(reg_a2 + 2) < 0x21) {
            *(u16 *)(reg_a2 + 4) = (u16) reg_d5.h[0];
            *(u16 *)(reg_a2 + 2) = 0U;
        }
    }
}

extern u16 select_panel_piece_6_draw_table[];
extern u16 select_panel_piece_6_draw_table_2[];
extern u16 select_panel_piece_6_draw_table_3[];
extern u16 select_panel_piece_6_draw_table_4[];

void select_panel_piece_6_draw(void) {
    u8 *save_a0;

    reg_a0 = (u8 *)(select_panel_piece_6_draw_table_4);
    reg_a1 = (u8 *)(select_panel_piece_6_draw_table_2);
    reg_a2 = (u8 *)&doll_preview_choices[1];
    reg_a3 = (u8 *)&doll_caption_pages[1].pages;
    if (reg_d7.h[0] == 0) goto load_doll_preview;
    reg_a0 = (u8 *)(select_panel_piece_6_draw_table_3);
    reg_a1 = (u8 *)(select_panel_piece_6_draw_table);
    reg_a2 = (u8 *)&doll_preview_choices[0];
    reg_a3 = (u8 *)&doll_caption_pages[0].pages;
load_doll_preview:
    reg_d0.h[0] = ENTITY(reg_a6)->x.h;
    reg_d0.h[0] += reg_d0.h[0];
    reg_d0.h[0] += reg_d0.h[0];
    reg_tmp.h[1] = (reg_d0.h[0] != 0) ? *(u16 *)((u8 *)reg_a2 + ((s16)reg_d0.h[0] & ~1)) : *(u16 *)reg_a2;
    reg_tmp.h[0] = (((u16) reg_d0.h[0] + 2) != 0) ? *(u16 *)((u8 *)reg_a2 + ((s16)((u16) reg_d0.h[0] + 2) & ~1)) : *(u16 *)reg_a2;
    reg_a2 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    if (ENTITY(reg_a6)->flags.b[0] != 4) goto finish_panel;
    if (SHIP_SELECT_PANEL(reg_a6)->restart_caption.h == 0) goto update_caption_page;
    SHIP_SELECT_PANEL(reg_a6)->restart_caption.h = 0;
    SHIP_SELECT_PANEL(reg_a6)->caption_timer.h = 0xB4;
    SHIP_SELECT_PANEL(reg_a6)->caption_page_offset.h = 4;
update_caption_page:
    reg_d0.h[0] = ENTITY(reg_a6)->x.h;
    reg_d1.h[0] = 0;
    reg_d0.h[0] += reg_d0.h[0];
    reg_d0.h[0] += reg_d0.h[0];
    if (SHIP_SELECT_PANEL(reg_a6)->caption_active.h == 0) goto draw_first_caption;
    SHIP_SELECT_PANEL(reg_a6)->caption_timer.h -= 1;
    if (!(0 > (s16) SHIP_SELECT_PANEL(reg_a6)->caption_timer.h)) goto choose_caption_page;
    SHIP_SELECT_PANEL(reg_a6)->caption_timer.h = 0xB4;
    SHIP_SELECT_PANEL(reg_a6)->caption_page_offset.h += 4;
    if (SHIP_SELECT_PANEL(reg_a6)->caption_page_offset.h != 0xC) goto choose_caption_page;
    SHIP_SELECT_PANEL(reg_a6)->caption_page_offset.h = 0;
choose_caption_page:
    reg_d1.h[0] = SHIP_SELECT_PANEL(reg_a6)->caption_page_offset.h;
    if (reg_d1.h[0] == 0) goto draw_first_caption;
    if (reg_d1.h[0] == 4) goto draw_animated_caption;
    if (reg_d1.h[0] == 8) goto draw_last_caption;
    return;
draw_first_caption:
    reg_tmp.h[1] = (reg_d1.h[0] != 0) ? *(u16 *)((u8 *)reg_a3 + ((s16)reg_d1.h[0] & ~1)) : *(u16 *)reg_a3;
    reg_tmp.h[0] = (((u16) reg_d1.h[0] + 2) != 0) ? *(u16 *)((u8 *)reg_a3 + ((s16)((u16) reg_d1.h[0] + 2) & ~1)) : *(u16 *)reg_a3;
    reg_a3 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    reg_tmp.h[1] = (reg_d0.h[0] != 0) ? *(u16 *)((u8 *)reg_a3 + ((s16)reg_d0.h[0] & ~1)) : *(u16 *)reg_a3;
    reg_tmp.h[0] = (((u16) reg_d0.h[0] + 2) != 0) ? *(u16 *)((u8 *)reg_a3 + ((s16)((u16) reg_d0.h[0] + 2) & ~1)) : *(u16 *)reg_a3;
    reg_a3 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    reg_d1.h[1] = *(u16 *)reg_a3;
    reg_a3 += 2;
    reg_d1.h[0] = *(u16 *)reg_a3;
    reg_a3 += 2;
    reg_d3.h[0] = *(u16 *)reg_a3;
    reg_a3 += 2;
    reg_d2.h[1] = *(u16 *)reg_a3;
    reg_a3 += 2;
    reg_d2.h[0] = *(u16 *)reg_a3;
    reg_a3 += 2;
    goto submit_caption;
draw_animated_caption:
    reg_tmp.h[1] = (reg_d1.h[0] != 0) ? *(u16 *)((u8 *)reg_a3 + ((s16)reg_d1.h[0] & ~1)) : *(u16 *)reg_a3;
    reg_tmp.h[0] = ((reg_d1.h[0] + 2) != 0) ? *(u16 *)((u8 *)reg_a3 + ((s16)(reg_d1.h[0] + 2) & ~1)) : *(u16 *)reg_a3;
    reg_a3 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    reg_tmp.h[1] = (reg_d0.h[0] != 0) ? *(u16 *)((u8 *)reg_a3 + ((s16)reg_d0.h[0] & ~1)) : *(u16 *)reg_a3;
    reg_tmp.h[0] = (((u16) reg_d0.h[0] + 2) != 0) ? *(u16 *)((u8 *)reg_a3 + ((s16)((u16) reg_d0.h[0] + 2) & ~1)) : *(u16 *)reg_a3;
    reg_a3 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    save_a0 = reg_a0;
    reg_d1.h[1] = *(u16 *)reg_a3;
    reg_a3 += 2;
    reg_d1.h[0] = *(u16 *)reg_a3;
    reg_a3 += 2;
    reg_d3.h[0] = *(u16 *)reg_a3;
    reg_a3 += 2;
    reg_tmp.h[1] = *(u16 *)reg_a3;
    reg_a3 += 2;
    reg_tmp.h[0] = *(u16 *)reg_a3;
    reg_a3 += 2;
    reg_d2.w = 0xE;
    reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    reg_d2.h[0] &= g_game_frame;
    reg_d2.h[0] += reg_d2.h[0];
    reg_d2.h[1] = (reg_d2.h[0] != 0) ? *(u16 *)((u8 *)reg_a0 + ((s16)reg_d2.h[0] & ~1)) : *(u16 *)reg_a0;
    reg_d2.h[0] = ((reg_d2.h[0] + 2) != 0) ? *(u16 *)((u8 *)reg_a0 + ((s16)(reg_d2.h[0] + 2) & ~1)) : *(u16 *)reg_a0;
    reg_a0 = save_a0;
    goto submit_caption;
draw_last_caption:
    reg_tmp.h[1] = (reg_d1.h[0] != 0) ? *(u16 *)((u8 *)reg_a3 + ((s16)reg_d1.h[0] & ~1)) : *(u16 *)reg_a3;
    reg_tmp.h[0] = ((reg_d1.h[0] + 2) != 0) ? *(u16 *)((u8 *)reg_a3 + ((s16)(reg_d1.h[0] + 2) & ~1)) : *(u16 *)reg_a3;
    reg_a3 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    reg_tmp.h[1] = (reg_d0.h[0] != 0) ? *(u16 *)((u8 *)reg_a3 + ((s16)reg_d0.h[0] & ~1)) : *(u16 *)reg_a3;
    reg_tmp.h[0] = (((u16) reg_d0.h[0] + 2) != 0) ? *(u16 *)((u8 *)reg_a3 + ((s16)((u16) reg_d0.h[0] + 2) & ~1)) : *(u16 *)reg_a3;
    reg_a3 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    reg_d1.h[1] = *(u16 *)reg_a3;
    reg_a3 += 2;
    reg_d1.h[0] = *(u16 *)reg_a3;
    reg_a3 += 2;
    reg_d3.h[0] = *(u16 *)reg_a3;
    reg_a3 += 2;
    reg_d2.h[1] = *(u16 *)reg_a3;
    reg_a3 += 2;
    reg_d2.h[0] = *(u16 *)reg_a3;
    reg_a3 += 2;
submit_caption:
    reg_d4.h[0] = 0x12;
    sprite_draw_keep();
    if (g_frame_mod2 == 0) goto draw_preview;
    reg_d1.h[0] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d1.h[0] += 0xE600 & 0xFFFF;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] = *(u16 *)reg_a0;
    reg_d1.h[0] += 0xE600;
    reg_d0.h[0] = ENTITY(reg_a6)->x.h;
    reg_d0.h[0] += reg_d0.h[0];
    reg_d0.h[0] += reg_d0.h[0];
    reg_d2.h[1] = (reg_d0.h[0] != 0) ? *(u16 *)((u8 *)reg_a1 + ((s16)reg_d0.h[0] & ~1)) : *(u16 *)reg_a1;
    reg_d2.h[0] = (((u16) reg_d0.h[0] + 2) != 0) ? *(u16 *)((u8 *)reg_a1 + ((s16)((u16) reg_d0.h[0] + 2) & ~1)) : *(u16 *)reg_a1;
    reg_d3.h[0] = 0x1AD0;
    reg_d4.h[0] = 0x12;
    sprite_draw_keep();
draw_preview:
    reg_d1.h[1] = *(u16 *)reg_a2;
    reg_a2 += 2;
    reg_d1.h[0] = *(u16 *)reg_a2;
    reg_a2 += 2;
draw_preview_piece:
    reg_d3.h[0] = *(u16 *)reg_a2;
    reg_a2 += 2;
    reg_tmp.h[1] = *(u16 *)reg_a2;
    reg_a2 += 2;
    reg_tmp.h[0] = *(u16 *)reg_a2;
    reg_a2 += 2;
    reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    reg_d2.w = 0xE;
    reg_d2.h[0] &= g_game_frame;
    reg_d2.h[0] += reg_d2.h[0];
    reg_d2.h[1] = (reg_d2.h[0] != 0) ? *(u16 *)((u8 *)reg_a0 + ((s16)reg_d2.h[0] & ~1)) : *(u16 *)reg_a0;
    reg_d2.h[0] = ((reg_d2.h[0] + 2) != 0) ? *(u16 *)((u8 *)reg_a0 + ((s16)(reg_d2.h[0] + 2) & ~1)) : *(u16 *)reg_a0;
    reg_d4.h[0] = 0x12;
    sprite_draw_keep();
    reg_d1.h[1] = *(u16 *)reg_a2;
    reg_a2 += 2;
    reg_d1.h[0] = *(u16 *)reg_a2;
    reg_a2 += 2;
    if (reg_d1.w != 0) goto draw_preview_piece;
finish_panel:
    return;
}


void select_other_side_piece_draw(void) {
    reg_a1 = reg_a6 - 0x70;
    if (reg_d7.h[0] != 0) {
        reg_a1 = reg_a6 + 0x70;
    }
    if (reg_d7.h[0] == 0) {
        select_other_side_piece_pick();
        return;
    }
    if (reg_a1[1] != 0) {
        select_panel_piece_7_draw();
    } else {
        select_panel_piece_8_draw();
        select_panel_piece_7_draw();
    }
}

void select_panel_piece_7_draw(void) {
    if (g_loop != 0) goto block_rts;
    reg_d1.w = 0x5B001C00;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] += 0xEA00;
    reg_d1.h[0] += SHIP_SELECT_PANEL(reg_a6)->outer_panel_slide.h;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] += 0xE400;
    reg_d2.w = 0xAD8;
    reg_d3.h[0] = 0x16E0;
    reg_d4.h[0] = 0x16;
    sprite_draw_keep();
    reg_d1.w = 0x3FC03000;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] += 0xF600;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] += 0xF800;
    reg_d1.h[0] += SHIP_SELECT_PANEL(reg_a6)->inner_panel_slide.h;
    reg_d2.w = 0xAD9;
    reg_d3.h[0] = 0xA40;
    reg_d4.h[0] = 0x16;
    sprite_draw_keep();
block_rts:
    return;
}


void select_other_side_piece_pick(void) {
    if (*(u8 *)(reg_a1 + 1) != 0) {
        select_panel_piece_8_draw();
        return;
    }
    select_panel_piece_7_draw();
    select_panel_piece_8_draw();
}

void select_panel_piece_8_draw(void) {
    if (g_loop != 0) goto block_rts;
    reg_d1.w = 0x15401C00;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] -= SHIP_SELECT_PANEL(reg_a6)->outer_panel_slide.h;
    reg_d1.h[0] += 0xEA00;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] += 0xE400;
    reg_d2.w = 0xAD8;
    reg_d3.h[0] = 0x16E0;
    reg_d4.h[0] = 0x16;
    reg_d4.h[0] |= 0x60;
    sprite_draw_keep();
    reg_d1.w = 0x30000800;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] += 0xF600;
    reg_tmp.w = reg_d1.w;
    reg_d1.h[1] = reg_tmp.h[0];
    reg_d1.h[0] = reg_tmp.h[1];
    reg_d1.h[0] += 0xF800;
    reg_d1.h[0] -= SHIP_SELECT_PANEL(reg_a6)->inner_panel_slide.h;
    reg_d2.w = 0xADA;
    reg_d3.h[0] = 0xA40;
    reg_d4.h[0] = 0x16;
    sprite_draw_keep();
block_rts:
    return;
}

extern u8 select_panel_piece_9_draw_table[];
extern u8 select_panel_piece_9_draw_table_2[];
extern u8 select_panel_piece_9_draw_table_3[];

void select_panel_piece_9_draw(void) {
    reg_a0 = (u8 *)select_panel_piece_9_draw_table;
    reg_d5.h[0] = SHIP_SELECT_PANEL(reg_a6)->inner_panel_slide.h;
    if (reg_d7.h[0] != 0) goto next_0;
    reg_a0 = (u8 *)select_panel_piece_9_draw_table_2;
    reg_d5.h[0] *= 0xFFFF;
next_0:
    if (ENTITY(reg_a6)->flags.b[0] < 7) goto next_1;
    reg_a0 += 0x18;
    goto next_2;
next_1:
    reg_d1.h[1] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d1.h[0] = *(u16 *)reg_a0;
    reg_a0 += 2;
    if (g_frame_mod2 == 0) goto next_3;
    reg_d2.w = 0xA9D;
    if (ENTITY(reg_a6)->flags.b[0] != 4) goto next_4;
    reg_d2.w = 0xA9E;
next_4:
    reg_d3.h[0] = 0x458;
    reg_d4.h[0] = 0x12;
    sprite_draw_keep();
next_3:
    reg_d1.h[1] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d1.h[0] = *(u16 *)reg_a0;
    reg_a0 += 2;
    if (SHIP_SELECT_PANEL(reg_a6)->caption_active.h == 0) goto next_5;
    reg_a1 = (u8 *)select_panel_piece_9_draw_table_3;
    reg_a1 += SHIP_SELECT_PANEL(reg_a6)->detail_frame_offset.h;
    reg_d2.h[1] = *(u16 *)reg_a1;
    reg_d2.h[0] = *(u16 *)(reg_a1 + 2);
    reg_d3.h[0] = 0xE20;
    reg_d4.h[0] = 0x17;
    SHIP_SELECT_PANEL(reg_a6)->detail_frame_offset.h += 4;
    if (SHIP_SELECT_PANEL(reg_a6)->detail_frame_offset.h != 0x30) goto next_6;
    SHIP_SELECT_PANEL(reg_a6)->detail_frame_offset.h = 0;
next_6:
    if (reg_d7.h[0] != 0) goto next_7;
    reg_d4.h[0] |= 0x60;
next_7:
    sprite_draw_keep();
next_5:
    reg_d1.h[1] = *(u16 *)reg_a0;
    reg_d1.h[0] = *(u16 *)(reg_a0 + 2);
    reg_d2.h[1] = *(u16 *)(reg_a0 + 4);
    reg_d2.h[0] = *(u16 *)(reg_a0 + 6);
    reg_d3.h[0] = 0x630;
    reg_d4.h[0] = 0x12;
    if (GAME_RULE(ENTITY(reg_a6)->flags.b[0] != 1, 1)) goto next_8;
    if (ENTITY(reg_a6)->y.h == 0) goto next_9;
next_8:
    sprite_draw_keep();
next_9:
    reg_d1.h[1] = *(u16 *)(reg_a0 + 8);
    reg_d1.h[0] = *(u16 *)(reg_a0 + 0xA);
    reg_d2.h[1] = *(u16 *)(reg_a0 + 0xC);
    reg_d2.h[0] = *(u16 *)(reg_a0 + 0xE);
    if (GAME_RULE(ENTITY(reg_a6)->flags.b[0] != 1, 1)) goto next_10;
    if (ENTITY(reg_a6)->y.h == 1) goto next_11;
next_10:
    sprite_draw_keep();
next_11:
    reg_a0 += 0x10;
next_2:
    if (g_loop != 0) return;
    reg_d1.h[1] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d1.h[0] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d1.h[0] += reg_d5.h[0];
    reg_d2.h[1] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d2.h[0] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d3.h[0] = 0x218;
    reg_d4.h[0] = 0x12;
    sprite_draw_keep();
    reg_d1.h[1] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d1.h[0] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d1.h[0] += reg_d5.h[0];
    reg_d2.h[1] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d2.h[0] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d0.w = 0;
    reg_d0.h[0] = SHIP_SELECT_PANEL(reg_a6)->countdown_bcd.h;
    reg_d0.h[0] &= 0xF0;
    reg_d0.h[0] >>= 4;
    reg_d2.w += reg_d0.w;
    reg_d3.h[0] = 0x818;
    reg_d4.h[0] = 0x12;
    reg_d6.w = 0x80005000;
    sprite_draw_layer1_zoom_keep();
    reg_d2.h[1] = (*(u16 *)((u8 *)(reg_a0) + (-4)));
    reg_d2.h[0] = (*(u16 *)((u8 *)(reg_a0) + (-2)));
    reg_d1.h[0] -= 0x3C0;
    reg_d0.w = 0;
    reg_d0.h[0] = SHIP_SELECT_PANEL(reg_a6)->countdown_bcd.h;
    reg_d0.h[0] &= 0xF00;
    reg_d0.h[0] >>= 8;
    reg_d2.w += reg_d0.w;
    reg_d6.w = 0x80005000;
    sprite_draw_layer1_zoom_keep();
    reg_d1.h[1] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d1.h[0] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d1.h[0] += reg_d5.h[0];
    reg_d2.h[1] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d2.h[0] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_d0.w = 0xF;
    reg_d0.h[0] &= SHIP_SELECT_PANEL(reg_a6)->countdown_bcd.h;
    reg_d2.w += reg_d0.w;
    reg_d3.h[0] = 0x610;
    reg_d4.h[0] = 0x12;
    reg_d6.w = 0x80005000;
    sprite_draw_layer1_zoom_keep();
}


void select_side_palette_step_entry(void) {
    select_side_palette_step();
}

s32 text_layer_print();
extern u8 join_blank_prompt[][16];
typedef struct { u16 column, row; } JoinPromptCell;
extern JoinPromptCell join_prompt_cells[];

void select_side_palette_load(void) {
    u8 *save_a0;
    u8 *save_a1;
    u8 *save_a2;
    u8 *save_a3;
    u8 *save_a4;
    u8 *save_a5;
    u8 *save_a6;
    u32 save_d0;
    u32 save_d1;
    u32 save_d2;
    u32 save_d3;
    u32 save_d4;
    u32 save_d5;
    u32 save_d6;
    u32 save_d7;
    u16 temp_a0;

    temp_a0 = reg_d0.h[0];
    save_d0 = reg_d0.w;
    save_d1 = reg_d1.w;
    save_d2 = reg_d2.w;
    save_d3 = reg_d3.w;
    save_d4 = reg_d4.w;
    save_d5 = reg_d5.w;
    save_d6 = reg_d6.w;
    save_d7 = reg_d7.w;
    save_a0 = reg_a0;
    save_a1 = reg_a1;
    save_a2 = reg_a2;
    save_a3 = reg_a3;
    save_a4 = reg_a4;
    save_a6 = reg_a6;
    reg_a4 = (u8 *)&join_prompt_cells[0];
    save_a5 = reg_a5;
    if (temp_a0 != 0) {
        reg_a4 = (u8 *)&join_prompt_cells[1];
    }
    reg_d4.h[0] = temp_a0;
    reg_a0 = (u8 *)join_blank_prompt;
    reg_d0.h[0] = ((JoinPromptCell *)reg_a4)->row;
    reg_d1.h[0] = ((JoinPromptCell *)reg_a4)->column;
    reg_d2.h[0] = 0;
    text_layer_print();
    reg_a0 += 0x10;
    reg_d1.h[0] -= 1;
    text_layer_print();
    reg_d0.w = save_d0;
    reg_d1.w = save_d1;
    reg_d2.w = save_d2;
    reg_d3.w = save_d3;
    reg_d4.w = save_d4;
    reg_d5.w = save_d5;
    reg_d6.w = save_d6;
    reg_d7.w = save_d7;
    reg_a0 = save_a0;
    reg_a1 = save_a1;
    reg_a2 = save_a2;
    reg_a3 = save_a3;
    reg_a4 = save_a4;
    reg_a5 = save_a5;
    reg_a6 = save_a6;
}

s32 credits_get();
s32 coins_get();
s32 p1_credits_get();
s32 text_layer_put_hex_digit();
extern u8 join_insert_coins_prompt[][16];
extern u8 join_insert_more_coin_prompt[][16];
extern u8 join_insert_one_more_coin_prompt[][16];
extern u8 g_setting_chute_type;
extern u8 g_setting_coin_mode;

void select_side_palette_step(void) {
    cond_flag = 0;
    reg_a4 = (u8 *)&join_prompt_cells[0];
    if (reg_d7.h[0] != 0) goto next_1;
    reg_a4 = (u8 *)&join_prompt_cells[1];
next_1:
    p1_credits_get();
    if (reg_d7.h[0] != 0) goto next_2;
    if (g_setting_chute_type != 1) goto next_2;
    reg_d0.h[0] = reg_d1.h[0];
next_2:
    if (reg_d0.h[0] != 0) goto block_4;
    reg_d0.b[0] = g_setting_coin_mode;
    if (reg_d0.b[0] == 0x12) goto block_5;
    if (reg_d0.b[0] == 0x11) goto block_7;
    if ((s8) reg_d0.b[0] > 8) goto block_7;
    goto block_6;
block_4:
    reg_d0.h[0] = 4;
    return;
block_5:
    reg_d0.h[0] = 4;
    return;
block_6:
    reg_d0.h[0] = 0;
    return;
block_7:
    if (reg_d7.h[0] != 0) goto next_8;
    coins_get();
    goto next_9;
next_8:
    credits_get();
next_9:
    if (reg_d0.h[0] != 1) goto next_10;
    if (reg_d1.h[0] != 0) goto block_4;
    goto block_6;
next_10:
    if (reg_d1.h[0] != 0) goto next_11;
    reg_d4.h[0] = reg_d0.h[0];
    reg_a0 = (u8 *)join_insert_coins_prompt;
    reg_d0.h[0] = ((JoinPromptCell *)reg_a4)->row;
    reg_d1.h[0] = ((JoinPromptCell *)reg_a4)->column;
    reg_d2.h[0] = 0;
    text_layer_print();
    reg_a0 += 0x10;
    reg_d1.h[0] -= 1;
    text_layer_print();
    reg_d0.h[0] = 1;
    reg_d0.h[0] += ((JoinPromptCell *)reg_a4)->row;
    text_layer_put_hex_digit();
    cond_flag = 1;
    return;
next_11:
    reg_d0.h[0] -= reg_d1.h[0];
    if (0 >= (s16) reg_d0.h[0]) goto block_4;
    if ((reg_d0.h[0] & 0xFFFF) == 1) goto next_12;
    reg_d4.h[0] = reg_d0.h[0];
    reg_a0 = (u8 *)join_insert_more_coin_prompt;
    reg_d0.h[0] = ((JoinPromptCell *)reg_a4)->row;
    reg_d1.h[0] = ((JoinPromptCell *)reg_a4)->column;
    reg_d2.h[0] = 0;
    text_layer_print();
    reg_a0 += 0x10;
    reg_d1.h[0] -= 1;
    text_layer_print();
    reg_d0.h[0] = 1;
    reg_d0.h[0] += ((JoinPromptCell *)reg_a4)->row;
    text_layer_put_hex_digit();
    cond_flag = 1;
    return;
next_12:
    reg_a0 = (u8 *)join_insert_one_more_coin_prompt;
    reg_d0.h[0] = ((JoinPromptCell *)reg_a4)->row;
    reg_d1.h[0] = ((JoinPromptCell *)reg_a4)->column;
    reg_d2.h[0] = 0;
    text_layer_print();
    reg_a0 += 0x10;
    reg_d1.h[0] -= 1;
    text_layer_print();
    cond_flag = 1;
}

PanelZoom select_panel_growing_zoom[16] = {
    {0x8000, 0x8000}, {0x8800, 0x8800}, {0x9000, 0x9000}, {0x9800, 0x9800},
    {0xA000, 0xA000}, {0xA800, 0xA800}, {0xB000, 0xB000}, {0xB800, 0xB800},
    {0xC000, 0xC000}, {0xC800, 0xC800}, {0xD000, 0xD000}, {0xD800, 0xD800},
    {0xE000, 0xE000}, {0xE800, 0xE800}, {0xF000, 0xF000}, {0xF800, 0xF800},
};

PanelZoom select_panel_shrinking_zoom[16] = {
    {0xF800, 0xF800}, {0xF000, 0xF000}, {0xE800, 0xE800}, {0xE000, 0xE000},
    {0xD800, 0xD800}, {0xD000, 0xD000}, {0xC800, 0xC800}, {0xC000, 0xC000},
    {0xB800, 0xB800}, {0xB000, 0xB000}, {0xA800, 0xA800}, {0xA000, 0xA000},
    {0x9800, 0x9800}, {0x9000, 0x9000}, {0x8800, 0x8800}, {0x8000, 0x8000},
};

u8 select_side_begin_table[16] = {
    0x00, 0x1E, 0x80, 0x1F, 0x00, 0x00, 0x9C, 0x0A, 0x00, 0x00, 0x81, 0x0A, 0x00, 0x00, 0x00, 0x00,
};

u8 select_side_begin_table_2[16] = {
    0x40, 0x52, 0x40, 0x18, 0x00, 0x00, 0x9C, 0x0A, 0x00, 0x00, 0x7B, 0x0A, 0x00, 0x00, 0x00, 0x00,
};

u8 select_panel_piece_5_draw_table[32] = {
    0x00, 0x00, 0xDE, 0x0A, 0x00, 0x00, 0xDD, 0x0A, 0x00, 0x00, 0xF1, 0x0A, 0x00, 0x00, 0xF3, 0x0A,
    0x00, 0x00, 0xF5, 0x0A, 0x00, 0x00, 0xE5, 0x0A, 0x00, 0x00, 0xE1, 0x0A, 0x00, 0x00, 0x00, 0x00,
};

u8 select_panel_piece_5_draw_table_2[32] = {
    0x00, 0x00, 0xE0, 0x0A, 0x00, 0x00, 0xDF, 0x0A, 0x00, 0x00, 0xF2, 0x0A, 0x00, 0x00, 0xF4, 0x0A,
    0x00, 0x00, 0xF6, 0x0A, 0x00, 0x00, 0xED, 0x0A, 0x00, 0x00, 0xE9, 0x0A, 0x00, 0x00, 0x00, 0x00,
};

u8 select_panel_piece_5_draw_table_3[32] = {
    0x00, 0x1A, 0x10, 0x00, 0x00, 0xE6, 0x00, 0xFA, 0x40, 0x52, 0x1C, 0x00, 0x1A, 0x00, 0x0D, 0x00,
    0x0C, 0x00, 0x00, 0xEC, 0x00, 0xF8, 0x00, 0xEC, 0x00, 0xF8, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

u8 select_panel_piece_5_draw_table_4[32] = {
    0x40, 0x1E, 0x30, 0x00, 0x00, 0x52, 0x00, 0x06, 0x00, 0x1E, 0x1E, 0x00, 0x1D, 0x00, 0x0F, 0x00,
    0x0E, 0x00, 0x00, 0x14, 0x00, 0x06, 0x00, 0x12, 0x00, 0x06, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

#define CAPTION_CHOICES { { { 0, 1 }, { 2, 3 }, { 4, 5 } }, { 0, 0 } }

DollCaptionPages doll_caption_pages[2] = {
    { CAPTION_CHOICES, { CAPTION_CHOICES, CAPTION_CHOICES, CAPTION_CHOICES } },
    { CAPTION_CHOICES, { CAPTION_CHOICES, CAPTION_CHOICES, CAPTION_CHOICES } },
};

#undef CAPTION_CHOICES

DollCaption doll_captions[2][3][3] = {
    {
        {
            { 0x3A81, 0x05C0, 0x0288, { { 0, 0x0AC2 } } },
            { 0x3A81, 0x05C0, 0x0288, { { 0, 0x0ABF } } },
            { 0x3A81, 0x0480, 0x0288, { { 0, 0x0ABC } } },
        },
        {
            { 0x3A81, 0x05C0, 0x0288, { { 3, 0x0004 } } },
            { 0x3A81, 0x0600, 0x0288, { { 3, 0x0004 } } },
            { 0x3A81, 0x0540, 0x0288, { { 3, 0x0004 } } },
        },
        {
            { 0x3A81, 0x05C0, 0x0288, { { 0, 0x0AC4 } } },
            { 0x3A81, 0x05C0, 0x0288, { { 0, 0x0AC1 } } },
            { 0x3A81, 0x04C0, 0x0288, { { 0, 0x0ABE } } },
        },
    },
    {
        {
            { 0x3141, 0x10C0, 0x0288, { { 0, 0x0AC2 } } },
            { 0x3141, 0x10C0, 0x0288, { { 0, 0x0ABF } } },
            { 0x3141, 0x10C0, 0x0288, { { 0, 0x0ABC } } },
        },
        {
            { 0x3141, 0x10C0, 0x0288, { { 3, 0x0004 } } },
            { 0x3141, 0x1100, 0x0288, { { 3, 0x0004 } } },
            { 0x3141, 0x1180, 0x0288, { { 3, 0x0004 } } },
        },
        {
            { 0x3141, 0x10C0, 0x0288, { { 0, 0x0AC4 } } },
            { 0x3141, 0x10C0, 0x0288, { { 0, 0x0AC1 } } },
            { 0x3141, 0x1140, 0x0288, { { 0, 0x0ABE } } },
        },
    },
};

DollCaptionFrame doll_caption_frames[3][8] = {
    {
        { 0, 0x0AC3 }, { 0, 0x0AC3 }, { 0, 0x0AC3 }, { 0, 0x0AC3 },
        { 0, 0x0AC3 }, { 0, 0x0AC3 }, { 0, 0x0AC3 }, { 0, 0x0AC3 },
    },
    {
        { 0, 0x0AC0 }, { 0, 0x0AC0 }, { 0, 0x0AC0 }, { 0, 0x0AC0 },
        { 0, 0x0AC0 }, { 0, 0x0AC0 }, { 0, 0x0AC0 }, { 0, 0x0AC0 },
    },
    {
        { 0, 0x0ABD }, { 0, 0x0ABD }, { 0, 0x0ABD }, { 0, 0x0ABD },
        { 0, 0x0ABD }, { 0, 0x0ABD }, { 0, 0x0ABD }, { 0, 0x0ABD },
    },
};

#ifdef DDPDOJ_PC
#include <stddef.h>
_Static_assert(sizeof(DollCaption) == 16, "doll caption stride");
_Static_assert(offsetof(DollCaption, art) == 6, "doll caption artwork offset");
_Static_assert(sizeof(DollCaptionChoices) == 16, "caption address table size");
_Static_assert(sizeof(DollCaptionPages) == 64, "caption page tables per player");
#endif

DollCaptionChoices doll_preview_choices[2] = {
    { { { 0, 1 }, { 2, 3 }, { 4, 5 } }, { 0, 0 } },
    { { { 0, 1 }, { 2, 3 }, { 4, 5 } }, { 0, 0 } },
};

DollAttackPreviews doll_attack_previews = {
    {
        { { 0x4781, 0x0E40, 0x0A40, { 3, 4 } }, { 0, 0 }, 0 },
        { { 0x43C1, 0x1180, 0x0E28, { 3, 4 } }, { 0, 0 }, 0 },
    },
    {
        {
            { 0x4441, 0x0440, 0x0C40, { 3, 4 } },
            { 0x45C1, 0x1940, 0x0C30, { 8, 9 } },
        },
        { 0, 0 },
    },
    {
        { { 0x1541, 0x1980, 0x0A40, { 3, 4 } }, { 0, 0 }, 0 },
        { { 0x1101, 0x1C40, 0x0E28, { 3, 4 } }, { 0, 0 }, 0 },
    },
    { 0 },
    {
        {
            { 0x1201, 0x1080, 0x0C40, { 3, 4 } },
            { 0x1381, 0x2580, 0x0C30, { 8, 9 } },
        },
        { 0, 0 },
    },
};

DollCaptionFrame doll_attack_frames[4][8] = {
    {
        { 0, 0x0AA0 }, { 0, 0x0AA1 }, { 0, 0x0AA2 }, { 0, 0x0AA3 },
        { 0, 0x0AA4 }, { 0, 0x0AA5 }, { 0, 0x0AA6 }, { 0, 0x0AA7 },
    },
    {
        { 0, 0x0A94 }, { 0, 0x0A95 }, { 0, 0x0A96 }, { 0, 0x0A97 },
        { 0, 0x0A98 }, { 0, 0x0A99 }, { 0, 0x0A9A }, { 0, 0x0A9B },
    },
    {
        { 0, 0x0A8C }, { 0, 0x0A8D }, { 0, 0x0A8E }, { 0, 0x0A8F },
        { 0, 0x0A90 }, { 0, 0x0A91 }, { 0, 0x0A92 }, { 0, 0x0A93 },
    },
    {
        { 0, 0x0A84 }, { 0, 0x0A85 }, { 0, 0x0A86 }, { 0, 0x0A87 },
        { 0, 0x0A88 }, { 0, 0x0A89 }, { 0, 0x0A8A }, { 0, 0x0A8B },
    },
};

#ifdef DDPDOJ_PC
_Static_assert(sizeof(DollPreviewPiece) == 10, "doll attack preview piece stride");
_Static_assert(offsetof(DollAttackPreviews, p2_single) == 0x38, "second player preview offset");
_Static_assert(offsetof(DollAttackPreviews, p2_pair) == 0x60, "second player paired preview offset");
_Static_assert(sizeof(DollAttackPreviews) == 128, "doll attack preview layout");
#endif

u16 select_panel_piece_6_draw_table[8] = {
    0x0000, 0x0A7D, 0x0000, 0x0A7A, 0x0000, 0x0A78, 0x0000, 0x0000,
};

u16 select_panel_piece_6_draw_table_2[8] = {
    0x0000, 0x0A83, 0x0000, 0x0A80, 0x0000, 0x0A7E, 0x0000, 0x0000,
};

u8 select_panel_piece_9_draw_table[48] = {
    0x41, 0x65, 0x40, 0x0D, 0x01, 0x4F, 0x00, 0x30, 0x01, 0x60, 0x00, 0x01, 0x00, 0x00, 0x79, 0x0A,
    0x01, 0x60, 0x80, 0x23, 0x00, 0x00, 0x7C, 0x0A, 0x41, 0x39, 0x80, 0x31, 0x00, 0x00, 0x9F, 0x0A,
    0x01, 0x38, 0x80, 0x2D, 0x00, 0x00, 0xA8, 0x0A, 0x41, 0x3B, 0x40, 0x32, 0x00, 0x00, 0xB2, 0x0A,
};

u8 select_panel_piece_9_draw_table_2[48] = {
    0x81, 0x02, 0xC0, 0x14, 0x41, 0x05, 0x00, 0x00, 0x01, 0x03, 0x80, 0x08, 0x00, 0x00, 0x7F, 0x0A,
    0x01, 0x03, 0x80, 0x2B, 0x00, 0x00, 0x82, 0x0A, 0x01, 0x29, 0x80, 0x07, 0x00, 0x00, 0x9F, 0x0A,
    0xC1, 0x27, 0x80, 0x03, 0x00, 0x00, 0xA8, 0x0A, 0x01, 0x2B, 0x40, 0x08, 0x00, 0x00, 0xB2, 0x0A,
};

u8 select_panel_piece_9_draw_table_3[48] = {
    0x00, 0x00, 0xD4, 0x0A, 0x00, 0x00, 0xD4, 0x0A, 0x00, 0x00, 0xD4, 0x0A, 0x00, 0x00, 0xD5, 0x0A,
    0x00, 0x00, 0xD5, 0x0A, 0x00, 0x00, 0xD5, 0x0A, 0x00, 0x00, 0xD6, 0x0A, 0x00, 0x00, 0xD6, 0x0A,
    0x00, 0x00, 0xD6, 0x0A, 0x00, 0x00, 0xD7, 0x0A, 0x00, 0x00, 0xD7, 0x0A, 0x00, 0x00, 0xD7, 0x0A,
};

u8 select_panel_piece_3_draw_table_2[8] = {
    0x00, 0x00, 0xD7, 0x02, 0x00, 0x00, 0xE8, 0x02,
};

PackedGameAddress selection_exhaust_by_ship[2] = { { 0, 1 }, { 2, 3 } };

u16 select_panel_piece_6_draw_table_3[2] = {
    0x5200, 0x1A00,
};

u16 select_panel_piece_6_draw_table_4[2] = {
    0x1E00, 0x1E00,
};

JoinPromptCell join_prompt_cells[2] = {
    {40, 5}, {14, 9},
};
