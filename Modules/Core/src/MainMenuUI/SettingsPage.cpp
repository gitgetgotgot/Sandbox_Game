#include <DeviceSystem/DeviceContext.h>
#include "Core/MainMenuUI/SettingsPage.h"
#include <Core/MainMenuUI/MenuUIController.h>
#include <UI/Widgets/Button.h>
#include <Core/SettingsManager.h>
#include <Resources/Sprite.h>
#include <UI/UI_Creator.h>
#include <UI/UI_ObjectManager.h>

void SettingsPage::update() {

}

void SettingsPage::enable(bool state) {
	canvas->is_enabled = state;
	if (!state && settings_changed) { // exit settings after any changes --> save config in file
		SettingsManager::Instance().save_config();
		settings_changed = false;
	}
}

void SettingsPage::set_page_layer_index(uint32_t layer_index) {
	canvas->set_layer_index(layer_index);
}

void SettingsPage::setup_page() {
	canvas = Engine::UI::UI_Creator::create_canvas();
	canvas->set_layer_index(2); // set to 2 because it's also used in game menu, apart from main menu

	button_click_sound.setup_source("Core:Button");

	uint32_t sprite_white_id = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:White").value();
	uint32_t sprite_gradient_id = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:Gradient").value();
	uint32_t slider_sprite_id = Engine::Resource::SpriteManager::Instance().get_sprite9sliced_id("Core:UI_Button64p").value();
	uint32_t button64_sprite_id = Engine::Resource::SpriteManager::Instance().get_sprite9sliced_id("Core:UI_Button64p1").value();

	auto settings_logo = Engine::UI::UI_Creator::create_SDF_text(
		glm::vec2(1.0f, 0.1f), glm::vec2(0.0f, 0.8f), "Settings", 0.2f, glm::vec4(0.0f, 1.0f, 0.0f, 1.0f), Engine::UI::SDF_Text::MiddleCenter
	);

	auto button_resolution = Engine::UI::UI_Creator::create_button_image(
		glm::vec2(1.5f, 0.1f), glm::vec2(0.0f, 0.545f), true, button64_sprite_id,
		true, "", glm::vec4(0.9f, 0.9f, 0.9f, 1.0f), 0.07f
	);
	auto button_fullscreen = Engine::UI::UI_Creator::create_button_image(
		glm::vec2(0.7f, 0.1f), glm::vec2(-0.4f, 0.42f), true, button64_sprite_id,
		true, "", glm::vec4(0.9f, 0.9f, 0.9f, 1.0f), 0.07f
	);
	auto button_vsync = Engine::UI::UI_Creator::create_button_image(
		glm::vec2(0.7f, 0.1f), glm::vec2(0.4f, 0.42f), true, button64_sprite_id,
		true, "", glm::vec4(0.9f, 0.9f, 0.9f, 1.0f), 0.07f
	);
	auto button_exit = Engine::UI::UI_Creator::create_button_image(
		glm::vec2(0.7f, 0.1f), glm::vec2(0.0f, -0.8f), true, button64_sprite_id,
		true, "Save&Exit", glm::vec4(0.9f, 0.9f, 0.9f, 1.0f), 0.07f
	);

	auto scroll_master_volume = Engine::UI::UI_Creator::create_scroll_bar(
		glm::vec2(1.0f, 0.075f), glm::vec2(1.0f, 0.025f), glm::vec2(0.075f, 0.075f), glm::vec2(0.3f, 0.295f),
		false, true, sprite_gradient_id, slider_sprite_id, glm::vec4(0.0f, 0.5f, 0.9f, 1.0f), glm::vec4(0.0f, 1.0f, 1.0f, 1.0f),
		false, true, true, 100
	);
	auto scroll_music_volume = Engine::UI::UI_Creator::create_scroll_bar(
		glm::vec2(1.0f, 0.075f), glm::vec2(1.0f, 0.025f), glm::vec2(0.075f, 0.075f), glm::vec2(0.3f, 0.17f),
		false, true, sprite_gradient_id, slider_sprite_id, glm::vec4(0.0f, 0.5f, 0.9f, 1.0f), glm::vec4(0.0f, 1.0f, 1.0f, 1.0f),
		false, true, true, 100
	);
	auto scroll_sfx_volume = Engine::UI::UI_Creator::create_scroll_bar(
		glm::vec2(1.0f, 0.075f), glm::vec2(1.0f, 0.025f), glm::vec2(0.075f, 0.075f), glm::vec2(0.3f, 0.045f),
		false, true, sprite_gradient_id, slider_sprite_id, glm::vec4(0.0f, 0.5f, 0.9f, 1.0f), glm::vec4(0.0f, 1.0f, 1.0f, 1.0f),
		false, true, true, 100
	);

	auto master_volume_text = Engine::UI::UI_Creator::create_SDF_text(
		glm::vec2(1.0f, 0.1f), glm::vec2(-0.3f, 0.295f), "Master Volume:", 0.07f
	);
	auto music_volume_text = Engine::UI::UI_Creator::create_SDF_text(
		glm::vec2(1.0f, 0.1f), glm::vec2(-0.3f, 0.17f), "Music Volume:", 0.07f
	);
	auto sfx_volume_text = Engine::UI::UI_Creator::create_SDF_text(
		glm::vec2(1.0f, 0.1f), glm::vec2(-0.3f, 0.045f), "SFX Volume:", 0.07f
	);

	resolution_text = Engine::UI::UI_ObjectManager::Instance().get(
		button_resolution->transform.children[1])->get_component<Engine::UI::SDF_Text>();
	fullscreen_text = Engine::UI::UI_ObjectManager::Instance().get(
		button_fullscreen->transform.children[1])->get_component<Engine::UI::SDF_Text>();
	vsync_text = Engine::UI::UI_ObjectManager::Instance().get(
		button_vsync->transform.children[1])->get_component<Engine::UI::SDF_Text>();

	auto master_volume_slider = scroll_master_volume->get_component<Engine::UI::ScrollBar>();
	auto music_volume_slider = scroll_music_volume->get_component<Engine::UI::ScrollBar>();
	auto sfx_volume_slider = scroll_sfx_volume->get_component<Engine::UI::ScrollBar>();
	volume_slider_master = master_volume_slider;
	volume_slider_music = music_volume_slider;
	volume_slider_sfx = sfx_volume_slider;
	master_volume_slider->on_value_changed.set_callback_method<SettingsPage, &SettingsPage::set_master_volume>(this);
	music_volume_slider->on_value_changed.set_callback_method<SettingsPage, &SettingsPage::set_music_volume>(this);
	sfx_volume_slider->on_value_changed.set_callback_method<SettingsPage, &SettingsPage::set_sfx_volume>(this);

	button_resolution->get_component<Engine::UI::Button>()->on_button_click.set_callback_method<SettingsPage, &SettingsPage::change_resolution>(this);
	button_fullscreen->get_component<Engine::UI::Button>()->on_button_click.set_callback_method<SettingsPage, &SettingsPage::toggle_fullscreen>(this);
	button_vsync->get_component<Engine::UI::Button>()->on_button_click.set_callback_method<SettingsPage, &SettingsPage::change_present_mode>(this);
	button_exit->get_component<Engine::UI::Button>()->on_button_click.set_callback_method<MenuUIController, &MenuUIController::close_settings_page>(&MenuUIController::Instance());

	canvas->add_object(settings_logo);
	canvas->add_object(button_resolution);
	canvas->add_object(button_fullscreen);
	canvas->add_object(button_vsync);
	canvas->add_object(scroll_master_volume);
	canvas->add_object(scroll_music_volume);
	canvas->add_object(scroll_sfx_volume);
	canvas->add_object(master_volume_text);
	canvas->add_object(music_volume_text);
	canvas->add_object(sfx_volume_text);
	canvas->add_object(button_exit);

	DisplayController::DisplayVideoMode& mode = DeviceContext::display.get_current_video_mode();
	text_builder.add_text("Resolution: ").add_int(mode.width).add_text("x").add_int(mode.height);
	resolution_text->set_text(text_builder.data());
	text_builder.reset();

	if (SettingsManager::Instance().is_fullscreen())
		fullscreen_text->set_text("Fullscreen: ON");
	else
		fullscreen_text->set_text("Fullscreen: OFF");

	uint8_t present_mode_code = SettingsManager::Instance().get_present_mode_code();
	if (present_mode_code == 0)
		vsync_text->set_text("V-Sync: OFF");
	else if (present_mode_code == 1)
		vsync_text->set_text("V-Sync: Double");
	else
		vsync_text->set_text("V-Sync: Triple");

	volume_slider_master->set_value(SettingsManager::Instance().get_master_volume());
	volume_slider_music->set_value(SettingsManager::Instance().get_music_volume());
	volume_slider_sfx->set_value(SettingsManager::Instance().get_sfx_volume());
}

void SettingsPage::change_resolution() {
	button_click_sound.play();
	SettingsManager::Instance().change_resolution();
	DisplayController::DisplayVideoMode& mode = DeviceContext::display.get_current_video_mode();
	text_builder.add_text("Resolution: ").add_int(mode.width).add_text("x").add_int(mode.height);
	resolution_text->set_text(text_builder.data());
	text_builder.reset();
	settings_changed = true;
}

void SettingsPage::toggle_fullscreen() {
	button_click_sound.play();
	SettingsManager::Instance().toggle_fullscreen();
	if (SettingsManager::Instance().is_fullscreen())
		fullscreen_text->set_text("Fullscreen: ON");
	else
		fullscreen_text->set_text("Fullscreen: OFF");
	settings_changed = true;
}

void SettingsPage::change_present_mode() {
	button_click_sound.play();
	SettingsManager::Instance().change_present_mode();
	uint8_t present_mode_code = SettingsManager::Instance().get_present_mode_code();
	if (present_mode_code == 0)
		vsync_text->set_text("V-Sync: OFF");
	else if (present_mode_code == 1)
		vsync_text->set_text("V-Sync: Double");
	else
		vsync_text->set_text("V-Sync: Triple");
	settings_changed = true;
}

void SettingsPage::set_master_volume(float volume) {
	SettingsManager::Instance().set_master_volume(volume);
	settings_changed = true;
}

void SettingsPage::set_music_volume(float volume) {
	SettingsManager::Instance().set_music_volume(volume);
	settings_changed = true;
}

void SettingsPage::set_sfx_volume(float volume) {
	SettingsManager::Instance().set_sfx_volume(volume);
	settings_changed = true;
}