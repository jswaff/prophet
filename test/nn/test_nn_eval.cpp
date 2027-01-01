#include "prophet/nn.h"

#include "nn/nn_internal.h"
#include "position/position.h"

#include "test_globals.h"
#include "util/test_paths.h"

#include <gtest/gtest.h>

#include <stdint.h>
#include <string>

class nn_eval_test : public ::testing::Test
{
protected:
    void SetUp() override
    {
        std::string nn_path = test_resource_path("nn.txt");
        ASSERT_EQ(0, load_neural_network(nn_path.c_str()));
    }

    void TearDown() override
    {
        use_neural_network = false;
    }
};

// A position and its color flipped mirror are the same position from the point of view of the player to move, so
// the scores should be identical.
static void testcase_symmetry(const char *fen)
{
    position_t pos;
    ASSERT_TRUE(set_pos(&pos, fen));
    position_t flipped_pos = position_flip(&pos);
    populate_accumulators(&flipped_pos, &neural_network);

    EXPECT_EQ(nn_eval(&pos, &neural_network), nn_eval(&flipped_pos, &neural_network)) << fen;
}

TEST_F(nn_eval_test, symmetry)
{
    testcase_symmetry("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq -");
    testcase_symmetry("7r/R6p/2K4P/5k1P/2p4n/5p2/8/8 w - -");
    testcase_symmetry("3b4/1n3n2/1pk3Np/p7/P4P1p/1P6/5BK1/3R4 b - -");
    testcase_symmetry("1rb1r1k1/2q2pb1/pp1p4/2n1pPPQ/Pn1BP3/1NN4R/1PP4P/R5K1 b - -");
    testcase_symmetry("r1b2r1k/pp3n1p/2p1p3/3Pnppq/3PP3/1P1N1PP1/P5BP/R1Q2RK1 w - -");
    testcase_symmetry("1n1q1rk1/4ppbp/3p1np1/1PpP4/4P3/2N2N2/3B1PPP/Q3K2R b K -");
}

// The network should know whose turn it is.  If it doesn't, then changing the player to move just negates the score.
TEST_F(nn_eval_test, player_to_move_is_an_input)
{
    int32_t white_to_move = nn_eval_from_fen("r4rk1/1ppqbppp/p2p1n2/8/1n1PP3/1Q3N2/PP1N1PPP/R1B1R1K1 w - -");
    int32_t black_to_move = nn_eval_from_fen("r4rk1/1ppqbppp/p2p1n2/8/1n1PP3/1Q3N2/PP1N1PPP/R1B1R1K1 b - -");

    EXPECT_NE(white_to_move, -black_to_move);
}
