#include "search/search_internal.h"

#include "prophet/square.h"

#include "position/position.h"

#include <gtest/gtest.h>


TEST(search_test, history_cutoff)
{
    clear_history_scores();
    ASSERT_EQ(get_history_score(WHITE, E2, E4), 0);
    ASSERT_EQ(get_history_score(BLACK, D7, D5), 0);
    
    add_history_cutoff(WHITE, E2, E4, 5);
    add_history_cutoff(BLACK, D7, D5, 6);

    ASSERT_EQ(get_history_score(WHITE, E2, E4), 25);
    ASSERT_EQ(get_history_score(BLACK, D7, D5), 36);

    clear_history_scores();
    ASSERT_EQ(get_history_score(WHITE, E2, E4), 0);
    ASSERT_EQ(get_history_score(BLACK, D7, D5), 0);
}


TEST(search_test, history_non_cutoff)
{
    clear_history_scores();
    ASSERT_EQ(get_history_score(WHITE, D2, D4), 0);
    
    add_history_non_cutoff(WHITE, D2, D4, 5);
    ASSERT_EQ(get_history_score(WHITE, D2, D4), -25);

    clear_history_scores();
    ASSERT_EQ(get_history_score(WHITE, D2, D4), 0);
}


TEST(search_test, history_scores_are_bounded) 
{

    for (int32_t depth = 0; depth < 1000; depth++) {
        add_history_cutoff(WHITE, E2, E4, depth);
        add_history_non_cutoff(BLACK, D7, D5, depth);
    }

    ASSERT_LE(get_history_score(WHITE, E2, E4), 16384);
    ASSERT_GE(get_history_score(BLACK, D7, D5), -16384);
}
