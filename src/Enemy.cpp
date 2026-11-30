#include "../include/Enemy.hpp"

Enemy::Enemy(sf::Texture& texture, float speed)
  : Entity(texture) {
	//sets position y at a random location when object is crated
	posY = static_cast<float>(rand() % 500);
	sprite.setPosition(799.f, posY);
	movementSpeed = speed;
}

void Enemy::move(float dt) {
	sprite.move(movementSpeed * dt, 0.f);
}
