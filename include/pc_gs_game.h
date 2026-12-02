#ifndef DDPDOJ_PC_GS_GAME_H
#define DDPDOJ_PC_GS_GAME_H

#ifdef DDPDOJ_PC
#include <stdbool.h>

void pc_gs_game_reset(void);
bool pc_gs_game_display(int width, int field_height, bool wide);
void pc_gs_game_offset(int width, int dx, int dy);
void pc_gs_game_target(unsigned base, int width, int height);
bool pc_gs_begin_frame(void);
#else
/* The GS receives the render target and offsets directly on the console. */
#define pc_gs_game_target(base, width, height) ((void)0)
#define pc_gs_game_offset(width, dx, dy) ((void)0)
#endif

#endif
