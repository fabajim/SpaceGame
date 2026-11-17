#include "../include/Stars.hpp"

Stars::Stars(sf::Texture* texture)
  : Entity(texture) {

	this->shape.setPosition(800.f, rand() % 599);
	this->starSeeed = -5.f;
}

void Stars::moveStar() {
	this->shape.move(starSeeed, 0.f);
}
