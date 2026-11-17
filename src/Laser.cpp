#include "../include/Laser.hpp"

Laser::Laser(
    sf::Texture* texture, 
    float posX, float posY, 
    float dirX, float dirY, 
    float movement_speed
  ) : Entity(texture) {
  

	this->shape.setPosition(posX, posY);
	this->direction.x = dirX;
	this->direction.y = dirY;
	this->movementSpeed = movement_speed;
}

void Laser::update() {
	//Laser Movement
	this->shape.move(this->movementSpeed * this->direction);
}
