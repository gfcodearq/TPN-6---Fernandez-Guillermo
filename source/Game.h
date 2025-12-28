#pragma once
#include "raylib.h"
#include "Canon.h"
#include "Enemy.h"
#include <vector>

class Game
{
public:
    Game(int width, int height, const char* title);
    ~Game();

    void Run();
    void ResetGame();

private:
    void Init();
    void Update();
    void Draw();
    void Unload();

    int score;
    int lives;
    bool gameOver;
    int screenWidth;
    int screenHeight;
    const char* windowTitle;
    bool running;
    Sound hitSound;

    Canon* canon;
    std::vector<Enemy> enemies;
    std::vector<Texture2D> enemyTextures;

    float enemySpawnTimer;
    float enemySpawnDelay;

    Texture2D background;
};
