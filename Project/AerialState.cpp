#include "AerialState.h"
#include "Player.h"
#include <raymath.h>
#include <cmath>

AerialState::AerialState(Player& t_player) : PlayerState(t_player)
{
}

bool AerialState::CheckForExit()
{
    if (hitGround)
    {
        // Allow for straight change into sliding instead
        float currentSpeed = Vector3Length(p.velocity);
        if (IsKeyDown(KEY_LEFT_SHIFT) && currentSpeed > p.MIN_SLIDE_SPEED)
        {
            p.SwapState(p.slidingState);
            return true;
        }

        if (HitGroundTimer())
        {
            p.SwapState(p.groundedState);
            return true;
        }
    }

    return false;
}

void AerialState::Update()
{
    // Leave state when not grounded to aerial state
    if (p.isGrounded && !hitGround)
    {
        p.velocity.y = 0.0f;
        hitGround = true;
        timer = 0.0f;
    }

    if (CheckForExit())
        return;

    float deltaTime = GetFrameTime();
    // Flattened so you dont go in the direction you're facing
    //float yaw = p.camera->GetYaw();
    //Vector3 flatForward = { sinf(yaw), 0.0f, cosf(yaw) };
    //Vector3 right = { cosf(yaw), 0.0f, -sinf(yaw) };

    // Make speed not based off FPS
    float speed = p.moveSpeed * deltaTime;

    // Move Forward or Backward
    //if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))
    //{
    //    p.velocity += Vector3Scale(flatForward, speed);
    //}
    //else if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
    //{
    //    p.velocity -= Vector3Scale(flatForward, speed);
    //}
    //// Move Left or Right
    //if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
    //{
    //    p.velocity += Vector3Scale(right, speed);
    //}
    //else if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
    //{
    //    p.velocity -= Vector3Scale(right, speed);
    //}
    // Only possible with multiple jumps
    if (IsKeyPressed(KEY_SPACE))
    {
        p.jump.CheckJump(p.velocity);
    }

    // Gravity
    p.velocity.y -= p.gravityForce * deltaTime;

    // Clamp Velocity
    if (Vector3Length(p.velocity) > p.MAX_VELOCITY)
    {
        p.velocity = Vector3Scale(Vector3Normalize(p.velocity), p.MAX_VELOCITY);
    }

    p.position = Vector3Add(p.position, p.velocity);

    p.velocity.x *= p.AERIAL_DRAG;
    p.velocity.z *= p.AERIAL_DRAG;
}

void AerialState::OnEnterState()
{
    hitGround = false;
    timer = 0.0f;
}

bool AerialState::HitGroundTimer()
{
    if (timer >= TIME_TILL_STATE_CHANGE)
    {
        return true;
    }

    timer += GetFrameTime();
    return false;
}
