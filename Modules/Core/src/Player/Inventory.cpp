#include "Core/Player/Inventory.h"
#include "Core/System/CraftingSystem.h"
#include "Core/GameUI/Inventory_UI.h"
#include "Core/GameUI/HUD_UI.h"
#include <DeviceSystem/DeviceContext.h>
#include <Utility/TimeManager.h>

void Inventory::init() {
	// TEST
	for (uint32_t i = 0; i < 10; ++i) {
		auto& item = items[i];
		item.item_id = rand() % 30 + 2;
		item.amount = rand() % 9999 + 1;
	}

	for (uint32_t i = 0; i < INVENTORY_SIZE; ++i) {
		auto& item = items[i];
		Inventory_UI::Instance().update_slot_item(i, SlotType::BaseSlot, item.item_id, item.amount);
	}
	HUD_UI::Instance().change_selected_item_pos(0, items[0].item_id);
}

void Inventory::toggle_inventory() {
	is_open = !is_open;
	if (!is_open) {
		has_open_chest = false;
		active_chest_items_ptr = nullptr;
		Inventory_UI::Instance().enable(false);
		Inventory_UI::Instance().hide_tooltip();
		Inventory_UI::Instance().toggle_chest_slots(false);
	}
	else {
		Inventory_UI::Instance().enable(true);
	}
}

void Inventory::update() {
	if (!HUD_UI::Instance().console_enabled()) {
		if (DeviceContext::keyBoard.key_is_pressed(Key::Key::KeyE)) {
			toggle_inventory();
			return;
		}
		else if (DeviceContext::keyBoard.key_is_pressed(Key::KeyEscape) && is_open) {
			toggle_inventory();
			return;
		}
	}
	// update hotbar item selection if inventory UI is closed
	if (!is_open) {
		uint8_t new_hotbar_slot = current_active_hotbar_slot;
		if (DeviceContext::mouse.wheel_offset != 0.0f) {
			if (DeviceContext::mouse.wheel_offset < 0 && new_hotbar_slot < hotbar_max_slot) {
				new_hotbar_slot++;
			}
			else if (DeviceContext::mouse.wheel_offset > 0 && new_hotbar_slot > 0) {
				new_hotbar_slot--;
			}
		}
		for (uint16_t i = Key::Key1; i <= Key::Key9; i++) {
			if (DeviceContext::keyBoard.key_is_pressed(i)) {
				new_hotbar_slot = i - 49;
				break;
			}
		}
		if (DeviceContext::keyBoard.key_is_pressed(Key::Key0)) {
			new_hotbar_slot = 9;
		}
		if (current_active_hotbar_slot != new_hotbar_slot) {
			current_active_hotbar_slot = new_hotbar_slot;
			HUD_UI::Instance().change_selected_item_pos(current_active_hotbar_slot, items[current_active_hotbar_slot].item_id);
		}
		return;
	}

	/*
	if (current_player_flags != prev_player_flags) {
		should_update_available_crafts = true;
		prev_player_flags = current_player_flags;
	}

	if (should_update_available_crafts) {
		update_crafts();
	}
	*/
}

void Inventory::show_tooltip(uint32_t slot_index) {
	// tooltip information can be updated if item slot is known
	Inventory_UI::Instance().show_tooltip(items[slot_index].item_id);
}

void Inventory::hide_tooltip() {
	Inventory_UI::Instance().hide_tooltip();
}

bool Inventory::place_item(uint16_t item_id, uint16_t amount) {
	if (amount > MAX_STACK_COUNT) return false;
	if (item_id < 2) return false; // 0 and 1 are reserved for "Air" and "MultiBlockTile"

	for (uint16_t i = 0; i < INVENTORY_MAIN_SIZE; i++) {
		Engine::Resource::InventorySlot& slot = items[i];
		if (slot.item_id == 0) {
			slot.item_id = item_id;
			slot.amount = amount;
			Inventory_UI::Instance().update_slot_item(i, SlotType::BaseSlot, slot.item_id, slot.amount);
			return true;
		}
		else if (slot.item_id == item_id) {
			slot.amount += amount;
			if (slot.amount > MAX_STACK_COUNT) {
				amount = slot.amount - MAX_STACK_COUNT;
				slot.amount = 9999;
			}
			Inventory_UI::Instance().update_slot_item(i, SlotType::BaseSlot, slot.item_id, slot.amount);
			return true;
		}
	}
	return false;
}

void Inventory::craft_item() {
	//Engine::Resource::CraftableItem& item = get_craft_item(current_craftable_item_index);
	//if (cursor_item.item_id != item.item_id && cursor_item.item_id != 0) return;

	//for (auto& needed_item : item.items_needed) {
	//	uint16_t amount_needed = needed_item.amount;
	//	for (int i = 0; i < INVENTORY_MAIN_SIZE; i++) {
	//		Engine::Resource::InventorySlot& slot = items[i];
	//		if (slot.item_id == needed_item.item_id) {
	//			if (amount_needed <= slot.amount) {
	//				slot.amount -= amount_needed;
	//				if (slot.amount == 0) slot.item_id = 0;
	//				break;
	//			}
	//			else {
	//				amount_needed -= slot.amount;
	//				slot.item_id = 0; slot.amount = 0;
	//			}
	//		}
	//	}
	//}
	//cursor_item.item_id = item.item_id;
	//cursor_item.amount += item.item_amount;
	//should_update_available_crafts = true;
	//should_update_base_items = true;
}

void Inventory::spend_active_item() {
	Engine::Resource::InventorySlot& slot = items[current_active_hotbar_slot];
	slot.amount--;
	if (slot.amount == 0) slot.item_id = 0;
}

void Inventory::on_slot_MLB_down(uint16_t slot_index, SlotType slot_type) {
	Engine::Resource::InventorySlot* slot = nullptr;
	if (slot_type == SlotType::BaseSlot) {
		slot = &items[slot_index];
	}
	else if (slot_type == SlotType::ChestSlot && active_chest_items_ptr) {
		slot = &active_chest_items_ptr[slot_index];
	}

	//take item from slot if cursor is empty
	if (cursor_item.item_id == 0) {
		//stop if slot has no item
		if (slot->item_id == 0) return;

		cursor_item.item_id = slot->item_id;
		cursor_item.amount = slot->amount;
		Inventory_UI::Instance().show_captured_item(cursor_item.item_id, cursor_item.amount);
		slot->item_id = 0;
		slot->amount = 0;
		Inventory_UI::Instance().update_slot_item(slot_index, slot_type, 0, 0);
	}
	//place item to slot from cursor
	else {
		if (slot->item_id == 0) {
			slot->item_id = cursor_item.item_id;
			slot->amount = cursor_item.amount;
			Inventory_UI::Instance().update_slot_item(slot_index, slot_type, slot->item_id, slot->amount);
			cursor_item.item_id = 0;
			cursor_item.amount = 0;
			Inventory_UI::Instance().hide_captured_item();
		}
		else {
			//cursor and slot have the same item
			if (slot->item_id == cursor_item.item_id) {
				slot->amount += cursor_item.amount;
				if (slot->amount > MAX_STACK_COUNT) {
					cursor_item.amount = slot->amount - MAX_STACK_COUNT;
					slot->amount = MAX_STACK_COUNT;
					Inventory_UI::Instance().show_captured_item(cursor_item.item_id, cursor_item.amount);
				}
				else {
					cursor_item.item_id = 0;
					cursor_item.amount = 0;
					Inventory_UI::Instance().hide_captured_item();
				}
				Inventory_UI::Instance().update_slot_item(slot_index, slot_type, slot->item_id, slot->amount);
			}
			//have different items
			else {
				uint16_t temp_id = slot->item_id;
				uint16_t temp_amount = slot->amount;
				slot->item_id = cursor_item.item_id;
				slot->amount = cursor_item.amount;
				Inventory_UI::Instance().update_slot_item(slot_index, slot_type, slot->item_id, slot->amount);
				cursor_item.item_id = temp_id;
				cursor_item.amount = temp_amount;
				Inventory_UI::Instance().show_captured_item(cursor_item.item_id, cursor_item.amount);
			}
		}
	}
}

void Inventory::on_slot_MRB_down(uint16_t slot_index, SlotType slot_type) {
	Engine::Resource::InventorySlot* slot = nullptr;
	if (slot_type == SlotType::BaseSlot) {
		slot = &items[slot_index];
	}
	else if (slot_type == SlotType::ChestSlot && active_chest_items_ptr) {
		slot = &active_chest_items_ptr[slot_index];
	}

	//take one item from slot
	if (cursor_item.item_id == 0) {
		if (slot->item_id == 0) return;

		cursor_item.item_id = slot->item_id;
		cursor_item.amount++;
		slot->amount--;
		if (slot->amount == 0)
			slot->item_id = 0;
	}
	//place one item to slot from cursor
	else if (slot->item_id == 0 || slot->item_id == cursor_item.item_id) {
		slot->item_id = cursor_item.item_id;
		slot->amount++;
		cursor_item.amount--;
		if (cursor_item.amount == 0)
			cursor_item.item_id = 0;
	}
}

uint16_t Inventory::get_active_item_id() const {
	return items[current_active_hotbar_slot].item_id;
}

void Inventory::open_chest(Engine::Resource::InventorySlot* chest_slots_ptr) {
	active_chest_items_ptr = chest_slots_ptr;
	has_open_chest = true;
	is_open = true;
	Inventory_UI::Instance().enable(true);
	Inventory_UI::Instance().toggle_chest_slots(true);
}

void Inventory::update_crafts() {
	/*should_update_available_crafts = false;
	Engine::Resource::CraftingSystem::get_instance().update_available_crafts(items, INVENTORY_MAIN_SIZE, current_player_flags);
	current_crafts_available = CraftingSystem::get_instance().available_crafts.size();
	if (current_craftable_item_index >= current_crafts_available)
		current_craftable_item_index = current_crafts_available - 1;
	update_dynamic_craft_slots_items();*/
}

Engine::Core::Craft::CraftableItem& Inventory::get_craft_item(uint32_t craft_index) {
	// probably incorrect
	return Engine::Core::Craft::CraftManager::Instance().get_craft(craft_index);
}