#include "ranking_board.h"
#include "cdvd.h"
#include "black_label.h"
#include "game_loop.h"
#include "gs.h"
#include "memory_card.h"
#include "pad.h"
#include "pc_replay_storage.h"
#include "sfx.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdlib.h>

extern u8 g_mc_task, g_mc_step, g_mc_choice, g_setting_difficulty;
extern s32 g_mc_operation_done, g_mc_save_succeeded, g_mc_load_succeeded;
extern s32 g_mc_operation, g_mc_operation_phase;
extern u16 g_unlocked_options, g_unlocked_options_shown;
static u8 *const bindings[] = {
    &g_button_assignments[0][0], &g_button_assignments[0][1], &g_button_assignments[0][2], &g_button_assignments[0][3],
    &g_button_assignments[1][0], &g_button_assignments[1][1], &g_button_assignments[1][2], &g_button_assignments[1][3],
};

void mc_operation_update(void);
void mc_save_update(s32 slot);
void mc_load_update(s32 slot);
void mc_replay_load_begin(s32 slot);
void save_block_to_settings(void);

static void require(bool condition, const char *message)
{
    if (!condition) {
        SDL_LogError(SDL_LOG_CATEGORY_TEST, "%s (%s)", message, SDL_GetError());
        exit(EXIT_FAILURE);
    }
}

s32 sceGsSyncV(s32 mode)
{
    (void)mode;
    return 0;
}

static void card_operation(bool save, int slot)
{
    g_mc_operation_done = 0;
    for (unsigned frame = 0; frame < 4000 && !g_mc_operation_done; ++frame) {
        /* Select Yes on the original save, overwrite and load prompts. */
        bool prompt = g_mc_task == 0xa || g_mc_task == 0x12 || g_mc_task == 0x14;
        g_pad_trigger[2] = 0;
        if ((prompt && g_mc_step <= 2 && g_mc_choice) || frame % 4 == 0) {
            g_pad_trigger[2] = 0x8000;
        } else if (frame % 4 == 2) {
            g_pad_trigger[2] = 0x20;
        }
        if (save) mc_save_update(slot);
        else if (slot) mc_replay_load_begin(slot);
        else mc_load_update(slot);
        SDL_Delay(1);
    }
    require(g_mc_operation_done && (save ? g_mc_save_succeeded : g_mc_load_succeeded),
            save ? "Complete the original save dialog" : "Complete the original load dialog");
}

static void test_unlock_notice(u16 unlocked, u16 already_shown)
{
    const u16 new_options = unlocked & ~already_shown;
    g_unlocked_options = unlocked;
    g_unlocked_options_shown = already_shown;
    g_mc_operation = 8;
    g_mc_operation_phase = 0;
    mc_operation_update();
    require(g_mc_task == 0x50 && g_mc_step == 0, "Enter the option-unlock notice");

    mc_operation_update();
    require(g_mc_step == (new_options ? 1 : 99), "Skip the notice when no options are new");
    if (!new_options) return;

    const u16 options[] = {1, 2, 8};
    for (unsigned i = 0; i < SDL_arraysize(options); ++i) {
        unsigned message_step = 2 + 2 * i;
        mc_operation_update();
        if (new_options & options[i]) {
            require(g_mc_step == message_step, "Display the newly unlocked option");
            g_pad_trigger[2] = 0;
            mc_operation_update();
            require(g_mc_step == message_step, "Wait for confirmation on the same message");
            g_pad_trigger[2] = 0x20;
            mc_operation_update();
            g_pad_trigger[2] = 0;
        }
        require(g_mc_step == message_step + 1, "Advance past the option");
    }
    mc_operation_update();
    require(g_mc_step == 99, "Finish the option notices");
}

static void verify_icon(const char *card, const char *directory)
{
    char *path = NULL;
    require(SDL_asprintf(&path, "%s/card1/%s/icon.sys", card, directory) >= 0, "Find saved icon");
    size_t size;
    u8 *icon = SDL_LoadFile(path, &size);
    require(icon && size == 0x3c4 && SDL_memcmp(icon, "PS2D", 4) == 0 &&
            icon[6] == 14 && icon[12] == 96 && icon[0xc0] != 0 &&
            SDL_memcmp(icon + 0x104, "icon1.ico", 10) == 0 &&
            SDL_memcmp(icon + 0x144, "icon1.ico", 10) == 0 &&
            SDL_memcmp(icon + 0x184, "icon1.ico", 10) == 0, "Write the original icon.sys layout");
    SDL_free(icon);
    SDL_free(path);
}

static void test_card(const char *card, bool black)
{
    require(g_ranking_scores.places[0] == (black ? 0x1182223 : 0x729671), "Initialize mode ranking");
    g_ranking_scores.places[0] += 1;
    for (unsigned i = 0; i < SDL_arraysize(bindings); ++i) *bindings[i] = i + 1;
    g_setting_difficulty = 3;
    card_operation(true, 0);
    verify_icon(card, black ? "BISLPS-25233BL" : "BISLPS-25233");
    g_ranking_scores.places[0] = 0;
    for (unsigned i = 0; i < SDL_arraysize(bindings); ++i) *bindings[i] = 0;
    g_setting_difficulty = 0;
    card_operation(false, 0);
    save_block_to_settings();
    require(g_ranking_scores.places[0] == (black ? 0x1182224 : 0x729672), "Restore mode ranking");
    require(g_setting_difficulty == 3, "Restore the saved difficulty");

    for (unsigned i = 0; i < SDL_arraysize(bindings); ++i)
        require(*bindings[i] == i + 1, "Restore each player's button assignments");

    static u8 expected[PC_REPLAY_CARD_SIZE];
    for (size_t i = 0; i < sizeof(expected); ++i) ((u8 *)&g_replay_file_loaded)[i] = (u8)(i * 7 + i / 256 + black);
    card_operation(true, 1);
    verify_icon(card, black ? "BISLPS-25233REPLAY1BL" : "BISLPS-25233REPLAY1");
    SDL_memcpy(expected, &g_replay_file_loaded, sizeof(expected));
    SDL_memset(&g_replay_file_loaded, 0, sizeof(expected));
    card_operation(false, 1);
    require(SDL_memcmp(expected, &g_replay_file_loaded, sizeof(expected)) == 0, "Reload the complete replay file");
}

int main(int argc, char **argv)
{
    bool check_boot = argc > 3 && SDL_strcmp(argv[argc - 1], "--check-boot") == 0;
    if (check_boot) --argc;
    bool black = false;
#ifdef DDPDOJ_BONUS_FEATURES
    black = argc == 4 && SDL_strcmp(argv[3], "--black-label") == 0;
    g_black_label_active = black;
#endif
    require((argc == 3 || black) && SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD | SDL_INIT_AUDIO), "Open SDL");
    SDL_Window *window;
    SDL_Renderer *renderer;
    require(SDL_CreateWindowAndRenderer("Card test", 640, 480, SDL_WINDOW_HIDDEN, &window, &renderer) &&
            pc_mc_open_storage(argv[2]) && pc_cdvd_mount(argv[1]) && pc_sfx_load(argv[1]), "Open test disc and card");
    pc_gs_bind_game(renderer);
    game_boot_begin();

    if (check_boot) {
        bool loaded = false;
        for (unsigned frame = 0; frame < 3000 && *bindings[0] != 1; ++frame) {
            if (loaded) game_run_frame();
            else loaded = game_boot_frame();
            SDL_Delay(1);
        }
        for (unsigned i = 0; i < SDL_arraysize(bindings); ++i)
            require(*bindings[i] == i + 1, "Load button assignments at startup");
    } else {
        test_card(argv[2], black);
        test_unlock_notice(0xB, 0xB);
        test_unlock_notice(0xB, 2);
        test_unlock_notice(2, 8);
    }

    pc_mc_close_storage();
    pc_cdvd_unmount();
    pc_sfx_shutdown();
    pc_gs_bind_game(NULL);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return EXIT_SUCCESS;
}
