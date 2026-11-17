#include "../include/Entity.hpp"

Entity::Entity(sf::Texture* texture)
  : texture(texture)
{
  this->shape.setTexture(*this-> texture);
}

bool Entity::isDead() const {
  return this->isDestroyed;
}

void Entity::destroy() {
  this->isDestroyed = true;
}

const sf::FloatRect Entity::getBounds() const {
	return this->shape.getGlobalBounds();
}

void Entity::render(sf::RenderTarget* target) {
	//places image to object
	target->draw(this->shape);
}
