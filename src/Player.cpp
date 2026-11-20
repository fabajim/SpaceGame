#include "../include/Player.hpp"
#include <filesystem>
#include <iostream>


//initiates the variabels
void Player::initVariables()
{
	movementSpeed = 1.f;
	laserCooldownMax = 10.f;
	laserCooldown = laserCooldownMax;
}

void Player::initSprite()
{
	//set texture to the sprite
	sprite.setTexture(texture);
	sprite.setPosition(100.f, 250.f);
}

//Player Constructor
Player::Player(sf::Texture texture)
  : texture(texture) {
  initSprite();  
	initVariables();
	//initTexture();
	initSprite();
}

Player::~Player()
{


}

const sf::Vector2f& Player::getPos() const
{
	//Laser appear at player possition
	return sprite.getPosition();
}

const sf::FloatRect Player::getBounds() const
{
	//returns the players current location. 
	return sprite.getGlobalBounds();
}



//player Methods

void Player::move(const float dirX, const float dirY)
{
	/*
		user input movement
		player moves along x and y axis at movement speed
	*/

	sprite.move(movementSpeed * dirX, movementSpeed * dirY);
}

const bool Player::canFireLaser()
{
	//Keeps laser from being a continues stream
	if (laserCooldown >= laserCooldownMax)
	{
		laserCooldown = 0.f;
		return true;
	}

	return false;
}

void Player::updateLaser()
{
	//when laser fired cool down at 0
	//increase cool down to > than cooldownMax
	if (laserCooldown < laserCooldownMax)
		laserCooldown += 0.5f;
}

void Player::update()
{
	//moves laser to the right
	updateLaser();
}


/* void Player::render(sf::RenderTarget& target)
{
	target.draw(sprite);
} */

sf::Sprite Player::GetSprite() {
  return sprite;
}
