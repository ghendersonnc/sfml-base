#include "sfml-game/entity.h"


SfmlBase::Entity::Entity(const sf::Texture& atlas, const sf::IntRect rect) : sprite(atlas), position_point_(.5f), hitbox_shape_({ 16, 16 }) {
	
	entity_count++;
}

SfmlBase::Entity::~Entity() {
	entity_count--;
}