#include "layout_check.h"
#include "replay_recording.h"
#include "common.h"
#include "black_label.h"
#ifdef DDPDOJ_PC
#include "pc_replay_storage.h"
#endif
#include "task.h"
#include "sdk/ps2sdk.h"
#include "debug_views.h"

/* Lists a viewer could show; nothing in this build reads them. */
DebugListView debug_list_views[34] = {
    { 0x0017, 0x002C, 0x0030, { 3, 4 }, 1, 0x0000, "    tagBOM:" },
    { 0x0030, 0x0000, 0x0062, { 3, 4 }, 1, 0x0000, "  tagFIG1p:" },
    { 0x0030, 0x0000, 0x0062, { 3, 4 }, 1, 0x0000, "  tagFIG2p:" },
    { 0x0031, 0x0000, 0x0064, { 3, 4 }, 1, 0x0000, "  tagOPT1p:" },
    { 0x0031, 0x0000, 0x0064, { 3, 4 }, 1, 0x0000, "  tagOPT2p:" },
    { 0x0017, 0x0023, 0x0030, { 3, 4 }, 1, 0x0000, " tagFSHT1p:" },
    { 0x0017, 0x0023, 0x0030, { 3, 4 }, 1, 0x0000, " tagFSHT2p:" },
    { 0x0017, 0x001F, 0x0030, { 3, 4 }, 1, 0x0000, "   tagLA1p:" },
    { 0x0017, 0x001F, 0x0030, { 3, 4 }, 1, 0x0000, "   tagLA2p:" },
    { 0x000F, 0x0000, 0x0020, { 3, 4 }, 1, 0x0000, "   tagLT1p:" },
    { 0x000F, 0x0000, 0x0020, { 3, 4 }, 1, 0x0000, "   tagLT2p:" },
    { 0x000F, 0x0000, 0x0020, { 3, 4 }, 0, 0x2020, "LT_ANI1p:" },
    { 0x000F, 0x0000, 0x0020, { 3, 4 }, 1, 0x0000, "  LT_ANI2p:" },
    { 0x0003, 0x0000, 0x0008, { 3, 4 }, 1, 0x0000, " REN_FIG1p:" },
    { 0x0003, 0x0000, 0x0008, { 3, 4 }, 1, 0x0000, " REN_FIG2p:" },
    { 0x000F, 0x0063, 0x0020, { 3, 4 }, 1, 0x0000, "    tagENE:" },
    { 0x000F, 0x0031, 0x0020, { 3, 4 }, 1, 0x0000, "   tagBOSS:" },
    { 0x001F, 0x0018, 0x0040, { 3, 4 }, 1, 0x0000, "   tagITEM:" },
    { 0x0000, 0x0000, 0x0001, { 3, 4 }, 1, 0x0000, "  LT_LIM1p:" },
    { 0x0000, 0x0000, 0x0001, { 3, 4 }, 1, 0x0000, "  LT_LIM2p:" },
    { 0x0015, 0x0045, 0x002C, { 3, 4 }, 1, 0x0000, "       BUI:" },
    { 0x0010, 0x001D, 0x0022, { 3, 4 }, 1, 0x0000, "    TILI1p:" },
    { 0x0010, 0x001D, 0x0022, { 3, 4 }, 1, 0x0000, "    TILI2p:" },
    { 0x003F, 0x01FF, 0x0080, { 3, 4 }, 1, 0x0001, "  TEXT_BUF:" },
    { 0x002C, 0x0000, 0x000A, { 3, 4 }, 1, 0x0000, "  tagSCO1p:" },
    { 0x002C, 0x0000, 0x000A, { 3, 4 }, 1, 0x0000, "  tagSCO2p:" },
    { 0x0004, 0x0000, 0x000A, { 3, 4 }, 1, 0x0000, "  tagCNT1p:" },
    { 0x0004, 0x0000, 0x000A, { 3, 4 }, 1, 0x0000, "  tagCNT2p:" },
    { 0x001F, MAIN_OR_DEATH_LABEL(0x00D1, 0x0419), 0x0040, { 3, 4 }, 1, 0x0000, "    tagBUL:" },
    { 0x000F, 0x0001, 0x0020, { 3, 4 }, 1, 0x0000, "    tagMEN:" },
    { 0x001F, 0x0013, 0x0040, { 3, 4 }, 1, 0x0000, "  tagHAHEN:" },
    { 0x0001, 0x0000, 0x0002, { 3, 4 }, 1, 0x0000, "  bull_bui:" },
    { 0x001B, 0x004F, 0x0038, { 3, 4 }, 1, 0x0000, "    tagEXP:" },
    { 0x0017, 0x001D, 0x0030, { 3, 4 }, 1, 0x0000, "    tagZAN:" },
};

ScriptedDemo scripted_demos[3] = {
    { 0, 0, 2, 0, { 4, 5 }, { 0x0030, 0x0000 } },
    { 1, 2, 4, 4, { 4, 5 }, { 0x0030, 0x0800 } },
    { 2, 0, 6, 8, { 4, 5 }, { 0x0030, 0x1000 } },
};

#ifdef DEATH_LABEL
static ScriptedDemo *attract_demos[3] = {
    &scripted_demos[0],
    &scripted_demos[1],
    &scripted_demos[2],
};
#endif

/* The first cell of each frame of the demo's picture, 28 by 6 cells: tile in the high word, palette in the low word. */
u32 attract_picture_frames[4] = {
    (0x07C7 << 16) | 0x18,
    (0x086F << 16) | 0x18,
    (0x0917 << 16) | 0x18,
    (0x09BF << 16) | 0x18,
};

extern u16 game_flow_debug_clear_state;
extern u16 game_flow_debug_clear_state_2;
extern u16 game_flow_debug_clear_state_3;
extern u16 g_game_flow_debug_value;

void game_flow_debug_clear(void) {
    reg_d0.w = 0;
    g_game_flow_debug_value = reg_d0.h[0];
    game_flow_debug_clear_state_3 = reg_d0.h[0];
    game_flow_debug_clear_state_2 = reg_d0.h[0];
    game_flow_debug_clear_state = reg_d0.h[0];
}

extern s16 ending_state_clear_buffer_2[];

void debug_number_get(void) {
    *(u16 *)&reg_d0 = ((u16 *)ending_state_clear_buffer_2)[1];
}

extern s16 g_ending_started;
extern s16 ending_state_clear_buffer[];
extern s16 ending_state_clear_buffer_2[];

void ending_state_clear(void) {
    g_ending_started = 0;
    (*(s16 **)&reg_a0) = ending_state_clear_buffer_2;
    *(*(s16 **)&reg_a0) = 0;
    (*(s16 **)&reg_a0) = ending_state_clear_buffer;
    *(*(s16 **)&reg_a0) = 0;
    game_flow_debug_clear();
}


void attract_demo_state_clear(void) {
    g_scripted_demo.unread_00 = 0;
    g_scripted_demo.runs = NULL;
    g_scripted_demo.input_offset = 0;
    g_scripted_demo.frames_left.h = 0;
    g_scripted_demo.input.h = 0;
    g_scripted_demo.input_phase = 0;
    g_scripted_demo.power = 0;
    g_scripted_demo.power_style = 0;
    g_scripted_demo.ship = 0;
    g_scripted_demo.picture_offset = 0;
    g_scripted_demo.play_frames = 0;
    g_scripted_demo.opening_frames = 0;
    g_scripted_demo.phase = 0;
}

#ifdef DEATH_LABEL
s32 stage_doors_clear();
s32 text_palette_load();
extern u16 attract_picture_palette[];
extern u16 g_attract_demo_stage;
extern u16 g_attract_demo;

void attract_demo_begin(void) {
    u32 save_d0;
    u32 save_d1;
    u32 save_d2;
    u32 save_d3;
    u32 save_d4;
    u32 save_d5;
    u32 save_d6;
    u32 save_d7;
    u8 *save_a0;
    u8 *save_a1;
    u8 *save_a2;
    u8 *save_a3;
    u8 *save_a4;
    u8 *save_a5;
    u8 *save_a6;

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
    save_a5 = reg_a5;
    save_a6 = reg_a6;
    g_attract_demo = 1;
    attract_demo_state_clear();
    g_scripted_demo.opening_frames = 0x10;
    g_scripted_demo.play_frames = 0x960;
    reg_a0 = (u8 *)attract_demos;
    reg_d2.h[0] = g_attract_demo_stage;
    reg_tmp.w = ARCADE_ADDRESS_ENCODE(attract_demos[reg_d2.h[0]]);
    reg_a0 = ARCADE_ADDRESS_DECODE(u8 *, reg_tmp.w);
    reg_d7.h[0] = *(u16 *)reg_a0;
    reg_a0 += 2;
    g_scripted_demo.ship = *(u16 *)reg_a0;
    reg_a0 += 2;
    g_scripted_demo.power_style = *(u16 *)reg_a0;
    reg_a0 += 2;
    g_scripted_demo.power = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_tmp.h[1] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_tmp.h[0] = *(u16 *)reg_a0;
    reg_a0 += 2;
    g_scripted_demo.runs = ARCADE_ADDRESS_DECODE(const DemoInputRun *, reg_tmp.w);
    reg_tmp.h[1] = *(u16 *)reg_a0;
    reg_a0 += 2;
    reg_tmp.h[0] = *(u16 *)reg_a0;
    reg_a0 += 2;
    g_scripted_demo.unread_00 = reg_tmp.w;
    reg_d0.h[0] = TASK_GAME;
    task_start();
    *(u16 *)(reg_a0 + 4) = reg_d7.h[0];
    stage_doors_clear();
    reg_a0 = (u8 *)attract_picture_palette;
    reg_d0.h[0] = 0xC;
    text_palette_load();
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
#else
extern u8 g_attract_replay_ready;
extern u16 g_attract_picture_frame;
extern u16 g_attract_play_frames;
extern u8 g_attract_replay_phase;
extern u16 g_attract_demo;
extern s8 g_menu_pad;

#ifdef DDPDOJ_BONUS_FEATURES
#include "black_label_demo_inputs.h"

extern u16 g_attract_demo_stage;
static const struct {
    u16 ship, style, power;
    const u8 (*inputs)[2];
    unsigned count;
} demo_ships[] = {
    { 2, 2, 0, stage_1_demo_inputs, sizeof(stage_1_demo_inputs) / sizeof(stage_1_demo_inputs[0]) },
    { 0, 4, 4, stage_2_demo_inputs, sizeof(stage_2_demo_inputs) / sizeof(stage_2_demo_inputs[0]) },
    { 2, 6, 8, stage_3_demo_inputs, sizeof(stage_3_demo_inputs) / sizeof(stage_3_demo_inputs[0]) },
};
static unsigned demo_input_index, demo_input_ticks, demo_wait;
static u8 demo_buttons;

#ifdef DDPDOJ_PC
#include "pc_frame_regions.h"

const PcFrameRegion pc_demo_input_regions[] = {
    PC_FRAME_REGION(demo_input_index),
    PC_FRAME_REGION(demo_input_ticks),
    PC_FRAME_REGION(demo_wait),
    PC_FRAME_REGION(demo_buttons),
    { NULL, 0 },
};
#endif

u16 black_label_demo_power(void) {
    return demo_ships[g_attract_demo_stage].power;
}

u8 black_label_demo_input(void) {
    const u8 (*inputs)[2] = demo_ships[g_attract_demo_stage].inputs;
    if (demo_wait) return 0;
    if (demo_input_ticks > 1) {
        --demo_input_ticks;
    } else if (demo_input_index < demo_ships[g_attract_demo_stage].count) {
        demo_input_ticks = inputs[demo_input_index][0];
        demo_buttons = inputs[demo_input_index++][1];
    } else {
        demo_buttons = 0;
    }
    return demo_buttons;
}
#endif

void attract_demo_begin(void) {
    g_attract_replay_phase = 0;
    g_attract_play_frames = 0x960;
    g_attract_picture_frame = 0;
    g_attract_demo = 1;
    g_attract_replay_ready = 1;
    g_menu_pad = 0;
#ifdef DDPDOJ_BONUS_FEATURES
    if (g_black_label_active) {
        g_attract_replay_phase = 4;
        demo_input_index = 0;
        demo_input_ticks = 0;
        demo_buttons = 0;
        demo_wait = 16;
    }
#endif
}
#endif

#ifndef DEATH_LABEL
s32 deferred_text_put();
extern u16 g_attract_picture_frame;

void attract_picture_draw(void) {
    u32 save_d0;
    u32 save_d1;
    u32 save_d2;
    u32 save_d3;
    u32 save_d4;
    u32 save_d5;
    u32 save_d6;
    u32 save_d7;
    u8 *save_a0;
    u8 *save_a1;
    u8 *save_a2;
    u8 *save_a3;
    u8 *save_a4;
    u8 *save_a5;
    u32 temp_a1;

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
    save_a5 = reg_a5;
    reg_a0 = (u8 *)(attract_picture_frames);
    reg_a0 += g_attract_picture_frame;
    temp_a1 = *(u32 *)reg_a0;
    reg_d4.w = temp_a1;
    reg_d0.h[0] = 0x88;
    reg_d2.w = 5;
    reg_d3.w = 0x1B;
    reg_d1.h[0] = 0;
    deferred_text_put();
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
}
#endif

#ifndef DEATH_LABEL

s32 text_palette_load();
s32 delta_encode();
s32 menu_settings_restore();
s32 replay_disc_headers_load();
s32 replay_disc_file_load();
extern u16 attract_picture_palette[];
extern u8 g_attract_picture_ticks;
extern u8 g_attract_replay_ready;
extern u16 g_attract_picture_frame;
extern u16 g_attract_play_frames;
extern u8 g_attract_replay_slot;
extern u8 g_attract_replay_phase;
extern u16 g_attract_demo;
extern u8 g_replay_buffer_state;
extern u8 g_replay_mode;

#ifdef DDPDOJ_BONUS_FEATURES
static void black_label_demo_step(void) {
    void stage_doors_clear(void);
    void stage_doors_update(void);
    void stage_doors_open_request(void);
    void ship_select_apply(void);
    void frame_counters_reset(void);
    void bg_scroll_reset(void);
    void bg_layer_clear(void);
    void layers_reset(void);
    extern u16 g_game_frame;

    if (demo_wait == 16) {
        reg_d0.h[0] = TASK_GAME;
        task_start();
        *(u16 *)(reg_a0 + 4) = g_attract_demo_stage;
        stage_doors_clear();
        reg_a0 = (u8 *)attract_picture_palette;
        reg_d0.h[0] = 12;
        text_palette_load();
    }
    stage_doors_update();
    attract_picture_draw();
    if (!(g_game_frame & 1)) g_attract_picture_frame = (g_attract_picture_frame + 4) & 15;
    if (demo_wait && --demo_wait == 0) {
        frame_counters_reset();
        demo_buttons = demo_ships[g_attract_demo_stage].inputs[0][1];
        demo_input_ticks = demo_ships[g_attract_demo_stage].inputs[0][0];
        demo_input_index = 1;
        stage_doors_open_request();
        reg_d0.w = demo_ships[g_attract_demo_stage].ship;
        reg_d1.w = demo_ships[g_attract_demo_stage].style;
        reg_d2.h[0] = reg_d3.h[0] = 0xFF;
        reg_d4.w = 1;
        ship_select_apply();
    }
    if (!demo_wait && --g_attract_play_frames == 0) {
        bg_scroll_reset();
        bg_layer_clear();
        layers_reset();
        g_attract_demo_stage = (g_attract_demo_stage + 1) % 3;
        g_attract_demo = 0;
        cond_flag = 0;
    } else {
        cond_flag = 1;
    }
}
#endif

void attract_demo_start(void) {
    void layers_reset(void);
    void bg_scroll_reset(void);
    void bg_layer_clear(void);
    u32 save_d0;
    u32 save_d1;
    u32 save_d2;
    u32 save_d3;
    u32 save_d4;
    u32 save_d5;
    u32 save_d6;
    u32 save_d7;
    u8 *save_a0;
    u8 *save_a1;
    u8 *save_a2;
    u8 *save_a3;
    u8 *save_a4;
    u8 *save_a5;
    s32 temp_a1;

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
    save_a5 = reg_a5;
#ifdef DDPDOJ_BONUS_FEATURES
    if (g_black_label_active) {
        black_label_demo_step();
        goto restore_registers;
    }
#endif
    temp_a1 = g_attract_replay_phase;
    cond_flag = 1;
    g_attract_picture_ticks += 1;
    switch (temp_a1) {                              /* irregular */
    case 0:
        g_attract_replay_phase = temp_a1 + 1;
        replay_disc_headers_load(4, temp_a1, 1);
        reg_a0 = (u8 *)attract_picture_palette;
        reg_d0.h[0] = 0xC;
        text_palette_load();
        /* fallthrough */
    case 1:
        if (replay_disc_file_load(g_attract_replay_slot) != 0) {
            g_attract_replay_phase += 1;
            memcpy(&g_recorded_replay, &g_replay_file_loaded, sizeof(ReplayPayload));
            delta_encode(((u8 *)&g_recorded_replay.payload.snapshot));
            replay_file_pointers_decode(&g_recorded_replay);
            g_replay_mode = 2;
            g_loaded_replay_id.session.month = g_recorded_replay.payload.header.session.month;
            reg_d0.h[0] = 0x14;
            g_loaded_replay_id.session.day = g_recorded_replay.payload.header.session.day;
            g_loaded_replay_id.session.hour = g_recorded_replay.payload.header.session.hour;
            g_loaded_replay_id.session.minute = g_recorded_replay.payload.header.session.minute;
            g_loaded_replay_id.session.second = g_recorded_replay.payload.header.session.second;
            g_loaded_replay_id.session.stage_reached = g_recorded_replay.payload.header.session.stage_reached;
            g_loaded_replay_id.session.other_06[0] = g_recorded_replay.payload.header.session.other_06[0];
            g_loaded_replay_id.session.other_06[1] = g_recorded_replay.payload.header.session.other_06[1];
            task_start();
            *(s8 *)(reg_a0 + 5) = 3;
        }
        break;
    case 2:
        if (g_attract_replay_ready != 0) {
            g_attract_replay_phase = temp_a1 + 1;
        }
        break;
    case 3:
        g_attract_replay_phase = temp_a1 + 1;
        break;
    case 4:
        g_attract_play_frames -= 1;
        if (g_attract_play_frames == 0) {
            g_attract_replay_phase = 0;
            cond_flag = 0;
            g_attract_demo = 0;
            g_replay_mode = 0;
            g_replay_buffer_state = 0;
            bg_scroll_reset();
            bg_layer_clear();
            layers_reset();
            menu_settings_restore();
            g_attract_replay_slot += 1;
            if ((s32) g_attract_replay_slot >= 3) {
                g_attract_replay_slot = 0;
            }
        }
        break;
    }
    if ((s32) g_attract_replay_phase > 0) {
        attract_picture_draw();
        reg_d0.h[0] = (u16) g_attract_picture_ticks;
        if ((reg_d0.h[0] &= 1) == 0) {
            g_attract_picture_frame += 4;
            g_attract_picture_frame &= 0xF;
        }
    }
#ifdef DDPDOJ_BONUS_FEATURES
restore_registers:
#endif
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
}
#endif

#ifdef DEATH_LABEL
void frame_counters_reset(void);

void scripted_input_apply(void) {
    u32 save_d6;
    u32 save_d7;
    u8 *save_a0;
    u8 *save_a1;

    save_d6 = reg_d6.w;
    save_d7 = reg_d7.w;
    save_a0 = reg_a0;
    save_a1 = reg_a1;
    reg_d6.h[0] = reg_d0.h[0];
    reg_d0.h[0] &= 0xFF;
    reg_d6.h[0] &= 0xFF00;
    if (g_scripted_demo.input_phase != 0) {
        reg_d7.h[0] = g_scripted_demo.input_offset;
        if (reg_d7.h[0] == 0x800) {
            reg_d0.h[0] = 0;
        } else if (g_scripted_demo.input_phase == 1) {
            g_scripted_demo.input_phase = 2;
            frame_counters_reset();
            reg_d0.b[0] = 0;
        } else {
            reg_d0.b[0] = g_scripted_demo.input.b[1];
            g_scripted_demo.frames_left.h -= 1;
            if (!(0 < (s16) g_scripted_demo.frames_left.h)) {
                reg_a0 = (u8 *)g_scripted_demo.runs;
                reg_a0 += g_scripted_demo.input_offset;
                reg_d7.w = 0;
                reg_d7.b[0] = *(s8 *)&((DemoInputRun *)reg_a0)->frames;
                g_scripted_demo.frames_left.h = reg_d7.h[0];
                reg_d0.b[0] = *(s8 *)&((DemoInputRun *)reg_a0)->buttons;
                g_scripted_demo.input_offset += sizeof(DemoInputRun);
                g_scripted_demo.input.b[1] = reg_d0.b[0];
            }
        }
    }
    reg_d0.h[0] |= reg_d6.h[0];
    reg_d6.w = save_d6;
    reg_d7.w = save_d7;
    reg_a0 = save_a0;
    reg_a1 = save_a1;
}
#endif

#ifdef DEATH_LABEL
void ship_select_apply(void);
void stage_doors_open_request(void);
void stage_doors_update(void);
extern u8 g_game_frame_ran;
extern u16 g_attract_demo_stage;
extern u16 g_attract_demo;
extern u16 g_game_frame;

void attract_demo_start(void) {
    void layers_reset(void);
    void deferred_text_put(void);
    void bg_scroll_reset(void);
    void bg_layer_clear(void);
    u32 save_d0;
    u32 save_d1;
    u32 save_d2;
    u32 save_d3;
    u32 save_d4;
    u32 save_d5;
    u32 save_d6;
    u32 save_d7;
    u8 *save_a0;
    u8 *save_a1;
    u8 *save_a2;
    u8 *save_a3;
    u8 *save_a4;
    u8 *save_a5;
    u8 *save_a6;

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
    save_a5 = reg_a5;
    save_a6 = reg_a6;
    stage_doors_update();
    reg_a0 = (u8 *)attract_picture_frames;
    reg_a0 += g_scripted_demo.picture_offset;
    reg_d4.w = *(u32 *)reg_a0;
    reg_d0.h[0] = 0x88;
    reg_d1.h[0] = 0;
    reg_d2.w = 5;
    reg_d3.w = 0x1B;
    deferred_text_put();
    reg_d0.h[0] = g_game_frame;
    if ((reg_d0.h[0] &= 1) == 0) {
        g_scripted_demo.picture_offset += 4;
        g_scripted_demo.picture_offset &= 0xF;
    }
    if (g_scripted_demo.phase == 0) {
        g_scripted_demo.opening_frames -= 1;
        if (g_scripted_demo.opening_frames != 0) {
            goto check_end;
        }
        g_scripted_demo.phase = 2;
        g_scripted_demo.frames_left.b[1] = 1;
        reg_d0.w = 0;
        reg_a0 = (u8 *)g_scripted_demo.runs;
        reg_a0 += g_scripted_demo.input_offset;
        reg_d0.b[0] = *(s8 *)&((DemoInputRun *)reg_a0)->frames;
        g_scripted_demo.frames_left.h = reg_d0.h[0];
        g_scripted_demo.input.b[1] = *(s8 *)&((DemoInputRun *)reg_a0)->buttons;
        g_scripted_demo.input_offset += sizeof(DemoInputRun);
        frame_counters_reset();
        g_game_frame_ran = 0;
        stage_doors_open_request();
        reg_d0.w = 0;
        reg_d1.w = 0;
        reg_d0.h[0] = g_scripted_demo.ship;
        reg_d1.h[0] = g_scripted_demo.power_style;
        reg_d2.h[0] = 0xFF;
        reg_d3.h[0] = 0xFF;
        reg_d4.w = 1;
        ship_select_apply();
    }
    if ((g_scripted_demo.phase == 2) && (g_game_frame_ran != 0)) {
        g_scripted_demo.input_phase = 1;
        g_scripted_demo.phase = 1;
    }
check_end:
    if (g_scripted_demo.phase == 1) {
        g_scripted_demo.play_frames -= 1;
        if (g_scripted_demo.play_frames == 0) {
            bg_scroll_reset();
            bg_layer_clear();
            layers_reset();
            goto finished;
        }
    }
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
    cond_flag = 1;
    return;
finished:
    g_attract_demo_stage += 1;
    g_scripted_demo.input_phase = 0;
    if ((s16) g_attract_demo_stage >= 3) {
        g_attract_demo_stage = 0;
    }
    g_attract_demo = 0;
    cond_flag = 0;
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
#endif

/* .sbss (the compiler lays these out in reverse) */
#ifndef DEATH_LABEL
u8 g_attract_replay_phase __attribute__((aligned(4)));
u8 g_attract_replay_slot __attribute__((aligned(4)));
u16 g_attract_play_frames __attribute__((aligned(4)));
u16 g_attract_picture_frame __attribute__((aligned(4)));
u8 g_attract_replay_ready __attribute__((aligned(4)));
u8 g_attract_picture_ticks __attribute__((aligned(4)));
#endif

LAYOUT_ASSERT(sizeof(DemoInputRun) == 2, "demo input run stride");
LAYOUT_ASSERT(sizeof(ScriptedDemo) == 16, "demo descriptor stride");
