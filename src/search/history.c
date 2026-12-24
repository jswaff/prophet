#include "search_internal.h"

#include <assert.h>
#include <stdlib.h>
#include <stdint.h>

extern int32_t history_scores[2][64][64];

static const int MAX_HISTORY_SCORE = 16384;

static int32_t bonus_history_score(int32_t depth);
static void update_history_scores(int32_t color, square_t from_sq, square_t to_sq, int32_t delta);


void clear_history_scores(void)
{
    for (int32_t color = 0; color < 2; color++) {
        for (int32_t from_sq = 0; from_sq < 64; from_sq++) {
            for (int32_t to_sq = 0; to_sq < 64; to_sq++) {
                history_scores[color][from_sq][to_sq] = 0;
            }
        }
    }
}


int32_t get_history_score(int32_t color, square_t from_sq, square_t to_sq)
{
    assert(color == WHITE || color == BLACK);
    assert(from_sq < 64);
    assert(to_sq < 64);

    return history_scores[color][from_sq][to_sq];
}


void add_history_cutoff(int32_t color, square_t from_sq, square_t to_sq, int32_t depth)
{
    assert(color == WHITE || color == BLACK);
    assert(from_sq < 64);
    assert(to_sq < 64);

    update_history_scores(color, from_sq, to_sq, bonus_history_score(depth));
}


void add_history_non_cutoff(int32_t color, square_t from_sq, square_t to_sq, int32_t depth)
{
    assert(color == WHITE || color == BLACK);
    assert(from_sq < 64);
    assert(to_sq < 64);

    update_history_scores(color, from_sq, to_sq, -bonus_history_score(depth));
}


static int32_t bonus_history_score(int32_t depth)
{
    /* the delta is proportional to the square of the depth */
    int32_t delta = depth * depth;
    return delta < MAX_HISTORY_SCORE ? delta : MAX_HISTORY_SCORE;
}


static void update_history_scores(int32_t color, square_t from_sq, square_t to_sq, int32_t delta)
{
    assert(color == WHITE || color == BLACK);
    assert(from_sq < 64);
    assert(to_sq < 64);

    history_scores[color][from_sq][to_sq] += delta - history_scores[color][from_sq][to_sq] * abs(delta) / MAX_HISTORY_SCORE;
}
