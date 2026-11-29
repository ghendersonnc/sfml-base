#include <iostream>
#include <sfml-game/enemy.h>

SfmlBase::Enemy::Enemy(const sf::Texture& atlas, const sf::IntRect rect, const sf::Vector2f hitbox_size) : Entity(atlas, rect) {
	sprite.setTextureRect(rect);
	sprite.setPosition({ 50.f,50.f });
	const auto sprite_position = sprite.getPosition();

	position_point_.setPosition({ sprite_position.x + (8 - position_point_.getRadius()), sprite_position.y + (16 - position_point_.getRadius()) });
	position_point_.setFillColor(sf::Color::White);

	hitbox_shape_.setSize(hitbox_size);

	float hitbox_x_offset = (static_cast<float>(rect.size.x) - hitbox_size.x) / 2.0f;
	float hitbox_y_offset = static_cast<float>(rect.size.y) - hitbox_size.y;

	hitbox_shape_.setPosition({ sprite_position.x + hitbox_x_offset, sprite_position.y + hitbox_y_offset });
	hitbox_shape_.setFillColor(sf::Color::Transparent);
	hitbox_shape_.setOutlineColor(sf::Color::Red);
	hitbox_shape_.setOutlineThickness(.5f);

	sprite.setColor(sf::Color::White);
	world_position = sprite_position;
	enemy_count++;
}

SfmlBase::Enemy::~Enemy() {
	enemy_count--;
}

void SfmlBase::Enemy::draw(sf::RenderWindow& window) {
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
