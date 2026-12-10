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


    }

    CloseWindow();
}