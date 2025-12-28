#pragma once
#include "raylib.h"
#include "Bullet.h"
#include <vector>

class Canon
{
public:
    Canon(Vector2 basePos);
    ~Canon();
    void Update(float dt);
    void Draw();
    void Shoot();

    std::vector<Bullet>& GetBullets();
    Vector2 GetPosition() const;
    float GetAngle() const;
    float GetPower() const;

private:
    Vector2 basePosition;

    float angle;      // en grados
    float power;      // potencia del disparo

    Texture2D baseTexture;
    Texture2D barrelTexture;

    Sound shootSound;

    std::vector<Bullet> bullets;
};

