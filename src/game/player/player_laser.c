#include "player_tables.h"
#include "black_label.h"
#include "common.h"
#include "doll_select.h"
#include "player_palette.h"
#ifdef DDPDOJ_PC
#include "arcade_gameplay.h"
#endif
#include "player.h"
#include "entity.h"

void p1_laser_segment_b(void);
void p2_laser_segment_b(void);
void laser_segment_move(void);
void p1_laser_front_hyper(void);
void p2_laser_front_hyper(void);
void laser_front_update();
void laser_muzzle_update();
void laser_muzzle_update_strong();
void p1_laser_ship_glow_hyper(void);
void p2_laser_ship_glow_hyper(void);
void laser_ship_glow_update(void);
void p1_laser_option_glow_hyper(void);
void p2_laser_option_glow_hyper(void);
void laser_option_glow_update();
void laser_segment_move_strong(void);
void laser_segment_move_hyper(void);
void laser_segment_spawn(void);
void laser_segment_end(void);
void laser_segment_hit_check(void);
void laser_segment_skip_check(void);
void laser_impact_start(void);

s32 debug_print_hex8_stub();
s32 debug_print_hex_short_stub();

void shooter_drone_debug_print(void) {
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

    save_d0 = reg_d0.w;
    save_d1 = reg_d1.w;
    save_d2 = reg_d2.w;
    save_d3 = reg_d3.w;
    save_d4 = reg_d4.w;
    save_d5 = reg_d5.w;
    save_d6 = reg_d6.w;
    save_d7 = reg_d7.w;
    save_a0 = reg_a0;
    save_a6 = reg_a6;
    reg_d2.h[0] = 0;
    save_a1 = reg_a1;
    save_a2 = reg_a2;
    save_a3 = reg_a3;
    save_a4 = reg_a4;
    save_a5 = reg_a5;
    debug_print_hex8_stub();
    reg_d2.h[0] = 1;
    reg_d0.h[0] -= 2;
    reg_d3.h[0] = reg_d5.h[0];
    debug_print_hex_short_stub();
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

extern u8 player_weapon_tables[];

void weapon_level_data_set(u8 *arg0) {
    u8 *sa0;
    u8 *sa1;
    u8 *sa2;
    u8 *sa4;
    u32 sd0;
    u32 sd1;
    u32 stmp;

    sa0 = reg_a0;
    sa1 = reg_a1;
    sa2 = reg_a2;
    sa4 = reg_a4;
    sd0 = reg_d0.w;
    sd1 = reg_d1.w;
    stmp = reg_tmp.w;
    if (g_player1.bytes == arg0) {
        reg_a4 = (u8 *)g_p1_weapon_levels;
    } else {
        reg_a4 = (u8 *)g_p2_weapon_levels;
    }
    reg_d1.w = 0;
    reg_d1.h[0] = *(u16 *)(arg0 + 0x20);
    reg_d0.h[0] = *(u16 *)(arg0 + 0x5A);
    reg_d0.h[0] -= 2;
    reg_d0.h[0] <<= 1;
    reg_d0.h[0] += *(u16 *)(arg0 + 0x58);
    reg_d0.h[0] <<= 2;
    reg_a2 = (u8 *)player_weapon_tables;
    *(u16 *)(reg_a4 + 0) = (reg_d0.h[0] != 0) ? *(u16 *)(reg_a2 + ((s16)reg_d0.h[0] & ~1)) : *(u16 *)reg_a2;
    *(u16 *)(reg_a4 + 2) = (((u16)reg_d0.h[0] + 2) != 0) ? *(u16 *)(reg_a2 + ((s16)((u16)reg_d0.h[0] + 2) & ~1)) : *(u16 *)reg_a2;
    *(u16 *)(reg_a4 + 4) = (((u16)reg_d0.h[0] + 4) != 0) ? *(u16 *)(reg_a2 + ((s16)((u16)reg_d0.h[0] + 4) & ~1)) : *(u16 *)reg_a2;
    *(u16 *)(reg_a4 + 6) = (((u16)reg_d0.h[0] + 6) != 0) ? *(u16 *)(reg_a2 + ((s16)((u16)reg_d0.h[0] + 6) & ~1)) : *(u16 *)reg_a2;
    reg_tmp.h[1] = *(u16 *)(reg_a4 + 0);
    reg_tmp.h[0] = *(u16 *)(reg_a4 + 2);
    reg_tmp.w += reg_d1.w;
    *(u16 *)(reg_a4 + 0) = reg_tmp.h[1];
    *(u16 *)(reg_a4 + 2) = reg_tmp.h[0];
    reg_tmp.h[1] = *(u16 *)(reg_a4 + 4);
    reg_tmp.h[0] = *(u16 *)(reg_a4 + 6);
    reg_tmp.w += reg_d1.w;
    *(u16 *)(reg_a4 + 4) = reg_tmp.h[1];
    *(u16 *)(reg_a4 + 6) = reg_tmp.h[0];
    reg_a0 = sa0;
    reg_a1 = sa1;
    reg_a2 = sa2;
    reg_a4 = sa4;
    reg_d0.w = sd0;
    reg_d1.w = sd1;
    reg_tmp.w = stmp;
}

s32 sprite_palette_load();
extern u16 g_input_p2_previous;
extern u16 g_input_p2_pressed;
extern u16 g_input_p1_previous;
extern u16 g_input_p1_pressed;

void ship_select_ship_begin(void) {
    ENTITY(reg_a6)->y.sh = 0;
    reg_a4 = (u8 *)&ship_select_sides[1];
    if (reg_d7.h[0] != 0) {
        reg_a4 = (u8 *)&ship_select_sides[0];
        ENTITY(reg_a6)->y.sh = 0;
    }
    reg_d0.h[0] = 0x1E40;
    reg_d1.h[0] = 0x5200;
    if (reg_d7.h[0] != 0) {
        reg_d0.h[0] = 0x1A00;
        reg_d1.h[0] = 0xE600;
    }
    ENTITY(reg_a6)->look.h = (u16) reg_d0.h[0];
    ENTITY(reg_a6)->hit_x_plus.h = (u16) reg_d1.h[0];
    ENTITY(reg_a6)->move.h = (u16) reg_d1.h[0];
    SHIP_SELECT_PANEL(reg_a6)->panel_x.h = (u16) reg_d1.h[0];
    SHIP_SELECT_PANEL(reg_a6)->alternate_panel_x.h = (u16) reg_d1.h[0];
    ENTITY(reg_a6)->draw.sh = 0x60;
    ENTITY(reg_a6)->sprite.sh = 0xC00;
    ENTITY(reg_a6)->hit_y_plus.sh = 0x60;
    ENTITY(reg_a6)->hit_y_minus.sh = 0xC00;
    SHIP_SELECT_PANEL(reg_a6)->countdown_bcd.sh = 0x599;
    SHIP_SELECT_PANEL(reg_a6)->countdown_divider = 2;
    SHIP_SELECT_PANEL(reg_a6)->countdown_expired = 0;
    SHIP_SELECT_PANEL(reg_a6)->unread_35 = 0;
    SHIP_SELECT_PANEL(reg_a6)->hide_outer_panel = 0;
    SHIP_SELECT_PANEL(reg_a6)->outer_panel_slide.sh = 0;
    SHIP_SELECT_PANEL(reg_a6)->inner_panel_slide.sh = 0;
    SHIP_SELECT_PANEL(reg_a6)->outer_panel_speed.sh = 0;
    SHIP_SELECT_PANEL(reg_a6)->inner_panel_speed.sh = 0;
    SHIP_SELECT_PANEL(reg_a6)->center_panel_slide.sh = 0;
    SHIP_SELECT_PANEL(reg_a6)->ship_drop_height.sh = 0x1AC0;
    SHIP_SELECT_PANEL(reg_a6)->impact_frames.sh = 0;
    SHIP_SELECT_PANEL(reg_a6)->impact_offset.sh = 0;
    SHIP_SELECT_PANEL(reg_a6)->door_slide.sh = 0;
    SHIP_SELECT_PANEL(reg_a6)->door_lead.sh = 0;
    SHIP_SELECT_PANEL(reg_a6)->launch_displacement.sh = 0;
    SHIP_SELECT_PANEL(reg_a6)->launch_speed.sh = 0;
    SHIP_SELECT_PANEL(reg_a6)->trailing_panel_slide.sh = 0;
    SHIP_SELECT_PANEL(reg_a6)->trailing_panel_speed.sh = 0;
    SHIP_SELECT_PANEL(reg_a6)->trailing_step_offset.sh = 0;
    SHIP_SELECT_PANEL(reg_a6)->launch_started.sh = 0;
    reg_a0 = (u8 *)ship_select_preview_palettes[8];
    reg_d0.w = 0x18;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_preview_palettes[7];
    reg_d0.w = 0x19;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_preview_palettes[6];
    reg_d0.w = 0x1B;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_opening_palettes[3];
    reg_d0.w = 0x1A;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_opening_palettes[4];
    reg_d0.w = 0x1C;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_preview_palettes[0];
    reg_d0.w = 0x1D;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_preview_palettes[1];
    reg_d0.w = 0x1E;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_preview_palettes[2];
    reg_d0.w = 0xC;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_preview_palettes[3];
    reg_d0.w = 0xD;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_preview_palettes[4];
    reg_d0.w = 0xE;
    sprite_palette_load();
    reg_a0 = (u8 *)ship_select_preview_palettes[5];
    reg_d0.w = 0xF;
    sprite_palette_load();
    ENTITY(reg_a6)->flags.sb[0] = 1;
    g_input_p1_previous = 0xFFFF;
    g_input_p2_previous = 0xFFFF;
    g_input_p1_pressed = 0;
    g_input_p2_pressed = 0;
}

#ifndef DDPDOJ_PC
s32 text_layer_print();
#endif
s32 ship_palettes_load();
extern u16 ship_select_ship_confirm_table[];
extern u16 ship_select_ship_confirm_table_2[];

void ship_select_ship_confirm(void) {
    u16 temp_a0;
    reg_d0.w = 0;
    reg_d0.b[0] = *(u8 *)(reg_a6 + 2);
    reg_a0 = (u8 *)(ship_select_ship_confirm_table_2);
    reg_d0.h[0] += reg_d0.h[0];
    reg_d0.h[0] = (reg_d0.h[0] != 0) ? *(u16 *)((u8 *)reg_a0 + ((s16)reg_d0.h[0] & ~1)) : *(u16 *)reg_a0;
    if (reg_d7.h[0] != 0) {
        *(u8 *)(reg_a5 + 9) = (u8) reg_d0.b[0];
    } else {
        *(u8 *)(reg_a5 + 8) = (u8) reg_d0.b[0];
    }
    reg_d0.w = 0;
    if (reg_d7.h[0] == 0) {
        reg_d0.w = 1;
    }
    reg_d1.h[0] = *(u16 *)(reg_a6 + 2);
    ship_palettes_load();
    temp_a0 = ((SelectPlayerLayout *)reg_a4)->text_x;
    reg_d1.h[0] = temp_a0;
    reg_d0.h[0] = 8;
    reg_a0 = (u8 *)(ship_select_ship_confirm_table);
    reg_d2.h[0] = 0;
    reg_d1.h[0] >>= 6;
    reg_d1.h[0] >>= 3;
    reg_d1.h[0] += 8;
    text_layer_print();
    *(s8 *)reg_a6 = 3;
}

typedef void (*Fn)();

s32 sfx_confirm();
s32 sfx_cursor_move();
s32 select_panel_piece_0_draw();
s32 select_panel_piece_1_draw();
s32 select_panel_piece_4_draw();
s32 select_panel_piece_5_draw();
s32 select_panel_piece_6_draw();
s32 select_other_side_piece_draw();
s32 select_panel_piece_9_draw();
extern u8 *reg_call_target_as_u8_p;

void ship_select_ship_update(void) {
    u8 *temp_s0;
    u8 temp_v1;
    u8 temp_v1_2;

    reg_a4 = (u8 *)&ship_select_sides[1];
    if (reg_d7.h[0] != 0) {
        reg_a4 = (u8 *)&ship_select_sides[0];
    }
    reg_tmp.h[1] = ((SelectPlayerLayout *)reg_a4)->pressed[0];
    reg_tmp.h[0] = ((SelectPlayerLayout *)reg_a4)->pressed[1];
    reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    reg_call_target_as_u8_p = reg_a0;
    ((Fn)reg_call_target_as_u8_p)();
    reg_d6.h[0] = ENTITY(reg_a6)->y.h;
    if (reg_d0.w & 4) {
        ENTITY(reg_a6)->y.h -= 1;
        if (0 > (s16) ENTITY(reg_a6)->y.h) {
            ENTITY(reg_a6)->y.h = GAME_RULE(0U, 1U);
        }
    }
    if (ENTITY(reg_a6)->y.h != reg_d6.h[0]) {
        sfx_cursor_move();
    }
    reg_d6.h[0] = ENTITY(reg_a6)->y.h;
    if (reg_d0.w & 8) {
        ENTITY(reg_a6)->y.h += 1;
        if ((s16) ENTITY(reg_a6)->y.h > 1) {
            ENTITY(reg_a6)->y.h = GAME_RULE(1U, 0U);
        }
    }
    if (ENTITY(reg_a6)->y.h != reg_d6.h[0]) {
        sfx_cursor_move();
    }
    if ((SHIP_SELECT_PANEL(reg_a6)->countdown_expired != 0) || (reg_d0.h[0] &= 0x70, (reg_d0.h[0] != 0))) {
        sfx_confirm();
        ENTITY(reg_a6)->flags.sb[0] = 2;
        if (reg_d7.h[0] != 0) {
            g_p1_ship_palette_override = (s32) ENTITY(reg_a6)->y.h;
        } else {
            g_p2_ship_palette_override = ENTITY(reg_a6)->y.h + 2;
        }
    }
    temp_v1 = *(u8 *)(reg_a5 + 2);
    temp_s0 = (u8 *)(reg_a4);
    if (temp_v1 & 1) {
        *(u8 *)(reg_a5 + 2) = (u8) (temp_v1 | 1);
    } else {
        *(u8 *)(reg_a5 + 2) = (u8) (temp_v1 | 1);
        select_panel_piece_0_draw();
        select_panel_piece_1_draw();
    }
    temp_v1_2 = *(u8 *)(reg_a5 + 2);
    if (temp_v1_2 & 2) {
        *(u8 *)(reg_a5 + 2) = (u8) (temp_v1_2 | 2);
    } else {
        *(u8 *)(reg_a5 + 2) = (u8) (temp_v1_2 | 2);
        select_panel_piece_4_draw();
    }
    select_panel_piece_5_draw();
    select_panel_piece_6_draw();
    select_other_side_piece_draw();
    select_panel_piece_9_draw();
    reg_a4 = temp_s0;
}

s32 entity_draw_with_player_lasers();
extern u16 g_frame_mod2;
extern u16 g_two_player_game;

void laser_draw_alternating(arg0)
    u16 arg0;
{
    u16 var_a0;

    var_a0 = arg0;
    if (g_two_player_game == 0) {
        reg_d2.w = 0;
        if (ENTITY(reg_a6)->move.h != 0) {
            reg_d2.w = 1;
        }
        var_a0 = g_frame_mod2;
        if (var_a0 != reg_d2.h[0]) {
            goto block_4;
        }
    } else {
block_4:
        entity_draw_with_player_lasers();
    }
}

s32 entity_draw_with_player_lasers();                            /* extern */

void p1_laser_draw_alternating(void) {
    if ((g_two_player_game != 0) || (g_frame_mod2 == 0)) {
        entity_draw_with_player_lasers();
    }
}

void p2_laser_draw_alternating(void) {
    if ((g_two_player_game != 0) || (g_frame_mod2 != 0)) {
        entity_draw_with_player_lasers();
    }
}

#ifdef DDPDOJ_PC
typedef uintptr_t LaserRegisterAddress;
#else
typedef u32 LaserRegisterAddress;
#endif
extern Fn p1_laser_part_routines[20];
extern Fn p2_laser_part_routines[20];
extern u16 g_player_laser_count;
extern u16 g_hyper_hit_scratch;
extern u16 g_p2_hyper_active;
extern u16 g_p1_hyper_active;

void player_lasers_update(void) {
    u8 *temp_s0 = reg_a5;
    g_hyper_hit_scratch = 0;
    g_player_laser_count = 0;
    if (g_player1.record.ship.flags.sh < 0) {
        reg_a6 = g_p1_laser_entities.bytes;
        reg_d7.w = PLAYER_LASER_SLOTS - 1;
        g_hyper_hit_scratch = g_p1_hyper_active;
        do {
            reg_d0.h[0] = ENTITY(reg_a6)->flags.h;
            if (reg_d0.h[0] != 0) {
                reg_d1.w = 0x1F;
                g_player_laser_count += 1;
                reg_d1.h[0] &= reg_d0.h[0];
                p1_laser_part_routines[reg_d1.h[0]]();
            }
            reg_a6 += sizeof(PlayerLaserEntity);
        } while ((s16)(--reg_d7.h[0]) >= 0);
    }
    if (g_player2.record.ship.flags.sh < 0) {
        reg_a6 = g_p2_laser_entities.bytes;
        reg_d7.w = PLAYER_LASER_SLOTS - 1;
        g_hyper_hit_scratch = g_p2_hyper_active;
        do {
            reg_d0.h[0] = ENTITY(reg_a6)->flags.h;
            if (reg_d0.h[0] != 0) {
                reg_d1.w = 0x1F;
                g_player_laser_count += 1;
                reg_d1.h[0] &= reg_d0.h[0];
                p2_laser_part_routines[reg_d1.h[0]]();
            }
            reg_a6 += sizeof(PlayerLaserEntity);
        } while ((s16)(--reg_d7.h[0]) >= 0);
    }
    reg_a5 = (u8 *)temp_s0;
}


void p1_laser_segment_a(void) {
    p1_laser_segment_b();
}


void p1_laser_segment_b(void) {
    reg_d0.h[0] = g_player1.record.ship.moved_y.h;
    reg_d1.h[0] = g_player1.record.ship.x.h;
    laser_segment_move();
}


void p2_laser_segment_a(void) {
    p2_laser_segment_b();
}

void p2_laser_segment_b(void) {
    reg_d0.h[0] = g_player2.record.ship.moved_y.h;
    reg_d1.h[0] = g_player2.record.ship.x.h;
    laser_segment_move();
}


void laser_segment_move() {
    u8 *temp_a0;

    reg_d0.h[0] += 0x800;
    temp_a0 = reg_a6 + 2;
    reg_d0.h[0] += ENTITY(reg_a6)->y.h;
    if ((s32) reg_d0.h[0] >= 0x7800) {
        laser_segment_end();
        return;
    }
    ENTITY(reg_a6)->y.h = (u16) reg_d0.h[0];
    ENTITY(reg_a6)->x.h = (u16) reg_d1.h[0];
    laser_segment_hit_check();
}


void p1_laser_front_a(void) {
    p1_laser_front_hyper();
}


void p1_laser_front_b(void) {
    p1_laser_front_hyper();
}

void p1_laser_front_strong(void) {
    p1_laser_front_hyper();
}

void p1_laser_front_hyper(void)
{
  u16 value = g_player1.record.ship.moved_y.h;
  int new_var;
  reg_a0 = g_p1_laser_beam.bytes;
  if ((!new_var) && (!new_var))
  {
  }
  reg_d2.h[0] = (new_var = g_player1.record.ship.x.h);
  reg_a1 = (u8 *)&g_p1_laser_impact;
  reg_d1.h[0] = value;
  laser_front_update(value);
}


void p2_laser_front_a(void) {
    p2_laser_front_hyper();
}

void p2_laser_front_b(void) {
    p2_laser_front_hyper();
}

void p2_laser_front_strong(void) {
    p2_laser_front_hyper();
}

inline int inline_fn(u16 arg0, u16 arg1, u16 arg2)
{
  return (arg0 && arg1) && arg2;
}

void p2_laser_front_hyper(void)
{
  u16 sourceValue = g_player2.record.ship.moved_y.h;
  u16 new_var;
  u16 new_var3;
  int new_var2;
  reg_a0 = g_p2_laser_beam.bytes;
  new_var = sourceValue;
  new_var2 = 0;
  new_var3 = g_player2.record.ship.x.h;
  reg_a1 = (u8 *)&g_p2_laser_impact;
  if (!new_var)
  {
  }
  if (inline_fn(new_var, new_var, new_var))
  {
  }
  reg_d1.h[new_var2] = new_var;
  reg_d2.h[new_var2] = new_var3;
  laser_front_update(new_var);
}

void sparks_spawn_for_laser(void);
extern u16 g_p2_laser_bomb_active;
extern u16 g_p1_laser_bomb_active;

void laser_front_update() {
    reg_d1.h[0] += 0x800;
    ENTITY(reg_a6)->y.h += reg_d1.h[0];
    ENTITY(reg_a6)->x.h = reg_d2.h[0];
    reg_d0.h[0] = ((PlayerLaserEntity *)reg_a6)->frame_offset;
    reg_tmp.h[1] = ENTITY(reg_a6)->misc.h;
    reg_tmp.h[0] = ((PlayerLaserEntity *)reg_a6)->frame_address_lo;
    reg_a2 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    ENTITY(reg_a6)->draw.h = (reg_d0.h[0] != 0) ? *(u16 *)(reg_a2 + ((s16)reg_d0.h[0] & ~1)) : *(u16 *)reg_a2;
    ENTITY(reg_a6)->sprite.h = ((reg_d0.h[0] + 2) != 0) ? *(u16 *)(reg_a2 + ((s16)(reg_d0.h[0] + 2) & ~1)) : *(u16 *)reg_a2;
    reg_tmp.h[0] = ((PlayerLaserEntity *)reg_a6)->frame_offset;
    ((PlayerLaserEntity *)reg_a6)->frame_offset -= 4;
    if ((s32)reg_tmp.h[0] < 4) {
        ((PlayerLaserEntity *)reg_a6)->frame_offset = 4;
    }
    if (ENTITY(reg_a6)->flags.b[1] & 1) goto block_1;
    if (ENTITY(reg_a6)->flags.sb[0] >= 0) {
        switch (g_two_player_game) {
            case 0:
                break;
            default:
                reg_tmp.b[0] = ((PlayerLaserEntity *)reg_a6)->cycle.sparks.wait;
                ((PlayerLaserEntity *)reg_a6)->cycle.sparks.wait -= 1;
                if ((s32)reg_tmp.b[0] <= 0) {
                    ((PlayerLaserEntity *)reg_a6)->cycle.sparks.wait = ((PlayerLaserEntity *)reg_a6)->cycle.sparks.interval;
                    sparks_spawn_for_laser();
                }
                break;
        }
    }
    if ((s32)ENTITY(reg_a6)->y.h >= 0x7800) goto block_4;
    if (!(*(u8 *)(reg_a0 + 1) & 0x10)) goto block_2;
block_1:
    if (*(s16 *)reg_a1 < 0) goto block_3;
    ENTITY(reg_a6)->flags.b[1] |= 1;
block_2:
    reg_a0 = (u8 *)&g_p1_laser_bomb_active;
    if (ENTITY(reg_a6)->move.h == 0) goto block_5;
    if (g_p1_laser_bomb_active == 0) goto block_6;
    return;
block_3:
    ENTITY(reg_a6)->flags.h = 0;
    return;
block_4:
    laser_segment_end();
    return;
block_5:
    if (g_p2_laser_bomb_active != 0) return;
block_6:
    laser_draw_alternating();
}

void p1_laser_muzzle_a(void)
{
    extern void sfx_p1_laser_a_start(void);
  unsigned int highWord = g_p1_options.active.pair.satellites[0].y.h;
  reg_a4 = (u8 *)((LaserRegisterAddress) ((u16 *)g_p1_options.active.bytes));
  reg_d0.h[0] = g_p1_options.active.pair.satellites[0].x.h;
  reg_a3 = (u8 *)((LaserRegisterAddress) (&sfx_p1_laser_a_start));
  reg_d0.h[1] = highWord;
  laser_muzzle_update(highWord);
}

void p1_laser_muzzle_b(void) {
    extern void sfx_p1_laser_b_start(void);
    unsigned int highWord = g_p1_options.active.pair.satellites[0].y.h;
    reg_a4 = (u8 *)((LaserRegisterAddress)((u16 *)g_p1_options.active.bytes));
    reg_d0.h[0] = g_p1_options.active.pair.satellites[0].x.h;
    reg_a3 = (u8 *)((LaserRegisterAddress)(&sfx_p1_laser_b_start));
    reg_d0.h[1] = highWord;
    laser_muzzle_update(highWord);
}

void p2_laser_muzzle_a(void)
{
    extern void sfx_p2_laser_a_start(void);
  u16 highWord = g_p2_options.active.pair.satellites[0].y.h;
  reg_d0.h[1] = highWord;
  reg_a4 = (u8 *)((LaserRegisterAddress) ((u16 *)g_p2_options.active.bytes));
  reg_d0.h[0] = g_p2_options.active.pair.satellites[0].x.h;
  reg_a3 = (u8 *)((LaserRegisterAddress) sfx_p2_laser_a_start);
  reg_d0.h[0] = g_p2_options.active.pair.satellites[0].x.h;
  laser_muzzle_update(highWord);
}

void p2_laser_muzzle_b(void) {
    extern void sfx_p2_laser_b_start(void);
    unsigned int highWord = g_p2_options.active.pair.satellites[0].y.h;
    reg_a4 = (u8 *)((LaserRegisterAddress)((u16 *)g_p2_options.active.bytes));
    reg_d0.h[0] = g_p2_options.active.pair.satellites[0].x.h;
    reg_a3 = (u8 *)((LaserRegisterAddress)(&sfx_p2_laser_b_start));
    reg_d0.h[1] = highWord;
    laser_muzzle_update(highWord);
}


void laser_muzzle_update() {
    s64 temp_v1;
    u16 temp_a0;

    ENTITY(reg_a6)->y.h = (u16) reg_d0.h[1];
    ENTITY(reg_a6)->x.h = (u16) reg_d0.h[0];
    reg_tmp.h[1] = ENTITY(reg_a6)->misc.h;
    reg_tmp.h[0] = ((PlayerLaserEntity *)reg_a6)->frame_address_lo;
    reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    ((PlayerLaserEntity *)reg_a6)->step.muzzle_command = (u16) *(u16 *)reg_a0;
    reg_a0 += 2;
    temp_v1 = (s64) ((s64) ((PlayerLaserEntity *)reg_a6)->step.muzzle_command << 0x30) >> 0x30;
    if (temp_v1 < 0) {
        ((PlayerLaserEntity *)reg_a6)->step.muzzle_command = (u16) ~temp_v1;
        temp_a0 = ((PlayerLaserEntity *)reg_a6)->step.muzzle_command;
        if (temp_a0 == 0x7F) {
            ENTITY(reg_a6)->flags.sh = 0;
            return;
        }
        if (ENTITY(reg_a6)->move.h != 0) {
            if (g_p1_laser_bomb_active == 0) {
                goto block_7;
            }
            goto block_8;
        } else if (g_p2_laser_bomb_active == 0) {
block_7:
            reg_call_target = (Fn)(reg_a3);
            reg_call_target();
        }
block_8:
        laser_segment_spawn();
        goto block_9;
    }
block_9:
    ENTITY(reg_a6)->draw.h = (u16) *(u16 *)reg_a0;
    reg_a0 += 2;
    ENTITY(reg_a6)->sprite.h = (u16) *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_tmp.w = ARCADE_ADDRESS_ENCODE(reg_a0);
    ENTITY(reg_a6)->misc.h = (u16) reg_tmp.h[1];
    ((PlayerLaserEntity *)reg_a6)->frame_address_lo = (u16) reg_tmp.h[0];
    reg_d0.h[0] = ((PlayerLaserEntity *)reg_a6)->cycle.muzzle_y_offset;
    ENTITY(reg_a6)->y.h += reg_d0.h[0];
    laser_draw_alternating();
}


void p1_laser_muzzle_strong(void) {
#ifndef DDPDOJ_PC
    extern void laser_muzzle_update_strong(u16);
#endif
    extern void sfx_p1_laser_a_start();
    extern void sfx_p1_laser_b_start();
    reg_a4 = g_p1_options.active.bytes;
    reg_a3 = (void *)sfx_p1_laser_a_start;
    reg_d0.h[1] = g_p1_options.active.pair.satellites[0].y.h;
    reg_d0.h[0] = g_p1_options.active.pair.satellites[0].x.h;
    if (g_player1.record.ship.ship_type.h == 0) {
        ARCADE_REGISTER_CALL(laser_muzzle_update_strong, g_p1_options.active.pair.satellites[0].y.h);
        return;
    }
    reg_a3 = (void *)sfx_p1_laser_b_start;
    ARCADE_REGISTER_CALL(laser_muzzle_update_strong, g_p1_options.active.pair.satellites[0].y.h);
}

extern void sfx_p1_laser_hyper_start(void);

void p1_laser_muzzle_hyper(void) {
    unsigned int highWord = g_p1_options.active.pair.satellites[0].y.h;
    reg_a4 = (u8 *)((LaserRegisterAddress)((u16 *)g_p1_options.active.bytes));
    reg_d0.h[0] = g_p1_options.active.pair.satellites[0].x.h;
    reg_a3 = (u8 *)((LaserRegisterAddress)(&sfx_p1_laser_hyper_start));
    reg_d0.h[1] = highWord;
    ARCADE_REGISTER_CALL(laser_muzzle_update_strong, highWord);
}


void p2_laser_muzzle_strong(void) {
#ifndef DDPDOJ_PC
    extern void laser_muzzle_update_strong(u16);
#endif
    extern void sfx_p2_laser_a_start();
    extern void sfx_p2_laser_b_start();
    reg_a4 = g_p2_options.active.bytes;
    reg_a3 = (void *)sfx_p2_laser_a_start;
    reg_d0.h[1] = g_p2_options.active.pair.satellites[0].y.h;
    reg_d0.h[0] = g_p2_options.active.pair.satellites[0].x.h;
    if (g_player2.record.ship.ship_type.h != 0) {
        reg_a3 = (void *)sfx_p2_laser_b_start;
    }
    ARCADE_REGISTER_CALL(laser_muzzle_update_strong, g_p2_options.active.pair.satellites[0].y.h);
}

extern void sfx_p2_laser_hyper_start(void);

void p2_laser_muzzle_hyper(void) {
    unsigned int highWord = g_p2_options.active.pair.satellites[0].y.h;
    reg_a4 = (u8 *)((LaserRegisterAddress)((u16 *)g_p2_options.active.bytes));
    reg_d0.h[0] = g_p2_options.active.pair.satellites[0].x.h;
    reg_a3 = (u8 *)((LaserRegisterAddress)(&sfx_p2_laser_hyper_start));
    reg_d0.h[1] = highWord;
    ARCADE_REGISTER_CALL(laser_muzzle_update_strong, highWord);
}

void laser_muzzle_update_strong() {
    s64 temp_v1;
    u16 temp_a0;

    ENTITY(reg_a6)->y.h = (u16) reg_d0.h[1];
    ENTITY(reg_a6)->x.h = (u16) reg_d0.h[0];
    reg_tmp.h[1] = ENTITY(reg_a6)->misc.h;
    reg_tmp.h[0] = ((PlayerLaserEntity *)reg_a6)->frame_address_lo;
    reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    ((PlayerLaserEntity *)reg_a6)->step.muzzle_command = (u16) *(u16 *)reg_a0;
    reg_a0 += 2;
    temp_v1 = (s64) ((s64) ((PlayerLaserEntity *)reg_a6)->step.muzzle_command << 0x30) >> 0x30;
    if (temp_v1 < 0) {
        ((PlayerLaserEntity *)reg_a6)->step.muzzle_command = (u16) ~temp_v1;
        temp_a0 = ((PlayerLaserEntity *)reg_a6)->step.muzzle_command;
        if (temp_a0 == 0x7F) {
            ENTITY(reg_a6)->flags.sh = 0;
            return;
        }
        if (ENTITY(reg_a6)->move.h != 0) {
            if (g_p1_laser_bomb_active == 0) {
                goto block_7;
            }
            goto block_8;
        } else if (g_p2_laser_bomb_active == 0) {
block_7:
            reg_call_target = (Fn)(reg_a3);
            reg_call_target();
        }
block_8:
        laser_segment_spawn();
        goto block_9;
    }
block_9:
    ENTITY(reg_a6)->draw.h = (u16) *(u16 *)reg_a0;
    reg_a0 += 2;
    ENTITY(reg_a6)->sprite.h = (u16) *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_tmp.w = ARCADE_ADDRESS_ENCODE(reg_a0);
    ENTITY(reg_a6)->misc.h = (u16) reg_tmp.h[1];
    ((PlayerLaserEntity *)reg_a6)->frame_address_lo = (u16) reg_tmp.h[0];
    reg_d0.h[0] = ((PlayerLaserEntity *)reg_a6)->cycle.muzzle_y_offset;
    ENTITY(reg_a6)->y.h += reg_d0.h[0];
    laser_draw_alternating();
}


void p1_laser_ship_glow_a(void) {
    p1_laser_ship_glow_hyper();
}


void p1_laser_ship_glow_b(void) {
    p1_laser_ship_glow_hyper();
}

void p1_laser_ship_glow_strong(void) {
    p1_laser_ship_glow_hyper();
}


void p1_laser_ship_glow_hyper(void) {
    reg_d0.h[1] = g_player1.record.ship.y.h;
    *(u16 *)&reg_d0 = g_player1.record.ship.x.h;
    laser_ship_glow_update();
}


void p2_laser_ship_glow_a(void) {
    p2_laser_ship_glow_hyper();
}


void p2_laser_ship_glow_b(void) {
    p2_laser_ship_glow_hyper();
}

void p2_laser_ship_glow_strong(void) {
    p2_laser_ship_glow_hyper();
}


void p2_laser_ship_glow_hyper(void) {
    reg_d0.h[1] = g_player2.record.ship.y.h;
    *(u16 *)&reg_d0 = g_player2.record.ship.x.h;
    laser_ship_glow_update();
}

void laser_ship_glow_update(void) {
    ENTITY(reg_a6)->y.h = (u16) reg_d0.h[1];
    ENTITY(reg_a6)->x.h = (u16) reg_d0.h[0];
    reg_d0.w = 0;
    switch (ENTITY(reg_a6)->move.h) { case 0: break; default:
        reg_d0.w = 1;
    }
    if (g_frame_mod2 != reg_d0.h[0]) {
        reg_d0.h[0] = ((PlayerLaserEntity *)reg_a6)->frame_offset;
        reg_tmp.h[1] = ENTITY(reg_a6)->misc.h;
        reg_tmp.h[0] = ((PlayerLaserEntity *)reg_a6)->frame_address_lo;
        reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
        ENTITY(reg_a6)->draw.h = (reg_d0.h[0] != 0) ? *(u16 *)((u8 *)reg_a0 + ((s16)reg_d0.h[0] & ~1)) : *(u16 *)reg_a0;
        ENTITY(reg_a6)->sprite.h = ((reg_d0.h[0] + 2) != 0) ? *(u16 *)((u8 *)reg_a0 + ((s16)(reg_d0.h[0] + 2) & ~1)) : *(u16 *)reg_a0;
        reg_tmp.h[0] = ((PlayerLaserEntity *)reg_a6)->frame_offset;
        ((PlayerLaserEntity *)reg_a6)->frame_offset -= 4;
        if ((s32) reg_tmp.h[0] < 4) {
            ((PlayerLaserEntity *)reg_a6)->frame_offset = (u16) ((PlayerLaserEntity *)reg_a6)->step.restart_offset;
        }
        if (ENTITY(reg_a6)->move.h != 0) {
            if (g_p1_laser_bomb_active != 0) {
                return;
            }
            goto block_15;
        }
        if (g_p2_laser_bomb_active == 0) {
block_15:
            entity_draw_with_player_lasers();
        }
    }
}


void p1_laser_option_glow_a(void) {
    p1_laser_option_glow_hyper();
}


void p1_laser_option_glow_b(void) {
    p1_laser_option_glow_hyper();
}

void p1_laser_option_glow_strong(void) {
    p1_laser_option_glow_hyper();
}
void p1_laser_option_glow_hyper(void) {
    reg_d0.h[1] = g_p1_options.active.pair.satellites[0].y.h;
    reg_d0.h[0] = g_p1_options.active.pair.satellites[0].x.h;
    reg_d1.h[0] = g_player1.record.ship.laser_power.h;
    laser_option_glow_update();
}


void p2_laser_option_glow_a(void) {
    p2_laser_option_glow_hyper();
}

void p2_laser_option_glow_b(void) {
    p2_laser_option_glow_hyper();
}

void p2_laser_option_glow_strong(void) {
    p2_laser_option_glow_hyper();
}

void p2_laser_option_glow_hyper(void) {
    u16 reg_value = g_p2_options.active.pair.satellites[0].y.h;

    reg_d0.h[1] = reg_value;
    reg_d0.h[0] = g_p2_options.active.pair.satellites[0].x.h;
    reg_d1.h[0] = g_player2.record.ship.laser_power.h;
    laser_option_glow_update(reg_value);
}

void laser_option_glow_update() {
    ENTITY(reg_a6)->y.h = reg_d0.h[1];
    ENTITY(reg_a6)->x.h = reg_d0.h[0];
    if (((PlayerLaserEntity *)reg_a6)->source.glow.laser_power == reg_d1.h[0]) goto step_animation;
    ((PlayerLaserEntity *)reg_a6)->source.glow.laser_power = reg_d1.h[0];
    reg_d1.h[0] *= 2;
    reg_tmp.h[1] = ENTITY(reg_a6)->misc.h;
    reg_tmp.h[0] = ((PlayerLaserEntity *)reg_a6)->frame_address_lo;
    reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    reg_tmp.h[1] = (reg_d1.h[0]) ? *(u16 *) (reg_a0 + ((s16) reg_d1.h[0] & ~1)) : *(u16 *) reg_a0;
    reg_tmp.h[0] = ((u16) reg_d1.h[0] + 2) ? *(u16 *) (reg_a0 + ((s16) ((u16) reg_d1.h[0] + 2) & ~1)) : *(u16 *) reg_a0;
    reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    ((PlayerLaserEntity *)reg_a6)->source.glow.frames[0] = *(u16 *) reg_a0;
    reg_a0 += 2;
    ((PlayerLaserEntity *)reg_a6)->source.glow.frames[1] = *(u16 *) reg_a0;
    reg_a0 += 2;
    ENTITY(reg_a6)->offset_y.h = *(u16 *) reg_a0;
    reg_a0 += 2;
    ENTITY(reg_a6)->offset_x.h = *(u16 *) reg_a0;
    reg_a0 += 2;
    ENTITY(reg_a6)->look.h = *(u16 *) reg_a0;
    reg_a0 += 2;
    ((PlayerLaserEntity *)reg_a6)->step.animation.wait = 0;
    ((PlayerLaserEntity *)reg_a6)->frame_offset = ((PlayerLaserEntity *)reg_a6)->cycle.restart_offset;
step_animation:
    reg_tmp.b[0] = ((PlayerLaserEntity *)reg_a6)->step.animation.wait;
    ((PlayerLaserEntity *)reg_a6)->step.animation.wait -= 1;
    if ((s32) reg_tmp.b[0] > 0) goto check_bomb;
    ((PlayerLaserEntity *)reg_a6)->step.animation.wait = ((PlayerLaserEntity *)reg_a6)->step.animation.interval;
    reg_d0.h[0] = ((PlayerLaserEntity *)reg_a6)->frame_offset;
    reg_tmp.h[1] = ((PlayerLaserEntity *)reg_a6)->source.glow.frames[0];
    reg_tmp.h[0] = ((PlayerLaserEntity *)reg_a6)->source.glow.frames[1];
    reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    ENTITY(reg_a6)->draw.h = (reg_d0.h[0]) ? *(u16 *) (reg_a0 + ((s16) reg_d0.h[0] & ~1)) : *(u16 *) reg_a0;
    ENTITY(reg_a6)->sprite.h = (reg_d0.h[0] + 2) ? *(u16 *) (reg_a0 + ((s16) (reg_d0.h[0] + 2) & ~1)) : *(u16 *) reg_a0;
    reg_tmp.h[0] = ((PlayerLaserEntity *)reg_a6)->frame_offset;
    ((PlayerLaserEntity *)reg_a6)->frame_offset -= 4;
    if ((s32) reg_tmp.h[0] >= 4) goto check_bomb;
    ((PlayerLaserEntity *)reg_a6)->frame_offset = ((PlayerLaserEntity *)reg_a6)->cycle.restart_offset;
check_bomb:
    switch (ENTITY(reg_a6)->move.h) { case 0: goto check_player_two; }
    if (g_p1_laser_bomb_active == 0) goto draw_glow;
    return;
check_player_two:
    if (g_p2_laser_bomb_active != 0) return;
draw_glow:
    laser_draw_alternating();
}


void p1_laser_segment_strong(void) {
    reg_d0.h[0] = g_player1.record.ship.moved_y.h;
    reg_d1.h[0] = g_player1.record.ship.x.h;
    laser_segment_move_strong();
}

void p2_laser_segment_strong(void) {
    reg_d0.h[0] = g_player2.record.ship.moved_y.h;
    reg_d1.h[0] = g_player2.record.ship.x.h;
    laser_segment_move_strong();
}

void laser_segment_move_strong() {
    reg_d0.h[0] += 0x800;
    ENTITY(reg_a6)->y.h += reg_d0.h[0];
    reg_d0.h[0] = ENTITY(reg_a6)->y.h;
    if ((s32) reg_d0.h[0] >= 0x7800) {
        laser_segment_end();
        return;
    }
    ENTITY(reg_a6)->x.h = (u16) reg_d1.h[0];
    laser_segment_hit_check();
}

extern Reg32 reg_d0;
extern Reg32 reg_d1;

void p1_laser_segment_hyper(void) {
    reg_d0.h[0] = g_player1.record.ship.moved_y.h;
    reg_d1.h[0] = g_player1.record.ship.x.h;
    laser_segment_move_hyper();
}

void p2_laser_segment_hyper(void) {
    reg_d0.h[0] = g_player2.record.ship.moved_y.h;
    reg_d1.h[0] = g_player2.record.ship.x.h;
    laser_segment_move_hyper();
}

void laser_segment_move_hyper() {
    reg_d0.h[0] += 0x800;
    ENTITY(reg_a6)->y.h += reg_d0.h[0];
    reg_d0.h[0] = ENTITY(reg_a6)->y.h;
    if ((s32) reg_d0.h[0] >= 0x7800) {
        laser_segment_end();
        return;
    }
    ENTITY(reg_a6)->x.h = (u16) reg_d1.h[0];
    laser_segment_hit_check();
}

void laser_parts_spawn(void) {
    reg_tmp.h[1] = ((PlayerLaserEntity *)reg_a6)->source.spawn.parts[0];
    reg_tmp.h[0] = ((PlayerLaserEntity *)reg_a6)->source.spawn.parts[1];
    reg_a1 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    *(u16 *)reg_a3 = (u16) *(u16 *)reg_a1;
    reg_a1 += 2;
    reg_a3 += 2;
    reg_a3 += 4;
    *(u16 *)reg_a3 = (u16) *(u16 *)reg_a1;
    reg_a1 += 2;
    reg_a3 += 2;
    *(u16 *)reg_a3 = (u16) *(u16 *)reg_a1;
    reg_a1 += 2;
    reg_a3 += 2;
    reg_a3 += 4;
    *(u16 *)reg_a3 = (u16) *(u16 *)reg_a1;
    reg_a1 += 2;
    reg_a3 += 2;
    *(u16 *)reg_a3 = (u16) *(u16 *)reg_a1;
    reg_a1 += 2;
    reg_a3 += 2;
    *(u16 *)reg_a3 = (u16) *(u16 *)reg_a1;
    reg_a1 += 2;
    reg_a3 += 2;
    *(u16 *)reg_a3 = (u16) *(u16 *)reg_a1;
    reg_a1 += 2;
    reg_a3 += 2;
    *(u16 *)reg_a3 = (u16) *(u16 *)reg_a1;
    reg_a1 += 2;
    reg_a3 += 2;
    *(u16 *)reg_a3 = (u16) reg_d0.h[0];
    reg_a3 += 2;
    *(u16 *)reg_a3 = (u16) ENTITY(reg_a6)->move.h;
    reg_a3 += 2;
    *(u16 *)reg_a3 = (u16) *(u16 *)reg_a1;
    reg_a1 += 2;
    reg_a3 += 2;
    (*(u8 *)((u8 *)(reg_a3) + (-2))) = (u8) ENTITY(reg_a6)->attr.b.palette;
    *(u16 *)reg_a3 = (u16) *(u16 *)reg_a1;
    reg_a1 += 2;
    reg_a3 += 2;
    *(u16 *)reg_a3 = (u16) *(u16 *)reg_a1;
    reg_a1 += 2;
    reg_a3 += 2;
    *(u16 *)reg_a3 = (u16) *(u16 *)reg_a1;
    reg_a1 += 2;
    reg_a3 += 2;
    *(u16 *)reg_a3 = (u16) *(u16 *)reg_a1;
    reg_a1 += 2;
    reg_a3 += 2;
    reg_a3 += 0xA;
    *(u16 *)reg_a3 = (u16) *(u16 *)reg_a1;
    reg_a1 += 2;
    reg_a3 += 0x1A;
    *(u16 *)reg_a3 = (u16) ENTITY(reg_a6)->move.h;
    reg_a3 += 2;
    *(u16 *)reg_a3 = (u16) *(u16 *)reg_a1;
    reg_a1 += 2;
    reg_a3 += 2;
    (*(u8 *)((u8 *)(reg_a3) + (-2))) = (u8) ENTITY(reg_a6)->attr.b.palette;
    *(u16 *)reg_a3 = (u16) *(u16 *)reg_a1;
    reg_a1 += 2;
    reg_a3 += 2;
    *(u16 *)reg_a3 = (u16) *(u16 *)reg_a1;
    reg_a1 += 2;
    reg_a3 += 2;
    *(u16 *)reg_a3 = (u16) *(u16 *)reg_a1;
    reg_a1 += 2;
    reg_a3 += 2;
    *(u16 *)reg_a3 = (u16) *(u16 *)reg_a1;
    reg_a1 += 2;
    reg_a3 += 2;
    *(u16 *)reg_a3 = (u16) *(u16 *)reg_a1;
    reg_a1 += 2;
    reg_a3 += 2;
    *(u16 *)reg_a3 = (u16) *(u16 *)reg_a1;
    reg_a1 += 2;
    reg_a3 += 2;
}

extern u8 laser_segment_spawn_table[];
extern u16 g_p2_laser_stop_y;
extern u16 g_p1_laser_stop_y;

void laser_segment_spawn(void) {
    u8 *temp_a3;
    u16 temp_a2;
    u16 temp_a2_2;
    u16 var_a0;
    temp_a3 = (u8 *)(reg_a4);
    (*(u8 *)((u8 *)(temp_a3) + (1))) |= 0x20;
    reg_a2 = (u8 *)g_p1_laser_beam.bytes;
    reg_a3 = (u8 *)&g_p1_laser_entities.slots[LASER_SPAWNED_PARTS_SLOT];
    reg_a4 = &(*(u8 *)&g_p1_laser_stop_y);
    reg_a5 = g_player1.bytes;
    if (ENTITY(reg_a6)->move.h == 0) {
        reg_a2 = (u8 *)g_p2_laser_beam.bytes;
        reg_a3 = (u8 *)&g_p2_laser_entities.slots[LASER_SPAWNED_PARTS_SLOT];
        reg_a4 = &(*(u8 *)&g_p2_laser_stop_y);
        reg_a5 = g_player2.bytes;
    }
    reg_tmp.h[1] = ((PlayerLaserEntity *)reg_a6)->source.spawn.segment[0];
    reg_tmp.h[0] = ((PlayerLaserEntity *)reg_a6)->source.spawn.segment[1];
    reg_a1 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    ((PlayerLaserBeam *)reg_a2)->flags.h = (u16) *(u16 *)reg_a1;
    reg_a1 += 2;
    reg_d1.h[1] = *(u16 *)(reg_a5 + 2);
    reg_d1.h[0] = *(u16 *)(reg_a5 + 4);
    temp_a2 = *(u16 *)reg_a1;
    reg_a1 += 2;
    reg_tmp.h[1] = temp_a2;
    temp_a2_2 = *(u16 *)reg_a1;
    reg_tmp.h[0] = temp_a2_2;
    reg_a1 += 2;
    reg_d1.w += reg_tmp.w;
    ((PlayerLaserBeam *)reg_a2)->y = (u16) reg_d1.h[1];
    ((PlayerLaserBeam *)reg_a2)->x = (u16) reg_d1.h[0];
    ((PlayerLaserBeam *)reg_a2)->reach = (u16) *(u16 *)reg_a1;
    reg_a1 += 2;
    ((PlayerLaserBeam *)reg_a2)->hit_x_plus = (u16) *(u16 *)reg_a1;
    reg_a1 += 2;
    ((PlayerLaserBeam *)reg_a2)->hit_x_minus = (u16) *(u16 *)reg_a1;
    reg_a1 += 2;
    var_a0 = *(u16 *)reg_a1;
    ((PlayerLaserBeam *)reg_a2)->segment_ended = var_a0;
    reg_a1 = (u8 *)((LaserRegisterAddress) laser_segment_spawn_table);
    reg_d0.h[0] = *(u16 *)(reg_a5 + 0x22);
    if (*(u8 *)reg_a5 & 1) {
        reg_d0.h[0] += 0x3C;
        reg_d2.h[0] = *(u16 *)(reg_a5 + 0x58);
        reg_d3.h[0] = *(u16 *)(reg_a5 + 0x5A);
        reg_d3.h[0] -= 2;
    } else {
        reg_d3.h[0] = *(u16 *)(reg_a5 + 0x5A);
        reg_d3.h[0] -= 2;
        reg_d1.h[0] = reg_d3.h[0];
        reg_d1.h[0] *= 5;
        reg_d0.h[0] += reg_d1.h[0];
        reg_d2.h[0] = *(u16 *)(reg_a5 + 0x58);
        if (reg_d2.h[0] != 0) {
            reg_d0.h[0] += 0x1E;
        }
    }
    reg_d0.h[0] = (reg_d0.h[0] != 0) ? *(u16 *)((u8 *)reg_a1 + ((s16)reg_d0.h[0] & ~1)) : *(u16 *)reg_a1;
#ifdef DDPDOJ_BONUS_FEATURES
    if (g_black_label_active && !(PLAYER(reg_a5)->flags.b[0] & 1)) {
        if (reg_d3.h[0] == 0) reg_d0.h[0] += reg_d2.h[0] == 0 ? 2 : 4;
        if (reg_d3.h[0] == 4 && reg_d2.h[0] == 0) reg_d0.h[0] += 4;
    }
#endif
    ((PlayerLaserBeam *)reg_a2)->damage = (u16) reg_d0.h[0];
    ((PlayerLaserBeam *)reg_a2)->ship_type = (u16) reg_d2.h[0];
    ((PlayerLaserBeam *)reg_a2)->power_style_offset = (u16) reg_d3.h[0];
    ((PlayerLaserBeam *)reg_a2)->base_damage = (u16) reg_d0.h[0];
    laser_parts_spawn();
}

void laser_segment_end(void) {
    reg_a0 = g_p1_laser_beam.bytes;
    if (ENTITY(reg_a6)->move.h == 0) {
        reg_a0 = g_p2_laser_beam.bytes;
    }
    if (((PlayerLaserBeam *)reg_a0)->segment_ended == 0) {
        ((PlayerLaserBeam *)reg_a0)->flags.b[0] |= 1;
        ((PlayerLaserBeam *)reg_a0)->segment_ended = 1U;
    }
    ENTITY(reg_a6)->flags.sh = 0;
}

extern u16 g_p2_laser_stop_y;
extern u16 g_p1_laser_stop_y;

void laser_segment_hit_check(void) {
    reg_d1.h[0] = g_p1_laser_stop_y;
    reg_a0 = (u8 *)&g_p1_laser_impact;
    reg_a2 = (u8 *)g_p1_laser_beam.bytes;
    reg_a5 = g_player1.bytes;
    if (ENTITY(reg_a6)->move.h != 0) goto check_contact;
    reg_d1.h[0] = g_p2_laser_stop_y;
    reg_a0 = (u8 *)&g_p2_laser_impact;
    reg_a2 = (u8 *)g_p2_laser_beam.bytes;
    reg_a5 = g_player2.bytes;
check_contact:
    switch (((PlayerLaserBeam *)reg_a2)->flags.b[1] & 0x10) {
    case 0:
        goto check_linger;
    }
    ((LaserImpactEntity *)reg_a0)->linger_frames = 9;
compare_stop_y:
    if ((s32)reg_d1.h[0] <= (s32)reg_d0.h[0]) goto end_segment;
    if ((s32)reg_d0.h[0] >= (s32)((LaserImpactEntity *)reg_a0)->y) goto start_impact;
    laser_segment_skip_check();
    return;
start_impact:
    reg_d1.h[0] = reg_d0.h[0];
    laser_impact_start();
    laser_segment_skip_check();
    return;
end_segment:
    ENTITY(reg_a6)->flags.h = 0;
    if (*(s16 *)reg_a0 < 0) return;
    laser_impact_start();
    return;
check_linger:
    if (((LaserImpactEntity *)reg_a0)->linger_frames != 0) goto compare_stop_y;
    *(u16 *)reg_a0 = 0;
    laser_segment_skip_check();
}


void laser_segment_skip_check(void) {
    if (ENTITY(reg_a6)->move.h != 0) {
        if (g_p1_laser_bomb_active != 0) {
            return;
        }
        goto block_4;
    }
    if (g_p2_laser_bomb_active == 0) {
block_4:
        laser_draw_alternating();
    }
}

void laser_impact_start(void) {
    *(u16 *)reg_a0 = 0x8000U;
    reg_a0 += 2;
    reg_d1.h[0] += 0x200;
    *(u16 *)reg_a0 = (u16) reg_d1.h[0];
    reg_a0 += 2;
    *(u16 *)reg_a0 = (u16) ENTITY(reg_a6)->x.h;
    reg_a0 += 2;
    reg_a0 += 0xA;
    reg_d3.h[0] = PLAYER(reg_a5)->laser_power.h;
    reg_d3.h[0] *= 4;
    if (*(u8 *)reg_a5 & 1) {
        reg_d3.h[0] += 0x78;
    } else if (PLAYER(reg_a5)->power_style.h != 2) {
        reg_d3.h[0] += 0x50;
    } else if (PLAYER(reg_a5)->ship_type.h != 0) {
        reg_d3.h[0] += 0x28;
    }
    reg_a1 = (u8 *)laser_impact_styles;
    reg_a1 += reg_d3.h[0];
    reg_d0.h[1] = *(u16 *)reg_a1;
    reg_a1 += 2;
    reg_d0.h[0] = *(u16 *)reg_a1;
    reg_a1 += 2;
    *(u16 *)reg_a0 = (u16) reg_d0.h[0];
    reg_a0 += 2;
    *(u16 *)reg_a0 = (u16) *(u16 *)reg_a1;
    reg_a1 += 2;
    reg_a0 += 2;
    *(u16 *)reg_a0 = (u16) *(u16 *)reg_a1;
    reg_a1 += 2;
    reg_a0 += 2;
    reg_a0 += 2;
    *(u16 *)reg_a0 = (u16) reg_d0.h[0];
    *(u8 *)(reg_a0 + 4) = (u8) ENTITY(reg_a6)->attr.b.palette;
}

s32 sparks_spawn_for_laser_first_half();
s32 sparks_spawn_for_laser_second_half();

void laser_impacts_update(void) {
    u16 temp_a2;
    u16 temp_a2_2;
    LaserRegisterAddress temp_a1;
    LaserRegisterAddress temp_a1_2;

    reg_a6 = (u8 *)&g_p1_laser_impact;
    if (ENTITY(reg_a6)->flags.sh < 0) {
        if ((g_frame_mod2 != 0) && (g_two_player_game != 0) && (g_p1_laser_bomb_active == 0)) {
            sparks_spawn_for_laser_first_half();
        }
        reg_d0.h[0] = g_p1_laser_stop_y;
        reg_d1.h[0] = g_p1_options.active.pair.satellites[0].y.h;
        reg_d0.h[0] += 0x180;
        reg_d1.h[0] += 0x400;
        if ((s32) reg_d1.h[0] > (s32) reg_d0.h[0]) {
            reg_d0.h[0] = reg_d1.h[0];
        }
        reg_a1 = (u8 *)(reg_a6 + 2);
        reg_tmp.h[1] = ((LaserImpactEntity *)reg_a6)->frames[0];
        reg_tmp.h[0] = ((LaserImpactEntity *)reg_a6)->frames[1];
        reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
        temp_a2 = ((LaserImpactEntity *)reg_a6)->frame_offset;
        reg_a0 += temp_a2;
        *(u16 *)reg_a1 = reg_d0.h[0];
        reg_a1 += 2;
        *(u16 *)reg_a1 = g_player1.record.ship.x.h;
        reg_a1 += 2;
        *(u16 *)reg_a1 = *(u16 *)reg_a0;
        reg_a0 += 2;
        reg_a1 += 2;
        *(u16 *)reg_a1 = *(u16 *)reg_a0;
        reg_a0 += 2;
        reg_a1 += 2;
        *(u16 *)reg_a1 = *(u16 *)reg_a0;
        reg_a0 += 2;
        reg_a1 += 2;
        *(u16 *)reg_a1 = *(u16 *)reg_a0;
        reg_a0 += 2;
        reg_a1 += 2;
        *(u16 *)reg_a1 = *(u16 *)reg_a0;
        temp_a1 = (LaserRegisterAddress)(reg_a0 + 2);
        reg_a0 = (u8 *)(temp_a1);
        reg_a1 += 2;
        reg_tmp.h[0] = ((LaserImpactEntity *)reg_a6)->frame_offset;
        ((LaserImpactEntity *)reg_a6)->frame_offset -= sizeof(LaserImpactFrame);
        if ((s32) reg_tmp.h[0] < (s32)sizeof(LaserImpactFrame)) {
            ((LaserImpactEntity *)reg_a6)->frame_offset = (u16) ((LaserImpactEntity *)reg_a6)->restart_offset;
        }
        if (g_p1_laser_bomb_active == 0) {
            p1_laser_draw_alternating();
        }
    }
    reg_a6 = (u8 *)&g_p2_laser_impact;
    if (ENTITY(reg_a6)->flags.sh < 0) {
        if ((g_frame_mod2 == 0) && (g_two_player_game != 0) && (g_p2_laser_bomb_active == 0)) {
            sparks_spawn_for_laser_second_half();
        }
        reg_d0.h[0] = g_p2_laser_stop_y;
        reg_d1.h[0] = g_p2_options.active.pair.satellites[0].y.h;
        reg_d1.h[0] += 0x400;
        if ((s32) reg_d1.h[0] > (s32) reg_d0.h[0]) {
            reg_d0.h[0] = reg_d1.h[0];
        }
        reg_a1 = (u8 *)(reg_a6 + 2);
        reg_tmp.h[1] = ((LaserImpactEntity *)reg_a6)->frames[0];
        reg_tmp.h[0] = ((LaserImpactEntity *)reg_a6)->frames[1];
        reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
        temp_a2_2 = ((LaserImpactEntity *)reg_a6)->frame_offset;
        reg_a0 += temp_a2_2;
        *(u16 *)reg_a1 = reg_d0.h[0];
        reg_a1 += 2;
        *(u16 *)reg_a1 = g_player2.record.ship.x.h;
        reg_a1 += 2;
        *(u16 *)reg_a1 = *(u16 *)reg_a0;
        reg_a0 += 2;
        reg_a1 += 2;
        *(u16 *)reg_a1 = *(u16 *)reg_a0;
        reg_a0 += 2;
        reg_a1 += 2;
        *(u16 *)reg_a1 = *(u16 *)reg_a0;
        reg_a0 += 2;
        reg_a1 += 2;
        *(u16 *)reg_a1 = *(u16 *)reg_a0;
        reg_a0 += 2;
        reg_a1 += 2;
        *(u16 *)reg_a1 = *(u16 *)reg_a0;
        temp_a1_2 = (LaserRegisterAddress)(reg_a0 + 2);
        reg_a0 = (u8 *)(temp_a1_2);
        reg_a1 += 2;
        reg_tmp.h[0] = ((LaserImpactEntity *)reg_a6)->frame_offset;
        ((LaserImpactEntity *)reg_a6)->frame_offset -= sizeof(LaserImpactFrame);
        if ((s32) reg_tmp.h[0] < (s32)sizeof(LaserImpactFrame)) {
            ((LaserImpactEntity *)reg_a6)->frame_offset = (u16) ((LaserImpactEntity *)reg_a6)->restart_offset;
        }
        if (g_p2_laser_bomb_active == 0) {
            p2_laser_draw_alternating();
        }
    }
}

SelectPlayerLayout ship_select_sides[2] = {
    { 0, { 1, 2 }, { 3, 4 }, 0x5000, 0x1200, 0 },
    { 0x100, { 1, 2 }, { 3, 4 }, 0x1C00, 0x1200, 0 },
};

u16 ship_select_ship_confirm_table[8] = {
    0x2020, 0x2020, 0x2020, 0x2020, 0x2020, 0x2020, 0x2020, 0x0000,
};

u16 ship_select_ship_confirm_table_2[2] = {
    0x0000, 0x0002,
};

u16 join_ship_types[2] = {
    0x0000, 0x0002,
};

u16 join_doll_types[4] = {
    0x0002, 0x0004, 0x0006, 0x0000,
};

#ifdef DDPDOJ_PC
_Static_assert(sizeof(SelectPlayerLayout) == 16, "selection input layout");
#endif
