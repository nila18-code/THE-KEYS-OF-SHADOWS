#pragma once

#include "game_state.h"
#include "save_system.h"

#include <GLFW/glfw3.h>

#include <functional>
#include <string>

namespace frontend_ui {

struct Context {
	GLFWwindow* window;
	game_state::Flow& flow;
	bool game_started;
	bool game_over;
	bool show_loading;
	bool victory;
	double victory_total_time;
	int victory_final_health;
	std::string& message;
	bool& show_minimap;
	int& cam_fov;
	int& cam_speed;
	int& cam_run_speed;
	float& mouse_sensitivity;
	float& displacement_intensity;
	float& ao_intensity;
	std::function<bool()> has_saved_game;
	std::function<bool(save_system::SavedGameData&)> read_saved_game;
	std::function<void(int, const save_system::SavedGameData*)> queue_level_load;
	std::function<void(bool)> return_to_main_menu;
	std::function<void()> give_up_current_run;
};

void render(Context& context);

} // namespace frontend_ui
