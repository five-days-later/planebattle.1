#pragma once
#include "Player.h"
#include "Bullet.h"
#include "EnemyPlane.h"
#include <vector>

class Game {
    Player player;
    std::vector<Bullet> bullets;
    std::vector<EnemyPlane> enemies;
    int enemiesDestroyed;
    int enemiesSpawned;
    int enemySpawnTimer;
    int frame;
    bool running;
    char buf[GAME_HEIGHT][GAME_WIDTH + 1];

public:
    Game();
    void run();

private:
    void input();
    void update();
    void draw();
    void gameOver();
};
