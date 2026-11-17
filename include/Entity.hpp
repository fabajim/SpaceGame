#pragma once
#include<SFML/Graphics.hpp>
#include<SFML/System.hpp>
#include<iostream>

class Entity {
  protected:
    sf::Sprite shape;
    sf::Texture* texture;
    bool isDestroyed = false;
    
  public:
    Entity(sf::Texture* texture);
    virtual ~Entity() = default;

    bool isDead() const;
    void destroy();
    const sf::FloatRect getBounds() const;
    void render(sf::RenderTarget* target);
};


