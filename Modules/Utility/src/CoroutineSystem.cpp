#include "Utility/CoroutineSystem.h"
#include "Utility/TimeManager.h"

void Engine::Util::CoroutineSystem::update() {
    const float dt = TimeManager::deltaTime;

	// 1. Update wait tasks
	if (!wait_entries.empty()) {
        // Move active entries out before resuming so callbacks/resumptions can safely add new timers without invalidating iteration.
        std::vector<WaitEntry> active = std::move(wait_entries);
        wait_entries.clear();

        for (auto& entry : active) {
            if (!entry.alive || !*entry.alive || !entry.handle || entry.handle.done()) {
                continue;
            }
            entry.remaining_time -= dt;
            if (entry.remaining_time <= 0.0f) {
                auto h = entry.handle;
                entry.handle = {};
                h.resume();
            }
            else {
                wait_entries.push_back(std::move(entry));
            }
        }
	}

    // 2. Update frame tasks
    if (!frame_entries.empty()) {
        std::vector<FrameEntry> active = std::move(frame_entries);
        frame_entries.clear();

        for (auto& entry : active) {
            if (!entry.alive || !*entry.alive || !entry.handle || entry.handle.done()) {
                continue;
            }
            entry.handle.resume();
            entry.handle = {};
        }
    }
}

void Engine::Util::CoroutineSystem::add_wait_task(float seconds, std::coroutine_handle<> h, std::shared_ptr<bool> alive) {
    if (!h || h.done() || seconds <= 0.0f) return;
    wait_entries.push_back(WaitEntry{ seconds, h, std::move(alive) });
}

void Engine::Util::CoroutineSystem::add_frame_task(std::coroutine_handle<> h, std::shared_ptr<bool> alive) {
    if (!h || h.done()) return;
    frame_entries.push_back(FrameEntry{ h, std::move(alive) });
}