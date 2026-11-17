#include "../include/Enemy.hpp"

Enemy::Enemy(sf::Texture* texture, float speed)
  : Entity(texture)
{
	//sets position y at a random location when object is crated
	this->posY = static_cast<float>(rand() % 500);
	this->shape.setPosition(799.f, posY);
	this->movementSpeed = speed;
}

void Enemy::move() {
	/*
		movement of the enemy
		moves at negative sped * 1 x postion
	*/
	this->shape.move(this->movementSpeed * 1, this->movementSpeed * 0.f);
}
