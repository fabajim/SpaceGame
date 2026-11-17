#pragma once
#include<SFML/Graphics.hpp>
#include<SFML/System.hpp>
#include<iostream>
#include "../include/Entity.hpp"

class Laser : public Entity {
private:
	sf::Vector2f direction;
	float movementSpeed;
  bool isDestroyed = false;

public:
	Laser(sf::Texture* texture, float posX, float posY, float dirX, float dirY, float movement_speed);
	virtual ~Laser() = default;

	void update();
};
