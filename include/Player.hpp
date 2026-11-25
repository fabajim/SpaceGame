#pragma once

#include<SFML/Graphics.hpp>
#include<SFML/System.hpp>
#include<iostream>

class Player {
  private:
    sf::Sprite sprite;
    sf::Texture& texture;

    bool  isCanFire;
    float fireCooldown;
    float fireTimer;

  public:
    Player(sf::Texture& texture);
    virtual ~Player() = default;

    const sf::Vector2f& getPos() const;
    const sf::FloatRect getBounds() const;
    sf::Sprite GetSprite();

    void move(const float dirX, const float dirY);
    bool canFireLaser();
    void updateLaserCooldown(float dt);

};

