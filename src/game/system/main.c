#include "sprite_palette_data.h"
#include "system.h"
#include "gfx.h"
#include "arcade_sprite.h"
#include "palette.h"
#include "layout_check.h"
#include "game_address.h"
#include "replay_recording.h"
#include "common.h"
#include "black_label.h"
#include "task.h"

#ifdef DDPDOJ_PC
#include "game_loop.h"
#include <stdio.h>
#include <string.h>
static u32 boot_phase;
#endif

void layers_reset(void);
void layers_clear_all(void);
void coin_init(void);
void frame_counters_init(void);
void frame_counters_advance(void);
void game_init(void);
void ending_state_clear(void);
void attract_demo_state_clear(void);
void fades_reset(void);
void fades_update(void);
void players_clear(void);
void input_clear(void);
void input_update_pressed(void);
void pointer_tables_init(void);
void sound_init(void);
void sound_unused(void);
void checked_pointers_store(void);
void sprite_lists_reset(void);
void sprite_lists_build(void);
void palettes_init(void);
void hud_setup(void);
void rankings_set_defaults(void);
void scores_reset(void);
void display_control_init(void);
void display_control_bit_0_on(void);
void display_control_unused(void);
void zoom_init(void);
void test_mode_init(void);
void settings_reset(void);
void collision_reset(void);
void slowdown_init(void);
void slowdown_update(void);
void startup_pointers_store_a(void);
void startup_pointers_store_b(void);
void font_load_async(void);
void sim_rules_set_defaults(void);
void pause_update(void);
void disc_notice_begin(void);
void disc_notice_end(void);
void replay_slot_infos_clear(void);
void replay_begin_pending(void);

extern u8 text_palette_0[];
extern u8 text_palette_1[];
extern u8 text_palette_2[];
extern u8 text_palette_3[];
extern u8 text_palette_4[];
extern u8 g_attract_replay_phase;
#ifdef DEATH_LABEL
extern u8 g_game_mode;
#endif
extern u16 g_input_p2_previous;
extern u16 g_input_p2_pressed;
extern u16 g_input_p1_previous;
extern u16 g_input_p1_pressed;
extern s8 g_arcade_input_port[];
extern u8 g_stage_load_state;
extern u8 g_paused;
extern u8 g_game_frame_ran;
extern u8 g_disc_notice_kind;
extern u16 g_attract_demo;
extern u16 g_stage;
typedef struct {
    s8 port[2];
    /* 0x02 */ u16 unused_02;
    u16 p2_pressed;
    /* 0x06 */ u16 unused_06;
    u16 p1_pressed;
    /* 0x0A */ u16 unused_0A;
    u16 p2_previous;
    /* 0x0E */ u16 unused_0E;
    u16 p1_previous;
    /* 0x12 */ u16 unused_12;
} PauseInput;

LAYOUT_ASSERT(sizeof(PauseInput) == 0x14, "pause input snapshot size");
extern PauseInput g_input_before_pause PS2_SMALL_BSS;
extern s8 g_cd_async_state;
extern s8 g_cd_async_busy;
extern s8 g_stage_load_finished;

static inline void boot_init_game(void) {
#ifdef DDPDOJ_BONUS_FEATURES
    if (g_black_label_active) {
        black_label_title_init();
        black_label_menu_init();
        black_label_card_init();
    }
#endif

#ifdef DEATH_LABEL
    g_game_mode = 2;
#endif
    g_cd_async_state = 0;
    printf("--card   size[%d]\n", 0x9A8);
    printf("--replay size[%d]\n", 0x206EC);
    printf("--replay_data size[%d]\n", sizeof(ReplayPayload));
    replay_slot_infos_clear();
    memset(&g_recorded_replay, 0, sizeof(ReplayPayload));
    memset(&g_replay_file_loaded, 0, sizeof(ReplayPayload));
    sim_rules_set_defaults();
    sys_start();
    pointer_tables_init();
    checked_pointers_store();
    startup_pointers_store_a();
    startup_pointers_store_b();
    sound_init();
    arcade_sprite_init();
    test_mode_init();
    settings_reset();
    display_control_init();
    hud_setup();
    frame_counters_init();
    sound_unused();
    collision_reset();
    slowdown_init();
    zoom_init();
    layers_clear_all();
    coin_init();
    input_clear();
    palettes_init();
    fades_reset();
    sprite_lists_reset();
    task_reset_all();
    game_init();
    layers_reset();
    ending_state_clear();
    players_clear();
    attract_demo_state_clear();
    scores_reset();
    rankings_set_defaults();
    display_control_bit_0_on();
    display_control_unused();
    reg_a0 = (u8 *)text_palette_0;
    reg_d0.w = 0;
    text_palette_load();
    reg_a0 = (u8 *)text_palette_1;
    reg_d0.w = 1;
    text_palette_load();
    reg_a0 = (u8 *)text_palette_2;
    reg_d0.w = 2;
    text_palette_load();
    reg_a0 = (u8 *)text_palette_3;
    reg_d0.w = 3;
    text_palette_load();
    reg_a0 = (u8 *)text_palette_4;
    reg_d0.w = 4;
    text_palette_load();
    reg_d0.h[0] = TASK_ATTRACT;
    task_start();
    *(s16 *)(reg_a0 + 4) = 0x11;
}

enum {
    BOOT_LOAD_FONT,
    BOOT_LOAD_SPRITE_HEADER,
    BOOT_LOAD_SPRITE_PIXELS,
    BOOT_LOAD_STAGE,
    BOOT_WAIT_FOR_NOTICE,
    BOOT_LOAD_COMPLETE,
};

static inline u32 boot_load_frame(u32 phase) {
    sys_begin_frame();
    switch (phase) {
    case BOOT_LOAD_FONT:
        font_load_async();
        if (g_cd_async_busy == 0) {
            g_cd_async_state = 0;
            phase += 1;
            g_cd_async_busy = 1;
        }
        break;
    case BOOT_LOAD_SPRITE_HEADER:
        sprite_header_load_async();
        if (g_cd_async_busy == 0) {
            g_cd_async_state = 0;
            phase += 1;
            g_cd_async_busy = 1;
        }
        break;
    case BOOT_LOAD_SPRITE_PIXELS:
        sprite_pixels_load_async();
        if (g_cd_async_busy == 0) {
            g_cd_async_state = 0;
            phase += 1;
            g_stage = 0;
            g_cd_async_busy = 1;
            g_stage_load_state = 0;
        }
        break;
    case BOOT_LOAD_STAGE:
        stage_load_step();
        if (g_stage_load_state == 0) {
            g_cd_async_state = 0;
            g_cd_async_busy = 1;
            phase += 1;
            disc_notice_end();
        }
        break;
    case BOOT_WAIT_FOR_NOTICE:
        if (g_disc_notice_kind == 0) {
            phase += 1;
        }
        break;
    case BOOT_LOAD_COMPLETE:
        break;
    }
    sys_end_frame();
    return phase;
}

static inline s32 update_game_frame(void) {
    s32 tasks_ran;
    s32 resumed;

    sys_begin_frame();
    input_update_pressed();
    resumed = 0;
    tasks_ran = 0;
    if (g_paused != 0) {
        pause_update();
        if (g_paused == 0) {
            resumed = 1;
            g_input_p1_previous = g_input_before_pause.p1_previous;
            g_input_p2_previous = g_input_before_pause.p2_previous;
            g_input_p1_pressed = g_input_before_pause.p1_pressed;
            g_input_p2_pressed = g_input_before_pause.p2_pressed;
            g_arcade_input_port[0] = g_input_before_pause.port[0];
            g_arcade_input_port[1] = g_input_before_pause.port[1];
        }
    } else {
        task_run_all();
        frame_counters_advance();
        fades_update();
        sprite_lists_build();
        if (g_stage_load_finished != 0) {
            g_game_frame_ran = 1;
        }
        tasks_ran = 1;
    }
    if ((g_paused == 0) && (resumed == 0)) {
        g_input_before_pause.p1_previous = g_input_p1_previous;
        g_input_before_pause.p2_previous = g_input_p2_previous;
        g_input_before_pause.p1_pressed = g_input_p1_pressed;
        g_input_before_pause.p2_pressed = g_input_p2_pressed;
        g_input_before_pause.port[0] = g_arcade_input_port[0];
        g_input_before_pause.port[1] = g_arcade_input_port[1];
    }
    slowdown_update();
#ifndef DEATH_LABEL
    if ((g_attract_demo != 0) && ((s32) g_attract_replay_phase < 4)) {
        text_layer_clear_edge_top();
        text_layer_clear_edge_bottom();
    }
#endif
    sys_end_frame();
    return tasks_ran;
}

#ifdef DDPDOJ_PC
void game_boot_begin(void) {
    pc_arcade_address_init();
    boot_init_game();
    g_cd_async_state = 0;
    boot_phase = BOOT_LOAD_FONT;
    disc_notice_begin();
}

bool game_boot_frame(void) {
    if (boot_phase == BOOT_LOAD_COMPLETE) return true;
    boot_phase = boot_load_frame(boot_phase);
    if (boot_phase != BOOT_LOAD_COMPLETE) return false;
    wallpaper_load(0x14B5, g_menu_wallpapers_1);
    return true;
}

void game_run_frame(void) {
    if (update_game_frame()) replay_begin_pending();
}
#else
#ifdef DDPDOJ_BONUS_FEATURES
void game_main(s32 argc, char **argv) {
    s32 strcmp(const char *, const char *);
#else
void game_main(void) {
#endif
    u32 phase;
#ifdef DDPDOJ_BONUS_FEATURES
    g_black_label_active = argc > 0 && strcmp(argv[argc - 1], "black-label") == 0;
#endif
    boot_init_game();
    printf("memory[%x]\n", (u32)memalign(0x40, 0x10));
    g_cd_async_state = 0;
    phase = BOOT_LOAD_FONT;
    disc_notice_begin();
    printf("cd_read start\n");
    do {
        phase = boot_load_frame(phase);
    } while (phase != BOOT_LOAD_COMPLETE);
    wallpaper_load(0x14B5, g_menu_wallpapers_1);
next_game_frame:
    if (!update_game_frame()) goto next_game_frame;
    replay_begin_pending();
    goto next_game_frame;
}
#endif

#ifdef DDPDOJ_PC
s32 executable_launch(s32 mode) {
    if (mode == 0) {
        game_request_mode(GAME_MODE_GALLERY);
    } else if (mode == 1) {
        game_request_mode(GAME_MODE_DEATH_LABEL);
#ifdef DDPDOJ_BONUS_FEATURES
    } else if (mode == 3) {
        game_request_mode(GAME_MODE_BLACK_LABEL);
#endif
    } else {
        game_request_mode(GAME_MODE_MAIN);
    }
    return 0;
}
#else
extern char gallery_disc_executable[];
extern char death_label_disc_executable[];
extern char main_disc_executable[];

#include "sdk/eekernel.h"

void executable_launch(s32 mode) {
    sceSifInitRpc(0);
    sceCdInit(0);
    sceSifExitCmd();
    if (mode == 0) {
        LoadExecPS2(gallery_disc_executable, 0, 0);
    } else if (mode == 1) {
        LoadExecPS2(death_label_disc_executable, 0, 0);
#ifdef DDPDOJ_BONUS_FEATURES
    } else if (mode == 3) {
        char *args[] = {"black-label"};
        LoadExecPS2("cdrom0:\\SLPS_252.33;1", 1, args);
    } else if (g_black_label_active) {
        LoadExecPS2("cdrom0:\\SLPS_252.33;1", 0, 0);
#endif
    } else {
        LoadExecPS2(main_disc_executable, 0, 0);
    }
}

char gallery_disc_executable[64] = "cdrom0:\\GALLERY.ELF;1";
char death_label_disc_executable[64] = "cdrom0:\\DEATH.ELF;1";
#ifdef DEATH_LABEL
char main_disc_executable[32] = "cdrom0:\\SLPS_252.33;1";
#else
char main_disc_executable[32] = "cdrom0:\\SLPS_999.99;1";
#endif
#endif

PauseInput g_input_before_pause PS2_SMALL_BSS;
