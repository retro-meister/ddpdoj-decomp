#include "player.h"
#include "common.h"
#include "fade.h"
#include "stage_doors.h"

void stage_doors_close_update(void);
void stage_doors_open_update(void);


void stage_door_record_copy(void) {
    (*(u16 **)&reg_a1) = ((u16 *)reg_a6);
    reg_d0.h[0] = 0xF;
    do {
        *(*(u16 **)&reg_a1) = *((u16 *)reg_a0);
        (*(u16 **)&reg_a0) += 1;
        (*(u16 **)&reg_a1) += 1;
        *(*(u16 **)&reg_a1) = *((u16 *)reg_a0);
        (*(u16 **)&reg_a0) += 1;
        (*(u16 **)&reg_a1) += 1;
    } while ((s16)(--reg_d0.h[0]) >= 0);
}


void stage_door_words_copy(void) {
    (*(u16 **)&reg_a1) = ((u16 *)reg_a4);
    do {
        *(*(u16 **)&reg_a1) = *((u16 *)reg_a0);
        (*(u16 **)&reg_a0) += 1;
        (*(u16 **)&reg_a1) += 1;
    } while ((s16)(--reg_d0.h[0]) >= 0);
}

s32 velocity_from_direction();

void stage_door_move_a(void) {
    reg_d0.h[0] = ((StageDoorPanelEntity *)reg_a6)->speed;
    reg_d1.w = 0;
    reg_d1.b[0] = ENTITY(reg_a6)->move.b.speed;
    velocity_from_direction();
    ENTITY(reg_a6)->y.h += reg_d2.h[0];
    reg_d2.h[0] = ((StageDoorPanelEntity *)reg_a6)->target_y;
    reg_d0.h[0] = ENTITY(reg_a6)->y.h;
    reg_d0.h[0] -= reg_d2.h[0];
    if ((s16)(reg_d0.h[0]) < 0) {
        reg_d0.h[0] *= 0xFFFF;
    }
    if ((s32) ((StageDoorPanelEntity *)reg_a6)->braking_distance > (s32) reg_d0.h[0]) {
        ((StageDoorPanelEntity *)reg_a6)->speed >>= 1;
        ((StageDoorPanelEntity *)reg_a6)->braking_distance >>= 1;
        reg_d0.h[0] = ((StageDoorPanelEntity *)reg_a6)->braking_distance;
        if (((StageDoorPanelEntity *)reg_a6)->stop_distance > (s16) reg_d0.h[0]) {
            ENTITY(reg_a6)->y.h = 0x3800U;
            ((StageDoorPanelEntity *)reg_a6)->braking_distance = 0U;
            ((StageDoorMotion *)reg_a4)->moving_panels -= 1;
        }
    }
}

void stage_door_move_b(void) {
    reg_d0.h[0] = ((StageDoorPanelEntity *)reg_a6)->speed;
    reg_d1.w = 0;
    reg_d1.b[0] = ENTITY(reg_a6)->move.b.dir;
    velocity_from_direction();
    ENTITY(reg_a6)->x.h += reg_d3.h[0];
    reg_d2.h[0] = ((StageDoorPanelEntity *)reg_a6)->target_x;
    reg_d0.h[0] = ENTITY(reg_a6)->x.h;
    reg_d0.h[0] -= reg_d2.h[0];
    if ((s16)(reg_d0.h[0]) < 0) {
        reg_d0.h[0] *= 0xFFFF;
    }
    if ((s32) ((StageDoorPanelEntity *)reg_a6)->braking_distance > (s32) reg_d0.h[0]) {
        ((StageDoorPanelEntity *)reg_a6)->speed >>= 1;
        ((StageDoorPanelEntity *)reg_a6)->braking_distance >>= 1;
        reg_d0.h[0] = ((StageDoorPanelEntity *)reg_a6)->braking_distance;
        if (((StageDoorPanelEntity *)reg_a6)->stop_distance > (s16) reg_d0.h[0]) {
            ENTITY(reg_a6)->x.h = (u16) ((StageDoorPanelEntity *)reg_a6)->target_x;
            ((StageDoorPanelEntity *)reg_a6)->braking_distance = 0U;
            ((StageDoorMotion *)reg_a4)->moving_panels -= 1;
        }
    }
}

s32 entity_draw_with_bullets_keep();
s32 sprite_draw_with_bullets_keep();

void stage_door_draw_a(void) {
    entity_draw_with_bullets_keep();
    reg_d0.h[0] = 0x3800;
    reg_d0.h[0] -= ENTITY(reg_a6)->y.h;
    reg_d0.h[0] += reg_d0.h[0];
    reg_d1.h[1] = ENTITY(reg_a6)->y.h;
    reg_d1.h[0] = ENTITY(reg_a6)->x.h;
    reg_d1.h[0] += ENTITY(reg_a6)->offset_x.h;
    reg_d1.h[1] += ENTITY(reg_a6)->offset_y.h;
    reg_d1.h[1] += reg_d0.h[0];
    reg_d2.h[1] = ENTITY(reg_a6)->draw.h;
    reg_d2.h[0] = ENTITY(reg_a6)->sprite.h;
    reg_d3.h[0] = ENTITY(reg_a6)->look.h;
    reg_d4.h[0] = ENTITY(reg_a6)->attr.h;
    reg_d2.w = 0x11C6;
    sprite_draw_with_bullets_keep();
}

void stage_door_draw_b(void) {
    entity_draw_with_bullets_keep();
    reg_d0.h[0] = 0x3800;
    reg_d0.h[0] -= ENTITY(reg_a6)->y.h;
    reg_d0.h[1] = 0x1C00;
    reg_d0.h[0] += reg_d0.h[0];
    reg_d0.h[1] -= ENTITY(reg_a6)->x.h;
    reg_d0.h[1] += reg_d0.h[1];
    reg_d1.h[1] = ENTITY(reg_a6)->y.h;
    reg_d1.h[0] = ENTITY(reg_a6)->x.h;
    reg_d1.h[0] += ENTITY(reg_a6)->offset_x.h;
    reg_d1.h[0] += reg_d0.h[1];
    reg_d1.h[1] += ENTITY(reg_a6)->offset_y.h;
    reg_d1.h[1] += reg_d0.h[0];
    reg_d2.h[1] = ENTITY(reg_a6)->draw.h;
    reg_d2.h[0] = ENTITY(reg_a6)->sprite.h;
    reg_d3.h[0] = ENTITY(reg_a6)->look.h;
    reg_d4.h[0] = ENTITY(reg_a6)->attr.h;
    reg_d2.w = 0x11C4;
    sprite_draw_with_bullets_keep();
}

extern s16 g_stage_door_close_requested;
extern s16 g_stage_door_closing;
extern s16 g_stage_door_open_requested;
extern s16 stage_doors_clear_buffer[];
void stage_doors_clear(void) {
    s32 var_a1;
    u8 *temp_a2;

    var_a1 = 0;
    do {
        temp_a2 = (u8 *)g_stage_door_panels + var_a1;
        (*(s8 *)((u8 *)(temp_a2) + (0))) = 0;
        var_a1 += 8;
        (*(s8 *)((u8 *)(temp_a2) + (1))) = 0;
        (*(s8 *)((u8 *)(temp_a2) + (2))) = 0;
        (*(s8 *)((u8 *)(temp_a2) + (3))) = 0;
        (*(s8 *)((u8 *)(temp_a2) + (4))) = 0;
        (*(s8 *)((u8 *)(temp_a2) + (5))) = 0;
        (*(s8 *)((u8 *)(temp_a2) + (6))) = 0;
        (*(s8 *)((u8 *)(temp_a2) + (7))) = 0;
    } while (var_a1 < (s32)sizeof(g_stage_door_panels));
    g_stage_door_close_requested = 0;
    g_stage_transition.doors.moving_panels = 0;
    g_stage_door_closing = 0;
    g_stage_transition.doors.finished = 0;
    g_stage_door_open_requested = 0;
    g_stage_transition.doors.unread_04 = 0;
    g_stage_transition.doors.unread_06 = 0;
    stage_doors_clear_buffer[0] = 0;
}

void stage_doors_close_request(void) {
    g_stage_door_close_requested = 1;
}

void stage_doors_open_request(void) {
    g_stage_door_open_requested = 1;
}


void stage_doors_open_requested_check(void) {
    if ((u16)g_stage_door_open_requested != 0) {
        cond_flag = 1;
        return;
    }
    cond_flag = 0;
}


void stage_doors_update(void) {
    reg_a6 = (u8 *)g_stage_door_panels;
    reg_a4 = (u8 *)&g_stage_transition.doors;
    if ((u16)g_stage_door_closing != 0) {
        stage_doors_close_update();
        return;
    }
    if ((u16)g_stage_door_open_requested != 0) {
        stage_doors_open_update();
    }
}

s32 sprite_palette_load();
extern u16 close_door_palette_slots[];
extern StageDoorPanelEntity close_door_panels[];
extern StageDoorMotion close_door_motion[];
extern u16 g_stage_x2;

void stage_doors_close_update(void) {
    s32 var_v0;
    u16 temp_a2;

    if (ENTITY(reg_a6)->flags.sh >= 0) {
        reg_a0 = (u8 *)close_door_panels;
        stage_door_record_copy();
        reg_a0 = (u8 *)close_door_motion;
        var_v0 = (s32) closing_motion_size.byte_count >> 1;
        if (closing_motion_size.byte_count < 0) {
            var_v0 = (s32) (closing_motion_size.byte_count + 1) >> 1;
        }
        reg_d0.w = var_v0 - 1;
        stage_door_words_copy();
        reg_d0.h[0] = g_stage_x2;
        temp_a2 = reg_d0.h[0];
        reg_d0.h[0] = *(u16 *)((u8 *)close_door_palette_slots + (temp_a2 & ~1));
        ENTITY(reg_a6)->attr.b.palette = (u8) reg_d0.b[0];
        ENTITY(reg_a6 + sizeof(StageDoorPanelEntity))->attr.b.palette = (u8) reg_d0.b[0];
        reg_a0 = (u8 *)palette_white;
        sprite_palette_load();
        return;
    }
    if (((StageDoorMotion *)reg_a4)->moving_panels == 0) {
        if ((u16)g_stage_door_close_requested != 0) {
            ((StageDoorMotion *)reg_a4)->finished = 1;
            g_stage_door_closing = 0;
            ENTITY(reg_a6)->flags.sh = 0;
            return;
        }
        reg_d1.w = 0;
        reg_d2.w = 0x10AA;
        reg_d3.h[0] = ENTITY(reg_a6)->look.h;
        reg_d4.h[0] = ENTITY(reg_a6)->attr.h;
        sprite_draw_with_bullets_keep();
        return;
    }
    if (((StageDoorPanelEntity *)reg_a6)->braking_distance != 0) {
        stage_door_move_a();
    }
    stage_door_draw_a();
    reg_a6 += sizeof(StageDoorPanelEntity);
    if (((StageDoorPanelEntity *)reg_a6)->braking_distance != 0) {
        stage_door_move_b();
    }
    stage_door_draw_b();
}

s32 p1_hyper_items_update();
s32 p2_hyper_items_update();
extern u16 open_door_palette_slots[];
extern StageDoorPanelEntity open_door_panels[];
extern StageDoorMotion open_door_motion[];
extern u8 g_game_frame_ran;
extern u16 g_boss_hyper_wait;
extern u16 g_p2_hyper_active;
extern u16 g_p1_hyper_active;
extern u16 g_stage;
extern u8 g_replay_start_pending;
extern u8 g_replay_mode;
extern u8 g_simulation_active;

void stage_doors_open_update(void) {
    u16 temp_a0;
    u16 temp_a2;
    u16 temp_v1;
    u16 temp_v1_2;
    u16 var_a0;
    u8 *var_a0_2;

    if (ENTITY(reg_a6)->flags.sh >= 0) {
        reg_a0 = (u8 *)open_door_panels;
        stage_door_record_copy();
        reg_a0 = (u8 *)open_door_motion;
        reg_d0.w = 1;
        stage_door_words_copy();
        reg_d0.h[0] = g_stage_x2;
        temp_a2 = reg_d0.h[0];
        reg_d0.h[0] = *(u16 *)((u8 *)open_door_palette_slots + (temp_a2 & ~1));
        ENTITY(reg_a6)->attr.b.palette = (u8) reg_d0.b[0];
        ENTITY(reg_a6 + sizeof(StageDoorPanelEntity))->attr.b.palette = (u8) reg_d0.b[0];
        reg_a0 = (u8 *)palette_white;
        sprite_palette_load();
    }
    var_a0 = 1;
    if (((StageDoorMotion *)reg_a4)->moving_panels == 0) {
        ((StageDoorMotion *)reg_a4)->finished = 1;
        g_boss_hyper_wait = 0;
        if ((g_replay_mode != 2) || (g_stage != 0)) {
            if ((g_player1.record.ship.flags.sh < 0) && (g_p1_hyper_active == 0)) {
                p1_hyper_items_update();
            }
            if ((g_player2.record.ship.flags.sh < 0) && (g_p2_hyper_active == 0)) {
                p2_hyper_items_update();
            }
        }
        g_stage_door_open_requested = 0;
        ENTITY(reg_a6)->flags.sh = 0;
        return;
    }
    if ((g_game_frame_ran != 0) && ((var_a0 = g_replay_mode, (var_a0 != 2)) || (g_replay_start_pending == 0)) && ((g_simulation_active == 0) || (g_replay_start_pending == 0))) {
        var_a0 = ((StageDoorPanelEntity *)reg_a6)->braking_distance;
        if (var_a0 != 0) {
            temp_v1 = ((StageDoorPanelEntity *)reg_a6)->delay_frames;
            if (temp_v1 != 0) {
                ((StageDoorPanelEntity *)reg_a6)->delay_frames = (u16) (temp_v1 - 1);
                goto draw_vertical_panel;
            }
            if (var_a0 != 0) {
                reg_d1.w = 0;
                reg_d0.w = 0x30;
                reg_d1.b[0] = ENTITY(reg_a6)->move.b.speed;
                velocity_from_direction();
                ENTITY(reg_a6)->y.h += reg_d2.h[0];
                reg_d2.h[0] = ((StageDoorPanelEntity *)reg_a6)->target_y;
                reg_d0.h[0] = ENTITY(reg_a6)->y.h;
                reg_d0.h[0] -= reg_d2.h[0];
                if ((s16)(reg_d0.h[0]) < 0) {
                    reg_d0.h[0] *= 0xFFFF;
                }
                if ((s32) reg_d0.h[0] < 0x400) {
                    ((StageDoorPanelEntity *)reg_a6)->braking_distance = 0;
                    ((StageDoorMotion *)reg_a4)->moving_panels -= 1;
                }
                goto draw_vertical_panel;
            }
        }
    } else {
draw_vertical_panel:
        stage_door_draw_a();
    }
    var_a0_2 = reg_a6 + sizeof(StageDoorPanelEntity);
    reg_a6 = var_a0_2;
    if ((g_game_frame_ran != 0) && ((var_a0_2 = (void *) g_replay_mode, (var_a0_2 != (void *)2)) || (g_replay_start_pending == 0)) && ((g_simulation_active == 0) || (g_replay_start_pending == 0))) {
        temp_a0 = ((StageDoorPanelEntity *)reg_a6)->braking_distance;
        if (temp_a0 != 0) {
            temp_v1_2 = ((StageDoorPanelEntity *)reg_a6)->delay_frames;
            if (temp_v1_2 != 0) {
                ((StageDoorPanelEntity *)reg_a6)->delay_frames = (u16) (temp_v1_2 - 1);
                goto move_horizontal_panel;
            }
            if (temp_a0 != 0) {
move_horizontal_panel:
                reg_d1.w = 0;
                reg_d0.w = 0x30;
                reg_d1.b[0] = ENTITY(reg_a6)->move.b.dir;
                velocity_from_direction();
                ENTITY(reg_a6)->x.h += reg_d3.h[0];
                var_a0_2 = (u8 *)(reg_a6);
                reg_d2.h[0] = ((StageDoorPanelEntity *)var_a0_2)->target_x;
                reg_d0.h[0] = ((StageDoorPanelEntity *)var_a0_2)->x;
                reg_d0.h[0] -= reg_d2.h[0];
                if ((s16)(reg_d0.h[0]) < 0) {
                    reg_d0.h[0] *= 0xFFFF;
                }
                if ((s32) reg_d0.h[0] < 0x400) {
                    ((StageDoorPanelEntity *)var_a0_2)->braking_distance = 0U;
                    ((StageDoorMotion *)reg_a4)->moving_panels -= 1;
                }
                goto draw_horizontal_panel;
            }
        }
    } else {
draw_horizontal_panel:
        stage_door_draw_b();
    }
}

u16 close_door_palette_slots[8] = {
    23, 23, 23, 23, 23, 0, 0, 0,
};

StageDoorPanelEntity close_door_panels[2] = {
    {
        0x8000, 0xA800, 0x1C00, 0xC800, 0xE400, 0x0000, 0x11C5, 0x38E0,
        0x2000, 0x0000, 0x3000, 0x1440, 0x0040, 0x2030, 0x0000, 0x0800,
    },
    {
        0x8000, 0x0000, 0x5440, 0xC800, 0xE400, 0x0000, 0x11C3, 0x38E0,
        0x2000, 0x0000, 0x3000, 0x1440, 0x0040, 0x2030, 0x0000, 0x0800,
    },
};

u16 open_door_palette_slots[8] = {
    23, 23, 23, 23, 23, 0, 0, 0,
};

StageDoorPanelEntity open_door_panels[2] = {
    {
        0x8000, 0x3800, 0x1C00, 0xC800, 0xE400, 0x0000, 0x11C5, 0x38E0,
        0x2000, 0x0010, 0xB000, 0x5C00, 0x0040, 0x0010, 0x0001, 0x0400,
    },
    {
        0x8000, 0x3800, 0x1C40, 0xC800, 0xE400, 0x0000, 0x11C3, 0x38E0,
        0x2000, 0x0008, 0xB000, 0x5C00, 0x0040, 0x0010, 0x0001, 0x0400,
    },
};

StageDoorMotion close_door_motion[1] = {
    { 2, 0, 4, 0 },
};

StageDoorMotion open_door_motion[1] = {
    { 2, 0, 0, 0 },
};

/* .sbss (the compiler lays these out in reverse) */
s16 g_stage_door_open_requested __attribute__((aligned(4)));
s16 g_stage_door_closing __attribute__((aligned(4)));
s16 g_stage_door_close_requested __attribute__((aligned(4)));

#ifdef DDPDOJ_PC
#include "pc_frame_regions.h"

const PcFrameRegion pc_clear_door_regions[] = {
    PC_FRAME_REGION(g_stage_door_open_requested),
    PC_FRAME_REGION(g_stage_door_closing),
    PC_FRAME_REGION(g_stage_door_close_requested),
    { NULL, 0 },
};
#endif
