#include "prophet/const.h"

#include "hash/hash_internal.h"
#include "position/position.h"

#include <stdint.h>

/* the game position, or global position */
position_t gpos;

/* killer moves */
move_t killer1[MAX_PLY];
move_t killer2[MAX_PLY];

/* history scores */
int32_t history_scores[2][64][64];

/* undo information for the game position*/
undo_t gundos[MAX_HALF_MOVES_PER_GAME];

zobrist_keys zkeys;
