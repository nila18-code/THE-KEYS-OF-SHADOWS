#pragma once

namespace game_state {

enum class EndingState {
	Playing,
	DoorOpening,
	PortalAppearing,
	CameraMoving,
	FadeOut,
	VictoryScreen,
	DefeatScreen
};

enum class Screen {
	MainMenu,
	LevelSelect,
	Instructions,
	Settings,
	Playing,
	Paused,
	Victory,
	GameOver
};

class Flow {
public:
	Screen screen() const noexcept { return screen_; }
	EndingState ending() const noexcept { return ending_; }
	Screen settings_return() const noexcept { return settings_return_; }
	Screen instructions_return() const noexcept { return instructions_return_; }

	void show_main_menu() noexcept { screen_ = Screen::MainMenu; }
	void start_game() noexcept { screen_ = Screen::Playing; ending_ = EndingState::Playing; }
	void show_level_selection() noexcept { screen_ = Screen::LevelSelect; }
	void open_settings(Screen return_to) noexcept { settings_return_ = return_to; screen_ = Screen::Settings; }
	void back_from_settings() noexcept { screen_ = settings_return_; }
	void open_instructions(Screen return_to) noexcept { instructions_return_ = return_to; screen_ = Screen::Instructions; }
	void back_from_instructions() noexcept { screen_ = instructions_return_; }
	void pause() noexcept { if (screen_ == Screen::Playing) screen_ = Screen::Paused; }
	void resume() noexcept { if (screen_ == Screen::Paused) screen_ = Screen::Playing; }
	void set_ending(EndingState ending) noexcept;
	void reset_ending() noexcept { ending_ = EndingState::Playing; }

private:
	Screen screen_ = Screen::MainMenu;
	Screen settings_return_ = Screen::MainMenu;
	Screen instructions_return_ = Screen::MainMenu;
	EndingState ending_ = EndingState::Playing;
};

} // namespace game_state
