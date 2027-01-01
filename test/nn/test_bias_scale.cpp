#include "nn/nn_internal.h"
#include "position/position.h"

#include <gtest/gtest.h>

#include <string.h>

// With all weights set to zero the score comes from the output biases alone.  A quantized bias of 64 represents 1.0,
// which is one pawn for the first output, and a certain win (1000) for the second.  Each output is half of the score.
TEST(nn_test, output_bias_scale)
{
    static neural_network_t nn;
    memset(&nn, 0, sizeof(neural_network_t));

    position_t pos;
    reset_pos(&pos);
    populate_accumulators(&pos, &nn);
    EXPECT_EQ(0, nn_eval(&pos, &nn));

    nn.B1[0] = 64;
    EXPECT_EQ(50, nn_eval(&pos, &nn));

    nn.B1[0] = -64;
    EXPECT_EQ(-50, nn_eval(&pos, &nn));

    nn.B1[0] = 0;
    nn.B1[1] = 64;
    EXPECT_EQ(500, nn_eval(&pos, &nn));
}
