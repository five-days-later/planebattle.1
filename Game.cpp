#include "Game.h"
#include <iostream>
#include <algorithm>
#include <conio.h>
#include <windows.h>
#include <ctime>
#include <cstring>
using namespace std;

Game::Game()
    : enemiesDestroyed(0), enemiesSpawned(0), enemySpawnTimer(0),
      frame(0), running(true) {
    srand((unsigned)time(nullptr));
    for (int i = 0; i < GAME_HEIGHT; i++)
        buf[i][GAME_WIDTH] = '\0';

    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO ci;
    GetConsoleCursorInfo(h, &ci);
    ci.bVisible = false;
    SetConsoleCursorInfo(h, &ci);

    SetConsoleTitle(TEXT("Plane Battle - C++ Demo"));
}

void Game::run() {
    while (running) {
        input();
        update();
        draw();
        Sleep(45);
        frame++;
    }
    gameOver();
}

void Game::input() {
    if (!_kbhit()) return;
    int ch = _getch();
    if (ch == 224) {
        ch = _getch();
        switch (ch) {
            case 72: player.move( 0, -1); break;
            case 80: player.move( 0,  1); break;
            case 75: player.move(-1,  0); break;
            case 77: player.move( 1,  0); break;
        }
    } else {
        ch = tolower(ch);
        switch (ch) {
            case 'w': player.move( 0, -1); break;
            case 's': player.move( 0,  1); break;
            case 'a': player.move(-1,  0); break;
            case 'd': player.move( 1,  0); break;
            case ' ':
                if (player.canShoot()) {
                    bullets.push_back(
                        Bullet(player.getX() + 2, player.getY(), false));
                    player.resetCooldown();
                }
                break;
            case 27: running = false; break;
        }
    }
}

void Game::update() {
    player.tickCooldown();

    for (auto& b : bullets) b.update();

    for (auto& e : enemies) {
        e.update();
        if (e.canShoot()) {
            int bx = e.getX() + 1;
            int by = e.getY() + 2;
            if (by < GAME_HEIGHT - 1)
                bullets.push_back(Bullet(bx, by, true));
            e.resetShootTimer();
        }
    }

    for (size_t i = 0; i < bullets.size(); i++) {
        if (!bullets[i].isAlive()) continue;

        if (bullets[i].isEnemy() && player.hits(bullets[i])) {
            player.takeDamage();
            bullets[i].kill();
            continue;
        }

        if (!bullets[i].isEnemy()) {
            for (auto& e : enemies) {
                if (e.isAlive() && e.hits(bullets[i])) {
                    e.kill();
                    bullets[i].kill();
                    player.addKill();
                    enemiesDestroyed++;
                    break;
                }
            }
        }
    }

    bullets.erase(
        remove_if(bullets.begin(), bullets.end(),
                  [](const Bullet& b) { return !b.isAlive(); }),
        bullets.end());

    enemies.erase(
        remove_if(enemies.begin(), enemies.end(),
                  [](const EnemyPlane& e) { return !e.isAlive(); }),
        enemies.end());

    enemySpawnTimer++;
    if (enemySpawnTimer >= ENEMY_SPAWN_DELAY
        && enemiesSpawned < TOTAL_ENEMIES
        && (int)enemies.size() < MAX_ON_SCREEN) {
        enemySpawnTimer = 0;
        int ex = rand() % (GAME_WIDTH - 8) + 3;
        int ey = rand() % 4 + 2;
        enemies.push_back(EnemyPlane(ex, ey));
        enemiesSpawned++;
    }

    if (player.getScore() <= 0)
        running = false;
    if (enemiesDestroyed >= TOTAL_ENEMIES)
        running = false;
}

void Game::draw() {
    for (int i = 0; i < GAME_HEIGHT; i++) {
        memset(buf[i], ' ', GAME_WIDTH);
        buf[i][GAME_WIDTH] = '\0';
    }

    for (int i = 0; i < GAME_HEIGHT; i++) {
        buf[i][0] = '|';
        buf[i][GAME_WIDTH - 1] = '|';
    }
    for (int j = 0; j < GAME_WIDTH; j++) {
        buf[0][j] = '-';
        buf[GAME_HEIGHT - 1][j] = '-';
    }
    buf[0][0] = buf[GAME_HEIGHT - 1][0] = '+';
    buf[0][GAME_WIDTH - 1] = buf[GAME_HEIGHT - 1][GAME_WIDTH - 1] = '+';

    for (const auto& b : bullets) {
        if (b.isAlive()) {
            int bx = b.getX(), by = b.getY();
            if (bx > 0 && bx < GAME_WIDTH - 1 && by > 0 && by < GAME_HEIGHT - 1)
                buf[by][bx] = b.getSym();
        }
    }

    for (const auto& e : enemies) {
        if (!e.isAlive()) continue;
        int ex = e.getX(), ey = e.getY();
        if (ex > 0 && ex < GAME_WIDTH - 1 && ey > 0 && ey < GAME_HEIGHT - 1)
            buf[ey][ex] = '\\';
        if (ex + 1 > 0 && ex + 1 < GAME_WIDTH - 1) buf[ey][ex + 1] = '+';
        if (ex + 2 > 0 && ex + 2 < GAME_WIDTH - 1) buf[ey][ex + 2] = '/';
        if (ey + 1 > 0 && ey + 1 < GAME_HEIGHT - 1
            && ex + 1 > 0 && ex + 1 < GAME_WIDTH - 1)
            buf[ey + 1][ex + 1] = '|';
    }

    int px = player.getX(), py = player.getY();
    if (py > 0 && py < GAME_HEIGHT - 1) {
        if (px + 1 > 0 && px + 1 < GAME_WIDTH - 1) buf[py][px + 1] = '/';
        if (px + 2 > 0 && px + 2 < GAME_WIDTH - 1) buf[py][px + 2] = '=';
        if (px + 3 > 0 && px + 3 < GAME_WIDTH - 1) buf[py][px + 3] = '\\';
        if (py + 1 < GAME_HEIGHT - 1) {
            if (px > 0 && px < GAME_WIDTH - 1)         buf[py + 1][px]     = '<';
            if (px + 1 > 0 && px + 1 < GAME_WIDTH - 1) buf[py + 1][px + 1] = '<';
            if (px + 2 > 0 && px + 2 < GAME_WIDTH - 1) buf[py + 1][px + 2] = '*';
            if (px + 3 > 0 && px + 3 < GAME_WIDTH - 1) buf[py + 1][px + 3] = '>';
            if (px + 4 > 0 && px + 4 < GAME_WIDTH - 1) buf[py + 1][px + 4] = '>';
        }
        if (py + 2 < GAME_HEIGHT - 1) {
            if (px + 1 > 0 && px + 1 < GAME_WIDTH - 1) buf[py + 2][px + 1] = '*';
            if (px + 3 > 0 && px + 3 < GAME_WIDTH - 1) buf[py + 2][px + 3] = '*';
        }
    }

    COORD zero = {0, 0};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), zero);

    cout << "  Score: " << player.getScore()
         << "   Kills: " << enemiesDestroyed << " / " << TOTAL_ENEMIES;
    cout << "   WASD:Move  Space:Shoot  ESC:Quit\n";

    for (int i = 0; i < GAME_HEIGHT; i++)
        cout << "  " << buf[i] << '\n';
}

void Game::gameOver() {
    system("cls");
    cout << "\n\n";
    cout << "  ====================================\n";
    if (player.getScore() <= 0) {
        cout << "         GAME OVER - You were shot down!\n";
    } else {
        cout << "         VICTORY! All enemies destroyed!\n";
    }
    cout << "  ------------------------------------\n";
    cout << "         Final Score: " << player.getScore() << "\n";
    cout << "         Enemies Destroyed: " << enemiesDestroyed
         << " / " << TOTAL_ENEMIES << "\n";
    cout << "  ====================================\n";
    cout << "\n  Press any key to exit...";
    _getch();
}
