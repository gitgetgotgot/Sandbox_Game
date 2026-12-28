#pragma once
#include <chrono>

namespace Engine::Util {
	class TimeManager {
	public:
		static TimeManager& Instance() {
			static TimeManager mgr;
			return mgr;
		}
		void update();
		int get_current_FPS() const;
		inline static float deltaTime = 0.0f;
		inline static float deltaTimeScale = 1.0f;
	private:
		TimeManager();
		~TimeManager();
		float game_delta_Time = 0.f;
		int FPS_counter = 0;
		int current_FPS = 0;
		std::chrono::steady_clock::time_point previous_time;
		std::chrono::steady_clock::time_point current_time;
	};
}