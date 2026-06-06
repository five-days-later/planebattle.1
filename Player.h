#pragma once
#include "GameObject.h"
#include "Config.h"

class Player : public GameObject {
    int score;
    int cooldown;
public:
    Player();

    int getScore() const;
    void takeDamage();
    void addKill();
    bool canShoot() const;
    void resetCooldown();
    void tickCooldown();
    void move(int dx, int dy);
};
