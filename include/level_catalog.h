#pragma once

#include <array>

namespace level_catalog {

struct LevelInfo {
	const char* title;
	const char* file_name;
	const char* map_path;
	int side_size;
	const char* summary;
};

const std::array<LevelInfo, 3>& all_levels() noexcept;
const LevelInfo* by_index(int index) noexcept;

} // namespace level_catalog
