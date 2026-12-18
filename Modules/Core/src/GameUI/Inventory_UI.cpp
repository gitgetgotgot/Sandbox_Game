#include <Core/GameUI/Inventory_UI.h>
#include <Core/Player/SlotScript.h>
#include <Core/GameUI/HUD_UI.h>
#include <Core/System/CraftingSystem.h>
#include <Core/System/Craft.h>
#include <UI/Widgets/Button.h>
#include <Resources/Sprite.h>
#include <DeviceSystem/DeviceContext.h>
#include <Objects/ObjectManager.h>
#include <Utility/TimeManager.h>
#include <Utility/Co_Awaitables.h>
#include <print>
#include <UI/UI_Creator.h>

void Inventory_UI::update() {
	if (captured_item.obj->is_enabled) {
		captured_item.obj->transform.set_local_pos(DeviceContext::mouse.ortho_x_pos, DeviceContext::mouse.ortho_y_pos);
	}
}

void Inventory_UI::enable(bool state) {
	canvas->is_enabled = state;
}

bool Inventory_UI::enabled() {
	return canvas->is_enabled;
}

void Inventory_UI::setup() {
	canvas = Engine::UI::UI_Creator::create_canvas();
	canvas->is_enabled = false;

	// setups are placed in preferred order
	setup_base_inventory_slots();

	setup_tabs_buttons();

	setup_armor_tab();
	setup_craft_tab();
	setup_handbook_tab();

	setup_tooltip();
	setup_captured_item();

	tooltip.obj->is_enabled = false;
	captured_item.obj->is_enabled = false;
	chest_slots_holder->is_enabled = false;
}

void Inventory_UI::toggle_chest_slots(bool state) {
	chest_slots_holder->is_enabled = state;
}

void Inventory_UI::show_tooltip(Engine::UI::UI_Obj_Ptr slot, uint16_t slot_index, uint16_t item_id) {
	if (item_id == 0) return;
	tooltip.obj->is_enabled = true;
	const auto object = Engine::Object::ObjectManager::Instance().get_object_info(item_id);
	auto& tr = slot->transform;
	float x = tr.global_pos.x + tr.size.x * 0.5f;
	float y = tr.global_pos.y + tr.size.y * 0.5f;

	//std::print("Test is dirty: {}\n", tooltip.text->_is_dirty());

	tooltip.obj->transform.set_local_pos(x, y);
	//tooltip.obj->transform.force_update();

	//std::print("Test is dirty: {}\n", tooltip.text->_is_dirty());
	tooltip.text->set_text(object->name);
	//tooltip.text->force_update();
}

void Inventory_UI::hide_tooltip() {
	tooltip.obj->is_enabled = false;
}

void Inventory_UI::show_captured_item(uint16_t item_id, uint16_t item_amount) {
	if (item_id < 2) return;
	const auto object = Engine::Object::ObjectManager::Instance().get_object_info(item_id);
	if (!object) return;

	captured_item.obj->is_enabled = true;
	captured_item.icon->set_sprite(object->sprites[0]);

	text_builder.add_int(item_amount);
	captured_item.text->set_text(text_builder.data());
	text_builder.reset();
}

void Inventory_UI::hide_captured_item() {
	captured_item.obj->is_enabled = false;
}

void Inventory_UI::update_slot_item(uint16_t slot, SlotType slot_type, uint16_t object_id, uint16_t object_amount) {
	uint16_t amount;
	uint32_t sprite_id;
	if (object_id == 0) {
		amount = 0;
		sprite_id = 0;
	}
	else {
		text_builder.add_int(object_amount);
		auto* object = Engine::Object::ObjectManager::Instance().get_object_info(object_id);
		sprite_id = object->sprites[0];
	}

	if (slot_type == SlotType::ChestSlot) {
		chest_slots[slot].item->set_sprite(sprite_id);
		chest_slots[slot].text->set_text(text_builder.data());
	}
	else {
		slots[slot].item->set_sprite(sprite_id);
		slots[slot].text->set_text(text_builder.data());
		if (slot < 10) { // update item in HUD if it's one of the first 10 items
			HUD_UI::Instance().update_slot_item(slot, object_id, object_amount);
		}
	}
	text_builder.reset();;
}

void Inventory_UI::toggle_armor_tab() {
	armor_tab.task = move_tab(TabType::ArmorTab);
}

void Inventory_UI::toggle_craft_tab() {
	craft_tab.task = move_tab(TabType::CraftTab);
}

void Inventory_UI::toggle_handbook_tab() {
	handbook_tab.task = move_tab(TabType::HandbookTab);
}

void Inventory_UI::setup_slots(
	const float slots_x, const float slots_y,
	const float start_x, const float start_y,
	const float slot_offset, uint32_t slot_sprite,
	ItemSlotUI* slots, Engine::UI::UI_Obj_Ptr& parent
) {
	uint32_t i = 0;
	float current_x = start_x, current_y = start_y;
	for (uint32_t y = 0; y < slots_y; ++y) {
		current_x = start_x;
		for (uint32_t x = 0; x < slots_x; ++x) {
			auto slot = Engine::UI::UI_Creator::create_image(
				slot_sprite, glm::vec2(slot_size), glm::vec2(current_x, current_y), glm::vec4(1.0f, 1.0f, 1.0f, 0.85f)
			);
			auto slot_item = Engine::UI::UI_Creator::create_image(
				0, glm::vec2(slot_item_size), glm::vec2(0.0f)
			);
			auto slot_item_image = slot_item->get_component<Engine::UI::Image>();
			slot_item_image->is_interactable = true;
			slot_item_image->blocks_input = true;

			auto* slot_script = slot_item->add_component_behaviour<SlotScript>();
			slot_script->set_slot_obj(slot);
			slot_script->set_slot_index(i);

			slot.add_child(slot_item);
			slots[i].obj = slot;
			slots[i].frame = slot->get_component<Engine::UI::Image>();
			slots[i].item = slot_item_image;

			parent.add_child(slot);
			current_x += slot_size + slot_offset;
			++i;
		}
		current_y -= slot_size + slot_offset;
	}
}

void Inventory_UI::setup_slots_text(
	const float slots_x, const float slots_y,
	const float start_x, const float start_y,
	const float slot_offset,
	ItemSlotUI* slots, Engine::UI::UI_Obj_Ptr& parent
) {
	uint32_t i = 0;
	float current_x = start_x, current_y = start_y;
	for (uint32_t y = 0; y < slots_y; ++y) {
		current_x = start_x;
		for (uint32_t x = 0; x < slots_x; ++x) {
			auto slot_text = Engine::UI::UI_Creator::create_SDF_text(
				glm::vec2(slot_size), glm::vec2(current_x, current_y), "", 0.04f, glm::vec4(1.0f), Engine::UI::SDF_Text::TextAlign::BottomLeft
			);
			slots[i].text = slot_text->get_component<Engine::UI::SDF_Text>();

			parent.add_child(slot_text);
			current_x += slot_size + slot_offset;
			++i;
		}
		current_y -= slot_size + slot_offset;
	}
}

void Inventory_UI::setup_base_inventory_slots() {
	slots.resize(SLOTS_COUNT);
	chest_slots.resize(CHEST_SLOTS_COUNT);

	const float slot_offset = 0.01f;
	float total_length = SLOTS_COUNT * slot_size + (SLOTS_COUNT - 1) * slot_offset;
	const float start_x = slot_size * 0.5f + 0.03f;
	float start_y = -0.09f;

	uint32_t slot_sprite = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:BaseSlot").value();
	uint32_t chest_slot_sprite = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:ChestSlot").value();

	// regular slots
	slots_holder = Engine::UI::UI_Creator::create_ui_empty_object();
	slots_holder->transform.set_anchor(Engine::UI::UI_Transform::Anchor::TopLeft);
	setup_slots(10, 5, start_x, start_y, slot_offset, slot_sprite, slots.data(), slots_holder);
	setup_slots_text(10, 5, start_x, start_y, slot_offset, slots.data(), slots_holder);

	// chest slots
	start_y -= (slot_size + slot_offset) * 5.5f;
	chest_slots_holder = Engine::UI::UI_Creator::create_ui_empty_object();
	chest_slots_holder->transform.set_anchor(Engine::UI::UI_Transform::Anchor::TopLeft);
	setup_slots(10, 4, start_x, start_y, slot_offset, chest_slot_sprite, chest_slots.data(), chest_slots_holder);
	setup_slots_text(10, 4, start_x, start_y, slot_offset, chest_slots.data(), chest_slots_holder);

	canvas->add_object(slots_holder);
	canvas->add_object(chest_slots_holder);
}

void Inventory_UI::setup_tooltip() {
	uint32_t tooltip_sprite = Engine::Resource::SpriteManager::Instance().get_sprite9sliced_id("Core:UI_Frame1").value();
	tooltip.obj = Engine::UI::UI_Creator::create_image9sliced(
		tooltip_sprite, glm::vec2(1.0f, 0.2f), glm::vec2(-0.5f), glm::vec4(1.0f), 0.02f
	);
	auto tooltip_text_obj = Engine::UI::UI_Creator::create_SDF_text(
		glm::vec2(0.96f, 0.16f), glm::vec2(0.02f, -0.02f), "Item Info", 0.05f, glm::vec4(1.0f), Engine::UI::SDF_Text::TextAlign::TopLeft
	);
	tooltip.obj.add_child(tooltip_text_obj);
	tooltip.obj->transform.set_pivot(0.0f, 1.0f);
	tooltip_text_obj->transform.set_pivot(0.0f, 1.0f);
	tooltip.icon = tooltip.obj->get_component<Engine::UI::Image>();
	tooltip.text = tooltip_text_obj->get_component<Engine::UI::SDF_Text>();
	//tooltip.text->set_widget_size_adaptation(Engine::UI::SDF_Text::TextWidgetAdapt::HeightAdaptation);

	canvas->add_object(tooltip.obj);
}

void Inventory_UI::setup_captured_item() {
	uint32_t unknown_object_sprite_id = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:UnknownItem").value();
	captured_item.obj = Engine::UI::UI_Creator::create_image(
		unknown_object_sprite_id, glm::vec2(slot_item_size), glm::vec2(0.0f)
	);
	auto captured_item_text_obj = Engine::UI::UI_Creator::create_SDF_text(
		glm::vec2(slot_size), glm::vec2(0.0f), "9999", 0.04f, glm::vec4(1.0f), Engine::UI::SDF_Text::TextAlign::BottomLeft
	);
	captured_item.obj.add_child(captured_item_text_obj);
	captured_item.icon = captured_item.obj->get_component<Engine::UI::Image>();
	captured_item.text = captured_item_text_obj->get_component<Engine::UI::SDF_Text>();

	canvas->add_object(captured_item.obj);
}

void Inventory_UI::setup_tabs_buttons() {
	uint32_t armor_tab_sprite = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:ArmorTab").value();
	uint32_t craft_tab_sprite = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:CraftTab").value();
	uint32_t handbook_tab_sprite = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:HandbookTab").value();

	auto button_armor_obj = Engine::UI::UI_Creator::create_button_image(glm::vec2(0.15f), glm::vec2(-1.0f, 0.09f), false, armor_tab_sprite);
	auto button_craft_obj = Engine::UI::UI_Creator::create_button_image(glm::vec2(0.15f), glm::vec2(-0.84f, 0.09f), false, craft_tab_sprite);
	auto button_handbook_obj = Engine::UI::UI_Creator::create_button_image(glm::vec2(0.15f), glm::vec2(-0.68f, 0.09f), false, handbook_tab_sprite);

	button_armor_obj->transform.set_anchor(Engine::UI::UI_Transform::Anchor::BottomRight);
	button_craft_obj->transform.set_anchor(Engine::UI::UI_Transform::Anchor::BottomRight);
	button_handbook_obj->transform.set_anchor(Engine::UI::UI_Transform::Anchor::BottomRight);

	button_armor_obj->get_component<Engine::UI::Button>()->on_button_click.set_callback_method<Inventory_UI, &Inventory_UI::toggle_armor_tab>(&Inventory_UI::Instance());
	button_craft_obj->get_component<Engine::UI::Button>()->on_button_click.set_callback_method<Inventory_UI, &Inventory_UI::toggle_craft_tab>(&Inventory_UI::Instance());
	button_handbook_obj->get_component<Engine::UI::Button>()->on_button_click.set_callback_method<Inventory_UI, &Inventory_UI::toggle_handbook_tab>(&Inventory_UI::Instance());

	canvas->add_object(button_armor_obj);
	canvas->add_object(button_craft_obj);
	canvas->add_object(button_handbook_obj);
}

void Inventory_UI::setup_armor_tab() {
	uint32_t armor_tab_sprite = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:ArmorTab").value();
	armor_tab.min_x = 1.5f; armor_tab.max_x = 2.1f;
	armor_tab.obj = Engine::UI::UI_Creator::create_image(armor_tab_sprite, glm::vec2(0.5f, 1.0f), glm::vec2(armor_tab.max_x, 0.0f));
	canvas->add_object(armor_tab.obj);
}

void Inventory_UI::setup_craft_tab() {
	craft_tab.setup();
	canvas->add_object(craft_tab.obj);
}

void Inventory_UI::setup_handbook_tab() {
	uint32_t frame_sprite = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:HandbookTab").value();
	handbook_tab.min_x = 1.0f; handbook_tab.max_x = 2.2f;
	handbook_tab.obj = Engine::UI::UI_Creator::create_image(frame_sprite, glm::vec2(1.0f, 1.0f), glm::vec2(handbook_tab.max_x, 0.0f));
	canvas->add_object(handbook_tab.obj);
}

Engine::Util::CoroutineTask Inventory_UI::move_tab(TabType type) {
	bool tab_open;
	float tab_min_x, tab_max_x;
	Engine::UI::UI_Obj_Ptr tab;

	if (type == TabType::ArmorTab) {
		tab = armor_tab.obj; tab_min_x = armor_tab.min_x; tab_max_x = armor_tab.max_x;
		armor_tab.is_open = !armor_tab.is_open; tab_open = armor_tab.is_open;
	}
	else if (type == TabType::CraftTab) {;
		tab = craft_tab.obj; tab_min_x = craft_tab.min_x; tab_max_x = craft_tab.max_x;
		craft_tab.is_open = !craft_tab.is_open; tab_open = craft_tab.is_open;
	}
	else {
		tab = handbook_tab.obj; tab_min_x = handbook_tab.min_x; tab_max_x = handbook_tab.max_x;
		handbook_tab.is_open = !handbook_tab.is_open; tab_open = handbook_tab.is_open;
	}
	const float tab_total_dist = tab_max_x - tab_min_x;
	const float velocity = TABS_MOVE_VELOCITY * tab_total_dist;

	if (tab_open) {
		tab->is_enabled = true; // enable always if opened
		while (true) {
			auto& tr = tab->transform;
			if (tr.global_pos.x <= tab_min_x) {
				break;
			}
			const float max_dx = -velocity * Engine::Util::TimeManager::deltaTime;
			const float min_dx = max_dx * 0.1f;
			const float dist_delta = (tr.global_pos.x - tab_min_x) / tab_total_dist;
			const float dx = std::lerp(min_dx, max_dx, dist_delta); // move a bit slower when close to opened position

			tr.translate(dx, 0.0f);
			co_await Engine::Util::WaitForFrame{};
		}
	}
	else {
		while (true) {
			auto& tr = tab->transform;
			if (tr.global_pos.x >= tab_max_x) {
				break;
			}
			tr.translate(velocity * Engine::Util::TimeManager::deltaTime, 0.0f);
			co_await Engine::Util::WaitForFrame{};
		}
		tab->is_enabled = false; // disable when closed and in closed pos
	}
}