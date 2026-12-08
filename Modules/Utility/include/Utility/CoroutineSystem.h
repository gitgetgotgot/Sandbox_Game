#pragma once
#include <coroutine>
#include <vector>
#include <memory>

namespace Engine::Util {
    class CoroutineSystem {
    public:
        struct WaitEntry {
            float remaining_time = 0.0f; // count in seconds
            std::coroutine_handle<> handle{};
            std::shared_ptr<bool> alive;
        };
        struct FrameEntry {
            std::coroutine_handle<> handle{};
            std::shared_ptr<bool> alive;
        };
    public:
        static CoroutineSystem& Instance() {
            static CoroutineSystem sys;
            return sys;
        }
        void update();
        void add_wait_task(float seconds, std::coroutine_handle<> h, std::shared_ptr<bool> alive);
        void add_frame_task(std::coroutine_handle<> h, std::shared_ptr<bool> alive);
    private:
        std::vector<WaitEntry> wait_entries;
        std::vector<FrameEntry> frame_entries;
    };
}