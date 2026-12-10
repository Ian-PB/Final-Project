#include <gtest/gtest.h>
#include "raylib.h"
#include "Player.h"

// Node Coverage
TEST(NodeCoverage, AllNodes) 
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

        p.SwapState(p.crouchingState);
        EXPECT_EQ(p.GetState(), State::Crouching);

        p.SwapState(p.slidingState);
        EXPECT_EQ(p.GetState(), State::Sliding);
    }

    CloseWindow();
}