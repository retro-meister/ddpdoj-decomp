/* Tables of the game task. */
#include "common.h"
#include "enemy_animation.h"
#ifdef DDPDOJ_PC
#include "pc_enemy_animation.h"
#endif

void entity_draw_layer1();
void entity_draw_layer2();
void entity_draw_layer3();
void entity_draw_layer4();
void entity_draw_layer5();

u16 g_starting_reserves_by_stock_setting[MAIN_OR_DEATH_LABEL(7, 8)] = {
    2, 3, 4, 0, 1,
};

EnemyAnimationTables g_enemy_animation_tables = {
    {
        entity_draw_layer2,
        entity_draw_layer1,
        entity_draw_layer2,
        entity_draw_layer3,
        entity_draw_layer4,
        entity_draw_layer5
    },
    { 0x8000, -1024, -512, 0x410, 0x1e, 0xb4, 0xc, 0x0 },
    { 0 },
    { { 0, 0x13db }, { 0, 0x13da }, { 0, 0x13d9 }, { 0, 0x13d8 } },
    { 0x8004, -1536, -768, 0x618, 0x1e, 0xb4, 0xc, 0x0 },
    { { 0, 0x13d3 }, { 0, 0x13d2 }, { 0, 0x13d1 }, { 0, 0x13d0 } },
    { 0x8008, -2048, -1280, 0x828, 0x1e, 0xb4, 0x1c, 0x0 },
    { { 0, 0x13c7 }, { 0, 0x13c6 }, { 0, 0x13c5 }, { 0, 0x13c4 }, { 0, 0x13c3 }, { 0, 0x13c2 }, { 0, 0x13c1 }, { 0, 0x13c0 } },
    { 0x800c, -1024, -512, 0x410, 0x1e, 0xb4, 0xc, 0x0 },
    { { 0, 0x13df }, { 0, 0x13de }, { 0, 0x13dd }, { 0, 0x13dc } },
    { 0x8010, -1536, -1024, 0x620, 0x1e, 0xb4, 0xc, 0x0 },
    { { 0, 0x13d7 }, { 0, 0x13d6 }, { 0, 0x13d5 }, { 0, 0x13d4 } },
    { 0x8014, -2048, -1536, 0x830, 0x1e, 0xb4, 0x1c, 0x0 },
    { { 0, 0x13cf }, { 0, 0x13ce }, { 0, 0x13cd }, { 0, 0x13cc }, { 0, 0x13cb }, { 0, 0x13ca }, { 0, 0x13c9 }, { 0, 0x13c8 } },
    {
        { 0x8128, -1024, -512, 0x410, 0x1e, 0xb4, 0xc, 0x0 },
        { 0x812c, -1536, -768, 0x618, 0x1e, 0xb4, 0xc, 0x0 },
        { 0x8130, -2048, -1280, 0x828, 0x1e, 0xb4, 0x1c, 0x0 },
        { 0x8134, -1024, -512, 0x410, 0x1e, 0xb4, 0xc, 0x0 },
        { 0x8138, -1536, -1024, 0x620, 0x1e, 0xb4, 0xc, 0x0 },
        { 0x813c, -2048, -1536, 0x830, 0x1e, 0xb4, 0x1c, 0x0 },
    },
    {
        (u8 *)&g_enemy_animation_tables.tank_small,
        (u8 *)&g_enemy_animation_tables.tank_medium,
        (u8 *)&g_enemy_animation_tables.tank_large,
        (u8 *)&g_enemy_animation_tables.midboss_small,
        (u8 *)&g_enemy_animation_tables.midboss_medium,
        (u8 *)&g_enemy_animation_tables.midboss_large,
        (u8 *)empty_enemy_animation_definitions[0], (u8 *)empty_enemy_animation_definitions[1], NULL, NULL,
        (u8 *)&g_enemy_animation_tables.parent_layer[0],
        (u8 *)&g_enemy_animation_tables.parent_layer[1],
        (u8 *)&g_enemy_animation_tables.parent_layer[2],
        (u8 *)&g_enemy_animation_tables.parent_layer[3],
        (u8 *)&g_enemy_animation_tables.parent_layer[4],
        (u8 *)&g_enemy_animation_tables.parent_layer[5],
        NULL, NULL, NULL, NULL,
    },
};


#ifdef DDPDOJ_PC
#include <stddef.h>

u8 *pc_enemy_animation_definition(u16 offset)
{
    unsigned index = offset / 4;
    if (offset % 4 || index >= sizeof(g_enemy_animation_tables.definitions) / sizeof(u8 *) ||
        !g_enemy_animation_tables.definitions[index]) {
        pc_arcade_address_invalid(offset);
    }
    return g_enemy_animation_tables.definitions[index];
}

void (*pc_enemy_animation_draw(u16 offset))(void)
{
    unsigned index = offset / 4;
    if (offset % 4 || index >= sizeof(g_enemy_animation_tables.draw) / sizeof(g_enemy_animation_tables.draw[0])) {
        pc_arcade_address_invalid(offset);
    }
    return g_enemy_animation_tables.draw[index];
}

_Static_assert(sizeof(EnemyAnimationSetup) == 16, "animation setup size");
_Static_assert(sizeof(EnemyAnimationFrame) == 4, "animation draw and sprite pair");
_Static_assert(offsetof(EnemyAnimationTables, definitions) - offsetof(EnemyAnimationTables, tank_small) == 0x148,
               "animation data before definition pointers");
#endif
