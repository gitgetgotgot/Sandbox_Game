#pragma once
#include "Utility/CoroutineSystem.h"
#include "Utility/CoroutineTask.h"

namespace Engine::Util {
    struct WaitForSeconds {
    public:
        WaitForSeconds(float seconds) : seconds{ seconds } {}
        bool await_ready() const noexcept {
            return seconds <= 0.0f;
        }
        void await_suspend(std::coroutine_handle<CoroutineTask::promise_type> h) const {
            CoroutineSystem::Instance().add_wait_task(seconds, h, h.promise().alive);
        }
        void await_resume() const noexcept {}
    public:
        float seconds = 0.0f;
    };

    struct WaitForFrame {
        bool await_ready() const noexcept {
            return false;
        }
        void await_suspend(std::coroutine_handle<CoroutineTask::promise_type> h) const {
            CoroutineSystem::Instance().add_frame_task(h, h.promise().alive);
        }
        void await_resume() const noexcept {}
    };
}