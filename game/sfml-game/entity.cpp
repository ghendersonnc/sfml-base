#include "sfml-game/entity.h"


SfmlBase::Entity::Entity(const sf::Texture& atlas, const sf::IntRect rect, const sf::Vector2f hitbox_size) : sprite(atlas), position_point_(.5f), hitbox_shape_(hitbox_size) {
	
	entity_count++;
}

SfmlBase::Entity::Entity(const sf::Texture& atlas, const sf::IntRect rect) : sprite(atlas), position_point_(.5f) {
	entity_count++;
}

SfmlBase::Entity::~Entity() {
	entity_count--;
}
