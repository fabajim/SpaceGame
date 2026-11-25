#include "../include/Player.hpp"
#include <filesystem>
#include <iostream>


Player::Player(sf::Texture& texture)
  : texture(texture) {

 	sprite.setTexture(texture);
	sprite.setPosition(100.f, 250.f);

  isCanFire = true;
  fireCooldown = 0.25f;
  fireTimer = 0.25f;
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

	sprite.move(dirX, dirY);
}

bool Player::canFireLaser() {
  if (isCanFire) {
    isCanFire = false;
    fireTimer = 0.f;
    return true;
  };

  return false;
}


void Player::updateLaserCooldown(float dt) {
	
  fireTimer += dt;

  if (fireTimer >= fireCooldown) {
    isCanFire = true;
  }
}

sf::Sprite Player::GetSprite() {
  return sprite;
}
