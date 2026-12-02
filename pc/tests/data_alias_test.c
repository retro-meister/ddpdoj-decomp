#include "player_tables.h"
#include "mounted_tank.h"
#include "score_hud.h"
#include "bullet_preset.h"
#include "ground_enemy_data.h"
#include "common.h"
#include "explosion_scripts.h"
#include "replay_recording.h"
#include "enemy_animation.h"

#include <stddef.h>
#include <stdio.h>

_Static_assert(sizeof(BossBarFlags) == 2 && offsetof(BossBarFlags, b.entering) == 1, "boss HUD transition flags");
_Static_assert(sizeof(FrameTimer) == 2 && offsetof(FrameTimer, b.countdown) == 1, "HUD countdown byte");
_Static_assert(sizeof(Stage3MidbossSetup) == 0xE0, "stage three midboss setup size");
_Static_assert(offsetof(Stage3MidbossSetup, damage_script) == 0xCE, "stage three damage script relocation");
_Static_assert(sizeof(OptionStartingStyle) == 96, "option starting style stride");
_Static_assert(offsetof(OptionStartingStyle, shadow_frames) == 78, "option shadow frame relocation");
_Static_assert(sizeof(EnemyVisualInit) == 16, "visual-only entity initializer");
_Static_assert(sizeof(EnemyDamageThreshold) == 14, "short damage threshold stride");
_Static_assert(offsetof(Stage1MidbossFormation, damage) == 17 * 28, "stage one midboss damage thresholds");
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

#include "enemy_animation.h"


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

static u8 *enemy_animation_definition_at(u16 offset)
{
    return ARCADE_POINTER_TABLE_AT(u8 *, g_enemy_animation_tables.definitions, enemy_animation_definition_offset(offset));
}

static int check_enemy_animation(void)
{
    g_enemy_animation_tables.draw[enemy_animation_draw_offset(0x14) / 4]();
    return selected_draw == 5 && g_enemy_animation_tables.tank_small.flags == 0x8000 &&
           same_address(enemy_animation_definition_at(0), &g_enemy_animation_tables.tank_small, "first enemy animation") &&
           same_address(enemy_animation_definition_at(4), &g_enemy_animation_tables.tank_medium, "second enemy animation") &&
           same_address(enemy_animation_definition_at(24), empty_enemy_animation_definitions[0], "empty enemy animation entry") &&
           same_address(enemy_animation_definition_at(0x3C), &g_enemy_animation_tables.parent_layer[5],
                        "animation using its parent draw layer");
}

int main(void)
{
    return !((sizeof(MountedTankSetup) == 0x38 && mounted_tank_b_stage_palettes.stage[3].hit == 21) &&
             (sizeof(g_bullet_move_addresses) == MAIN_OR_DEATH_LABEL(0x90, 0xa0)) &&
             same_address(&g_replay_file_loaded.checksum, (u8 *)&g_replay_file_loaded + 0x202e8, "loaded replay checksum") &&
             (battleship_setup.damage_animations[0].hp_low == 0x2A00 && battleship_setup.end_hp[0] == 0xFFFF) &&
             check_enemy_animation());
}
