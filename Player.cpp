#include "Player.h"

Player::Player()
    : GameObject(GAME_WIDTH / 2 - 2, GAME_HEIGHT - 4, 5, 3, 'A'),
      score(INITIAL_SCORE), cooldown(0) {}

int Player::getScore() const { return score; }

void Player::takeDamage() { score--; }

void Player::addKill() { score++; }

bool Player::canShoot() const { return cooldown <= 0; }

void Player::resetCooldown() { cooldown = SHOOT_COOLDOWN; }

void Player::tickCooldown() { if (cooldown > 0) cooldown--; }

void Player::move(int dx, int dy) {
    int nx = x + dx;
    int ny = y + dy;
    if (nx >= 1 && nx + w <= GAME_WIDTH - 1)  x = nx;
    if (ny >= 1 && ny + h <= GAME_HEIGHT - 1) y = ny;
}
