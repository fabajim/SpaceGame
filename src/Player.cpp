#include "../include/Player.hpp"
#include <filesystem>
#include <iostream>


Player::Player(sf::Texture& texture)
  : Entity(texture) {

 	//sprite.setTexture(texture);
	sprite.setPosition(100.f, 250.f);
  health = 3;
  isCanFire = true;
  fireCooldown = 0.15f;
  fireTimer = 0.15f;
}

const sf::Vector2f& Player::getPos() const {
	//Laser appear at player possition
	return sprite.getPosition();
}

void Player::move(const float dirX, const float dirY) {

  if (isDestroyed)
    return;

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

void Player::updateHealth() {
  health--;
}

int Player::getHealth() {
  return health;
}

void Player::updateLaserCooldown(float dt) {
	
  fireTimer += dt;

  if (fireTimer >= fireCooldown) {
    isCanFire = true;
  }
}

void Player::updateSprite(sf::Texture& texture) {

  sprite.setTexture(texture, true);
}
