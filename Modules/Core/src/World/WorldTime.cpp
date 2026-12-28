#include "Core/World/WorldTime.h"

void Game::World::WorldTime::update_world_time(float dt) {
	const float delta_time = dt * delta_time_scale;
	current_cycle_time += delta_time;

	if (current_cycle_time >= DAY_START_TIME && current_cycle_time <= DAY_END_TIME) is_daytime = true;
	else is_daytime = false;
}

float Game::World::WorldTime::get_global_light_value() const {
	return global_light_value;
}

bool Game::World::WorldTime::is_now_daytime() const {
	return is_daytime;
}

void Game::World::WorldTime::set_world_time(float time_in_minutes) {
	if (time_in_minutes > WHOLE_CYCLE_TIME || time_in_minutes < 0.0f) return;
	current_cycle_time = time_in_minutes;

	if (current_cycle_time >= DAY_START_TIME && current_cycle_time <= DAY_END_TIME) is_daytime = true;
	else is_daytime = false;
}

void Game::World::WorldTime::set_world_time(float hours, float minutes) {
	if (hours > 24.0f || minutes > 60.0f || hours < 0.0f || minutes < 0.0f) return;
	current_cycle_time = hours * 60.0f + minutes;

	if (current_cycle_time >= DAY_START_TIME && current_cycle_time <= DAY_END_TIME) is_daytime = true;
	else is_daytime = false;
}