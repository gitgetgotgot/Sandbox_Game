#include "Core/GameCore.h"
#include "Core/ResourceLoader.h"
#include "Core/SettingsManager.h"
#include "Core/World/WorldManager.h"
#include "Core/System/EntitySystem.h"
#include "Core/MainMenuUI/MenuUIController.h"
#include "Core/GameUI/GameUIController.h"
#include "Core/Player/Inventory.h"
#include "Core/Player/ConsoleController.h"

#include <Rendering/RHI/Renderer.h>
#include <UI/UI_System.h>
#include <Audio/AudioSystem.h>
#include <Resources/TextureArrayMgr.h>
#include <DeviceSystem/DeviceContext.h>
#include <Utility/TimeManager.h>
#include <Utility/CoroutineSystem.h>
#include <Utility/Logger.h>

#include <print>

GameEngine::~GameEngine() {
	uninit();
}

bool GameEngine::update() {
	Engine::Util::TimeManager::Instance().update();
	Engine::Util::CoroutineSystem::Instance().update();

	DeviceContext::mouse.get_mouse_ortho_coords(
		DeviceContext::display.width, DeviceContext::display.height, DeviceContext::display.ratio
	);

	if (DeviceContext::should_exit()) return 0;

	std::error_code ec;
	Engine::Graphics::Renderer::instance->wait_for_frame_slot(ec); //wait before current frame is rendered, then update dynamic buffers

	(this->*update_proc)();

	return 1;
}

void GameEngine::render() {
	std::error_code ec;

	rebind_dirty_tex_arrays();

	if (DeviceContext::display.width == 0 || DeviceContext::display.height == 0) return;

	Engine::Graphics::Renderer::instance->start_frame(ec);
	if (ec) {
		// process error and don't render new frame (should probably exit application if fatal error occurs)
		return;
	}
	Engine::Graphics::Renderer::instance->set_viewport(0, 0, DeviceContext::display.width, DeviceContext::display.height);
	Engine::Graphics::Renderer::instance->set_scissor_rect(0, 0, DeviceContext::display.width, DeviceContext::display.height);

	Engine::Graphics::Renderer::instance->clear(0.0, 0.0, 0.0);

	if (game_render_state == Game_State::inGame) {
		WorldManager::Instance().render(Engine::Graphics::Renderer::instance);
	}

	Engine::UI::UI_System::Instance().render(Engine::Graphics::Renderer::instance);

	DeviceContext::present_frame(ec);
	if (ec) {
		// process error (should probably exit application if fatal error occurs)
	}
}

bool GameEngine::init() {
	srand(time(NULL));
	bool ok = true;

	ok = SettingsManager::Instance().load_config();
	if (ok) ok = init_MainWindow();
	if (ok) ok = init_GraphicsAPI();
	if (ok) ok = init_input();
	if (ok) ok = init_main_resources();
	if (!ok) {
		std::print("FATAL ERRORS OCCURED:\n");
		for (const auto& err : Engine::Util::Logger::Get_Logs()) {
			std::print("Error: {}\n", err);
		}
	}
	return ok;
}

void GameEngine::main_loop() {
	while (!DeviceContext::main_window_should_close()) {
		DeviceContext::poll_events();

		if (!update()) DeviceContext::close_main_window();

		render();

		DeviceContext::process_end_input();
	}
}

void GameEngine::uninit() {
	Engine::Resource::TextureArrayManager::Instance().uninit();
	Engine::Audio::AudioSystem::Instance().uninit();
	Engine::UI::UI_System::Instance().uninit();
	//Engine::Core::EntitySystem::Instance().uninit();

	WorldManager::Instance().clear();

	DeviceContext::destroy_main_window();
}

void GameEngine::switch_update_state(Game_State state) {
	game_update_state = state;
}

bool GameEngine::init_MainWindow() {
	return DeviceContext::init_main_window();
}

bool GameEngine::init_GraphicsAPI() {
	return DeviceContext::init_renderer();
}

bool GameEngine::init_input() {
	bool ok = true;
	DeviceContext::setup_GLFW_callbacks();
	ok = DeviceContext::display.setup_monitor_video_modes();
	return ok;
}

bool GameEngine::init_main_resources() {
	bool ok = true;
	ok = Engine::Resource::TextureArrayManager::Instance().init();

	Engine::Audio::AudioSystem::Instance().init();
	Engine::Audio::AudioSystem::Instance().add_sound_group("Core:UI");
	Engine::Audio::AudioSystem::Instance().add_sound_group("Core:Music");
	Engine::Audio::AudioSystem::Instance().add_sound_group("Core:SFX");

	SettingsManager::Instance().load_settings();
	ConsoleController::Instance().setup();

	if (ok) ok = Engine::UI::UI_System::Instance().init();

	//Engine::Core::EntitySystem::Instance().init();

	if (ok) ok = ResourceLoader::Instance().load_minimal_core_resources();

	if (ok) {
		MenuUIController::Instance().init();

		DeviceContext::toggle_main_window(true);

		update_proc = &GameEngine::loading_update;
		ResourceLoader::Instance().start_resources_loading();
		MenuUIController::Instance().start_loading_resources();
	}
	else {
		DeviceContext::exit_application();
	}

	return ok;
}

void GameEngine::loading_update() {
	// lock mutex for resources loader when updating systems
	ResourceLoader::Instance().lock_resources_mutex();
	MenuUIController::Instance().update();
	Engine::UI::UI_System::Instance().update();
	Engine::Audio::AudioSystem::Instance().update();
	ResourceLoader::Instance().unlock_resources_mutex();

	// load availale resources from queue in main thread (textures)
	ResourceLoader::Instance().load_resources_from_queue();

	// change update proc if resources are loaded
	if (ResourceLoader::Instance().get_loading_status() != ResourceLoader::LOAD_NOT_READY) {
		ResourceLoader::Instance().stop_resources_loading();

		MenuUIController::Instance().stop_loading_resources();
		MenuUIController::Instance().open_main_menu_page();
		MenuUIController::Instance().load_mods();

		game_update_state = Game_State::inMainMenu;
		update_proc = &GameEngine::gameplay_update;

		if (ResourceLoader::Instance().get_loading_status() == ResourceLoader::LOAD_FAILED) {
			DeviceContext::exit_application();
			std::println("{}", Engine::Util::Logger::Get_Last_Log());
		}
	}
}

void GameEngine::gameplay_update() {
	Engine::UI::UI_System::Instance().update();
	Engine::Audio::AudioSystem::Instance().update();

	switch (game_update_state) {
	case Game_State::inMainMenu: {
		MenuUIController::Instance().update();
		game_render_state = Game_State::inMainMenu;
		break;
	}
	case Game_State::inGame: {
		GameUIController::Instance().update();
		WorldManager::Instance().update();
		Inventory::Instance().update();
		game_render_state = Game_State::inGame;
		break;
	}
	}
}

void GameEngine::rebind_dirty_tex_arrays() {
	const auto& dirty_tex_arrays = Engine::Graphics::Renderer::instance->get_dirty_tex_arrays();
	if (dirty_tex_arrays.empty()) return;

	// Test with UI for now
	Engine::UI::UI_System::Instance().rebind_pipeline_samplers();
}