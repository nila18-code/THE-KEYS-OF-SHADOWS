#include "level_catalog.h"

namespace level_catalog {
namespace {
constexpr std::array<LevelInfo, 3> levels = {{
	{"Map 1", "maze_map.txt", "bin/data/maze_map.txt", 15,
		"A winding maze with three keys and an exit near the north-central edge."},
	{"Map 2", "maze_map_2.txt", "bin/data/maze_map_2.txt", 15,
		"Long corridors place the exit near the eastern edge of this layout."},
	{"Map 3", "maze_map_3.txt", "bin/data/maze_map_3.txt", 15,
		"A branching route leads to an exit in the southeast corner."}
}};
}

const std::array<LevelInfo, 3>& all_levels() noexcept {
	return levels;
}

const LevelInfo* by_index(int index) noexcept {
	if (index < 0 || index >= static_cast<int>(levels.size())) return nullptr;
	return &levels[static_cast<std::size_t>(index)];
}

} // namespace level_catalog
