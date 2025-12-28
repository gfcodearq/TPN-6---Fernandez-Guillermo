#include "Bullet.h"
#include <cmath>

static const float GRAVITY = 600.0f;

Bullet::Bullet(Vector2 pos, Vector2 vel)
{
    position = pos;
    velocity = vel;

    texture = LoadTexture("bullet.png"); 
    origin = { texture.width / 2.0f, texture.height / 2.0f };
}

Bullet::~Bullet()
{
    UnloadTexture(texture);
}

void Bullet::Update(float dt)
{
    velocity.y += GRAVITY * dt;

    position.x += velocity.x * dt;
    position.y += velocity.y * dt;

    if (position.y > GetScreenHeight())
        alive = false;
}

void Bullet::Draw()
{
    float rotation = atan2f(velocity.y, velocity.x) * RAD2DEG;

    Rectangle src = {
        0, 0,
        (float)texture.width,
        (float)texture.height
    };

    Rectangle dst = {
        position.x,
        position.y,
        (float)texture.width,
        (float)texture.height
    };

    DrawTexturePro(texture, src, dst, origin, rotation, WHITE);
}

bool Bullet::IsAlive() const
{
    return alive;
}

Vector2 Bullet::GetPosition() const
{
    return position;
}

float Bullet::GetRadius() const
{
    return radius;
}

void Bullet::Kill()
{
    alive = false;
}