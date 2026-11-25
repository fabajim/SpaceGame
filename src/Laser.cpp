#include "../include/Laser.hpp"

Laser::Laser(
    sf::Texture& texture, 
    float posX, 
    float posY, 
    float speed
  ) : Entity(texture) {

	sprite.setPosition(posX, posY);
	direction.x = 1.f;
	direction.y = 0.f;
	movementSpeed = speed;
}

void Laser::update(float dt) {
	//Laser Movement
  float move = movementSpeed * direction.x * dt;
  //std::cout << "laser speed" << move << std::endl;
	sprite.move(move, 0.f);
}
