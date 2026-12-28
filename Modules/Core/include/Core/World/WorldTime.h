#pragma once

namespace Game::World {
	// 1 in-game minute is 1 real second
	class WorldTime {
	public:
		static WorldTime& Instance() {
			static WorldTime t;
			return t;
		}
		void update_world_time(float dt);
		float get_global_light_value() const;
		bool is_now_daytime() const;

		void set_world_time(float time_in_minutes);
		void set_world_time(float hours, float minutes);
	private:
		const double WHOLE_CYCLE_TIME = 24.0f * 60.0f; // 24 minutes
		const double DAY_TIME = 14.0f * 60.0f; // 14 minutes
		const double NIGHT_TIME = WHOLE_CYCLE_TIME - DAY_TIME;
		
		const double DAY_START_TIME = 6.5f * 60.0f; // starts at 6:30
		const double DAY_END_TIME = DAY_START_TIME + DAY_TIME;

		float global_light_value = 1.0; // [min, 1.0f]
		float global_light_min_value = 0.1f;

		double current_cycle_time = 0.0;
		float delta_time_scale = 1.0f; //delta time speed multiplier
		bool is_daytime = true;
	};
}