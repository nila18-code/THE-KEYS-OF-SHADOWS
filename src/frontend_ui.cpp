#include "frontend_ui.h"

#include "level_catalog.h"

#include <imgui.h>

#include <cstdio>

namespace frontend_ui {
namespace {
void begin_panel(const char* name, float width, float height) {
	ImGuiIO& io = ImGui::GetIO();
	ImGui::GetBackgroundDrawList()->AddRectFilled(ImVec2(0.0f, 0.0f), io.DisplaySize, IM_COL32(3, 6, 12, 175));
	ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
	ImGui::SetNextWindowSize(ImVec2(width, height), ImGuiCond_Always);
	ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.035f, 0.055f, 0.09f, 0.97f));
	ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.72f, 0.52f, 0.24f, 0.9f));
	ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 12.0f);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(28.0f, 24.0f));
	ImGui::Begin(name, nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove
		| ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoScrollbar);
}

void end_panel() {
	ImGui::End();
	ImGui::PopStyleVar(2);
	ImGui::PopStyleColor(2);
}

void title(const char* text, const char* subtitle, bool center_on_display = false) {
	ImGui::SetWindowFontScale(1.65f);
	const ImVec2 size = ImGui::CalcTextSize(text);
	if (center_on_display) {
		ImVec2 cursor = ImGui::GetCursorScreenPos();
		cursor.x = (ImGui::GetIO().DisplaySize.x - size.x) * 0.5f;
		ImGui::SetCursorScreenPos(cursor);
	} else {
		ImGui::SetCursorPosX((ImGui::GetWindowWidth() - size.x) * 0.5f);
	}
	ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.96f, 0.78f, 0.42f, 1.0f));
	ImGui::TextUnformatted(text);
	ImGui::SetWindowFontScale(1.0f);
	ImGui::PopStyleColor();
	if (subtitle && subtitle[0]) {
		ImGui::Spacing();
		ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.71f, 0.77f, 0.86f, 1.0f));
		ImGui::TextWrapped("%s", subtitle);
		ImGui::PopStyleColor();
	}
	ImGui::Spacing();
	ImGui::Separator();
	ImGui::Spacing();
}

bool button(const char* label) {
	ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.12f, 0.19f, 0.29f, 1.0f));
	ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.22f, 0.33f, 0.45f, 1.0f));
	ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.35f, 0.27f, 0.14f, 1.0f));
	ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 7.0f);
	const bool clicked = ImGui::Button(label, ImVec2(-1.0f, 40.0f));
	ImGui::PopStyleVar();
	ImGui::PopStyleColor(3);
	ImGui::Spacing();
	return clicked;
}

void wrapped_bullet(const char* text) {
	ImGui::Bullet();
	ImGui::SameLine();
	ImGui::TextWrapped("%s", text);
}

void settings(Context& c) {
	begin_panel("Settings", 560.0f, 500.0f);
	title("SETTINGS", "Adjust the view and movement to suit your play style.");
	ImGui::SetNextItemWidth(280.0f);
	ImGui::SliderInt("Field of view", &c.cam_fov, 55, 100);
	ImGui::SetNextItemWidth(280.0f);
	ImGui::SliderInt("Walk speed", &c.cam_speed, 1, 10);
	ImGui::SetNextItemWidth(280.0f);
	ImGui::SliderInt("Sprint speed", &c.cam_run_speed, 2, 15);
	ImGui::SetNextItemWidth(280.0f);
	ImGui::SliderFloat("Mouse sensitivity", &c.mouse_sensitivity, 0.01f, 0.5f, "%.2f");
	ImGui::Checkbox("Show minimap", &c.show_minimap);
	ImGui::SetNextItemWidth(280.0f);
	ImGui::SliderFloat("Displacement intensity", &c.displacement_intensity, 0.0f, 2.0f, "%.2f");
	ImGui::SetNextItemWidth(280.0f);
	ImGui::SliderFloat("Ambient occlusion intensity", &c.ao_intensity, 0.0f, 2.0f, "%.2f");
	ImGui::Spacing();
	if (button("Restore defaults")) {
		c.cam_fov = 62;
		c.cam_speed = 3;
		c.cam_run_speed = 4;
		c.mouse_sensitivity = 0.1f;
		c.displacement_intensity = 1.0f;
		c.ao_intensity = 1.0f;
		c.show_minimap = true;
	}
	if (button("Back")) c.flow.back_from_settings();
	end_panel();
}

void main_menu(Context& c) {
	begin_panel("THE KEYS OF SHADOWS Main Menu", 470.0f, 550.0f);
	title("THE KEYS OF SHADOWS", "A first-person dungeon adventure", true);
	ImGui::TextWrapped("Explore a shadow-bound dungeon. Find the three keys in your chosen maze and unlock its exit portal.");
	ImGui::Spacing();
	if (button("New Game")) c.queue_level_load(0, nullptr);
	const bool can_continue = c.has_saved_game();
	if (button(can_continue ? "Continue" : "Continue (No Save)")) {
		save_system::SavedGameData saved;
		if (c.read_saved_game(saved)) c.queue_level_load(saved.level_index, &saved);
		else c.message = "No valid saved game was found. Start a new game first.";
	}
	if (button("Level Selection")) c.flow.show_level_selection();
	if (button("Settings")) c.flow.open_settings(game_state::Screen::MainMenu);
	if (button("Instructions / How to Play")) c.flow.open_instructions(game_state::Screen::MainMenu);
	if (button("Exit Game")) glfwSetWindowShouldClose(c.window, true);
	if (!can_continue) {
		ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.67f, 0.72f, 0.80f, 1.0f));
		ImGui::TextWrapped("Continue is unavailable until you save from the pause menu.");
		ImGui::PopStyleColor();
	}
	if (!c.message.empty()) {
		ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.96f, 0.78f, 0.42f, 1.0f));
		ImGui::TextWrapped("%s", c.message.c_str());
		ImGui::PopStyleColor();
	}
	end_panel();
}

void level_selection(Context& c) {
	begin_panel("Level Selection", 570.0f, 540.0f);
	title("LEVEL SELECTION", "Each map has a distinct maze, key layout, torch pattern, and exit location.");
	const auto& levels = level_catalog::all_levels();
	for (std::size_t i = 0; i < levels.size(); ++i) {
		char label[96];
		snprintf(label, sizeof(label), "%s  -  %s", levels[i].title, levels[i].file_name);
		if (button(label)) c.queue_level_load(static_cast<int>(i), nullptr);
		ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.76f, 0.80f, 0.86f, 1.0f));
		ImGui::TextWrapped("%s", levels[i].summary);
		ImGui::PopStyleColor();
		ImGui::Spacing();
	}
	if (button("Back to Main Menu")) c.flow.show_main_menu();
	end_panel();
}

void instructions(Context& c) {
	begin_panel("Instructions", 600.0f, 520.0f);
	title("HOW TO PLAY", "Explore the maze and recover the keys needed to open the exit.");
	ImGui::BulletText("W, A, S, D: move through the maze.");
	ImGui::BulletText("Mouse: look around.");
	ImGui::BulletText("Hold Left Shift while moving: sprint. Stamina recovers after a short pause.");
	ImGui::BulletText("Walk close to a key to collect it. No extra interaction key is required.");
	ImGui::BulletText("Find all three keys, then approach the marked exit to open its portal.");
	ImGui::BulletText("Press Escape to pause or resume; press F11 to toggle fullscreen.");
	ImGui::Spacing();
	ImGui::TextWrapped("The minimap marks uncollected keys and the exit. Each of the three maps uses different corridors and object locations.");
	ImGui::Spacing();
	if (ImGui::CollapsingHeader("Graphics concepts for presentation")) {
		ImGui::BeginChild("Graphics concept guide", ImVec2(0.0f, 150.0f), true, ImGuiWindowFlags_AlwaysVerticalScrollbar);
		wrapped_bullet("Portal primitives: GL_TRIANGLES, GL_TRIANGLE_FAN, GL_LINES, GL_LINE_LOOP, GL_LINE_STRIP and GL_TRIANGLE_STRIP are rendered in src/portal.cpp after all keys are collected and the exit is approached.");
		wrapped_bullet("GL_POINTS particles are drawn by ParticleSystem::render in src/particle_system.cpp; key pickup creates a visible burst.");
		wrapped_bullet("2D shapes and translation, rotation and scaling are visible in the HUD and transformed player marker in renderMinimap (src/GPO_proyecto_final.cpp).");
		wrapped_bullet("3D objects and model transforms are used by the maze, door, key and torch modules (src/door.cpp, src/key_module.cpp, src/torch_module.cpp).");
		wrapped_bullet("The portal floor rune draws a circle and the portal core is a triangle-strip sphere (src/portal.cpp).");
		wrapped_bullet("Torch/player lighting and dungeon/model texture mapping are implemented in src/lighting.cpp, src/GPO_proyecto_final.cpp and the model modules.");
		ImGui::EndChild();
	}
	if (button("Back")) c.flow.back_from_instructions();
	end_panel();
}

void pause_menu(Context& c) {
	begin_panel("Pause Menu", 460.0f, 510.0f);
	title("PAUSED", "Your progress stays here while the game is paused.");
	if (button("Resume")) c.flow.resume();
	if (button("Save and Return to Main Menu")) c.return_to_main_menu(true);
	if (button("Settings")) c.flow.open_settings(game_state::Screen::Paused);
	if (button("Instructions / How to Play")) c.flow.open_instructions(game_state::Screen::Paused);
	if (button("Give Up (Game Over)")) c.give_up_current_run();
	if (button("Exit Game")) glfwSetWindowShouldClose(c.window, true);
	end_panel();
}

void end_screen(Context& c) {
	ImGuiIO& io = ImGui::GetIO();
	ImGui::GetBackgroundDrawList()->AddRectFilled(ImVec2(0.0f, 0.0f), io.DisplaySize, IM_COL32(2, 4, 9, 210));
	const float panel_width = 500.0f;
	ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
	ImGui::SetNextWindowSize(ImVec2(panel_width, 420.0f), ImGuiCond_Always);
	ImGui::PushStyleColor(ImGuiCol_WindowBg, c.victory ? ImVec4(0.10f, 0.08f, 0.10f, 0.98f) : ImVec4(0.11f, 0.045f, 0.045f, 0.98f));
	ImGui::PushStyleColor(ImGuiCol_Border, c.victory ? ImVec4(0.78f, 0.59f, 0.26f, 1.0f) : ImVec4(0.75f, 0.24f, 0.20f, 1.0f));
	ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 12.0f);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(30.0f, 26.0f));
	ImGui::Begin(c.victory ? "Victory" : "Game Over", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings);
	const char* heading = c.victory ? "VICTORY" : "GAME OVER";
	ImGui::SetWindowFontScale(2.0f);
	const ImVec2 title_size = ImGui::CalcTextSize(heading);
	ImGui::SetCursorPosX((panel_width - title_size.x) * 0.5f);
	ImGui::PushStyleColor(ImGuiCol_Text, c.victory ? ImVec4(1.0f, 0.82f, 0.43f, 1.0f) : ImVec4(0.95f, 0.35f, 0.30f, 1.0f));
	ImGui::TextUnformatted(heading);
	ImGui::SetWindowFontScale(1.0f);
	ImGui::PopStyleColor();
	ImGui::Spacing();
	ImGui::Separator();
	ImGui::Spacing();
	ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.83f, 0.85f, 0.89f, 1.0f));
	if (c.victory) {
		ImGui::TextWrapped("You found the way out of the dungeon. Well done!");
		ImGui::Spacing();
		ImGui::Text("Completion time: %.1f seconds", c.victory_total_time);
		ImGui::Text("Health remaining: %d / 100", c.victory_final_health);
	} else {
		ImGui::TextWrapped("This run has ended. Take a breath and try again.");
	}
	ImGui::PopStyleColor();
	ImGui::Spacing();
	if (button("New Game")) c.queue_level_load(0, nullptr);
	if (button("Main Menu")) c.return_to_main_menu(false);
	if (button("Exit Game")) glfwSetWindowShouldClose(c.window, true);
	ImGui::End();
	ImGui::PopStyleVar(2);
	ImGui::PopStyleColor(2);
}
}

void render(Context& context) {
	if (context.game_over && context.game_started && !context.show_loading) {
		end_screen(context);
		return;
	}
	switch (context.flow.screen()) {
		case game_state::Screen::MainMenu: main_menu(context); break;
		case game_state::Screen::LevelSelect: level_selection(context); break;
		case game_state::Screen::Instructions: instructions(context); break;
		case game_state::Screen::Settings: settings(context); break;
		case game_state::Screen::Paused: pause_menu(context); break;
		case game_state::Screen::Playing:
		case game_state::Screen::Victory:
		case game_state::Screen::GameOver:
			break;
	}
}

} // namespace frontend_ui
