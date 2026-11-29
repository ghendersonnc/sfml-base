#include "sfml-game/entity.h"


SfmlBase::Entity::Entity(const sf::Texture& atlas, const sf::IntRect rect) : sprite(atlas), position_point_(.5f), hitbox_shape_({ 16, 16 }) {
	sprite.setTextureRect(rect);
	sprite.setPosition({ 50.f,50.f });
	const auto sprite_position = sprite.getPosition();

	position_point_.setPosition({ sprite_position.x + (8 - position_point_.getRadius()), sprite_position.y + (16 - position_point_.getRadius()) });
	position_point_.setFillColor(sf::Color::Magenta);

	hitbox_shape_.setPosition(sprite_position);
	hitbox_shape_.setFillColor(sf::Color::Transparent);
	hitbox_shape_.setOutlineColor(sf::Color::White);
	hitbox_shape_.setOutlineThickness(.5f);

	sprite.setColor(sf::Color::White);
	world_position = sprite_position;
	entity_count++;
}

SfmlBase::Entity::~Entity() {
	entity_count--;
}