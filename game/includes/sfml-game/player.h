#pragma once
#include "sfml-game/entity.h"

namespace SfmlBase {
	class Player : public Entity {
	public:
		Player(const sf::Texture& atlas, sf::IntRect rect);
		~Player() override;

		void draw(sf::RenderWindow& window) override;
		void move();
	private:

	};
}
