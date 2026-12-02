#ifndef DDPDOJ_SDK_LIBPKT_H
#define DDPDOJ_SDK_LIBPKT_H

#include "types.h"
#include "layout_check.h"

typedef struct {
    u8 *cursor;
    u8 *base;
    u8 *dma_tag;
    u8 *open_tag;
} sceGifPacket;

LAYOUT_ASSERT(sizeof(sceGifPacket) == 4 * sizeof(void *), "GIF packet descriptor size");
LAYOUT_ASSERT(LAYOUT_OFFSET(sceGifPacket, open_tag) == 3 * sizeof(void *), "GIF tag pointer offset");

void sceGifPkInit(sceGifPacket *packet, void *base);
void sceGifPkReset(sceGifPacket *packet);
void *sceGifPkTerminate(sceGifPacket *packet);
u32 sceGifPkSize(sceGifPacket *packet);
void sceGifPkAddGsData(sceGifPacket *packet, u64 data, ...);
void sceGifPkOpenGifTag(sceGifPacket *packet, unsigned __int128 tag);
void sceGifPkCloseGifTag(sceGifPacket *packet);
void sceGifPkAddGsAD(sceGifPacket *packet, s32 addr, u64 data);

#endif
