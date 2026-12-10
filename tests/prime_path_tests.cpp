#include <gtest/gtest.h>
#include "raylib.h"
#include "Player.h"

TEST(Prime_Path_Coverage, PrimeCoverage) 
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
        // Testing variables
        p.instantGroundHit = true;

        // Should start as grounded
        EXPECT_EQ(p.GetState(), State::Grounded);

        // E0: Grounded -> Aerial via Jump
        p.jumpRequested = true;
        p.jump.CheckJump(p.velocity);
        p.state->CheckForExit();
        EXPECT_EQ(p.GetState(), State::Aerial);

        // E4: Aerial -> Sliding via hitGround && crouch held && currentSpeed >= MIN_SLIDE_SPEED
        p.crouchHeld = true;
        p.hitGround = true;
        p.currentSpeed = 9999;
        p.state->CheckForExit();
        EXPECT_EQ(p.GetState(), State::Sliding);
        p.isGrounded = true;

        // E10: Sliding -> Crouching via currentSpeed < MIN_SLIDE_SPEED && OnWalkableSlope()
        p.walkableSlope = true;
        p.currentSpeed = -9999;
        p.state->CheckForExit();
        EXPECT_EQ(p.GetState(), State::Crouching);

        // E5: Crouching -> Grounded via crouch released
        p.crouchHeld = false;
        p.state->CheckForExit();
        EXPECT_EQ(p.GetState(), State::Grounded);
    }

    CloseWindow();
}