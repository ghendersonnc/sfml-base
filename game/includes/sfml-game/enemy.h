#pragma once
#include "SFML/Graphics.hpp"

#include "sfml-game/entity.h"

namespace SfmlBase {
	class Enemy : public Entity {
	public:
		inline static int enemy_count = 0;
		
		Enemy(const sf::Texture& atlas, sf::IntRect rect, sf::Vector2f hitbox_size);
		~Enemy() override;

		void draw(sf::RenderWindow& window) override;
		void move();

	private:
		
	};
}
