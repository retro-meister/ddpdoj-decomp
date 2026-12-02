/* Global variables of the stage clear unit. They lie in a block apart from the unit's own, and one object file can
   place only one block of a section in our link, so they are defined here. */
#include "common.h"
#include "stage_tally.h"

/* .sbss (the compiler lays these out in reverse) */
Field16 g_stage_clear_flags __attribute__((aligned(4)));
u16 g_stage_clear_running __attribute__((aligned(4)));
s16 g_discard_hyper_pickups __attribute__((aligned(4)));
u16 g_p1_tally_sound_delay __attribute__((aligned(4)));
u16 g_p2_tally_sound_delay __attribute__((aligned(4)));
s16 stage_clear_state_clear_state __attribute__((aligned(4)));
s16 g_game_task_handle __attribute__((aligned(4)));

/* .bss (the compiler lays these out in reverse) */
StageClearStorage g_stage_clear;

#include "layout_check.h"
#include "pc_frame_regions.h"

LAYOUT_ASSERT(sizeof(StageStarTally) == 10, "player star tally stride");
LAYOUT_ASSERT(LAYOUT_OFFSET(StageTally, players) == 0x18, "star tally offset");
LAYOUT_ASSERT(LAYOUT_OFFSET(StageTally, panel_position) == 0x40, "panel positions offset");
LAYOUT_ASSERT(sizeof(StageTally) == 0x60, "stage tally size");
LAYOUT_ASSERT(LAYOUT_OFFSET(StageClearStorage, original) == 0x40, "original colors offset");
LAYOUT_ASSERT(LAYOUT_OFFSET(StageClearStorage, display) == 0x80, "stage tally offset");
LAYOUT_ASSERT(sizeof(StageClearStorage) == 0xe0, "stage clear storage size");

PC_FRAME_GROUP(pc_stage_clear_regions)
    PC_FRAME_REGION(g_stage_clear_flags)
    PC_FRAME_REGION(g_stage_clear_running)
    PC_FRAME_REGION(g_discard_hyper_pickups)
    PC_FRAME_REGION(g_p1_tally_sound_delay)
    PC_FRAME_REGION(g_p2_tally_sound_delay)
    PC_FRAME_REGION(stage_clear_state_clear_state)
    PC_FRAME_REGION(g_game_task_handle)
    PC_FRAME_REGION(g_stage_clear.display)
    PC_FRAME_REGION(g_stage_clear.original)
    PC_FRAME_REGION(g_stage_clear.dimmed)
PC_FRAME_GROUP_END
