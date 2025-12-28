#include "Game.h"

static bool CheckCircleCollision(
    Vector2 a, float ra,
    Vector2 b, float rb)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dist2 = dx * dx + dy * dy;
    float r = ra + rb;
    return dist2 <= r * r;
}


Game::Game(int width, int height, const char* title)
    : screenWidth(width), screenHeight(height), windowTitle(title)
{
    running = true;
    canon = nullptr;
    Init();
}

Game::~Game()
{
    Unload();
    CloseWindow();
}

void Game::Init()
{
    InitWindow(screenWidth, screenHeight, windowTitle);
    InitAudioDevice();
    SetTargetFPS(60);

    // Crear cañon
    canon = new Canon({ 100.0f, screenHeight - 75.0f});

    // Cargar sonido explosion
    hitSound = LoadSound("hit.mp3");
    
    // Cargar texturas de enemigos
    enemyTextures.push_back(LoadTexture("enemy1.png"));
    enemyTextures.push_back(LoadTexture("enemy2.png"));
    enemyTextures.push_back(LoadTexture("enemy3.png"));

    enemySpawnTimer = 0.0f;
    enemySpawnDelay = 3.0f; // cada 3 segundos

    score = 0; // inicio puntaje
    lives = 5; // vidas iniciales
    gameOver = false;

    background = LoadTexture("background.png");
}

void Game::Run()
{
    while (running && !WindowShouldClose())
    {
        Update();
        Draw();
    }
}

void Game::ResetGame()
{
    // Reset estado general
    score = 0;
    lives = 3;
    gameOver = false;

    enemySpawnTimer = 0.0f;

    // Limpiar enemigos
    enemies.clear();

    // Limpiar balas
    canon->GetBullets().clear();
}

void Game::Update()
{
    float dt = GetFrameTime();

    if (gameOver)
    {
        if (IsKeyPressed(KEY_R))
        {
            ResetGame();
        }
        return;
    }

    if (canon)
        canon->Update(dt);

    if (lives <= 0)
    {
        gameOver = true;
        lives = 0;
    }

    // Spawn enemigos
    enemySpawnTimer += dt;
    if (enemySpawnTimer >= enemySpawnDelay)
    {
        enemySpawnTimer = 0.0f;

        EnemyType type =
            (GetRandomValue(0, 1) == 0)
            ? EnemyType::Falling
            : EnemyType::Bouncing;

        Texture2D* randomTexture =
            &enemyTextures[GetRandomValue(0, enemyTextures.size() - 1)];

        float canonX = canon->GetPosition().x;
        float spawnMargin = 80.0f;

        float spawnX = (float)GetRandomValue(
            (int)(canonX + spawnMargin),
            screenWidth - 50
        );

        Vector2 spawnPos;

        if (type == EnemyType::Falling)
        {
            spawnPos = { spawnX, -50.0f };
        }
        else
        {
            spawnPos = {
                spawnX,
                (float)GetRandomValue(100, screenHeight - 200)
            };
        }

        enemies.emplace_back(spawnPos, type, randomTexture);
    }



    // Update enemigos
    for (auto& e : enemies)
        e.Update(dt);

    enemies.erase(
        std::remove_if(enemies.begin(), enemies.end(),
            [this](Enemy& e)
            {
                if (!e.IsAlive())
                {
                    if (!e.WasKilledByPlayer())
                        lives--;   // pierde vida

                    return true;
                }
                return false;
            }),
        enemies.end()
    );


    // Colisión balas vs enemigos
    auto& bullets = canon->GetBullets();

    for (auto& b : bullets)
    {
        if (!b.IsAlive()) continue;

        for (auto& e : enemies)
        {
            if (!e.IsAlive()) continue;

            if (CheckCircleCollision(
                b.GetPosition(), b.GetRadius(),
                e.GetPosition(), e.GetRadius()))
            {
                b.Kill();
                e.KillByPlayer();

                PlaySound(hitSound);

                score += 20; //Suma Puntos

                break;
            }
        }
    }
}

void Game::Draw()
{
    BeginDrawing();
    ClearBackground(RAYWHITE);

    DrawTexture(background, 0, 0, WHITE);

    if (canon)
        canon->Draw();

    // Dibujar enemigos
    for (auto& e : enemies)
        e.Draw();


    if (gameOver)
    {
        DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.6f));

        DrawText(
            "GAME OVER",
            screenWidth / 2 - MeasureText("GAME OVER", 60) / 2,
            screenHeight / 2 - 30,
            60,
            RED
        );

        DrawText(
            TextFormat("Final Score: %d", score),
            screenWidth / 2 - MeasureText("Final Score: 0000", 20) / 2,
            screenHeight / 2 + 40,
            20,
            RAYWHITE
        );

        DrawText(
            "Press R to Restart",
            screenWidth / 2 - MeasureText("Press R to Restart", 20) / 2,
            screenHeight / 2 + 80,
            20,
            LIGHTGRAY
        );
    }


    DrawText(
        TextFormat("Score: %d", score),
        20,
        140,
        20,
        WHITE
    );

    DrawText(
        TextFormat("Lives: %d", lives),
        20,
        60,
        24,
        WHITE
    );

    DrawText(
        TextFormat("Angle: %.1f deg", fabs(canon->GetAngle())),
        20,
        90,
        20,
        WHITE
    );

    DrawText(
        TextFormat("Power: %.0f", canon->GetPower()),
        20,
        115,
        20,
        WHITE
    );



    EndDrawing();
}

void Game::Unload()
{
    if (canon)
    {
        delete canon;
        canon = nullptr;
    }

    for (auto& t : enemyTextures)
        UnloadTexture(t);

    enemyTextures.clear();
    enemies.clear();

    UnloadSound(hitSound);

    CloseAudioDevice();
}
