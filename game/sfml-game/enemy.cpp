#include <iostream>
#include <sfml-game/enemy.h>

SfmlBase::Enemy::Enemy(const sf::Texture& atlas, const sf::IntRect rect) : Entity(atlas, rect) {
	enemy_count++;
}

SfmlBase::Enemy::~Enemy() {
	enemy_count--;
}

void SfmlBase::Enemy::draw(sf::RenderWindow& window) const {
	window.draw(sprite);
	window.draw(hitbox_shape_);
	window.draw(position_point_);
}

void SfmlBase::Enemy::move() {
	auto last_position = sprite.getPosition();

	sprite.setPosition({ (last_position.x + 1.0f), last_position.y });
	const auto sprite_position = sprite.getPosition();
	position_point_.setPosition({ sprite_position.x + (8 - position_point_.getRadius()), sprite_position.y + (16 - position_point_.getRadius()) });
	hitbox_shape_.setPosition(sprite_position);
}
