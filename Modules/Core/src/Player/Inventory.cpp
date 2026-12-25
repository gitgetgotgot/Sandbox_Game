#include "Core/Player/Inventory.h"
#include "Core/System/CraftingSystem.h"
#include "Core/GameUI/Inventory_UI.h"
#include "Core/GameUI/HUD_UI.h"
#include <DeviceSystem/DeviceContext.h>
#include <Utility/TimeManager.h>
#include <Resources/CoreTags.h>
#include <Utility/Co_Awaitables.h>
#include <unordered_map>

void Inventory::init() {
	// TEST
	for (uint32_t i = 0; i < 10; ++i) {
		auto& item = items[i];
		item.item_id = rand() % 30 + 2;
		item.amount = rand() % 9999 + 1;
	}
	items[10].item_id = 7;
	items[10].amount = 500;

	for (uint32_t i = 0; i < INVENTORY_SIZE; ++i) {
		auto& item = items[i];
		Inventory_UI::Instance().update_slot_item(i, SlotType::BaseSlot, item.item_id, item.amount);
	}
	HUD_UI::Instance().change_selected_item_pos(0, items[0].item_id);
	CraftSystem::Instance().notify_update();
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
		else {
			if (DeviceContext::keyBoard.key_is_pressed(Key::Key::KeyM)) {
				CraftSystem::Instance().notify_update();
			}
			if (CraftSystem::Instance().should_update() && Inventory_UI::Instance().craft_tab.obj->is_enabled && !hold_crafting) {
				update_available_crafts();
			}
		}
	}
}

void Inventory::show_tooltip(Engine::UI::UI_Obj_Ptr slot, SlotType slot_type, uint16_t slot_index) {
	// tooltip information can be updated if item slot is known
	uint16_t item_id = (slot_type == SlotType::ChestSlot) ? active_chest_items_ptr[slot_index].item_id : items[slot_index].item_id;
	Inventory_UI::Instance().show_tooltip(slot, slot_index, item_id);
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
			CraftSystem::Instance().notify_update();
			return true;
		}
		else if (slot.item_id == item_id) {
			slot.amount += amount;
			if (slot.amount > MAX_STACK_COUNT) {
				amount = slot.amount - MAX_STACK_COUNT;
				slot.amount = 9999;
			}
			Inventory_UI::Instance().update_slot_item(i, SlotType::BaseSlot, slot.item_id, slot.amount);
			CraftSystem::Instance().notify_update();
			return true;
		}
	}
	return false;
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
	
	if (cursor_item.item_id == 0 && slot->item_id == 0) return;

	// swap if different IDs
	if (cursor_item.item_id != slot->item_id) {
		swap_item_slots(cursor_item, *slot);
		if (cursor_item.item_id != 0)
			Inventory_UI::Instance().show_captured_item(cursor_item.item_id, cursor_item.amount);
		else
			Inventory_UI::Instance().hide_captured_item();
		Inventory_UI::Instance().update_slot_item(slot_index, slot_type, slot->item_id, slot->amount);
	}
	// place item to slot from cursor
	else {
		place_item_to_slot(*slot, cursor_item.amount);
		Inventory_UI::Instance().update_slot_item(slot_index, slot_type, slot->item_id, slot->amount);
	}
	CraftSystem::Instance().notify_update();
}

void Inventory::on_slot_MRB_down(uint16_t slot_index, SlotType slot_type) {
	Engine::Resource::InventorySlot* slot = nullptr;
	if (slot_type == SlotType::BaseSlot) {
		slot = &items[slot_index];
	}
	else if (slot_type == SlotType::ChestSlot && active_chest_items_ptr) {
		slot = &active_chest_items_ptr[slot_index];
	}

	if (cursor_item.item_id == 0 && slot->item_id == 0) return;

	// take half of stack from slot if cursor is empty
	if (cursor_item.item_id == 0 && slot->item_id != 0) {
		cursor_item.item_id = slot->item_id;
		if (slot->amount % 2 == 0)
			cursor_item.amount = slot->amount / 2;
		else
			cursor_item.amount = slot->amount / 2 + 1;
		slot->amount -= cursor_item.amount;
		if (slot->amount == 0) slot->item_id = 0;
	}
	// place one item from cursor stack to slot
	else if (slot->item_id == 0 || slot->item_id == cursor_item.item_id) {
		if (slot->amount == MAX_STACK_COUNT) return;
		if (slot->item_id == 0) slot->amount = 0;
		slot->item_id = cursor_item.item_id;
		++slot->amount;
		--cursor_item.amount;
		if (cursor_item.amount == 0) cursor_item.item_id = 0;
	}
	Inventory_UI::Instance().show_captured_item(cursor_item.item_id, cursor_item.amount);
	Inventory_UI::Instance().update_slot_item(slot_index, slot_type, slot->item_id, slot->amount);
	CraftSystem::Instance().notify_update();
}

void Inventory::on_craft_slot_MLB_down(uint16_t slot_index, SlotType slot_type) {
	if (slot_type == SlotType::AvailableCraftSlot) {
		select_craftable_item(slot_index);
	}
	else if (slot_type == SlotType::CraftSlot) {
		begin_hold_craft();
	}
}

void Inventory::begin_hold_craft() {
	if (!craft_item()) {
		Inventory_UI::Instance().craft_tab.clear_selected_craft();
		return;
	}
	hold_craft_task = start_crafting_item();
	hold_crafting = true;
}

void Inventory::cancel_hold_craft() {
	if (!hold_crafting) return;
	hold_craft_task = {};
	hold_crafting = false;
	CraftSystem::Instance().notify_update();
}

bool Inventory::craft_item() {
	const auto& craft = Engine::Core::Craft::CraftManager::Instance().get_craft(static_cast<uint16_t>(selected_craftable_item_id));

	if (cursor_item.item_id != 0 && cursor_item.item_id != craft.item_id) return false;
	if (cursor_item.amount + craft.item_amount > MAX_STACK_COUNT) return false;

	std::vector<std::pair<uint16_t/*slot_index*/, uint16_t/*slot_amount*/>> slots_to_use;
	slots_to_use.reserve(5);

	// find needed items
	for (auto& needed_item : craft.items_needed) {
		uint32_t current_amount_met = 0;

		for (uint32_t i = 0; i < INVENTORY_MAIN_SIZE; ++i) {
			const auto& item = items[i];
			if (item.item_id == needed_item.item_id) {
				if (current_amount_met + item.amount < needed_item.amount) {
					current_amount_met += item.amount;
					slots_to_use.emplace_back(i, item.amount);
				}
				else {
					slots_to_use.emplace_back(i, needed_item.amount - current_amount_met);
					current_amount_met = needed_item.amount;
					break;
				}
			}
		}

		if (current_amount_met != needed_item.amount) return false;
	}

	// spend needed items
	for (auto& [index, amount] : slots_to_use) {
		auto& item = items[index];
		item.amount -= amount;
		if (item.amount == 0) item.item_id = 0;
		Inventory_UI::Instance().update_slot_item(index, SlotType::BaseSlot, item.item_id, item.amount);
	}
	cursor_item.item_id = craft.item_id;
	cursor_item.amount += craft.item_amount;
	Inventory_UI::Instance().show_captured_item(cursor_item.item_id, cursor_item.amount);
	return true;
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

void Inventory::swap_item_slots(Engine::Resource::InventorySlot& s1, Engine::Resource::InventorySlot& s2) {
	const uint16_t temp_id = s1.item_id; const uint16_t temp_amount = s1.amount;
	s1.item_id = s2.item_id; s1.amount = s2.amount;
	s2.item_id = temp_id; s2.amount = temp_amount;
}

bool Inventory::place_item_to_slot(Engine::Resource::InventorySlot& slot, uint16_t amount) {
	slot.amount += amount;
	cursor_item.amount -= amount;
	if (slot.amount > MAX_STACK_COUNT) {
		cursor_item.amount += slot.amount - MAX_STACK_COUNT;
		slot.amount = MAX_STACK_COUNT;
		Inventory_UI::Instance().show_captured_item(cursor_item.item_id, cursor_item.amount);
		return false;
	}
	cursor_item.item_id = 0;
	Inventory_UI::Instance().hide_captured_item();
	return true;
}

Engine::Util::CoroutineTask Inventory::start_crafting_item() {
	float interval = 0.5f;
	const float min_interval = 0.05f;
	const float decay = 0.85f;

	co_await Engine::Util::WaitForSeconds(interval);
	while (true) {
		if (!craft_item()) {
			cancel_hold_craft();
			Inventory_UI::Instance().craft_tab.clear_selected_craft();
			co_return;
		}
		interval = std::max(min_interval, interval * decay);
		co_await Engine::Util::WaitForSeconds(interval);
	}
}

void Inventory::select_craftable_item(uint16_t index) {
	selected_craftable_item_index = index;
	selected_craftable_item_id = CraftSystem::Instance().get_available_crafts()[selected_craftable_item_index];
	Inventory_UI::Instance().craft_tab.update_selected_craft(selected_craftable_item_id);
}

void Inventory::update_available_crafts() {
	std::vector<uint16_t> flags;
	flags.emplace_back(Engine::Core::Tags::TAG_NONE);
	flags.emplace_back(Engine::Core::Tags::TAG_WORKBENCH);
	CraftSystem::Instance().update_available_crafts(items, 50, flags);
	Inventory_UI::Instance().craft_tab.update_available_crafts();

	bool current_craft_available = false;
	for (const auto& craft_id : CraftSystem::Instance().get_available_crafts()) {
		if (craft_id == selected_craftable_item_id) {
			current_craft_available = true;
			break;
		}
	}
	if (!current_craft_available) {
		Inventory_UI::Instance().craft_tab.clear_selected_craft();
	}
}