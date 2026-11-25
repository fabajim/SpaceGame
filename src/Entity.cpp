#include "../include/Entity.hpp"

Entity::Entity(sf::Texture& texture)
  : texture(texture)
{
  sprite.setTexture(texture);
}

bool Entity::isDead() const {
  return isDestroyed;
}

void Entity::destroy() {
  isDestroyed = true;
}

const sf::FloatRect Entity::getBounds() const {
	return sprite.getGlobalBounds();
}

sf::Sprite Entity::getSprite() {
  return sprite;
}
