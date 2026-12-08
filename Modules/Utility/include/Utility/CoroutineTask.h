#pragma once
#include <coroutine>
#include <exception>
#include <utility>
#include <memory>

namespace Engine::Util {
    struct CoroutineTask {
    public:
        struct promise_type {
        public:
            CoroutineTask get_return_object() {
                return CoroutineTask{ std::coroutine_handle<promise_type>::from_promise(*this) };
            }
            std::suspend_never initial_suspend() noexcept { return {}; }
            std::suspend_always final_suspend() noexcept { return {}; }
            void return_void() noexcept {}
            void unhandled_exception() { std::terminate(); }
        public:
            std::shared_ptr<bool> alive = std::make_shared<bool>(true);
        };
    public:
        CoroutineTask() noexcept = default;
        explicit CoroutineTask(std::coroutine_handle<promise_type> h) noexcept : handle(h) {}

        CoroutineTask(const CoroutineTask&) = delete;
        CoroutineTask& operator=(const CoroutineTask&) = delete;

        CoroutineTask(CoroutineTask&& other) noexcept : handle(std::exchange(other.handle, {})) {}
        CoroutineTask& operator=(CoroutineTask&& other) noexcept {
            if (this != &other) {
                reset();
                handle = std::exchange(other.handle, {});
            }
            return *this;
        }

        ~CoroutineTask() {
            reset();
        }

        void reset() noexcept {
            if (handle) {
                if (handle.promise().alive) {
                    *handle.promise().alive = false;
                }
                handle.destroy();
                handle = {};
            }
        }

        bool done() const noexcept {
            return !handle || handle.done();
        }

        void resume() const {
            if (handle && !handle.done()) {
                handle.resume();
            }
        }
    public:
        std::coroutine_handle<promise_type> handle{};
    };
}