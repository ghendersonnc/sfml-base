#pragma once
#include <SFML/Graphics.hpp>

namespace SfmlBase {
	class ImguiWindows {
	public:
		static void input_dialog(const sf::Vector2i& cursor_position);
	};
}