#ifndef DDPDOJ_ENEMY_ROUTINES_H
#define DDPDOJ_ENEMY_ROUTINES_H

#include "types.h"

void enemy_set_entity_count(u16 count);
void enemy_init_entities(void);
void enemy_init_entities_n(void);
void enemy_set_task_state(void);
void enemy_path_start(void);
void enemy_path_step(void);
void enemy_hitbox_debug_draw(void);

#endif
