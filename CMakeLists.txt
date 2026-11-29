cmake_minimum_required(VERSION 3.28)

project(game)

set(CMAKE_CXX_STANDARD 20)

if(MSVC AND CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
	set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT
		"$<$<CONFIG:Debug>:EditAndContinue>$<$<CONFIG:RelWithDebInfo>:ProgramDatabase>")

	add_link_options("$<$<CONFIG:Debug>:/INCREMENTAL>")
endif()

find_package(fmt CONFIG REQUIRED)
find_package(SFML COMPONENTS Main Graphics Window Audio System CONFIG REQUIRED)
find_package(spdlog CONFIG REQUIRED)
find_package(imgui CONFIG REQUIRED)
find_package(ImGui-SFML CONFIG REQUIRED)


add_executable(${CMAKE_PROJECT_NAME})

target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
	"${CMAKE_CURRENT_SOURCE_DIR}/game/includes"

)


target_sources(${CMAKE_PROJECT_NAME} PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}/game/main.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/game/sfml-game/game.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/game/sfml-game/imgui-window.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/game/sfml-game/enemy.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/game/sfml-game/player.cpp
	${CMAKE_CURRENT_SOURCE_DIR}/game/sfml-game/entity.cpp
)

target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE RESOURCE_PATH="${CMAKE_CURRENT_SOURCE_DIR}/game/resources/")

target_link_libraries(game PRIVATE
	fmt::fmt
	spdlog::spdlog
	imgui::imgui
	ImGui-SFML::ImGui-SFML
	SFML::Audio
	SFML::Graphics
	SFML::Main
	SFML::System
	SFML::Window
)