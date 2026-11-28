#pragma once
#include <vector>

#include <SFML/Graphics.hpp>

#include <sfml-game/enemy.h>

namespace SfmlBase {
	class Game {
	public:
		Game();
	private:
		bool running_;
		sf::RenderWindow window_;
		sf::Texture atlas_;
		std::vector<Enemy> enemies_;

		void poll_events(const std::optional<sf::Event>& event, const sf::Window& window);
	};
}