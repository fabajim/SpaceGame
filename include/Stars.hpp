#pragma once
#include<SFML/Graphics.hpp>
#include<SFML/System.hpp>
#include<iostream>
#include<cstdlib>
#include<ctime>
#include "../include/Entity.hpp"

class Stars : public Entity {
private:
	float posY;
	//float starSpeed;

public:
	Stars(sf::Texture& texture);
	virtual ~Stars() = default;

	float movementSpeed;
	void moveStar(float dt);

};
