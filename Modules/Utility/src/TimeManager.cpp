#include "Utility/TimeManager.h"

Engine::Util::TimeManager::TimeManager() {
	previous_time = std::chrono::steady_clock::now();
}

Engine::Util::TimeManager::~TimeManager() {

}

void Engine::Util::TimeManager::update() {
	//delta time
	current_time = std::chrono::steady_clock::now();
	deltaTime = std::chrono::duration<float>(current_time - previous_time).count();
	previous_time = current_time;

	//fps
	game_delta_Time += deltaTime;
	FPS_counter++;
	if (game_delta_Time >= 1.0) {
		game_delta_Time = 0.f;
		current_FPS = FPS_counter;
		FPS_counter = 0;
	}

	deltaTime *= deltaTimeScale;
}

int Engine::Util::TimeManager::get_current_FPS() const {
	return current_FPS;
}