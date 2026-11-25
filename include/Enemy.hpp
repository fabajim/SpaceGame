#pragma once
#include<SFML/Graphics.hpp>
#include<SFML/System.hpp>
#include<iostream>
#include<cstdlib>
#include<ctime>
#include "../include/Entity.hpp"

class Enemy : public Entity {
private:
	float posY;

public:
	Enemy(sf::Texture& texture, float speed);
	virtual ~Enemy() = default;

	float movementSpeed;
	void move(float dt);
};
