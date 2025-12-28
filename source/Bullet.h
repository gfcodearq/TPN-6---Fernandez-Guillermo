#pragma once
#include "raylib.h"

class Bullet
{
public:
    Bullet(Vector2 pos, Vector2 vel);
    ~Bullet();

    void Update(float dt);
    void Draw();
    bool IsAlive() const;

    Vector2 GetPosition() const;
    float GetRadius() const;
    void Kill();

private:
    Vector2 position;
    Vector2 velocity;

    Texture2D texture;
    Vector2 origin;

    float radius = 5.0f;
    bool alive = true;
};
