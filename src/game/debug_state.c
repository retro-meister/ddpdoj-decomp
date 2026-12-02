/* Global variables of the debug unit. They lie in a block apart from the unit's own, and one object file can
   place only one block of a section in our link, so they are defined here. */
#include "common.h"
#include "debug_views.h"

/* .sbss (the compiler lays these out in reverse) */
u16 g_game_flow_debug_value __attribute__((aligned(4)));
u16 game_flow_debug_clear_state_3 __attribute__((aligned(4)));
u16 game_flow_debug_clear_state_2 __attribute__((aligned(4)));
u16 game_flow_debug_clear_state __attribute__((aligned(4)));
ScriptedDemoPlayback g_scripted_demo DEMO_SMALL_BSS;

/* .bss (the compiler lays these out in reverse) */
s16 ending_state_clear_buffer_2[16];
s16 ending_state_clear_buffer[16];
