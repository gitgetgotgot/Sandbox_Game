#include "Core/GameUI/HUD_UI.h"
#include <UI/UI_Creator.h>
#include <UI/Widgets/SDF_Text.h>
#include <UI/UI_CompManager.h>
#include <Resources/Sprite.h>
#include <Core/Player/ConsoleController.h>
#include <Objects/ObjectManager.h>
#include <Utility/TimeManager.h>
#include <Utility/Co_Awaitables.h>
#include <DeviceSystem/DeviceContext.h>

void HUD_UI::update() {
	
}

void HUD_UI::enable(bool state) {
	canvas->is_enabled = state;
}

void HUD_UI::setup() {
	canvas = Engine::UI::UI_Creator::create_canvas();
	setup_entity_name_text();
	setup_hotbar();
	setup_stats();
	setup_console();
	setup_chat_view();
}

void HUD_UI::enable_console(bool state) {
	console_obj->is_enabled = state;
	chat_scroll_view_obj->is_enabled = state;
	chat_scroll_view->set_interactable(state);
	if (!state) {
		console_field->lose_focus();
		chat_view_task = present_logs_view();
	}
}

bool HUD_UI::console_enabled() {
	return console_obj->is_enabled;
}

void HUD_UI::execute_console_command() {
	ConsoleController::Instance().execute_command(console_text->text);
	console_field->clear_text();
}

void HUD_UI::add_string_to_chat_view(const std::string& str, const glm::vec4& str_color) {
	if (!console_obj->is_enabled) {
		chat_view_task = present_logs_view();
	}

	if (current_chat_size == MAX_CHAT_SIZE) { // update chat content_layout as ring buffer
		auto& tr = chat_content_obj->transform;
		const uint32_t first_child_id = tr.children[0];
		tr.children.erase(tr.children.begin());
		tr.children.push_back(first_child_id);

		auto* comp = Engine::UI::UI_ComponentManager::Instance().get(first_child_id);
		auto* text_comp = static_cast<Engine::UI::SDF_Text*>(comp->component);
		text_comp->set_color(str_color);
		text_comp->set_text(str);
		text_comp->force_update();
		chat_content_layout->force_update_content();
	}
	else { // add new object to content_layout
		// create text, force update for local text, then add child to update transform and global pos
		auto text_obj = Engine::UI::UI_Creator::create_SDF_text(
			glm::vec2(1.9f, 0.04f), glm::vec2(0.0f), str, 0.04f, str_color, Engine::UI::SDF_Text::TextAlign::TopLeft
		);
		auto text = text_obj->get_component<Engine::UI::SDF_Text>();
		text->set_widget_size_adapt(true);
		text->set_wrap(true);
		text->force_update();
		chat_content_obj.add_child(text_obj);
		++current_chat_size;
	}
}

void HUD_UI::change_selected_item_pos(uint8_t slot, uint32_t object_id) {
	hotbar_slots[active_hud_slot]->transform.set_size(slot_regular_size, slot_regular_size);
	active_hud_slot = slot;
	hotbar_slots[active_hud_slot]->transform.set_size(slot_selected_size, slot_selected_size);

	const auto object = Engine::Object::ObjectManager::Instance().get_object_info(object_id);
	if (object && object_id != 0) {
		active_item_hint_text->set_text(object->name);
		active_item_hint_text->set_color(1.0f, 1.0f, 1.0f, 1.0f);
		hint_task = present_hint_text();
	}
}

Engine::Util::CoroutineTask HUD_UI::present_hint_text() {
	co_await Engine::Util::WaitForSeconds(1.0f); // start fade after 1 second

	const float fade_total_time = 3.0f;
	float time_elapsed = 0.0f;
	while (time_elapsed < fade_total_time) {
		const float alpha = std::clamp(1.0f - time_elapsed / fade_total_time, 0.0f, 1.0f);
		active_item_hint_text->set_color(1.0f, 1.0f, 1.0f, alpha);

		co_await Engine::Util::WaitForFrame{};

		time_elapsed += Engine::Util::TimeManager::deltaTime;
	}

	active_item_hint_text->set_text("");
}

Engine::Util::CoroutineTask HUD_UI::present_logs_view() {
	chat_scroll_view_obj->is_enabled = true;
	chat_scroll_view->set_interactable(false);

	co_await Engine::Util::WaitForSeconds(10.0f); // show logs view for 10 seconds, then close (if console is not open)

	if (!console_obj->is_enabled) {
		chat_scroll_view_obj->is_enabled = false;
		chat_scroll_view->set_interactable(false);
	}
}

void HUD_UI::update_slot_item(uint8_t slot, uint32_t object_id, uint16_t object_amount) {
	if (object_id == 0) {
		hotbar_item_imgs[slot]->set_sprite(0);
		hotbar_items_text[slot]->set_text("");
		return;
	}

	auto* object = Engine::Object::ObjectManager::Instance().get_object_info(object_id);

	text_builder.add_int(object_amount);

	hotbar_item_imgs[slot]->set_sprite(object->sprites[0]);
	hotbar_items_text[slot]->set_text(text_builder.data());

	text_builder.reset();
}

void HUD_UI::update_HP(uint32_t new_value, uint32_t max_value) {
	const uint32_t hp_per_heart = max_value / stats_icons_size;
	const uint32_t max_hearts = new_value / hp_per_heart;
	uint32_t index = 0;
	for (; index < max_hearts; ++index) {
		HP_hearts[index]->set_sprite(sprite_hp_full);
	}
	if (max_hearts != stats_icons_size) {
		const uint32_t leftover = new_value % hp_per_heart;
		if (leftover != 0) {
			HP_hearts[index]->set_sprite(sprite_hp_half);
			++index;
		}
		for (; index < stats_icons_size; ++index) {
			HP_hearts[index]->set_sprite(sprite_hp_empty);
		}
	}
}

void HUD_UI::update_MANA(uint32_t new_value, uint32_t max_value) {
	const uint32_t hp_per_heart = max_value / stats_icons_size;
	const uint32_t max_hearts = new_value / hp_per_heart;
	uint32_t index = 0;
	for (; index < max_hearts; ++index) {
		MANA_stars[index]->set_sprite(sprite_mana_full);
	}
	if (max_hearts != stats_icons_size) {
		const uint32_t leftover = new_value % hp_per_heart;
		if (leftover != 0) {
			MANA_stars[index]->set_sprite(sprite_mana_half);
			++index;
		}
		for (; index < stats_icons_size; ++index) {
			MANA_stars[index]->set_sprite(sprite_mana_empty);
		}
	}
}

void HUD_UI::toggle_entity_name_text(bool state) {
	entity_name_text_obj->is_enabled = state;
}

void HUD_UI::show_entity_name_text(const std::string& txt) {
	entity_name_text->set_text(txt);
}

void HUD_UI::setup_entity_name_text() {
	auto text = Engine::UI::UI_Creator::create_SDF_text(
		glm::vec2(1.0f, 0.1f), glm::vec2(0.0f), "<EntityName>", 0.04f, glm::vec4(1.0f), Engine::UI::SDF_Text::TextAlign::MiddleCenter
	);
	entity_name_text_obj = text;
	entity_name_text = text->get_component<Engine::UI::SDF_Text>();
	canvas->add_object(text);
	entity_name_text_obj->is_enabled = false;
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
		glm::vec2(1.0f, 0.05f), glm::vec2(0.0f, 0.18f), "", 0.05f, glm::vec4(1.0f), Engine::UI::SDF_Text::TextAlign::MiddleCenter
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

	sprite_hp_full = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:HeartFull").value();
	sprite_hp_half = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:HeartHalf").value();
	sprite_hp_empty = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:HeartEmpty").value();

	sprite_mana_full = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:ManaFull").value();
	sprite_mana_half = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:ManaHalf").value();
	sprite_mana_empty = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:ManaEmpty").value();

	float current_x = start_x;
	for (uint32_t i = 0; i < stats_icons_size; ++i) {
		auto hp_icon = Engine::UI::UI_Creator::create_image(
			sprite_hp_full, glm::vec2(stat_icon_size), glm::vec2(current_x, HP_Y), glm::vec4(1.0f)
		);
		hp_icon->transform.set_anchor(Engine::UI::UI_Transform::Anchor::TopRight);
		HP_hearts[i] = hp_icon->get_component<Engine::UI::Image>();

		auto mana_icon = Engine::UI::UI_Creator::create_image(
			sprite_mana_full, glm::vec2(stat_icon_size), glm::vec2(current_x, MANA_Y), glm::vec4(1.0f)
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
	console_field = console_obj->get_component<Engine::UI::InputField>();
	console_text = console_field->field_text;
	console_obj->is_enabled = false;

	canvas->add_object(console_obj);
}

void HUD_UI::setup_chat_view() {
	uint32_t white = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:White").value();

	const float scroll_area_width = DeviceContext::display.ratio * 0.8f;
	chat_scroll_view_obj = Engine::UI::UI_Creator::create_scroll_view(
		glm::vec2(scroll_area_width, 0.6f), glm::vec2(scroll_area_width * 0.5f + 0.02f, 0.52f)
	);
	chat_scroll_view = chat_scroll_view_obj->get_component<Engine::UI::ScrollView>();
	chat_scroll_view->set_mouse_wheel_scroll_speed(0.05f);
	chat_scroll_view_obj->transform.set_anchor(Engine::UI::UI_Transform::Anchor::BottomLeft);
	// get content for scroll_view
	chat_content_obj = chat_scroll_view_obj.get_child_by_index(0);

	chat_scroll_view_obj->is_enabled = false;
	chat_content_layout = chat_content_obj->get_component<Engine::UI::ContentLayout>();
	chat_content_layout->set_content_children_offset(0.0f);
	chat_content_layout->set_auto_scroll_on_update(Engine::UI::ContentLayout::AutoScroll::Bottom);

	canvas->add_object(chat_scroll_view_obj);

	auto slot = Engine::UI::UI_Creator::create_image(
		white, glm::vec2(scroll_area_width, 0.6f), glm::vec2(0.0f), glm::vec4(0.0f, 1.0f, 1.0f, 0.3f)
	);
	//logs_scroll_view_obj.add_child(slot);
}