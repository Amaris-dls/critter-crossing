#include "Enemy.h"

DirVector Enemy::getDirection() const
{
  return direction;
}

void Enemy::setDirection(const DirVector& dir)
{
  direction = dir;
}

void Enemy::setSpeed(int spee)
{
  speed = spee;
}

bool Enemy::initialiseSprite(sf::Texture& sprite_texture){
    if (!texture->loadFromFile("../Data/Images/TLOU/fedra_soldiers.png")) {
        return false;
    }

    sprite->setTexture(*texture, true);
    return true;
}