#include "../include/Stars.hpp"

Stars::Stars(sf::Texture& texture)
  : Entity(texture) {

	sprite.setPosition(800.f, rand() % 599);
	starSpeed = -700.f;
}

void Stars::moveStar(float dt) {
	sprite.move(starSpeed * dt, 0.f);
}
