#ifndef DDPDOJ_MENU_WALLPAPER_H
#define DDPDOJ_MENU_WALLPAPER_H

#include "types.h"

typedef struct {
    s32 image;
    u16 *palette;
} Wallpaper;

extern Wallpaper g_menu_wallpapers[5];
void wallpaper_load(s32 image, u16 *palette);

static inline void menu_wallpaper_load(u16 selection)
{
#ifdef DDPDOJ_PC
    if (selection >= sizeof(g_menu_wallpapers) / sizeof(g_menu_wallpapers[0])) return;
#endif
    wallpaper_load(g_menu_wallpapers[selection].image, g_menu_wallpapers[selection].palette);
}

/* The settings paths index each column from the first row. */
static inline void menu_wallpaper_load_columns(u16 selection)
{
#ifdef DDPDOJ_PC
    menu_wallpaper_load(selection);
#else
    s32 row_offset = (selection & 0xFFFF) * sizeof(Wallpaper);
    s32 *image = (s32 *)((u8 *)&g_menu_wallpapers[0].image + row_offset);
    u16 **palette = (u16 **)((u8 *)&g_menu_wallpapers[0].palette + row_offset);
    wallpaper_load(*image, *palette);
#endif
}

#endif
