#pragma once

#include<SFML/Graphics.hpp>
#include<SFML/System.hpp>
#include<iostream>
#include "Entity.hpp"

class Player: public Entity {
  private:
    bool  isCanFire;
    float fireCooldown;
    float fireTimer;
    int health;

  public:
    Player(sf::Texture& texture);
    virtual ~Player() = default;

    const sf::Vector2f& getPos() const;

    void move(const float dirX, const float dirY);
    bool canFireLaser();
    void updateLaserCooldown(float dt);
    void updateHealth();
    int  getHealth();
    void updateSprite(sf::Texture& texture);
    
};

