#include "Core/MainMenuUI/ModsPage.h"
#include "Core/MainMenuUI/MenuUIController.h"
#include <UI/UI_Creator.h>
#include <UI/Widgets/ScrollView.h>
#include <UI/Widgets/Button.h>
#include <Resources/Sprite.h>
#include <Resources/ModsManager.h>

void ModElement::_toggle_mod() {
	button_click_sound.play();
	Engine::Mods::ModInfo& mod_info = Engine::Mods::ModsManager::Instance().get_mod(mod_id);
	mod_info.enabled = !mod_info.enabled;
	if (mod_info.enabled) {
		toggle_button_text->set_text("Enabled");
		toggle_button_text->set_color(glm::vec4(0.0f, 1.0f, 0.0f, 1.0f));
	}
	else {
		toggle_button_text->set_text("Disabled");
		toggle_button_text->set_color(glm::vec4(1.0f, 0.0f, 0.0f, 1.0f));
	}
}

void ModElement::_show_mod_info() {
	button_click_sound.play();
	Engine::Mods::ModInfo& mod_info = Engine::Mods::ModsManager::Instance().get_mod(mod_id);
	ModsPage::Instance().open_mod_description(mod_info.description);
}

void ModsPage::update() {

}

void ModsPage::enable(bool state) {
	canvas->is_enabled = state;
}

void ModsPage::setup_page() {
	canvas = Engine::UI::UI_Creator::create_canvas();

	ModElement::button_click_sound.setup_source("Core:Button");
	button_click_sound.setup_source("Core:Button");

	uint32_t gradient2_id = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:Gradient2").value();
	uint32_t button64_id = Engine::Resource::SpriteManager::Instance().get_sprite9sliced_id("Core:UI_Button64p1").value();
	uint32_t frame0_id = Engine::Resource::SpriteManager::Instance().get_sprite9sliced_id("Core:UI_Frame0").value();

	// Common ScrollView for mods and description
	auto button_back_obj = Engine::UI::UI_Creator::create_button_image(
		glm::vec2(1.0f, 0.1f), glm::vec2(0.0f, -0.85f), true, button64_id,
		true, "Back", glm::vec4(0.9f, 0.9f, 0.9f, 1.0f), 0.07f
	);
	page_exit_button = button_back_obj->get_component<Engine::UI::Button>();
	page_exit_button->on_button_click.set_callback_method<MenuUIController, &MenuUIController::close_mods_page>(&MenuUIController::Instance());

	//mods background
	auto label_background_obj = Engine::UI::UI_Creator::create_image9sliced(
		frame0_id, glm::vec2(1.0f, 0.16f), glm::vec2(0.0f, 0.8f), glm::vec4(1.0f)
	);
	auto page_label = Engine::UI::UI_Creator::create_SDF_text(
		glm::vec2(1.0f, 0.1f), glm::vec2(0.0f), "Mods list", 0.075f, glm::vec4(1.0f), Engine::UI::SDF_Text::MiddleCenter
	);
	page_title = page_label->get_component<Engine::UI::SDF_Text>();
	label_background_obj.add_child(page_label);

	auto mods_background_obj = Engine::UI::UI_Creator::create_image9sliced(
		frame0_id, glm::vec2(2.12f, 1.52f), glm::vec2(0.0f), glm::vec4(1.0f)
	);
	mods_background_obj->get_component<Engine::UI::Image>()->set_border_size(0.06f);

	// scroll_view
	auto scroll_view_obj = Engine::UI::UI_Creator::create_scroll_view(
		glm::vec2(2.0f, 1.4f), glm::vec2(0.0f)
	);
	scroll_view = scroll_view_obj->get_component<Engine::UI::ScrollView>();

	// get content layout for mods
	mods_content = scroll_view_obj.get_child_by_index(0);
	mods_content_layout = mods_content->get_component<Engine::UI::ContentLayout>();

	// create and add additional content for description
	desc_content = Engine::UI::UI_Creator::create_content_layout(glm::vec2(2.0f, 1.4f), glm::vec2(0.0f));
	desc_content_layout = desc_content->get_component<Engine::UI::ContentLayout>();
	scroll_view_obj.add_child(desc_content);
	desc_content->is_enabled = false;

	// add description text in desc content
	auto mod_description_obj = Engine::UI::UI_Creator::create_SDF_text(
		glm::vec2(1.9f, 0.1f), glm::vec2(0.0f), "", 0.05f, glm::vec4(1.0f), Engine::UI::SDF_Text::TopLeft
	);
	mod_description = mod_description_obj->get_component<Engine::UI::SDF_Text>();
	mod_description->set_widget_size_adaptation(Engine::UI::SDF_Text::TextWidgetAdapt::HeightAdaptation);
	desc_content.add_child(mod_description_obj);

	// vertical scroll_bar for scroll_view
	auto scroll_bar_Y = Engine::UI::UI_Creator::create_scroll_bar(
		glm::vec2(0.08f, 1.4f), glm::vec2(0.08f, 1.4f), glm::vec2(0.08f, 0.08f), glm::vec2(0.96f, 0.0f),
		false, true, gradient2_id, button64_id, glm::vec4(0.471f, 0.376f, 0.314f, 1.0f), glm::vec4(1.0f), true, false
	);
	auto scrollbar = scroll_bar_Y->get_component<Engine::UI::ScrollBar>();
	scroll_view->has_vertical_scrollbar = true;
	scroll_view->bind_vertical_scrollbar(scrollbar);

	scroll_view_obj.add_child(scroll_bar_Y);

	canvas->add_object(label_background_obj);
	canvas->add_object(mods_background_obj);
	canvas->add_object(button_back_obj);
	canvas->add_object(scroll_view_obj);
}

void ModsPage::load_mods_UI() {
	// prepare sprites IDs
	uint32_t sprite_info_button_id = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:UI_ButtonInfo").value();
	uint32_t button32_id = Engine::Resource::SpriteManager::Instance().get_sprite9sliced_id("Core:UI_Button32p").value();
	uint32_t button64_id = Engine::Resource::SpriteManager::Instance().get_sprite9sliced_id("Core:UI_Button64p1").value();
	uint32_t icon_frame_id = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:UI_IconFrame").value();
	glm::vec4 color_enabled(0.0f, 1.0f, 0.0f, 1.0f);
	glm::vec4 color_disabled(1.0f, 0.0f, 0.0f, 1.0f);

	uint32_t mod_ID = 0;
	for (auto& mod : Engine::Mods::ModsManager::Instance().get_mods()) {
		std::string mod_icon_sprite_UID(mod.UID);
		mod_icon_sprite_UID += ":mod_icon";
		uint32_t icon_id = Engine::Resource::SpriteManager::Instance().get_sprite_id(mod_icon_sprite_UID).value();

		// create UI mod element
		auto mod_element = Engine::UI::UI_Creator::create_image9sliced(button32_id, glm::vec2(1.9f, 0.27f), glm::vec2(0.0f), glm::vec4(0.441, 0.379, 0.332, 1.0f));
		auto button_toggle = Engine::UI::UI_Creator::create_button_image(
			glm::vec2(0.4f, 0.1f), glm::vec2(-0.45f, -0.06f), true, button64_id,
			true, mod.enabled ? "Enabled" : "Disabled", mod.enabled ? color_enabled : color_disabled, 0.07f
		);
		auto button_info = Engine::UI::UI_Creator::create_button_image(glm::vec2(0.1f, 0.1f), glm::vec2(-0.18f, -0.06f), false, sprite_info_button_id);

		std::string mod_name_version(mod.UID); mod_name_version += " (", mod_name_version += mod.version, mod_name_version += ")";
		auto mod_name = Engine::UI::UI_Creator::create_SDF_text(glm::vec2(1.5f, 0.1f), glm::vec2(0.1f, 0.06f), mod_name_version, 0.07f);

		auto mod_icon_frame = Engine::UI::UI_Creator::create_image(icon_frame_id, glm::vec2(0.22f), glm::vec2(-0.8f, 0.0f), glm::vec4(1.0f));
		auto mod_icon = Engine::UI::UI_Creator::create_image(icon_id, glm::vec2(0.165f), glm::vec2(0.0f), glm::vec4(1.0f));
		mod_icon_frame.add_child(mod_icon);

		mod_element.add_child(mod_icon_frame);
		mod_element.add_child(mod_name);
		mod_element.add_child(button_toggle);
		mod_element.add_child(button_info);

		// add element to scroll_view content
		mods_content.add_child(mod_element);

		// add mod element
		ModElement& new_mod_element = mod_elements.emplace_back();
		new_mod_element.mod_id = mod_ID++;
		auto toggle_button_comp = button_toggle->get_component<Engine::UI::Button>();
		auto info_button_comp = button_info->get_component<Engine::UI::Button>();
		new_mod_element.toggle_button_text = toggle_button_comp->button_text;
		toggle_button_comp->on_button_click.set_callback_method<ModElement, &ModElement::_toggle_mod>(&new_mod_element);
		info_button_comp->on_button_click.set_callback_method<ModElement, &ModElement::_show_mod_info>(&new_mod_element);
	}
	mods_content_layout->force_update_content();
}

void ModsPage::open_mod_description(std::string& mod_info_txt) {
	mod_description->set_text(mod_info_txt);
	mod_description->force_update();
	mods_content->is_enabled = false;
	desc_content->is_enabled = true;
	page_title->set_text("Mod Description");
	page_exit_button->on_button_click.set_callback_method<ModsPage, &ModsPage::close_mod_description>(&ModsPage::Instance());
	scroll_view->bind_content(desc_content_layout);
	scroll_view->reset_scrollbar_callbacks();
	desc_content_layout->force_update_content();
}

void ModsPage::close_mod_description() {
	button_click_sound.play();
	mods_content->is_enabled = true;
	desc_content->is_enabled = false;
	page_title->set_text("Mods List");
	page_exit_button->on_button_click.set_callback_method<MenuUIController, &MenuUIController::close_mods_page>(&MenuUIController::Instance());
	scroll_view->bind_content(mods_content_layout);
	scroll_view->reset_scrollbar_callbacks();
	mods_content_layout->mark_as_updated();
}