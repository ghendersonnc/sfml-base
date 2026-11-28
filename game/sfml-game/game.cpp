#include <sfml-game/game.h>

#include <spdlog/spdlog.h>

SfmlBase::Game::Game() {
	running_ = true;
	spdlog::info("Creating SFML Window");
	window_.create(sf::VideoMode({ 1440,810 }), "yoyo!");
	window_.setFramerateLimit(60);

	const auto window_size = static_cast<sf::Vector2f>(window_.getSize());

	spdlog::info("Loading texture atlas");
	if (!atlas_.loadFromFile(RESOURCE_PATH "dungeon_sheet.png")) {
		spdlog::error("Could not texture atlas at location " RESOURCE_PATH "dungeon_sheet.png");
	}

	enemies_.emplace_back(atlas_, sf::IntRect({ 20 * 16, 7 * 16 }, { 16, 16 }));


	sf::View view(sf::FloatRect({ 0.f, 0.f }, { (window_size.x / 4.0f), (window_size.y / 4.0f) }));
	window_.setView(view);


	spdlog::info("Game starting");
	while (window_.isOpen() && running_) {
		while (const std::optional event = window_.pollEvent()) {
			poll_events(event, window_);
		}

		window_.clear(sf::Color::Black);


		for (auto& enemy : enemies_) {
			enemy.draw(window_);
			enemy.move();
		}


		window_.display();

	}

	spdlog::info("Game has been quit");
	if (window_.isOpen()) {
		spdlog::info("Closing SFML Window");
		window_.close();
	}

}

void SfmlBase::Game::poll_events(const std::optional<sf::Event>& event, sf::Window& window) {
	if (event.has_value()) {
		if (event->is<sf::Event::Closed>()) {
			running_ = false;
		}
		else if (const auto* resized = event->getIf<sf::Event::Resized>()) {
			spdlog::info("Resized to x{} y{}", resized->size.x, resized->size.y);
		}
		else if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
			if (keyPressed->scancode == sf::Keyboard::Scancode::Escape) {
				running_ = false;
			}
		}
	}

}

