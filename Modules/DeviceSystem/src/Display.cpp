#include "DeviceSystem/Display.h"
#define GLFW_INCLUDE_NONE //don't use old OpenGL headers
#include <GLFW/glfw3.h>
#include <Utility/Logger.h>
#include <Rendering/RHI/Renderer.h>

bool DisplayController::setup_monitor_video_modes() {
    primary_monitor = glfwGetPrimaryMonitor();
    if (!primary_monitor) {
        Engine::Util::Logger::Log("Can't find primary monitor");
        return false;
    }
    modes = glfwGetVideoModes(primary_monitor, &modes_count);
    if (!modes || modes_count <= 0) {
        Engine::Util::Logger::Log("Can't load monitor video modes");
        return false;
    }

    video_modes.clear();
    video_modes.emplace_back();
    for (int i = 0; i < modes_count; i++) {
        const GLFWvidmode& mode = modes[i];
        if (mode.redBits < 8 || mode.greenBits < 8 || mode.blueBits < 8) {
            continue;
        }
        DisplayVideoMode& last_mode = video_modes.back();
        if (last_mode.width == mode.width && last_mode.height == mode.height && last_mode.max_refresh_rate < mode.refreshRate) {
            last_mode.max_refresh_rate = mode.refreshRate;
            last_mode.video_mode_index = i;
        }
        else {
            video_modes.emplace_back(DisplayVideoMode{ mode.width, mode.height, mode.refreshRate, i });
        }
    }
    video_modes.erase(video_modes.begin());
    if (video_modes.empty()) {
        Engine::Util::Logger::Log("No supported monitor video modes");
        return false;
    }
    current_video_mode = 0;

    return true;
}

void DisplayController::update_resolution_callback(int width, int height) {
    this->height = height;
    this->width = width;
    ratio = height > 0 ? static_cast<float>(width) / static_cast<float>(height) : 0.0f;
    double_x_ratio = ratio > 0.0f ? 1.0f / (2.0f * ratio) : 0.0f;
}

void DisplayController::toggle_fullscreen(bool state) {
    if (is_fullscreen == state) return;
    is_fullscreen = state;
    const GLFWvidmode& mode = modes[video_modes[current_video_mode].video_mode_index];

    if (is_fullscreen) {
        // Switch to full screen
        glfwSetWindowMonitor(window, primary_monitor, 0, 0, mode.width, mode.height, mode.refreshRate);
    }
    else {
        // Switch to windowed mode
        glfwSetWindowMonitor(window, nullptr, 100, 100, mode.width, mode.height, mode.refreshRate);
    }
}

void DisplayController::change_present_mode() {
    if (present_mode == DisplayPresentMode::Immediate) present_mode = DisplayPresentMode::Double;
    else if (present_mode == DisplayPresentMode::Double) present_mode = DisplayPresentMode::Triple;
    else present_mode = DisplayPresentMode::Immediate;

    Engine::Graphics::Renderer::instance->on_window_resize(width, height, static_cast<uint8_t>(present_mode));

    // only used for OpenGL
    glfwSwapInterval(present_mode == DisplayPresentMode::Double ? 1 : 0);
}

void DisplayController::change_resolution(bool next) {
    if (video_modes.empty()) return;
    if (next) {
        current_video_mode++;
        if (current_video_mode == video_modes.size()) {
            current_video_mode = 0;
        }
    }
    else {
        current_video_mode--;
        if (current_video_mode < 0) {
            current_video_mode = video_modes.size() - 1;
        }
    }

    const GLFWvidmode& mode = modes[video_modes[current_video_mode].video_mode_index];
    if (is_fullscreen)
        glfwSetWindowMonitor(window, primary_monitor, 0, 0, mode.width, mode.height, mode.refreshRate);
    else
        glfwSetWindowMonitor(window, nullptr, 100, 100, mode.width, mode.height, mode.refreshRate);
}

void DisplayController::change_resolution(uint32_t width, uint32_t height) {
    uint32_t size = video_modes.size();
    for (uint32_t index = 0; index < size; ++index) {
        DisplayVideoMode& res = video_modes[index];
        if (res.width == width && res.height == height) {
            current_video_mode = index;
            const GLFWvidmode& mode = modes[video_modes[current_video_mode].video_mode_index];
            if (is_fullscreen)
                glfwSetWindowMonitor(window, primary_monitor, 0, 0, mode.width, mode.height, mode.refreshRate);
            else
                glfwSetWindowMonitor(window, nullptr, 100, 100, mode.width, mode.height, mode.refreshRate);
            break;
        }
    }
}