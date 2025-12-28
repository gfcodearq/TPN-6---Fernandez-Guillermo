#include "Enemy.h"
#include <cmath>

static const float GRAVITY = 500.0f;
static const float BOUNCE_SPEED = 200.0f;
static const float BOUNCE_DAMPING = 0.8f; // pérdida de energía

Enemy::Enemy(Vector2 startPos, EnemyType t, Texture2D* tex)
{
    position = startPos;
    type = t;
    texture = tex;

    origin = { texture->width / 2.0f, texture->height / 2.0f };

    if (type == EnemyType::Falling)
        velocity = { 0.0f, 0.0f };
    else
        velocity = { 0.0f, 0.0f };
}

void Enemy::Update(float dt)
{
    if (type == EnemyType::Falling)
        UpdateFalling(dt);
    else
        UpdateBouncing(dt);
}

void Enemy::UpdateFalling(float dt)
{
    velocity.y += GRAVITY * dt;
    position.y += velocity.y * dt;

    if (position.y > GetScreenHeight() + origin.y)
        alive = false;
        killedByPlayer = false;
}

void Enemy::UpdateBouncing(float dt)
{
    // Gravedad
    velocity.y += GRAVITY * dt;
    position.y += velocity.y * dt;

    float floorY = GetScreenHeight() - origin.y;

    // Rebote SOLO abajo
    if (position.y >= floorY)
    {
        position.y = floorY;
        velocity.y *= -BOUNCE_DAMPING;

        // Si el rebote es muy chico, muere
        if (fabs(velocity.y) < 50.0f)
            alive = false;
            killedByPlayer = false;
    }
}

void Enemy::Draw()
{
    DrawTexturePro(
        *texture,
        { 0, 0, (float)texture->width, (float)texture->height },
        { position.x, position.y,
          (float)texture->width, (float)texture->height },
        origin,
        0.0f,
        WHITE
    );
}

bool Enemy::IsAlive() const
{
    return alive;
}

Vector2 Enemy::GetPosition() const
{
    return position;
}

float Enemy::GetRadius() const
{
    return origin.x; // mitad del sprite
}

void Enemy::Kill()
{
    alive = false;
}

void Enemy::KillByPlayer()
{
    alive = false;
    killedByPlayer = true;
}

bool Enemy::WasKilledByPlayer() const
{
    return killedByPlayer;
}
