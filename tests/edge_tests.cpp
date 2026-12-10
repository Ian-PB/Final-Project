#include <gtest/gtest.h>
#include "raylib.h"
#include "Player.h"

TEST(EdgeCoverage, GroundedToAerial) 
{
    // Initialize raylib without displaying a window
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(800, 600, "Unit Testing");

    {
        Player p(0);
        p.Init();

        EXPECT_EQ(p.GetState(), State::Grounded);

        p.SwapState(p.aerialState);
        EXPECT_EQ(p.GetState(), State::Aerial);
    }

    CloseWindow();
}