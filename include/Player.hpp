#pragma once

#include<SFML/Graphics.hpp>
#include<SFML/System.hpp>
#include<iostream>

class Player
{
private:
	sf::Sprite sprite;
	sf::Texture texture;

	float movementSpeed;

	float laserCooldown;
	float laserCooldownMax;

	//Private Methods
	void initVariables();
	void initSprite();

public:
	Player(sf::Texture texture);
	virtual ~Player();

	//Accessors
	const sf::Vector2f& getPos() const;
	const sf::FloatRect getBounds() const;


	//Player Methods
	void move(const float dirX, const float dirY);
	const bool canFireLaser();

	void updateLaser();
	void update();

  sf::Sprite GetSprite();
};

