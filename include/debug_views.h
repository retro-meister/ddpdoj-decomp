#ifndef DDPDOJ_DEBUG_VIEWS_H
#define DDPDOJ_DEBUG_VIEWS_H

#include "types.h"
#include "game_address.h"
#include "entity.h"

/* One list of records for a viewer that this build does not have. The start-up fill puts the address in. */
typedef struct {
    /* 0x00 */ u16 last_word;       /* entry_size / 2 - 1 */
    /* 0x02 */ u16 last_entry;
    /* 0x04 */ u16 entry_size;
    /* 0x06 */ u16 entries[2];
    /* 0x0A */ u16 other_0A;
    /* 0x0C */ u16 other_0C;
    /* 0x0E */ char title[18];
} DebugListView;

typedef struct { u8 frames, buttons; } DemoInputRun;

typedef struct {
    u16 stage, ship, power_style, power;
    PackedGameAddress runs;
    /* 0x0C */ u16 unread_0C[2];
} ScriptedDemo;

extern DebugListView debug_list_views[34];
extern ScriptedDemo scripted_demos[3];
extern const DemoInputRun stage_one_demo_runs[1024], stage_two_demo_runs[1024], stage_three_demo_runs[1024];

typedef struct {
    /* 0x00 */ u32 unread_00;
    const DemoInputRun *runs;
    u16 input_offset;
    /* 0x0A */ u16 unused_0A;
    Field16 frames_left;
    /* 0x0E */ u16 unused_0E;
    Field16 input;
    /* 0x12 */ u16 unused_12;
    u16 input_phase;
    /* 0x16 */ u16 unused_16;
    u16 power;
    /* 0x1A */ u16 unused_1A;
    u16 power_style;
    /* 0x1E */ u16 unused_1E;
    u16 ship;
    /* 0x22 */ u16 unused_22;
    u16 picture_offset;
    /* 0x26 */ u16 unused_26;
    u16 play_frames;
    /* 0x2A */ u16 unused_2A;
    u16 opening_frames;
    /* 0x2E */ u16 unused_2E;
    u16 phase;
} ScriptedDemoPlayback;

#ifdef DDPDOJ_PC
#define DEMO_SMALL_BSS
#else
#define DEMO_SMALL_BSS __attribute__((section(".sbss"), aligned(4)))
#endif
extern ScriptedDemoPlayback g_scripted_demo DEMO_SMALL_BSS;

#endif
