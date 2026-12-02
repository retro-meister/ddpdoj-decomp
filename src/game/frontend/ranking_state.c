/* Global variables of the ranking unit. They lie in a block apart from the unit's own, and one object file can
   place only one block of a section in our link, so they are defined here. */
#include "ranking_board.h"

RankingScreen g_ranking_screen RANKING_SCREEN_SECTION;
