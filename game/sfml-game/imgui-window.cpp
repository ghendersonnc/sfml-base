#include "sfml-game/imgui-windows.h"
#include <imgui.h>

#include "sfml-game/entity.h"

void SfmlBase::ImguiWindows::input_dialog(const sf::Vector2i& cursor_position) {
	ImGui::Begin("Info");

	if (cursor_position.x > 1440 || cursor_position.x < 0 || cursor_position.y > 810 || cursor_position.y < 0) {
		ImGui::Text("Mouse Position: <OUT_OF_BOUNDS>");
	}
	else {
		ImGui::Text("Mouse Position: x%d y%d", std::max(0, std::min(1440, cursor_position.x)), std::max(0, std::min(810, cursor_position.y)));
	}

	ImGui::Text("Entities: %d", Entity::entity_count);

	ImGui::End();
}
