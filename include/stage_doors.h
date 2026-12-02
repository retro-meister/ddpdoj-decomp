#ifndef DDPDOJ_STAGE_DOORS_H
#define DDPDOJ_STAGE_DOORS_H

#include "entity.h"

typedef struct {
    /* 0x00 */ s8 unused_00[2];
    s8 colors[6];
} StageColorOrder;

typedef struct {
    u16 moving_panels;
    u16 finished;
    /* 0x04 */ u16 unread_04;
    /* 0x06 */ u16 unread_06;
} StageDoorMotion;

typedef struct {
    StageColorOrder orders[5];
    StageDoorMotion doors;
} StageTransitionState;

typedef struct {
    s32 byte_count;
    /* 0x04 */ s32 unused_04;
} DoorMotionCopySize;

extern DoorMotionCopySize closing_motion_size;
extern StageTransitionState g_stage_transition;
typedef struct {
    u16 flags;
    u16 y;
    u16 x;
    u16 offset_y;
    u16 offset_x;
    u16 draw;
    u16 sprite;
    u16 look;
    u16 braking_distance;
    u16 delay_frames;
    u16 target_y;
    u16 target_x;
    u16 speed;
    u16 directions;
    u16 attr;
    s16 stop_distance;
} StageDoorPanelEntity;

extern StageDoorPanelEntity g_stage_door_panels[2];

#endif
