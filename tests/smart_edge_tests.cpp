#include <gtest/gtest.h>
#include "raylib.h"
#include "Player.h"

TEST(Smart_EdgeCoverage, AllEdgesSmart) 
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
        
        // E3: Aerial -> Grounded via hitGround && HitGroundTimer()
        p.hitGround = true;
        // HitGroundTimer() ignored thanks to instantGroundHit
        p.state->CheckForExit();
        EXPECT_EQ(p.GetState(), State::Grounded);
        p.isGrounded = true;

        // E1: Grounded -> Crouching via crouch held && currentSpeed < MIN_SLIDE_SPEED 
        p.currentSpeed = -9999;
        p.crouchHeld = true;
        p.state->CheckForExit();
        EXPECT_EQ(p.GetState(), State::Crouching);

        // E5: Crouching -> Grounded via crouch released
        p.crouchHeld = false;
        p.state->CheckForExit();
        EXPECT_EQ(p.GetState(), State::Grounded);

        // E2: Grounded -> Sliding via crouch held && currentSpeed >= MIN_SLIDE_SPEED 
        p.currentSpeed = 9999;
        p.crouchHeld = true;
        p.state->CheckForExit();
        EXPECT_EQ(p.GetState(), State::Sliding);

        // E9: Sliding -> Aerial via !isGrounded || Jump (Jump usually causes isGrounded to be false anyway)
        p.jumpRequested = true;
        p.isGrounded = false;
        p.state->CheckForExit();
        EXPECT_EQ(p.GetState(), State::Aerial);

        // E4: Aerial -> Sliding via hitGround && crouch held && currentSpeed >= MIN_SLIDE_SPEED
        p.crouchHeld = true;
        p.hitGround = true;
        p.currentSpeed = 9999;
        p.state->CheckForExit();
        EXPECT_EQ(p.GetState(), State::Sliding);
        p.isGrounded = true;

        // E8: Sliding -> Grounded via crouch released
        p.crouchHeld = false;
        p.state->CheckForExit();
        EXPECT_EQ(p.GetState(), State::Grounded);

        // E1: Grounded -> Crouching via crouch held && currentSpeed < MIN_SLIDE_SPEED  (REPEATED)
        p.currentSpeed = -9999;
        p.crouchHeld = true;
        p.state->CheckForExit();
        EXPECT_EQ(p.GetState(), State::Crouching);

        // E7: Crouching -> Sliding via !OnWalkableSlope()
        p.walkableSlope = false;
        p.state->CheckForExit();
        EXPECT_EQ(p.GetState(), State::Sliding);

        // E10: Sliding -> Crouching via currentSpeed < MIN_SLIDE_SPEED && OnWalkableSlope()
        p.walkableSlope = true;
        p.currentSpeed = -9999;
        p.state->CheckForExit();
        EXPECT_EQ(p.GetState(), State::Crouching);

        // E6: Crouching -> Aerial via !isGrounded || Jump (Jump usually causes isGrounded to be false anyway)
        p.jumpRequested = true;
        p.isGrounded = false;
        p.state->CheckForExit();
        EXPECT_EQ(p.GetState(), State::Aerial);
    }

    CloseWindow();
}