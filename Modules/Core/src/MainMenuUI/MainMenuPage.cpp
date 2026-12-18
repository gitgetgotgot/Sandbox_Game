#include "Core/MainMenuUI/MainMenuPage.h"
#include "Core/MainMenuUI/MenuUIController.h"
#include <UI/Widgets/Button.h>
#include <UI/Widgets/SDF_Text.h>
#include <DeviceSystem/DeviceContext.h>
#include <Resources/Sprite.h>
#include <UI/UI_Creator.h>

void MainMenuPage::update() {

}

void MainMenuPage::enable(bool state) {
	canvas->is_enabled = state;
}

void MainMenuPage::setup_page() {
	canvas = Engine::UI::UI_Creator::create_canvas();

	uint32_t button64_sprite_id = Engine::Resource::SpriteManager::Instance().get_sprite9sliced_id("Core:UI_Button64p1").value();
	uint32_t white_sprite_id = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:White").value();

	auto button_play = Engine::UI::UI_Creator::create_button_image(
		glm::vec2(0.7f, 0.1f), glm::vec2(0.0f, 0.4f), true, button64_sprite_id,
		true, "SinglePlay", glm::vec4(0.9f, 0.9f, 0.9f, 1.0f), 0.08f
	);
	auto button_settings = Engine::UI::UI_Creator::create_button_image(
		glm::vec2(0.7f, 0.1f), glm::vec2(0.0f, 0.275f), true, button64_sprite_id,
		true, "Settings", glm::vec4(0.9f, 0.9f, 0.9f, 1.0f), 0.08f
	);
	auto button_mods = Engine::UI::UI_Creator::create_button_image(
		glm::vec2(0.7f, 0.1f), glm::vec2(0.0f, 0.15f), true, button64_sprite_id,
		true, "Mods", glm::vec4(0.9f, 0.9f, 0.9f, 1.0f), 0.08f
	);
	auto button_exit = Engine::UI::UI_Creator::create_button_image(
		glm::vec2(0.7f, 0.1f), glm::vec2(0.0f, 0.025f), true, button64_sprite_id,
		true, "Exit", glm::vec4(0.9f, 0.9f, 0.9f, 1.0f), 0.08f
	);

	//auto logo_frame = Engine::UI::UI_Creator::create_image(white_sprite_id, glm::vec2(1.5f, 0.3f), glm::vec2(0.0f, 0.8f), glm::vec4(1.0f, 1.0f, 1.0f, 0.4f));
	auto menu_logo = Engine::UI::UI_Creator::create_SDF_text(
		glm::vec2(1.5f, 0.3f), glm::vec2(0.0f, 0.8f), "Sandbox 2D", 0.2f, glm::vec4(0.0f, 1.0f, 0.0f, 1.0f), Engine::UI::SDF_Text::MiddleCenter
	);

	auto version = Engine::UI::UI_Creator::create_SDF_text(
		glm::vec2(1.0f, 0.1f), glm::vec2(0.5f, 0.05f), "Version 1.0.0", 0.075f, glm::vec4(1.0f, 0.0f, 1.0f , 1.0f)
	);
	version->transform.set_anchor(Engine::UI::UI_Transform::Anchor::BottomLeft);

	auto renderer_api = Engine::UI::UI_Creator::create_SDF_text(
		glm::vec2(1.0f, 0.1f), glm::vec2(0.5f, 0.15f),
		(DeviceContext::graphics_API == DeviceContext::GraphicsAPI::OPEN_GL) ? "OpenGL 4.6" : "Vulkan 1.2", 0.075f, glm::vec4(1.0f, 0.0f, 1.0f, 1.0f)
	);
	renderer_api->transform.set_anchor(Engine::UI::UI_Transform::Anchor::BottomLeft);

	button_play->get_component<Engine::UI::Button>()->on_button_click.set_callback_method<MenuUIController, &MenuUIController::open_saves_page>(&MenuUIController::Instance());
	button_settings->get_component<Engine::UI::Button>()->on_button_click.set_callback_method<MenuUIController, &MenuUIController::open_settings_page>(&MenuUIController::Instance());
	button_mods->get_component<Engine::UI::Button>()->on_button_click.set_callback_method<MenuUIController, &MenuUIController::open_mods_page>(&MenuUIController::Instance());
	button_exit->get_component<Engine::UI::Button>()->on_button_click.set_callback_method<MenuUIController, &MenuUIController::exit_game>(&MenuUIController::Instance());

	canvas->add_object(button_play);
	canvas->add_object(button_settings);
	canvas->add_object(button_mods);
	canvas->add_object(button_exit);
	//canvas->add_object(logo_frame);
	canvas->add_object(menu_logo);
	canvas->add_object(version);
	canvas->add_object(renderer_api);
}