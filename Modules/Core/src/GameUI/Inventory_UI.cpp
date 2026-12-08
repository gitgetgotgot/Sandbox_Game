#include <Core/GameUI/Inventory_UI.h>
#include <Core/Player/SlotScript.h>
#include <Core/GameUI/HUD_UI.h>
#include <UI/UI_Creator.h>
#include <Resources/Sprite.h>
#include <DeviceSystem/DeviceContext.h>
#include <Objects/ObjectManager.h>

void Inventory_UI::update() {
	if (captured_item->is_enabled) {
		captured_item->transform.set_local_pos(DeviceContext::mouse.ortho_x_pos, DeviceContext::mouse.ortho_y_pos);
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

	const float slot_offset = 0.01f;
	float total_length = slots_count * slot_size + (slots_count - 1) * slot_offset;
	const float start_x = slot_size * 0.5f + 0.03f;
	float start_y = -0.09f;

	uint32_t slot_sprite = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:BaseSlot").value();
	uint32_t chest_slot_sprite = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:ChestSlot").value();

	auto setup_slots = [this](
		const float slots_x, const float slots_y,
		const float start_x, const float start_y,
		const float slot_offset, uint32_t slot_sprite,
		Engine::UI::UI_Component_Ptr<Engine::UI::Image>* slots,
		Engine::UI::UI_Component_Ptr<Engine::UI::Image>* slot_items,
		Engine::UI::UI_Obj_Ptr& parent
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
				slot_script->set_slot_index(i);

				slot.add_child(slot_item);
				slots[i] = slot->get_component<Engine::UI::Image>();
				slot_items[i] = slot_item_image;
				

				parent.add_child(slot);
				current_x += slot_size + slot_offset;
				++i;
			}
			current_y -= slot_size + slot_offset;
		}
	};

	auto setup_slots_text = [this](
		const float slots_x, const float slots_y,
		const float start_x, const float start_y,
		const float slot_offset,
		Engine::UI::UI_Component_Ptr<Engine::UI::SDF_Text>* slot_items_text,
		Engine::UI::UI_Obj_Ptr& parent
		) {
			uint32_t i = 0;
			float current_x = start_x, current_y = start_y;
			for (uint32_t y = 0; y < slots_y; ++y) {
				current_x = start_x;
				for (uint32_t x = 0; x < slots_x; ++x) {
					auto slot_text = Engine::UI::UI_Creator::create_SDF_text(
						glm::vec2(slot_size), glm::vec2(current_x, current_y), "", 0.04f, glm::vec4(1.0f), Engine::UI::SDF_Text::TextAlign::BottomLeft
					);
					slot_items_text[i] = slot_text->get_component<Engine::UI::SDF_Text>();

					parent.add_child(slot_text);
					current_x += slot_size + slot_offset;
					++i;
				}
				current_y -= slot_size + slot_offset;
			}
		};

	// regular slots
	slots_holder = Engine::UI::UI_Creator::create_ui_empty_object();
	slots_holder->transform.set_anchor(Engine::UI::UI_Transform::Anchor::TopLeft);
	setup_slots(10, 5, start_x, start_y, slot_offset, slot_sprite, slots, slot_items, slots_holder);
	setup_slots_text(10, 5, start_x, start_y, slot_offset, slot_items_text, slots_holder);

	// chest slots
	start_y -= (slot_size + slot_offset) * 5.5f;
	chest_slots_holder = Engine::UI::UI_Creator::create_ui_empty_object();
	chest_slots_holder->transform.set_anchor(Engine::UI::UI_Transform::Anchor::TopLeft);
	setup_slots(10, 4, start_x, start_y, slot_offset, chest_slot_sprite, chest_slots, chest_slot_items, chest_slots_holder);
	setup_slots_text(10, 4, start_x, start_y, slot_offset, chest_slot_items_text, chest_slots_holder);

	// item tooltip
	uint32_t tooltip_sprite = Engine::Resource::SpriteManager::Instance().get_sprite9sliced_id("Core:UI_Frame1").value();
	item_tooltip = Engine::UI::UI_Creator::create_image9sliced(
		tooltip_sprite, glm::vec2(1.0f, 0.2f), glm::vec2(-0.5f), glm::vec4(1.0f), 0.02f
	);
	auto tooltip_text_obj = Engine::UI::UI_Creator::create_SDF_text(
		glm::vec2(0.96f, 0.16f), glm::vec2(0.0f), "Item Info", 0.05f, glm::vec4(1.0f), Engine::UI::SDF_Text::TextAlign::TopLeft
	);
	item_tooltip.add_child(tooltip_text_obj);
	//item_tooltip->transform.set_pivot(0.0f, 1.0f);
	tooltip_text_obj->transform.set_pivot(0.5f, 1.0f);
	tooltip_frame = item_tooltip->get_component<Engine::UI::Image>();
	tooltip_text = tooltip_text_obj->get_component<Engine::UI::SDF_Text>();

	// captured item
	uint32_t unknown_object_sprite_id = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:UnknownItem").value();
	captured_item = Engine::UI::UI_Creator::create_image(
		unknown_object_sprite_id, glm::vec2(slot_item_size), glm::vec2(0.0f)
	);
	auto captured_item_text_obj = Engine::UI::UI_Creator::create_SDF_text(
		glm::vec2(slot_size), glm::vec2(0.0f), "9999", 0.04f, glm::vec4(1.0f), Engine::UI::SDF_Text::TextAlign::BottomLeft
	);
	captured_item.add_child(captured_item_text_obj);
	captured_item_image = captured_item->get_component<Engine::UI::Image>();
	captured_item_text = captured_item_text_obj->get_component<Engine::UI::SDF_Text>();

	canvas->add_object(slots_holder);
	canvas->add_object(chest_slots_holder);
	canvas->add_object(item_tooltip);
	canvas->add_object(captured_item);

	item_tooltip->is_enabled = false;
	captured_item->is_enabled = false;
	chest_slots_holder->is_enabled = false;
}

void Inventory_UI::toggle_chest_slots(bool state) {
	chest_slots_holder->is_enabled = state;
}

void Inventory_UI::show_tooltip(uint16_t item_id) {
	if (item_id == 0) return;
	item_tooltip->is_enabled = true;
	const auto object = Engine::Object::ObjectManager::Instance().get_object_info(item_id);
	tooltip_text->set_text(object->name);
}

void Inventory_UI::hide_tooltip() {
	item_tooltip->is_enabled = false;
}

void Inventory_UI::show_captured_item(uint16_t item_id, uint16_t item_amount) {
	if (item_id < 2) return;
	const auto object = Engine::Object::ObjectManager::Instance().get_object_info(item_id);
	if (!object) return;

	captured_item->is_enabled = true;
	captured_item_image->set_sprite(object->sprites[0]);

	text_builder.add_int(item_amount);
	captured_item_text->set_text(text_builder.data());
	text_builder.reset();
}

void Inventory_UI::hide_captured_item() {
	captured_item->is_enabled = false;
}

void Inventory_UI::update_slot_item(uint16_t slot, SlotType slot_type, uint16_t object_id, uint16_t object_amount) {
	if (object_id == 0) {
		if (slot_type == SlotType::BaseSlot) {
			slot_items[slot]->set_sprite(0);
			slot_items_text[slot]->set_text("");
		}
		else {
			chest_slot_items[slot]->set_sprite(0);
			chest_slot_items_text[slot]->set_text("");
		}
		if (slot < 10) {
			HUD_UI::Instance().update_slot_item(slot, 0, 0);
		}
		return;
	}

	auto* object = Engine::Object::ObjectManager::Instance().get_object_info(object_id);

	text_builder.add_int(object_amount);

	if (slot_type == SlotType::BaseSlot) {
		slot_items[slot]->set_sprite(object->sprites[0]);
		slot_items_text[slot]->set_text(text_builder.data());
		// update item in HUD if it's one of the first 10 items
		if (slot < 10) {
			HUD_UI::Instance().update_slot_item(slot, object_id, object_amount);
		}
	}
	else {
		chest_slot_items[slot]->set_sprite(object->sprites[0]);
		chest_slot_items_text[slot]->set_text(text_builder.data());
	}

	text_builder.reset();;
}