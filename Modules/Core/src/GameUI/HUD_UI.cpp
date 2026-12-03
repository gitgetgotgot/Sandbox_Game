#include "Core/GameUI/HUD_UI.h"
#include <UI/UI_Creator.h>
#include <UI/Widgets/SDF_Text.h>
#include <Resources/Sprite.h>
#include <Core/Player/ConsoleController.h>
#include <Objects/ObjectManager.h>
#include <Utility/TimeManager.h>
#include <DeviceSystem/DeviceContext.h>

void HUD_UI::update() {
	// test item selection
	if (DeviceContext::keyBoard.key_is_pressed(Key::Key::KeyI)) {
		if (active_hud_slot == 0) {
			change_selected_item_pos(1, 2);
			update_slot_item(1, rand() % 10 + 2, rand() % 10 + 1);
		}
		else {
			change_selected_item_pos(0, 3);
			update_slot_item(0, rand() % 10 + 2, rand() % 10 + 1);
		}
	}

	// update hint text fading over time
	if (hint_text_active) {
		active_item_hint_time += Engine::Util::TimeManager::deltaTime;
		if (active_item_hint_time >= active_item_hint_fade_start_time) {
			const float alpha = 1.0f - (active_item_hint_time - active_item_hint_fade_start_time) / active_item_hint_fade_time;
			active_item_hint_text->set_color(1.0f, 1.0f, 1.0f, alpha);
		}
		if (active_item_hint_time >= active_item_hint_show_time) {
			active_item_hint_time = 0.0f;
			hint_text_active = false;
			active_item_hint_text->set_text("");
		}
	}
}

void HUD_UI::enable(bool state) {
	canvas->is_enabled = state;
}

void HUD_UI::setup() {
	canvas = Engine::UI::UI_Creator::create_canvas();

	setup_hotbar();
	setup_stats();
	setup_console();
}

void HUD_UI::enable_console(bool state) {
	console_obj->is_enabled = state;
}

bool HUD_UI::console_enabled() {
	return console_obj->is_enabled;
}

void HUD_UI::execute_console_command() {
	ConsoleController::Instance().execute_command(console_text->text);
}

void HUD_UI::change_selected_item_pos(uint8_t slot, uint32_t object_id) {
	hotbar_slots[active_hud_slot]->transform.set_size(slot_regular_size, slot_regular_size);
	active_hud_slot = slot;
	hotbar_slots[active_hud_slot]->transform.set_size(slot_selected_size, slot_selected_size);

	const auto object = Engine::Object::ObjectManager::Instance().get_object_info(object_id);
	if (object && object_id != 0) {
		active_item_hint_text->set_text(object->name);
		active_item_hint_text->set_color(1.0f, 1.0f, 1.0f, 1.0f);
		hint_text_active = true;
		active_item_hint_time = 0.0f;
	}
}

void HUD_UI::update_slot_item(uint8_t slot, uint32_t object_id, uint16_t object_amount) {
	const auto object = Engine::Object::ObjectManager::Instance().get_object_info(object_id);
	if (object) {
		if (object_id == 0) {
			hotbar_item_imgs[slot]->set_sprite(0);
		}
		else {
			hotbar_item_imgs[slot]->set_sprite(object->sprites[0]);
		}
	}
	else {
		hotbar_item_imgs[slot]->set_sprite(unknown_object_sprite_id); // empty (should probably add "unknown" sprite)
	}

	text_builder.add_int(object_amount);
	hotbar_items_text[slot]->set_text(text_builder.data());
	text_builder.reset();
}

void HUD_UI::update_HP(uint32_t new_value, uint32_t max_value) {

}

void HUD_UI::update_MANA(uint32_t new_value, uint32_t max_value) {

}

void HUD_UI::setup_hotbar() {
	const float slot_offset = 0.01f;
	float total_length = hotbar_items_size * slot_regular_size + (hotbar_items_size - 1) * slot_offset;
	const float start_x = (-total_length + slot_regular_size) * 0.5f;
	const float start_y = 0.08f;

	uint32_t frame_id = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:BaseSlot").value();

	// 1. slots frame and item images
	float current_x = start_x;
	for (uint32_t i = 0; i < hotbar_items_size; ++i) {
		auto slot = Engine::UI::UI_Creator::create_image(
			frame_id, glm::vec2(slot_regular_size), glm::vec2(current_x, start_y), glm::vec4(1.0f, 1.0f, 1.0f, 0.85f)
		);
		auto slot_item = Engine::UI::UI_Creator::create_image(
			0, glm::vec2(slot_item_regular_size), glm::vec2(0.0f)
		);
		slot->transform.set_anchor(Engine::UI::UI_Transform::Anchor::BottomCenter);
		slot.add_child(slot_item);
		hotbar_item_imgs[i] = slot_item->get_component<Engine::UI::Image>();

		current_x += slot_regular_size + slot_offset;
		canvas->add_object(slot);
		hotbar_slots[i] = slot;
		hotbar_items[i] = slot_item;
	}

	// 2. slots item_count text
	current_x = start_x;
	for (uint32_t i = 0; i < hotbar_items_size; ++i) {

		auto slot_text = Engine::UI::UI_Creator::create_SDF_text(
			glm::vec2(slot_regular_size), glm::vec2(current_x, start_y), "9999", 0.04f, glm::vec4(1.0f), Engine::UI::SDF_Text::TextAlign::BottomLeft
		);
		slot_text->transform.set_anchor(Engine::UI::UI_Transform::Anchor::BottomCenter);
		hotbar_items_text[i] = slot_text->get_component<Engine::UI::SDF_Text>();

		canvas->add_object(slot_text);
		current_x += slot_regular_size + slot_offset;
	}

	// 3. active item name
	auto active_item_text_obj = Engine::UI::UI_Creator::create_SDF_text(
		glm::vec2(1.0f, 0.05f), glm::vec2(0.0f, 0.2f), "Some Item", 0.05f, glm::vec4(1.0f), Engine::UI::SDF_Text::TextAlign::MiddleCenter
	);
	active_item_text_obj->transform.set_anchor(Engine::UI::UI_Transform::Anchor::BottomCenter);
	active_item_hint_text = active_item_text_obj->get_component<Engine::UI::SDF_Text>();
	canvas->add_object(active_item_text_obj);

	unknown_object_sprite_id = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:UnknownItem").value();
}

void HUD_UI::setup_stats() {
	const float icon_offset = 0.005f;
	float total_length = stats_icons_size * (stat_icon_size + icon_offset) + 0.03f;
	const float start_x = -total_length + stat_icon_size * 0.5f;
	const float HP_Y = -0.06f;
	const float MANA_Y = -0.14f;

	hp_full = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:HeartFull").value();
	hp_half = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:HeartHalf").value();
	hp_empty = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:HeartEmpty").value();

	mana_full = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:ManaFull").value();
	mana_half = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:ManaHalf").value();
	mana_empty = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:ManaEmpty").value();

	float current_x = start_x;
	for (uint32_t i = 0; i < stats_icons_size; ++i) {
		auto hp_icon = Engine::UI::UI_Creator::create_image(
			hp_full, glm::vec2(stat_icon_size), glm::vec2(current_x, HP_Y), glm::vec4(1.0f)
		);
		hp_icon->transform.set_anchor(Engine::UI::UI_Transform::Anchor::TopRight);
		HP_hearts[i] = hp_icon->get_component<Engine::UI::Image>();

		auto mana_icon = Engine::UI::UI_Creator::create_image(
			mana_full, glm::vec2(stat_icon_size), glm::vec2(current_x, MANA_Y), glm::vec4(1.0f)
		);
		mana_icon->transform.set_anchor(Engine::UI::UI_Transform::Anchor::TopRight);
		MANA_stars[i] = mana_icon->get_component<Engine::UI::Image>();

		canvas->add_object(hp_icon);
		canvas->add_object(mana_icon);

		current_x += stat_icon_size + icon_offset;
	}
}

void HUD_UI::setup_console() {
	uint32_t frame1_id = Engine::Resource::SpriteManager::Instance().get_sprite9sliced_id("Core:UI_Frame1").value();
	float field_width = DeviceContext::display.ratio * 2 - 0.04f;

	console_obj = Engine::UI::UI_Creator::create_input_field_image(
		glm::vec2(field_width, 0.1f), glm::vec2(field_width * 0.5f + 0.02f, 0.07), true, frame1_id, glm::vec4(1.0f), 0.06f, 0.02f, 0.02f
	);
	console_obj->transform.set_anchor(Engine::UI::UI_Transform::Anchor::BottomLeft);
	console_text = console_obj->get_component<Engine::UI::InputField>()->field_text;
	console_obj->is_enabled = false;

	canvas->add_object(console_obj);
}

void HUD_UI::setup_logs_view() {
	auto logs_scroll_view_obj = Engine::UI::UI_Creator::create_scroll_view(
		glm::vec2(2.0f, 1.4f), glm::vec2(0.0f)
	);
	logs_scroll_view = logs_scroll_view_obj->get_component<Engine::UI::ScrollView>();
	// get content for scroll_view
	logs_content = logs_scroll_view_obj.get_child_by_index(0);
}