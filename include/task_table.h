#ifndef DDPDOJ_TASK_TABLE_H
#define DDPDOJ_TASK_TABLE_H

#include "task.h"
#include "game_address.h"
#include "layout_check.h"

typedef struct {
    /* 0x00 */ PackedGameAddress callback;
    /* 0x04 */ u16 priority;
    /* 0x06 */ u16 unused_06;
} TaskTableEntry;

LAYOUT_ASSERT(sizeof(TaskTableEntry) == 8, "task table entry size");
LAYOUT_ASSERT(LAYOUT_OFFSET(TaskTableEntry, priority) == 4, "task priority offset");

extern TaskTableEntry g_task_table[TASK_TABLE_COUNT];

#endif
