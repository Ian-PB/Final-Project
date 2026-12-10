#include <gtest/gtest.h>
#include "raylib.h"
#include "Player.h"

// Grounded
TEST(Basic_EdgeCoverage, GroundedToAerial) 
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
TEST(Basic_EdgeCoverage, GroundedToCrouching) 
{
    // Initialize raylib without displaying a window
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(800, 600, "Unit Testing");

    {
        Player p(0);
        p.Init();

        EXPECT_EQ(p.GetState(), State::Grounded);

        p.SwapState(p.crouchingState);
        EXPECT_EQ(p.GetState(), State::Crouching);
    }

    CloseWindow();
}
TEST(Basic_EdgeCoverage, GroundedToSliding) 
{
    // Initialize raylib without displaying a window
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(800, 600, "Unit Testing");

    {
        Player p(0);
        p.Init();

        EXPECT_EQ(p.GetState(), State::Grounded);

        p.SwapState(p.slidingState);
        EXPECT_EQ(p.GetState(), State::Sliding);
    }

    CloseWindow();
}


// Aerial
TEST(Basic_EdgeCoverage, AerialToGrounded) 
{
    // Initialize raylib without displaying a window
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(800, 600, "Unit Testing");

    {
        Player p(0);
        p.Init();
        p.SwapState(p.aerialState);

        EXPECT_EQ(p.GetState(), State::Aerial);

        p.SwapState(p.groundedState);
        EXPECT_EQ(p.GetState(), State::Grounded);
    }

    CloseWindow();
}
TEST(Basic_EdgeCoverage, AerialToSliding) 
{
    // Initialize raylib without displaying a window
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(800, 600, "Unit Testing");

    {
        Player p(0);
        p.Init();
        p.SwapState(p.aerialState);

        EXPECT_EQ(p.GetState(), State::Aerial);

        p.SwapState(p.slidingState);
        EXPECT_EQ(p.GetState(), State::Sliding);
    }

    CloseWindow();
}
TEST(Basic_EdgeCoverage, AerialToCrouching) 
{
    // Initialize raylib without displaying a window
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(800, 600, "Unit Testing");

    {
        Player p(0);
        p.Init();
        p.SwapState(p.aerialState);

        EXPECT_EQ(p.GetState(), State::Aerial);

        p.SwapState(p.crouchingState);
        EXPECT_EQ(p.GetState(), State::Crouching);
    }

    CloseWindow();
}


// Crouching
TEST(Basic_EdgeCoverage, CrouchingToGrounded) 
{
    // Initialize raylib without displaying a window
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(800, 600, "Unit Testing");

    {
        Player p(0);
        p.Init();
        p.SwapState(p.crouchingState);

        EXPECT_EQ(p.GetState(), State::Crouching);

        p.SwapState(p.groundedState);
        EXPECT_EQ(p.GetState(), State::Grounded);
    }

    CloseWindow();
}
TEST(Basic_EdgeCoverage, CrouchingToAerial) 
{
    // Initialize raylib without displaying a window
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(800, 600, "Unit Testing");

    {
        Player p(0);
        p.Init();
        p.SwapState(p.crouchingState);

        EXPECT_EQ(p.GetState(), State::Crouching);

        p.SwapState(p.aerialState);
        EXPECT_EQ(p.GetState(), State::Aerial);
    }

    CloseWindow();
}
TEST(Basic_EdgeCoverage, CrouchingToSliding) 
{
    // Initialize raylib without displaying a window
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(800, 600, "Unit Testing");

    {
        Player p(0);
        p.Init();
        p.SwapState(p.crouchingState);

        EXPECT_EQ(p.GetState(), State::Crouching);

        p.SwapState(p.slidingState);
        EXPECT_EQ(p.GetState(), State::Sliding);
    }

    CloseWindow();
}


// Sliding
TEST(Basic_EdgeCoverage, SlidingToGrounded) 
{
    // Initialize raylib without displaying a window
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(800, 600, "Unit Testing");

    {
        Player p(0);
        p.Init();
        p.SwapState(p.slidingState);

        EXPECT_EQ(p.GetState(), State::Sliding);

        p.SwapState(p.groundedState);
        EXPECT_EQ(p.GetState(), State::Grounded);
    }

    CloseWindow();
}
TEST(Basic_EdgeCoverage, SlidingToAerial) 
{
    // Initialize raylib without displaying a window
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(800, 600, "Unit Testing");

    {
        Player p(0);
        p.Init();
        p.SwapState(p.slidingState);

        EXPECT_EQ(p.GetState(), State::Sliding);

        p.SwapState(p.aerialState);
        EXPECT_EQ(p.GetState(), State::Aerial);
    }

    CloseWindow();
}
TEST(Basic_EdgeCoverage, SlidingToCrouching) 
{
    // Initialize raylib without displaying a window
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(800, 600, "Unit Testing");

    {
        Player p(0);
        p.Init();
        p.SwapState(p.slidingState);

        EXPECT_EQ(p.GetState(), State::Sliding);

        p.SwapState(p.crouchingState);
        EXPECT_EQ(p.GetState(), State::Crouching);
    }

    CloseWindow();
}