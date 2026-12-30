#pragma once

#include <string>
#include <vector>

namespace save_system {

struct SavedGameData {
	int level_index = 0;
	int health = 100;
	float stamina = 100.0f;
	float position_x = -2.0f;
	float position_y = 3.0f;
	float position_z = -2.0f;
	float yaw = 0.0f;
	float pitch = 0.0f;
	double elapsed_seconds = 0.0;
	std::vector<int> collected_keys;
};

class Store {
public:
	Store();
	explicit Store(std::vector<std::string> paths);

	bool load(SavedGameData& result, std::string& message) const;
	bool save(const SavedGameData& state, std::string& message) const;

private:
	std::vector<std::string> paths_;
};

bool is_valid(const SavedGameData& state) noexcept;

} // namespace save_system
