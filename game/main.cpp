#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/spdlog.h>

#include <sfml-game/game.h>
int main() {
	const auto logger = spdlog::stdout_color_mt("Logger");
	spdlog::set_default_logger(logger);

	spdlog::info("Resources found at " RESOURCE_PATH);

	SfmlBase::Game game{};
}

