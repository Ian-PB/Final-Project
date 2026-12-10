#include <gtest/gtest.h>
#include "raylib.h"
#include "Player.h"

// Node Coverage
TEST(NodeCoverage, GroundedNode) 
{
    // Initialize raylib without displaying a window
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(800, 600, "Unit Testing");

    {
        Player p(0);
        p.Init();

        EXPECT_EQ(p.GetState(), State::Grounded);
    }

    CloseWindow();
}
TEST(NodeCoverage, AerialNode) 
{
    // Initialize raylib without displaying a window
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(800, 600, "Unit Testing");

    {
        Player p(0);
        p.Init();
        p.SwapState(p.aerialState);

        EXPECT_EQ(p.GetState(), State::Aerial);
    }

    CloseWindow();
}
TEST(NodeCoverage, CrouchingNode) 
{
    // Initialize raylib without displaying a window
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(800, 600, "Unit Testing");

    {
        Player p(0);
        p.Init();
        p.SwapState(p.crouchingState);

        EXPECT_EQ(p.GetState(), State::Crouching);
    }

    CloseWindow();
}
TEST(NodeCoverage, SlidingNode) 
{
    // Initialize raylib without displaying a window
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(800, 600, "Unit Testing");

    {
        Player p(0);
        p.Init();
        p.SwapState(p.slidingState);

        EXPECT_EQ(p.GetState(), State::Sliding);
    }

    CloseWindow();
}