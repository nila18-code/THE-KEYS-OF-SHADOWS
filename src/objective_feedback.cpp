#include "objective_feedback.h"

#include <algorithm>

namespace objective_feedback {

std::string key_collection_message(int collected, int required) {
	collected = std::clamp(collected, 0, required);
	if (collected >= required) return "All required keys are found. The exit portal is ready.";
	return "Key recovered: " + std::to_string(collected) + "/" + std::to_string(required);
}

std::string exit_hint(int collected, int required) {
	const int remaining = std::max(0, required - collected);
	if (remaining == 0) return "The portal is ready. Approach the marked exit.";
	return "Exit sealed: find " + std::to_string(remaining) + (remaining == 1 ? " more key." : " more keys.");
}

} // namespace objective_feedback
