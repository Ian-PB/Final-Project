#include <gtest/gtest.h>
#include "raylib.h"
#include "Player.h"

TEST(Compact_EdgeCoverage, temp) 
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

        // Should start as grounded
        EXPECT_EQ(p.GetState(), State::Grounded);

        // E0: Grounded -> Aerial
        p.SwapState(p.aerialState);
        EXPECT_EQ(p.GetState(), State::Aerial);
        
        // E3: Aerial -> Grounded
        p.SwapState(p.groundedState);
        EXPECT_EQ(p.GetState(), State::Grounded);

        // E1: Grounded -> Crouching
        p.SwapState(p.crouchingState);
        EXPECT_EQ(p.GetState(), State::Crouching);

        // E5: Crouching -> Grounded
        p.SwapState(p.groundedState);
        EXPECT_EQ(p.GetState(), State::Grounded);

        // E2: Grounded -> Sliding
        p.SwapState(p.slidingState);
        EXPECT_EQ(p.GetState(), State::Sliding);

        // E9: Sliding -> Aerial
        p.SwapState(p.aerialState);
        EXPECT_EQ(p.GetState(), State::Aerial);

        // E4: Aerial -> Sliding
        p.SwapState(p.slidingState);
        EXPECT_EQ(p.GetState(), State::Sliding);

        // E8: Sliding -> Grounded
        p.SwapState(p.groundedState);
        EXPECT_EQ(p.GetState(), State::Grounded);

        // E1: Grounded -> Crouching
        p.SwapState(p.crouchingState);
        EXPECT_EQ(p.GetState(), State::Crouching);

        // E7: Crouching -> Sliding
        p.SwapState(p.slidingState);
        EXPECT_EQ(p.GetState(), State::Sliding);

        // E10: Sliding -> Crouching
        p.SwapState(p.crouchingState);
        EXPECT_EQ(p.GetState(), State::Crouching);

        // E6: Crouching -> Aerial
        p.SwapState(p.aerialState);
        EXPECT_EQ(p.GetState(), State::Aerial);
    }

    CloseWindow();
}