#include <gtest/gtest.h>
#include "raylib.h"
#include "Player.h"

// Grounded
// E0
TEST(Basic_EdgeCoverage, GroundedToAerial) 
{
    // Initialize raylib without displaying a window
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(800, 600, "Unit Testing");

    {
        auto w = std::make_unique<World>();
        Lighting::Init();
        Player p(0, *w);
        std::shared_ptr<MainCamera> camera = std::make_shared<MainCamera>(p.GetPosRef(), 0.8f);
        camera->SetHeight(p.GetHeight());
        p.SetCamera(camera);
        p.Init();

        EXPECT_EQ(p.GetState(), State::Grounded);

        p.SwapState(p.aerialState);
        EXPECT_EQ(p.GetState(), State::Aerial);
    }

    CloseWindow();
}
// E1
TEST(Basic_EdgeCoverage, GroundedToCrouching) 
{
    // Initialize raylib without displaying a window
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(800, 600, "Unit Testing");

    {
        auto w = std::make_unique<World>();
        Lighting::Init();
        Player p(0, *w);
        std::shared_ptr<MainCamera> camera = std::make_shared<MainCamera>(p.GetPosRef(), 0.8f);
        camera->SetHeight(p.GetHeight());
        p.SetCamera(camera);
        p.Init();

        EXPECT_EQ(p.GetState(), State::Grounded);

        p.SwapState(p.crouchingState);
        EXPECT_EQ(p.GetState(), State::Crouching);
    }

    CloseWindow();
}
// E2
TEST(Basic_EdgeCoverage, GroundedToSliding) 
{
    // Initialize raylib without displaying a window
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(800, 600, "Unit Testing");

    {
        auto w = std::make_unique<World>();
        Lighting::Init();
        Player p(0, *w);
        std::shared_ptr<MainCamera> camera = std::make_shared<MainCamera>(p.GetPosRef(), 0.8f);
        camera->SetHeight(p.GetHeight());
        p.SetCamera(camera);
        p.Init();

        EXPECT_EQ(p.GetState(), State::Grounded);

        p.SwapState(p.slidingState);
        EXPECT_EQ(p.GetState(), State::Sliding);
    }

    CloseWindow();
}


// Aerial
// E3
TEST(Basic_EdgeCoverage, AerialToGrounded) 
{
    // Initialize raylib without displaying a window
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(800, 600, "Unit Testing");

    {
        auto w = std::make_unique<World>();
        Lighting::Init();
        Player p(0, *w);
        std::shared_ptr<MainCamera> camera = std::make_shared<MainCamera>(p.GetPosRef(), 0.8f);
        camera->SetHeight(p.GetHeight());
        p.SetCamera(camera);
        p.Init();
        p.SwapState(p.aerialState);

        EXPECT_EQ(p.GetState(), State::Aerial);

        p.SwapState(p.groundedState);
        EXPECT_EQ(p.GetState(), State::Grounded);
    }

    CloseWindow();
}
// E4
TEST(Basic_EdgeCoverage, AerialToSliding) 
{
    // Initialize raylib without displaying a window
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(800, 600, "Unit Testing");

    {
        auto w = std::make_unique<World>();
        Lighting::Init();
        Player p(0, *w);
        std::shared_ptr<MainCamera> camera = std::make_shared<MainCamera>(p.GetPosRef(), 0.8f);
        camera->SetHeight(p.GetHeight());
        p.SetCamera(camera);
        p.Init();
        p.SwapState(p.aerialState);

        EXPECT_EQ(p.GetState(), State::Aerial);

        p.SwapState(p.slidingState);
        EXPECT_EQ(p.GetState(), State::Sliding);
    }

    CloseWindow();
}


// Crouching
// E5
TEST(Basic_EdgeCoverage, CrouchingToGrounded) 
{
    // Initialize raylib without displaying a window
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(800, 600, "Unit Testing");

    {
        auto w = std::make_unique<World>();
        Lighting::Init();
        Player p(0, *w);
        std::shared_ptr<MainCamera> camera = std::make_shared<MainCamera>(p.GetPosRef(), 0.8f);
        camera->SetHeight(p.GetHeight());
        p.SetCamera(camera);
        p.Init();
        p.SwapState(p.crouchingState);

        EXPECT_EQ(p.GetState(), State::Crouching);

        p.SwapState(p.groundedState);
        EXPECT_EQ(p.GetState(), State::Grounded);
    }

    CloseWindow();
}
// E6
TEST(Basic_EdgeCoverage, CrouchingToAerial) 
{
    // Initialize raylib without displaying a window
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(800, 600, "Unit Testing");

    {
        auto w = std::make_unique<World>();
        Lighting::Init();
        Player p(0, *w);
        std::shared_ptr<MainCamera> camera = std::make_shared<MainCamera>(p.GetPosRef(), 0.8f);
        camera->SetHeight(p.GetHeight());
        p.SetCamera(camera);
        p.Init();
        p.SwapState(p.crouchingState);

        EXPECT_EQ(p.GetState(), State::Crouching);

        p.SwapState(p.aerialState);
        EXPECT_EQ(p.GetState(), State::Aerial);
    }

    CloseWindow();
}
// E7
TEST(Basic_EdgeCoverage, CrouchingToSliding) 
{
    // Initialize raylib without displaying a window
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(800, 600, "Unit Testing");

    {
        auto w = std::make_unique<World>();
        Lighting::Init();
        Player p(0, *w);
        std::shared_ptr<MainCamera> camera = std::make_shared<MainCamera>(p.GetPosRef(), 0.8f);
        camera->SetHeight(p.GetHeight());
        p.SetCamera(camera);
        p.Init();
        p.SwapState(p.crouchingState);

        EXPECT_EQ(p.GetState(), State::Crouching);

        p.SwapState(p.slidingState);
        EXPECT_EQ(p.GetState(), State::Sliding);
    }

    CloseWindow();
}


// Sliding
// E8
TEST(Basic_EdgeCoverage, SlidingToGrounded) 
{
    // Initialize raylib without displaying a window
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(800, 600, "Unit Testing");

    {
        auto w = std::make_unique<World>();
        Lighting::Init();
        Player p(0, *w);
        std::shared_ptr<MainCamera> camera = std::make_shared<MainCamera>(p.GetPosRef(), 0.8f);
        camera->SetHeight(p.GetHeight());
        p.SetCamera(camera);
        p.Init();
        p.SwapState(p.slidingState);

        EXPECT_EQ(p.GetState(), State::Sliding);

        p.SwapState(p.groundedState);
        EXPECT_EQ(p.GetState(), State::Grounded);
    }

    CloseWindow();
}
// E9
TEST(Basic_EdgeCoverage, SlidingToAerial) 
{
    // Initialize raylib without displaying a window
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(800, 600, "Unit Testing");

    {
        auto w = std::make_unique<World>();
        Lighting::Init();
        Player p(0, *w);
        std::shared_ptr<MainCamera> camera = std::make_shared<MainCamera>(p.GetPosRef(), 0.8f);
        camera->SetHeight(p.GetHeight());
        p.SetCamera(camera);
        p.Init();
        p.SwapState(p.slidingState);

        EXPECT_EQ(p.GetState(), State::Sliding);

        p.SwapState(p.aerialState);
        EXPECT_EQ(p.GetState(), State::Aerial);
    }

    CloseWindow();
}
// E10
TEST(Basic_EdgeCoverage, SlidingToCrouching) 
{
    // Initialize raylib without displaying a window
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(800, 600, "Unit Testing");

    {
        auto w = std::make_unique<World>();
        Lighting::Init();
        Player p(0, *w);
        std::shared_ptr<MainCamera> camera = std::make_shared<MainCamera>(p.GetPosRef(), 0.8f);
        camera->SetHeight(p.GetHeight());
        p.SetCamera(camera);
        p.Init();
        p.SwapState(p.slidingState);

        EXPECT_EQ(p.GetState(), State::Sliding);

        p.SwapState(p.crouchingState);
        EXPECT_EQ(p.GetState(), State::Crouching);
    }

    CloseWindow();
}