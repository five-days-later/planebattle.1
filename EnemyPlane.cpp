#include "EnemyPlane.h"
#include <cstdlib>

EnemyPlane::EnemyPlane(int startX, int startY)
    : GameObject(startX, startY, 3, 2, 'E'),
      hp(1), dx(1), shootTimer(0), moveDownTimer(0), alive(true) {
    shootTimer = ENEMY_SHOOT_MIN + rand() % (ENEMY_SHOOT_MAX - ENEMY_SHOOT_MIN + 1);
}

bool EnemyPlane::isAlive() const { return alive; }

void EnemyPlane::kill() { alive = false; }

bool EnemyPlane::canShoot() const { return shootTimer <= 0; }

void EnemyPlane::resetShootTimer() {
    shootTimer = ENEMY_SHOOT_MIN + rand() % (ENEMY_SHOOT_MAX - ENEMY_SHOOT_MIN + 1);
}

void EnemyPlane::update() {
    if (!alive) return;
    x += dx;
    if (x <= 1 || x + w >= GAME_WIDTH - 1) {
        dx = -dx;
        x += dx;
    }
    moveDownTimer++;
    if (moveDownTimer >= ENEMY_MOVE_DOWN) {
        moveDownTimer = 0;
        if (y + h < GAME_HEIGHT - 1) y++;
    }
    if (shootTimer > 0) shootTimer--;
}
