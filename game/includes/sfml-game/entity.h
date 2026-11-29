#pragma once 

#include <SFML/Graphics.hpp>

namespace SfmlBase {
	class Entity {
	public:
		inline static int entity_count = 0;
		sf::Sprite sprite;
		sf::Vector2f world_position;
		sf::FloatRect hitbox;

		Entity(const sf::Texture& atlas, const sf::IntRect rect);
		~Entity();
	protected:
		sf::CircleShape position_point_;
		sf::RectangleShape hitbox_shape_;
	};
}