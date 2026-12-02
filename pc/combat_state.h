#ifndef DDPDOJ_PC_COMBAT_STATE_H
#define DDPDOJ_PC_COMBAT_STATE_H

#include "enemy_tables.h"
#include "enemy.h"
#include "effect_tables.h"
#include "explosion.h"
#include "spark.h"
#include "scenery.h"
#include "scroll_events.h"
#include <stdbool.h>

#include "bullet_pool.h"

typedef struct {
    ScrollEventsState scroll_events;
    Scenery pieces[8];
    u32 scenery_setups;
    EnemySlots enemies;
    Entity entities[150], spare_entities[50];
    EnemyState requests[40], spare_request;
    ExplosionPool explosions;
    SparkPool sparks;
    u16 wrecks[720];
    u16 wreck_counts[8];
    DebrisPool debris;
    u32 debris_spawn;
    StageEnemyCursor placement;
    SavedEnemyBullets bullets;
    u16 request_end, enemy_count, second_count, occupied;
    s16 small_enemy_flag, small_enemy_counter, unread_counter;
} PcCombatPools;

void pc_combat_capture(PcCombatPools *state);
bool pc_combat_restore(const PcCombatPools *state);

#endif
