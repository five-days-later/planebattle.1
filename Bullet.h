#pragma once
#include "GameObject.h"

class Bullet : public GameObject {
    bool enemy;
    bool alive;
public:
    Bullet(int bx, int by, bool isEnemy)
        : GameObject(bx, by, 1, 1, isEnemy ? '*' : '|'),
          enemy(isEnemy), alive(true) {}

    bool isEnemy() const { return enemy; }
    bool isAlive() const { return alive; }
    void kill() { alive = false; }

    void update() {
        if (!alive) return;
        y += enemy ? 1 : -2;
        if (y <= 0 || y >= GAME_HEIGHT - 1) alive = false;
    }
};
