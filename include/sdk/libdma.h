#ifndef DDPDOJ_SDK_LIBDMA_H
#define DDPDOJ_SDK_LIBDMA_H

#include "types.h"

#define SCE_DMA_VIF0 0
#define SCE_DMA_VIF1 1
#define SCE_DMA_GIF  2

typedef struct {
    u8 sts, std, mfd, rcycle;
    u16 express, notify;
    u16 sqwc, tqwc;
    void *rbadr;
    u32 rbmsk;
} sceDmaEnv;

sceDmaEnv *sceDmaGetEnv(sceDmaEnv *env);
s32 sceDmaPutEnv(sceDmaEnv *env);
void *sceDmaGetChan(s32 id);
s32 sceDmaReset(s32 mode);
void sceDmaSend(void *chan, void *tag);
void sceDmaSendN(void *chan, void *addr, s32 size);

#ifdef DDPDOJ_PC
#include <stddef.h>
void pc_dma_send_chain(void *chan, const void *tag, size_t capacity);
#define SEND_DMA_CHAIN(chan, tag, capacity) pc_dma_send_chain(chan, tag, capacity)
#else
#define SEND_DMA_CHAIN(chan, tag, capacity) sceDmaSend(chan, tag)
#endif

#endif
