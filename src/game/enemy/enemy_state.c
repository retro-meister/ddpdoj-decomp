#include "spare_entities.h"
/* Global variables of the enemy unit. They lie in a block apart from the unit's own, and one object file can
   place only one block of a section in our link, so they are defined here. */
#include "common.h"
#include "enemy.h"
#include "enemy_tables.h"
#include "layout_check.h"

/* .sbss (the compiler lays these out in reverse) */
u16 g_occupied_enemy_slots __attribute__((aligned(4)));
u16 g_enemy_count __attribute__((aligned(4)));
u16 g_enemy_count_second __attribute__((aligned(4)));
EnemyFrameEffects g_enemy_frame_effects PS2_SMALL_BSS;
u16 g_spawn_request_end __attribute__((aligned(4)));

/* .bss (the compiler lays these out in reverse) */
StageEnemyCursor g_stage_enemy_cursor;
EnemySlots g_enemy_slots;
EnemyEntityPools g_enemy_entity_pools;
EnemyState g_spawn_requests[40];
EnemyState g_spawn_request_spare;

LAYOUT_ASSERT(sizeof(StageEnemyCursor) == 0x20, "saved stage enemy cursor size");
LAYOUT_ASSERT(LAYOUT_OFFSET(StageEnemyCursor, paths) == 8, "stage enemy path address offset");
