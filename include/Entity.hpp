#pragma once
#include<SFML/Graphics.hpp>
#include<SFML/System.hpp>
#include<iostream>

class Entity {
  protected:
    sf::Sprite sprite;
    sf::Texture& texture;
    bool isDestroyed = false;
    
  public:
    Entity(sf::Texture& texture);
    virtual ~Entity() = default;

    bool isDead() const;
    void destroy();
    const sf::FloatRect getBounds() const;
    sf::Sprite getSprite();
};


