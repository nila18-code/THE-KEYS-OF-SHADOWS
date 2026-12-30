#pragma once

#include <string>

namespace objective_feedback {

std::string key_collection_message(int collected, int required);
std::string exit_hint(int collected, int required);

} // namespace objective_feedback
