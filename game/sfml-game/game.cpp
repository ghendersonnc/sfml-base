
#include <spdlog/spdlog.h>
#include <imgui.h>
#include <imgui-SFML.h>

#include <sfml-game/game.h>
#include <sfml-game/imgui-windows.h>
#include "sfml-game/player.h"

SfmlBase::Game::Game() {
	running_ = true;
	spdlog::info("Creating SFML Window");
	window_.create(sf::VideoMode({ 1440,810 }), "SFML GAME :)");
	window_.setFramerateLimit(60);

	const auto window_size = static_cast<sf::Vector2f>(window_.getSize());

	spdlog::info("Loading texture atlas");
	if (!atlas_.loadFromFile(RESOURCE_PATH "dungeon_sheet.png")) {
		spdlog::error("Could not texture atlas at location " RESOURCE_PATH "dungeon_sheet.png");
	}

	
	entities_.emplace_back(std::make_unique<Enemy>(atlas_, sf::IntRect({ 20 * 16, 7 * 16 }, { 16, 16 }), sf::Vector2f{ 12.0f, 16.0f }));
	entities_.emplace_back(std::make_unique<Player>(atlas_, sf::IntRect({ 19 * 16, 7 * 16 }, { 16, 16 })));


	sf::View view(sf::FloatRect({ 0.f, 0.f }, { (window_size.x / 4.0f), (window_size.y / 4.0f) }));
	window_.setView(view);

	if (!ImGui::SFML::Init(window_)) {
		spdlog::warn("Imgui was not initialized");
	}

	fix_glyphs();

	sf::Clock delta_clock;
	spdlog::info("Game starting");
	while (window_.isOpen() && running_) {
		while (const std::optional event = window_.pollEvent()) {
			poll_events(event, window_);
		}

		const auto cursor_position = sf::Mouse::getPosition(window_);
		ImGui::SFML::Update(window_, delta_clock.restart());
		
		ImguiWindows::input_dialog(cursor_position);

		window_.clear(sf::Color::Black);
		for (const auto& entity : entities_) {
			entity->draw(window_);
		}


		ImGui::SFML::Render(window_);
		window_.display();

	}
	ImGui::SFML::Shutdown(window_);
	spdlog::info("Game has been quit");
	if (window_.isOpen()) {
		spdlog::info("Closing SFML Window");
		window_.close();
	}

}

void SfmlBase::Game::poll_events(const std::optional<sf::Event>& event, const sf::Window& window) {

	if (event.has_value()) {
		ImGui::SFML::ProcessEvent(window, *event);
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

void SfmlBase::Game::fix_glyphs() {
	// Fix for Using ImGui 1.93 with SFML 3.1.
	// It pre-bakes ASCII characters, other characters will still corrupt when changed throughout the program loop
	if (ImFont* font = ImGui::GetIO().Fonts->AddFontDefault()) {
		if (ImFontBaked* baked = font->GetFontBaked(font->LegacySize)) {
			for (ImWchar c = 0x20; c <= 0x7E; ++c) {
				baked->FindGlyph(c);
			}
		}
	}
}

