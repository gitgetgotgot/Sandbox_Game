#pragma once
#include "Core/System/Craft.h"
#include "Core/Player/SlotType.h"
#include <UI/UI_Object.h>
#include <Resources/ResourceData.h>
#include <Utility/CoroutineTask.h>

class Inventory {
public:
	static Inventory& Instance() {
		static Inventory i;
		return i;
	}
	void init();
	void toggle_inventory();
	void update();
	
	void show_tooltip(Engine::UI::UI_Obj_Ptr slot, SlotType slot_type, uint16_t slot_index);
	void hide_tooltip();

	// returns true if specified <Amount> of this <Item> was placed in inventory
	bool place_item(uint16_t item_id, uint16_t amount);
	void spend_active_item();
	void on_slot_MLB_down(uint16_t slot_index, SlotType slot_type);
	void on_slot_MRB_down(uint16_t slot_index, SlotType slot_type);
	void on_craft_slot_MLB_down(uint16_t slot_index, SlotType slot_type);
	void begin_hold_craft();
	void cancel_hold_craft();
	bool craft_item();

	uint16_t get_active_item_id() const;
	void open_chest(Engine::Resource::InventorySlot* chest_slots_ptr);

	bool is_open = false;
	bool has_open_chest = false;
private:
	void swap_item_slots(Engine::Resource::InventorySlot& s1, Engine::Resource::InventorySlot& s2);
	// return TRUE if all amount was placed
	bool place_item_to_slot(Engine::Resource::InventorySlot& slot, uint16_t amount);
	Engine::Util::CoroutineTask start_crafting_item();
	void select_craftable_item(uint16_t index);
	void update_available_crafts();
	static const uint32_t INVENTORY_SIZE = 50;
	static const uint32_t INVENTORY_MAIN_SIZE = 50;
	static const uint32_t INVENTORY_CHEST_SIZE = 40;
	static const uint16_t MAX_STACK_COUNT = 9999;

	Engine::Resource::InventorySlot items[INVENTORY_SIZE] = {};
	Engine::Resource::InventorySlot cursor_item;
	Engine::Resource::InventorySlot* active_chest_items_ptr = nullptr;
	int selected_craftable_item_id = -1;
	uint32_t selected_craftable_item_index = 0;
	Engine::Util::CoroutineTask hold_craft_task;
	bool hold_crafting = false;

	static const uint8_t hotbar_max_slot = 9;
	uint8_t current_active_hotbar_slot = 0;
	uint32_t index_of_last_slot_used = 0;
};