#ifndef DDPDOJ_PICKUP_EFFECT_H
#define DDPDOJ_PICKUP_EFFECT_H

#include "entity.h"
#include "game_address.h"

typedef struct {
    s16 y;
    s16 x;
    u16 look;
    /* 0x06 */ u16 unused_06;
} PickupEffectOrigin;

typedef struct {
    u16 draw;
    u16 sprite;
} PickupEffectFrame;

typedef struct {
    PickupEffectOrigin origin;
    PickupEffectFrame frames[30];
} PickupCollectionAnimation;

typedef struct {
    PickupEffectOrigin origin;
    PickupEffectFrame frames[17];
    /* 0x4C */ u16 unused_4C[2];
} PickupBonusAnimation;

typedef struct {
    PackedGameAddress sprite_frames;
    s16 offset_y, offset_x;
    u16 look;
    u16 sprite_step;
    /* 0x0C */ u16 unused_0C[2];
} PickupAwardVariant;

typedef struct {
    u16 spawn[12];
    PickupAwardVariant *variants[3];
    /* Four bytes precede the first variant. */
    u16 unused_24[2]; /* PS2 0x24 */
    PickupAwardVariant awards[3];
    /* PS2 0x58 */ u16 unused_58[4];
} PickupAwardSetup;

extern PickupAwardSetup pickup_award_setup;
extern u32 pickup_award_sprite_frames[3][12];

typedef struct {
    union {
        u16 timing;
        struct { u8 duration, next_offset; } bytes;
    } advance;
    s16 delta_y, delta_x;
} HyperDriftStep;

typedef struct {
    HyperDriftStep steps[26];
    /* 0x9C */ u16 unused_9C[2];
} HyperDriftPath;

extern HyperDriftPath hyper_pickup_drift;

/* The pickup reuses the first 16 bytes of its entity during collection. */
typedef struct {
    Field16 flags;
    u16 y;
    u16 x;
    PackedGameAddress animation;
    u16 frame_offset;
    u8 frame_period;
    u8 frames_left;
    /* 0x0E */ u8 other_0E;
    u8 drift_down;
} CollectedPickupEntity;

#define COLLECTED_PICKUP(pointer) ((CollectedPickupEntity *)(pointer))

#ifdef DDPDOJ_PC
#include <stddef.h>
_Static_assert(sizeof(PickupAwardVariant) == 16, "pickup award variant stride");
_Static_assert(sizeof(HyperDriftStep) == 6, "hyper drift step stride");
_Static_assert(sizeof(HyperDriftPath) == 160, "hyper pickup movement data");
_Static_assert(sizeof(CollectedPickupEntity) == 16, "collected pickup header size");
_Static_assert(offsetof(CollectedPickupEntity, animation) == 6, "pickup animation address offset");
_Static_assert(sizeof(PickupEffectFrame) == 4, "pickup animation frame step");
_Static_assert(sizeof(PickupEffectOrigin) == 8, "pickup animation first frame offset");
_Static_assert(sizeof(PickupCollectionAnimation) == 128, "collection animation size");
_Static_assert(sizeof(PickupBonusAnimation) == 80, "bonus animation size");
#endif

#endif
