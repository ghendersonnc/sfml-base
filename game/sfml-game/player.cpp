#include "sfml-game/player.h"

SfmlBase::Player::Player(const sf::Texture& atlas, const sf::IntRect rect) : Entity(atlas, rect, {10.0f, 14.0f}) {
	sprite.setTextureRect(rect);
	sprite.setPosition({ 10.f,50.f });
	const auto sprite_position = sprite.getPosition();

	position_point_.setPosition({ sprite_position.x + (8 - position_point_.getRadius()), sprite_position.y + (16 - position_point_.getRadius()) });
	position_point_.setFillColor(sf::Color::Magenta);

	hitbox_shape_.setPosition({sprite_position.x + 3.0f, sprite_position.y + 2.0f});
	hitbox_shape_.setFillColor(sf::Color::Transparent);
	hitbox_shape_.setOutlineColor(sf::Color::Cyan);
	hitbox_shape_.setOutlineThickness(.5f);

	sprite.setColor(sf::Color::White);
	world_position = sprite_position;
}

SfmlBase::Player::~Player() {
}

void SfmlBase::Player::draw(sf::RenderWindow& window) {
	window.draw(sprite);
	window.draw(hitbox_shape_);
	window.draw(position_point_);
}

void SfmlBase::Player::move() {
}
