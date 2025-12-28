#pragma once
#include "raylib.h"

enum class EnemyType
{
    Falling,
    Bouncing
};

class Enemy
{
public:
    Enemy(Vector2 startPos, EnemyType type, Texture2D* tex);

    void Update(float dt);
    void Draw();
    bool IsAlive() const;

    Vector2 GetPosition() const;
    float GetRadius() const;
    void Kill();

    void KillByPlayer();
    bool WasKilledByPlayer() const;

private:
    void UpdateFalling(float dt);
    void UpdateBouncing(float dt);

    Vector2 position;
    Vector2 velocity;

    EnemyType type;

    Texture2D* texture;   
    Vector2 origin;

    bool alive = true;
    bool killedByPlayer = false;
};
