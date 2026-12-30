#include "level_catalog.h"
#include "game_state.h"
#include "objective_feedback.h"
#include "save_system.h"

#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

namespace {
int fail(const char* message) {
	std::cerr << "FAILED: " << message << '\n';
	return 1;
}

bool map_has_expected_contents(const level_catalog::LevelInfo& level) {
	std::ifstream input(level.map_path);
	if (!input) return false;
	std::string line;
	for (int row = 0; row < level.side_size; ++row) {
		if (!std::getline(input, line)) return false;
		std::stringstream cells(line);
		std::string cell;
		int count = 0;
		while (std::getline(cells, cell, ',')) {
			if (cell != "0" && cell != "1") return false;
			++count;
		}
		if (count != level.side_size) return false;
	}
	int keys = 0;
	int exits = 0;
	while (std::getline(input, line)) {
		if (!line.empty() && line[0] == 'k' && line.size() > 1 && line[1] == ',') ++keys;
		if (!line.empty() && line[0] == 'x' && line.size() > 1 && line[1] == ',') ++exits;
	}
	return keys == 3 && exits == 1;
}
}

int main() {
	if (level_catalog::all_levels().size() != 3) return fail("the catalog contains three maps");
	if (level_catalog::by_index(-1) != nullptr || level_catalog::by_index(3) != nullptr)
		return fail("invalid map indexes are rejected");
	for (int i = 0; i < 3; ++i) {
		const auto* level = level_catalog::by_index(i);
		if (level == nullptr || level->file_name == nullptr || level->map_path == nullptr || level->summary == nullptr)
			return fail("each map entry has a path and description");
		if (!map_has_expected_contents(*level)) return fail("each map contains a valid grid, three keys, and one exit");
	}
	game_state::Flow flow;
	flow.open_settings(game_state::Screen::MainMenu);
	if (flow.screen() != game_state::Screen::Settings) return fail("settings is a distinct game screen");
	flow.back_from_settings();
	if (flow.screen() != game_state::Screen::MainMenu) return fail("settings returns to its caller");
	flow.start_game();
	flow.pause();
	if (flow.screen() != game_state::Screen::Paused) return fail("pause changes the active game screen");
	flow.resume();
	if (flow.screen() != game_state::Screen::Playing) return fail("resume returns to gameplay");
	flow.set_ending(game_state::EndingState::VictoryScreen);
	if (flow.screen() != game_state::Screen::Victory) return fail("victory transitions to the victory screen");

	const auto nonce = std::chrono::steady_clock::now().time_since_epoch().count();
	const auto save_path = std::filesystem::temp_directory_path()
		/ ("the_keys_save_test_" + std::to_string(nonce) + ".txt");
	save_system::Store store({save_path.string()});
	save_system::SavedGameData original;
	original.level_index = 1;
	original.health = 73;
	original.stamina = 54.25f;
	original.position_x = -12.125f;
	original.position_y = 3.0f;
	original.position_z = 24.5f;
	original.yaw = 91.25f;
	original.pitch = -22.5f;
	original.elapsed_seconds = 1234.56789;
	original.collected_keys = {1, 0, 1};

	std::string message;
	if (!store.save(original, message)) return fail("save writes valid state");
	save_system::SavedGameData loaded;
	if (!store.load(loaded, message)) return fail("load reads saved state");
	if (loaded.level_index != original.level_index || loaded.health != original.health
		|| loaded.stamina != original.stamina || loaded.position_x != original.position_x
		|| loaded.position_y != original.position_y || loaded.position_z != original.position_z
		|| loaded.yaw != original.yaw || loaded.pitch != original.pitch
		|| loaded.elapsed_seconds != original.elapsed_seconds
		|| loaded.collected_keys != original.collected_keys)
		return fail("load restores every persisted player field");

	auto invalid = original;
	invalid.position_y = 11.0f;
	if (store.save(invalid, message)) return fail("out-of-range state is rejected");
	invalid = original;
	invalid.collected_keys[0] = 2;
	if (store.save(invalid, message)) return fail("invalid collected-key flags are rejected");
	{
		std::ofstream broken(save_path, std::ios::trunc);
		broken << "GLCRAWLER_SAVE 1\ninvalid\n";
	}
	if (store.load(loaded, message)) return fail("malformed save files are rejected");
	std::error_code remove_error;
	std::filesystem::remove(save_path, remove_error);
	if (remove_error) return fail("temporary save file is cleaned up");

	if (objective_feedback::key_collection_message(1, 3) != "Key recovered: 1/3")
		return fail("key pickup message reports progress");
	if (objective_feedback::key_collection_message(3, 3).find("portal is ready") == std::string::npos)
		return fail("last key indicates the portal objective");
	if (objective_feedback::exit_hint(2, 3) != "Exit sealed: find 1 more key.")
		return fail("locked exit explains the remaining objective");
	if (objective_feedback::exit_hint(3, 3) != "The portal is ready. Approach the marked exit.")
		return fail("unlocked exit explains the next action");

	std::cout << "All game logic checks passed.\n";
	return 0;
}
