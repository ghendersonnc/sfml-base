#pragma once
#include <vector>

#include <SFML/Graphics.hpp>

#include <sfml-game/enemy.h>
#include <sfml-game/entity.h>

namespace SfmlBase {
	class Game {
	public:
		Game();
	private:
		bool running_;
		sf::RenderWindow window_;
		sf::Texture atlas_;
		std::vector<std::unique_ptr<Entity>> entities_;

		void poll_events(const std::optional<sf::Event>& event, const sf::Window& window);
		static void fix_glyphs();
	};
}