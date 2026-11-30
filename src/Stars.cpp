#include "../include/Stars.hpp"

Stars::Stars(sf::Texture& texture)
  : Entity(texture) {

	sprite.setPosition(800.f, rand() % 599);
	//starSpeed = -700.f;
}

void Stars::moveStar(float speed) {
	sprite.move(speed, 0.f);
}
