#include "game_state.h"

namespace game_state {

void Flow::set_ending(EndingState ending) noexcept {
	ending_ = ending;
	if (ending == EndingState::VictoryScreen) screen_ = Screen::Victory;
	else if (ending == EndingState::DefeatScreen) screen_ = Screen::GameOver;
}

} // namespace game_state
