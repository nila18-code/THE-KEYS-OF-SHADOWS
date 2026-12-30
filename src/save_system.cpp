#include "save_system.h"

#include "level_catalog.h"

#include <cmath>
#include <fstream>
#include <iomanip>
#include <algorithm>
#include <utility>

namespace save_system {
namespace {
constexpr int SAVE_VERSION = 1;
constexpr float MAX_STAMINA = 100.0f;
constexpr int MAX_SAVED_KEYS = 32;
constexpr double MAX_ELAPSED_SECONDS = 100000000.0;

bool read_candidate(std::istream& input, SavedGameData& candidate) {
	std::string signature;
	int version = 0;
	int key_count = 0;
	if (!(input >> signature >> version) || signature != "GLCRAWLER_SAVE" || version != SAVE_VERSION) return false;
	if (!(input >> candidate.level_index >> candidate.health >> candidate.stamina
		>> candidate.position_x >> candidate.position_y >> candidate.position_z
		>> candidate.yaw >> candidate.pitch >> candidate.elapsed_seconds >> key_count)) return false;
	if (key_count < 0 || key_count > MAX_SAVED_KEYS || !is_valid(candidate)) return false;

	candidate.collected_keys.resize(static_cast<std::size_t>(key_count));
	for (int& collected : candidate.collected_keys) {
		if (!(input >> collected) || (collected != 0 && collected != 1)) return false;
	}
	return true;
}
}

bool is_valid(const SavedGameData& state) noexcept {
	return level_catalog::by_index(state.level_index) != nullptr
		&& state.health >= 1 && state.health <= 100
		&& std::isfinite(state.stamina) && state.stamina >= 0.0f && state.stamina <= MAX_STAMINA
		&& std::isfinite(state.position_x) && std::abs(state.position_x) <= 200.0f
		&& std::isfinite(state.position_y) && state.position_y >= 0.0f && state.position_y <= 10.0f
		&& std::isfinite(state.position_z) && std::abs(state.position_z) <= 200.0f
		&& std::isfinite(state.yaw)
		&& std::isfinite(state.pitch) && state.pitch >= -89.0f && state.pitch <= 89.0f
		&& std::isfinite(state.elapsed_seconds) && state.elapsed_seconds >= 0.0
		&& state.elapsed_seconds <= MAX_ELAPSED_SECONDS;
}

Store::Store() : paths_{"bin/savegame.txt", "savegame.txt"} {}

Store::Store(std::vector<std::string> paths) : paths_(std::move(paths)) {}

bool Store::load(SavedGameData& result, std::string& message) const {
	for (const std::string& path : paths_) {
		std::ifstream input(path);
		if (!input) continue;
		SavedGameData candidate;
		if (!read_candidate(input, candidate)) continue;
		result = std::move(candidate);
		message.clear();
		return true;
	}
	message = "No valid save file was found.";
	return false;
}

bool Store::save(const SavedGameData& state, std::string& message) const {
	const bool valid_key_flags = std::all_of(state.collected_keys.begin(), state.collected_keys.end(),
		[](int collected) { return collected == 0 || collected == 1; });
	if (!is_valid(state) || state.collected_keys.size() > MAX_SAVED_KEYS || !valid_key_flags) {
		message = "The game state is not valid for saving.";
		return false;
	}

	for (const std::string& path : paths_) {
		std::ofstream output(path, std::ios::trunc);
		if (!output) continue;
		output << "GLCRAWLER_SAVE " << SAVE_VERSION << '\n' << std::setprecision(9)
			<< state.level_index << ' ' << state.health << ' ' << state.stamina << ' '
			<< state.position_x << ' ' << state.position_y << ' ' << state.position_z << ' '
			<< state.yaw << ' ' << state.pitch << ' ' << std::setprecision(17)
			<< state.elapsed_seconds << ' ' << state.collected_keys.size() << '\n';
		for (int collected : state.collected_keys) output << collected << ' ';
		output << '\n';
		output.flush();
		if (output) {
			message = "Progress saved.";
			return true;
		}
	}
	message = "Could not write the save file in the current folder.";
	return false;
}

} // namespace save_system
