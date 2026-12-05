#pragma once
#include <SFML/Graphics.hpp>
#include "DirVector.h"
#include "GameObject.h"

class Enemy : public GameObject {

    public:

        DirVector getDirection() const;
        void setDirection(const DirVector& dir);
        void setSpeed(int spee);
        int getSpeed() const { return speed; }
        DirVector direction = { 0, 1 };
        bool initialiseSprite(sf::Texture& texture);
};