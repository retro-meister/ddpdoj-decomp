#include "ground_enemy_data.h"
#include "common.h"
#include "explosion_scripts.h"
#include "pc_replay_storage.h"
#include "pc_enemy_animation.h"
#include "enemy_animation.h"

#include <stddef.h>
#include <stdio.h>

_Static_assert(sizeof(GroundEntityInit) == 28, "ground Entity initializer");
_Static_assert(sizeof(BattleshipSetup) == 0x110, "battleship setup size");
_Static_assert(offsetof(BattleshipSetup, damage_animations) == 0xC4, "battleship damage triggers");
_Static_assert(offsetof(BattleshipSetup, end_hp) == 0x104, "end of damage triggers");
_Static_assert(sizeof(ExplosionFrame) == 4, "Explosion draw and sprite words");
_Static_assert(sizeof(ExplosionSetLook) == 8 && sizeof(ExplosionMove) == 8, "Explosion command sizes");
_Static_assert(sizeof(ExplosionIntro) == 0x1C, "Three-frame explosion intro");
_Static_assert(sizeof(ExplosionScriptEntry) == 8, "Packed frame and timing addresses");
_Static_assert(offsetof(struct ExplosionScript32Frames, frames) == 0x10, "Explosion frame data offset");
_Static_assert(sizeof(explosion_script_14) == 0x90, "Complete explosion script size");

extern u16 D_00242020[];
extern u16 D_00242058[];
extern u16 bullet_move_routines[];
extern u16 D_0024EBC0[];
extern s32 D_006C4AE8[];
extern u16 D_0028C0E0[];

extern s8 g_boss_hp_bar_flags;
extern u8 g_boss_bar_flags;

static unsigned selected_draw;
void entity_draw_layer1(void) { selected_draw = 1; }
void entity_draw_layer2(void) { selected_draw = 2; }
void entity_draw_layer3(void) { selected_draw = 3; }
void entity_draw_layer4(void) { selected_draw = 4; }
void entity_draw_layer5(void) { selected_draw = 5; }

static int same_address(const void *volatile actual, const void *expected, const char *name)
{
    if (actual == expected) {
        return 1;
    }
    fprintf(stderr, "%s points to %p, expected %p\n", name, actual, expected);
    return 0;
}

static int check_enemy_animation(void)
{
    pc_enemy_animation_draw(0x14)();
    return selected_draw == 5 && g_enemy_animation_tables.tank_small.flags == 0x8000 &&
           same_address(pc_enemy_animation_definition(0), &g_enemy_animation_tables.tank_small, "first enemy animation") &&
           same_address(pc_enemy_animation_definition(4), &g_enemy_animation_tables.tank_medium, "second enemy animation") &&
           same_address(pc_enemy_animation_definition(24), D_0028C0E0, "empty enemy animation entry") &&
           same_address(pc_enemy_animation_definition(0x3C), &g_enemy_animation_tables.parent_layer[5],
                        "animation using its parent draw layer");
}

int main(void)
{
    return !(same_address(&g_boss_bar_flags, (u8 *)&g_boss_hp_bar_flags + 1, "boss HUD transition flags") &&
             same_address(D_00242058, D_00242020 + 0x38 / sizeof(u16), "mounted tank table") &&
             same_address(D_0024EBC0,
                          bullet_move_routines + MAIN_OR_DEATH_LABEL(0x90, 0xa0) / sizeof(u16),
                          "bullet move table") &&
             same_address(D_006C4AE8, g_replay_file_loaded + 0x202e8, "loaded replay checksum") &&
             (battleship_setup.damage_animations[0].hp_low == 0x2A00 && battleship_setup.end_hp[0] == 0xFFFF) &&
             check_enemy_animation());
}
