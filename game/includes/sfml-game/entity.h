#pragma once 

#include <SFML/Graphics.hpp>

namespace SfmlBase {
	class Entity {
	public:
		inline static int entity_count = 0;
		sf::Sprite sprite;
		sf::Vector2f world_position;
		sf::FloatRect hitbox;

		Entity(const sf::Texture& atlas, const sf::IntRect rect, sf::Vector2f hitbox_size);
		Entity(const sf::Texture& atlas, const sf::IntRect rect);
		virtual ~Entity();
		virtual void draw(sf::RenderWindow& window) = 0;

	protected:
		sf::CircleShape position_point_;
		sf::RectangleShape hitbox_shape_;
	};
}