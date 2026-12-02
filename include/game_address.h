#ifndef DDPDOJ_GAME_ADDRESS_H
#define DDPDOJ_GAME_ADDRESS_H

#include "types.h"

#ifdef __MWERKS__
#define PS2_DATA __attribute__((section(".data")))
#define PS2_SMALL_BSS __attribute__((section(".sbss"), aligned(4)))
#define PS2_SMALL_DATA_ALIGNED(bytes) __attribute__((section(".sdata"), aligned(bytes)))
#else
#define PS2_DATA
#define PS2_SMALL_BSS
#define PS2_SMALL_DATA_ALIGNED(bytes)
#endif

#define PS2_SMALL_DATA PS2_SMALL_DATA_ALIGNED(8)

/* Address stored high halfword first, including in native replay data. */
typedef u16 PackedGameAddress[2];

#endif
