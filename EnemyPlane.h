#pragma once
#include "GameObject.h"
#include "Config.h"

class EnemyPlane : public GameObject {
    int hp;
    int dx;
    int shootTimer;
    int moveDownTimer;
    bool alive;
public:
    EnemyPlane(int startX, int startY);

    bool isAlive() const;
    void kill();
    bool canShoot() const;
    void resetShootTimer();
    void update();
};
