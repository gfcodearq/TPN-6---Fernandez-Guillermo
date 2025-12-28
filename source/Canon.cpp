#include "Canon.h"
#include <cmath>
#include <algorithm>

#define DEG2RAD 0.017453292f

Canon::Canon(Vector2 basePos)
{
    basePosition = basePos;
    angle = -10.0f;
    power = 500.0f;

    baseTexture = LoadTexture("base.png");
    barrelTexture = LoadTexture("barrel.png");

    shootSound = LoadSound("shoot.mp3");
}

Canon::~Canon()
{
    UnloadTexture(baseTexture);
    UnloadTexture(barrelTexture);
    UnloadSound(shootSound);
}

void Canon::Update(float dt)
{
    // Rotación
    if (IsKeyDown(KEY_UP)) angle -= 60 * dt;
    if (IsKeyDown(KEY_DOWN)) angle += 60 * dt;

    angle = std::clamp(angle, -80.0f, -10.0f);

    // Potencia (SHIFT)
    if (IsKeyDown(KEY_LEFT_SHIFT)) power += 300 * dt;
    if (IsKeyDown(KEY_RIGHT_SHIFT)) power -= 300 * dt;

    //Clamp permite controlar el valor minimo y maximo 
    power = std::clamp(power, 200.0f, 1000.0f);

    // Disparo
    if (IsKeyPressed(KEY_SPACE))
        Shoot();

    // Balas
    for (auto& b : bullets)
        b.Update(dt);

    // Limpia el vector de balas muertas
    bullets.erase(
        std::remove_if(bullets.begin(), bullets.end(),
            [](Bullet& b) { return !b.IsAlive(); }),
        bullets.end()
    );
}

void Canon::Draw()
{
    // Base
    DrawTexture(
        baseTexture,
        basePosition.x - baseTexture.width / 2,
        basePosition.y - baseTexture.height / 2,
        WHITE
    );

    // Barrel
    Rectangle src = {
        0, 0,
        (float)barrelTexture.width,
        (float)barrelTexture.height
    };

    Rectangle dst = {
        basePosition.x,
        basePosition.y,
        (float)barrelTexture.width,
        (float)barrelTexture.height
    };

    Vector2 origin = { 20.0f, barrelTexture.height / 4.5f };

    DrawTexturePro(barrelTexture, src, dst, origin, angle, WHITE);

    for (auto& b : bullets)
        b.Draw();
}

void Canon::Shoot()
{
    float rad = angle * DEG2RAD;

    // Dirección del disparo
    Vector2 direction = {
        cosf(rad),
        sinf(rad)
    };

    // Largo del cañón (ajustable)
    float barrelLength = barrelTexture.width * 0.7f;

    // Posición de salida (punta del cañón)
    Vector2 muzzlePosition = {
        basePosition.x + direction.x * barrelLength,
        basePosition.y + direction.y * barrelLength
    };

    // Velocidad
    Vector2 velocity = {
        direction.x * power,
        direction.y * power
    };

    bullets.emplace_back(muzzlePosition, velocity);

    PlaySound(shootSound);
}

std::vector<Bullet>& Canon::GetBullets()
{
    return bullets;
}

Vector2 Canon::GetPosition() const
{
    return basePosition;
}

float Canon::GetAngle() const
{
    return angle;
}

float Canon::GetPower() const
{
    return power;
}
