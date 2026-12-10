#include "Player.h"
#include <raymath.h>
#include <string>
#include <iostream>
#include "MeshCollider.h"
#include <memory>
#include "Bullet.h"
#include "Health.h"

const Vector3 Player::UP = { 0.0f, 1.0f, 0.0f };
const Vector3 Player::DOWN = { 0.0f, -1.0f, 0.0f };

Player::Player(int t_owner/*, World& t_world*/ ) : NetworkObject(t_owner), health(t_owner), /*WORLD(t_world),*/ light(Lighting::CreateLight(WHITE))
{
    position = collider.GetPos();
    shootRayCollision.distance = 9999.0f;
    shootRayCollision.hit = false;

    for (int i = 0; i < GROUND_CHECK_RAYS_AMOUNT; i++)
        groundCheckRays[i].direction = DOWN;

    groundCheckRaysOffsets[0] = { 0.0f, 0.0f, 0.0f };
    groundCheckRaysOffsets[1] = { radius, 0.0f, 0.0f };
    groundCheckRaysOffsets[2] = { -radius, 0.0f, 0.0f };
    groundCheckRaysOffsets[3] = { 0.0f, 0.0f, radius };
    groundCheckRaysOffsets[4] = { 0.0f, 0.0f, -radius };

    aboveCheckRay.direction = UP;

    //for (int i = 0; i < BULLET_AMOUNT; i++)
    //{
    //    bullets.push_back(std::make_shared<Bullet>(t_owner, WORLD));
    //}
}

void Player::Init()
{
    particleModel = LoadModelFromMesh(GenMeshCube(1, 1, 1));
    particleModel.materials[0].shader = Lighting::lightingShader;

    testParticles = std::make_shared<ParticleSpawner>(&particleModel, 15, 300);
    testParticles->AddColor(RED);
    testParticles->SetSpeeds(8.0f, 32.0f);
    testParticles->SetScales(0.2f, 1.2f);
    testParticles->SetGravity(2.0f);

    rayHeightDist = height / 2.0f + RAY_EXTENTION;

    light.strength = 25.0f;
    collider.Setup(height, radius);

    groundedState = std::make_shared<GroundedState>(*this);
    aerialState = std::make_shared<AerialState>(*this);
    slidingState = std::make_shared<SlidingState>(*this);
    crouchingState = std::make_shared<CrouchingState>(*this);

    state = groundedState;
}

void Player::Update()
{
    // Reset shot fired
    hasShot = false;

    // No need to update if not the owner
    if (!isOwner)
        return;

    if (!health.isAlive())
    {
        if (RespawnTimer())
        {
            Respawn();
        }

        return;
    }

    // Check if the player is in bounds
    if (!InBounds())
    {
        health.TakeDamage(health.GetMaxHealth());
    }

    // Enable / disable debug
    if (IsKeyReleased(KEY_F1))
        displayDebugElements = !displayDebugElements;
    else if (IsKeyReleased(KEY_F2))
        freeFly = !freeFly;


    if (camera != nullptr)
        camera->Update();

    Movement();

    if (IsMouseButtonPressed(0))
        Shoot();
    if (IsMouseButtonPressed(1))
    {
        breaking = !breaking;

        for (std::shared_ptr<Bullet> bullet : bullets)
            bullet->SetBreaking(breaking);
    }


    UpdateOccupiedChunks();
    CollisionDetection();

    // Scroll to increase or decrease ray
    float scroll = GetMouseWheelMove();
    if (scroll > 0.0f)
        rayRadius += radiusChange;

    else if (scroll < 0.0f)
    {
        rayRadius -= radiusChange;
        if (rayRadius < 0.0f) // Clamp
            rayRadius = 0.0f;
    }

    for (const std::shared_ptr<Bullet> bullet : bullets)
        bullet->Update();

    testParticles->Update();
}

void Player::Draw(const Camera& t_camera)
{
    if (shootRayCollision.hit)
    {
        if (displayDebugElements)
        {
            DrawSphere(shootRayStart, 0.2f, { 230, 41, 55, 100 }); // Start point
            DrawSphere(shootRayCollision.point, 0.5f, { 230, 41, 55, 100 }); // End point
            DrawLine3D(shootRayStart, shootRayCollision.point, { 230, 41, 55, 100 });

            // Temp destruction sphere
            DrawSphereWires(shootRayCollision.point, rayRadius, 10, 10, RED);
        }
    }

    for (const std::shared_ptr<Bullet> bullet : bullets)
        bullet->Draw();

    if (!isOwner && health.isAlive())
    {
        Vector3 end = position;
        end.y += std::max(radius, height - radius);
        Vector3 start = position;
        start.y += radius;
        DrawCapsule(start, end, radius, 10, 10, WHITE);
        DrawCapsuleWires(start, end, radius, 10, 10, BLACK);

        // Health bar
        Vector3 healthPos = position;
        healthPos.y += height;
        health.DrawOthers(t_camera, healthPos);
    }

    collider.Draw();

    testParticles->Draw();
}

void Player::Draw2D()
{
    if (breaking)
        DrawText("Breaking", 0, 25, 16, RED);
    else
        DrawText("Building", 0, 25, 16, GREEN);

    std::string radiusText = "Radius: " + std::to_string(rayRadius);
    DrawText(radiusText.c_str(), 0, 42, 10, WHITE);

    DrawText("F2 toggle flying", 0, 55, 10, BLUE);
    std::string posString = "Pos: " + std::to_string(position.x) + ", " + std::to_string(position.y) + ", " + std::to_string(position.z);
    DrawText(posString.c_str(), 0, 67, 10, WHITE);
    std::string velocityString = "Speed: " + std::to_string(Vector3Length(velocity));
    DrawText(velocityString.c_str(), 0, 80, 10, WHITE);

    if (jump.canJump)
        DrawText("canJump", 0, 100, 16, GREEN);
    else
        DrawText("canJump", 0, 100, 16, RED);

    if (isGrounded)
        DrawText("isGrounded", 0, 120, 16, GREEN);
    else
        DrawText("isGrounded", 0, 120, 16, RED);

    if (IsKeyDown(KEY_LEFT_SHIFT))
        DrawText("isSliding", 0, 140, 16, GREEN);
    else
        DrawText("isSliding", 0, 140, 16, RED);

    // Crossair
    DrawCircle(GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f, 2, BLUE);

    health.DrawUI();

    if (!health.isAlive())
    {
        DrawDeathScreen();
    }
}

void Player::UpdateHealthBarTexture()
{
    health.DrawTexture();
}

std::vector<char> Player::Serialise()
{
    std::vector<char> buffer;

    auto write = [&](const void* data, size_t size) {
        const char* bytes = reinterpret_cast<const char*>(data);
        buffer.insert(buffer.end(), bytes, bytes + size);
        };

    SerialiseBase(buffer);

    uint32_t len = 0;

    // Transform
    write(&position, sizeof(position));
    write(&height, sizeof(height));

    // Shooting
    write(&hasShot, sizeof(hasShot));
    if (hasShot) // Only send info if needed
    {
        write(&shootRayCollision.point, sizeof(shootRayCollision.point));
        write(&rayRadius, sizeof(rayRadius));
        write(&breaking, sizeof(breaking));
    }

    // Set true length of buffer
    len = static_cast<uint32_t>(buffer.size());
    memcpy(buffer.data(), &len, sizeof(len));

    return buffer;
}

NetworkObject* Player::UpdateFromDeserialisation(const char* t_data)
{
    size_t offset = 0;

    auto read = [&](void* out, size_t s) {
        memcpy(out, t_data + offset, s);
        offset += s;
        };

    // Transform
    read(&position, sizeof(position));
    read(&height, sizeof(height));
    UpdatePositions();

    // Shooting
    read(&hasShot, sizeof(hasShot));
    if (hasShot) // Only read if it was sent basicly
    {
        read(&shootRayCollision.point, sizeof(shootRayCollision.point));
        read(&rayRadius, sizeof(rayRadius));
        read(&breaking, sizeof(breaking));
        // Edit at pos
        EditAtPos(shootRayCollision.point);
    }

    return this;
}

void Player::SetOwner(bool t_b)
{
    isOwner = t_b;

    // Allow mesh tracking
    MeshCollider::AddTrackedPos(GetPosRef());
    for (int i = 0; i < BULLET_AMOUNT; i++)
    {
        MeshCollider::AddTrackedPos(bullets[i]->GetPosRef());
    }

    for (std::shared_ptr<Bullet> bullet : bullets)
        bullet->SetOwner(isOwner);
}

void Player::TakeDamage(int t_amount)
{
    health.TakeDamage(t_amount);
}

State Player::GetState()
{
    if (state == groundedState)
        return State::Grounded;
    else if (state == aerialState)
        return State::Aerial;
    else if (state == crouchingState)
        return State::Crouching;
    else if (state == slidingState)
        return State::Sliding;

    // Shouldnt reach
    return State::None;
}

bool Player::InBounds()
{

    // Minus coords
    if (position.x < -10.0f || position.y < -10.0f || position.z < -10.0f)
    {
        return false;
    }

    //Vector3 worldDimensions = WORLD.GetSizeDimensions();
    //if (position.x > worldDimensions.x + 10.0f || position.y > worldDimensions.y + 10.0f || position.z > worldDimensions.z + 10.0f)
    //{
    //    return false;
    //}

    return true;
}

void Player::Respawn()
{
    health.Reset();
    // Vector3 worldDimensions = WORLD.GetSizeDimensions();
    // position = Vector3Scale(worldDimensions, 0.5f);
    UpdatePositions();
}

void Player::DrawDeathScreen()
{
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), { 0, 0, 0, 100 });

    deathTextSize = GetScreenHeight() * 0.1f;
    int textLength = MeasureText(deathText.c_str(), deathTextSize);

    DrawText(deathText.c_str(), GetScreenWidth() / 2.0f - textLength / 2.0f, GetScreenHeight() / 2.0f - deathTextSize, deathTextSize, RED);

    // Timer
    std::string respawnCountdown = std::to_string((int)std::ceil(RESPAWN_DUR - respawnTimer));
    int timerLength = MeasureText(respawnCountdown.c_str(), deathTextSize);
    DrawText(respawnCountdown.c_str(), GetScreenWidth() / 2.0f - timerLength / 2.0f, GetScreenHeight() / 2.0f + deathTextSize, deathTextSize, RED);
}

bool Player::RespawnTimer()
{
    respawnTimer += GetFrameTime();

    if (respawnTimer >= RESPAWN_DUR)
    {
        respawnTimer = 0.0f;
        return true;
    }

    return false;
}

void Player::UpdatePositions()
{
    // Collider
    collider.SetPos(position);

    // Rays
    Vector3 bodyCenter = { position.x, position.y + height / 2.0f, position.z };

    for (int i = 0; i < GROUND_CHECK_RAYS_AMOUNT; i++)
        groundCheckRays[i].position = Vector3Add(bodyCenter, groundCheckRaysOffsets[i]);

    aboveCheckRay.position = bodyCenter;

    // Light
    light.position = bodyCenter;
}

void Player::Movement()
{
    if (freeFly)
        FreeFly();
    else
    {
        RayChecks();
        NormalMovement();
    }

    UpdatePositions();
}

void Player::NormalMovement()
{
    state->Update();
}

void Player::RayChecks()
{
    isGrounded = false;
    groundNormal = UP;
    closestGroundCollision = 99999.0f;

    for (const Chunk* chunk : occupiedChunks)
    {
        std::vector<Triangle> tris = chunk->GetCollider().GetTriangles();

        for (const Triangle& t : tris)
        {
            GroundCheck(t);
            // CeilingCheck(t);
        }
    }
}

void Player::CeilingCheck(const Triangle& tri)
{
    RayCollision ray = GetRayCollisionTriangle(aboveCheckRay, tri.a, tri.b, tri.c);
    if (ray.hit && ray.distance <= rayHeightDist) // Hit roof
    {
        // Stop upward momentum of roof hit
        velocity.y = 0.0f;
        jump.isJumping = false;
    }
}

void Player::GroundCheck(const Triangle& tri)
{
    if (jump.isJumping && velocity.y > 0.0f)
        return;

    for (int i = 0; i < GROUND_CHECK_RAYS_AMOUNT; i++)
    {
        RayCollision groundCollision = GetRayCollisionTriangle(groundCheckRays[i], tri.a, tri.b, tri.c);

        // No hit detected
        if (!groundCollision.hit)
            continue;

        // Check if grounded
        if (groundCollision.distance <= rayHeightDist && groundCollision.distance < closestGroundCollision)
        {
            float slopeAngle = Vector3Angle(groundCollision.normal, UP) * RAD2DEG;
            if (slopeAngle > MAX_SLOPE_ANGLE)
                continue;

            closestGroundCollision = groundCollision.distance;
            groundNormal = groundCollision.normal;

            // Refresh jump
            isGrounded = true;
            jump.canJump = true;
            jump.isJumping = false;
        }
    }
}

bool Player::OnWalkableSlope() const
{
    float slopeAngle = Vector3Angle(groundNormal, UP) * RAD2DEG;

    if (slopeAngle < MAX_SLOPE_ANGLE)
        return true;

    return false;
}

void Player::UpdateOccupiedChunks()
{
    BoundingBox bounds;
    bounds.min = { position.x - radius, position.y - RAY_EXTENTION, position.z - radius };
    bounds.max = { position.x + radius, position.y + height + RAY_EXTENTION, position.z + radius };

    // Save chunks that are occupied
    occupiedChunks.clear();
    // occupiedChunks = WORLD.GetChunksInBounds(bounds);
}

void Player::SwapState(std::shared_ptr<PlayerState> t_newState)
{
    state->OnLeaveState();

    state = t_newState;

    state->OnEnterState();
}

void Player::FreeFly()
{
    if (camera == nullptr)
        return;

    // Flattened so you dont go in the direction you're facing
    float yaw = camera->GetYaw();
    Vector3 flatForward = { sinf(yaw), 0.0f, cosf(yaw) };
    Vector3 right = { cosf(yaw), 0.0f, -sinf(yaw) };

    // Make speed not based off FPS
    float speed = 10.0f * GetFrameTime();

    // Move Forward or Backward
    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))
    {
        position = Vector3Add(position, Vector3Scale(flatForward, speed));
    }
    else if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
    {
        position = Vector3Subtract(position, Vector3Scale(flatForward, speed));
    }
    // Move Left or Right
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
    {
        position = Vector3Add(position, Vector3Scale(right, speed));
    }
    else if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
    {
        position = Vector3Subtract(position, Vector3Scale(right, speed));
    }

    // Move Up or Down
    if (IsKeyDown(KEY_SPACE))
    {
        position.y += speed;
    }
    else if (IsKeyDown(KEY_LEFT_SHIFT))
    {
        position.y -= speed;
    }
}

void Player::ShootRay()
{
    //Vector2 screenCenter =
    //{
    //    GetScreenWidth() / 2.0f,
    //    GetScreenHeight() / 2.0f
    //};
    //// Use screenCenter instead of the mouse pos because the mouse is locked
    //shootRay = GetScreenToWorldRay(screenCenter, camera->GetCameraRef());

    //bool hitFound = false;
    //shootRayCollision.hit = false;
    //shootRayCollision.distance = 9999.0f;
    //shootRayStart = camera->GetPos();

    //// Get the chunks array from world
    //Vector3 worldDimensions = WORLD.GetDimensions();
    //std::vector<Vector3> hitPositions;

    //for (int x = 0; x < worldDimensions.x; x++)
    //{
    //    for (int y = 0; y < worldDimensions.y; y++)
    //    {
    //        for (int z = 0; z < worldDimensions.z; z++)
    //        {
    //            const Chunk& chunk = WORLD.GetChunk(x, y, z);
    //            // Get chunks transform position
    //            Matrix transform = MatrixTranslate(
    //                chunk.GetPosition().x,
    //                chunk.GetPosition().y,
    //                chunk.GetPosition().z
    //            );

    //            RayCollision meshCollision = GetRayCollisionMesh(shootRay, chunk.GetMesh(), transform);

    //            // Check if in range and hit
    //            if (meshCollision.hit && (meshCollision.distance < shootRayCollision.distance))
    //            {
    //                shootRayCollision.hit = true;
    //                // Add to hit positions
    //                hitPositions.push_back(meshCollision.point);
    //                hitFound = true;
    //            }
    //        }
    //    }
    //}

    //// No hit was found
    //if (!hitFound)
    //    return;

    //hasShot = true;

    //// Find which point is the closest
    //float closestHitDist = 9999.0f;
    //Vector3 closestHit = shootRayStart; // Set to the same point until changed
    //for (Vector3 hitPos : hitPositions)
    //{
    //    float dist = Vector3Distance(shootRayStart, hitPos);
    //    if (Vector3Distance(shootRayStart, hitPos) < closestHitDist)
    //    {
    //        closestHit = hitPos;
    //        closestHitDist = dist;
    //    }
    //}

    //shootRayCollision.point = closestHit;

    //Point* p = nullptr;
    //Color particleColor = WHITE;
    //if (WORLD.GetChunkFromWorldPos(shootRayCollision.point).TryGetPointAtPos(shootRayCollision.point, p))
    //{
    //    particleColor = p->color;
    //}
    //testParticles->Spawn(shootRayCollision.point, particleColor);

    //EditAtPos(shootRayCollision.point);
}

void Player::EditAtPos(Vector3 t_pos)
{
    // WORLD.EditSphere(t_pos, rayRadius, breaking);
}

void Player::Shoot()
{
    Vector3 startPos = camera->GetPos();
    Vector3 dir = camera->GetForward();

    // Get the first inactive bullet
    for (int i = 0; i < bullets.size(); i++)
    {
        if (!bullets[i]->IsActive())
        {
            bullets[i]->Shoot(startPos, dir);
            return;
        }
    }

    bullets[0]->Shoot(startPos, dir);
}

void Player::CollisionDetection()
{
    for (const Chunk* chunk : occupiedChunks)
    {
        for (int i = 0; i < MAX_COLLISION_ITERATIONS; i++)
        {
            CollisionInfo collisionInfo = collider.CheckAgainstTriangles(chunk->GetCollider().GetTriangles());

            // Leave early if no collision
            if (!collisionInfo.hit)
                break;

            // Correct position
            Vector3 correction = Vector3Scale(collisionInfo.normal, collisionInfo.penetration);

            // Remove velocity into the surface
            float velocityIntoNormal = Vector3DotProduct(velocity, collisionInfo.normal);
            if (velocityIntoNormal < 0.0f)
            {
                velocity = Vector3Subtract(velocity, Vector3Scale(collisionInfo.normal, velocityIntoNormal));
            }

            position = Vector3Add(position, correction);
            collider.SetPos(position);
        }
    }

    // Update camera after resolving collisions
    if (camera != nullptr)
        camera->UpdatePos();

    UpdatePositions();
}

bool Player::JumpInfo::CheckJump(Vector3& t_velocity)
{
    if (canJump)
    {
        canJump = false;
        t_velocity.y = jumpForce;
        isJumping = true;

        return true;
    }

    return false;
}
