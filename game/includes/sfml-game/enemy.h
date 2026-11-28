#pragma once
#include "SFML/Graphics.hpp"

#include <tuple>
namespace SfmlBase {
	class Enemy {
	public:
		inline static int enemy_count = 0;
		sf::Sprite sprite;
		sf::Vector2f world_position;
		sf::FloatRect hitbox;

		explicit Enemy(const sf::Texture& atlas, const sf::IntRect rect);
		~Enemy();

		void draw(sf::RenderWindow& window) const;
		void move();

	private:
		sf::CircleShape position_point_;
		sf::RectangleShape hitbox_shape_;
	};
}
