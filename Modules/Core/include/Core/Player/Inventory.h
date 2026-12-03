#pragma once
#include "Core/System/Craft.h"
#include "Core/Player/SlotType.h"
#include <Resources/ResourceData.h>
#include <glm/ext/vector_float2.hpp>

struct TooltipData {
	glm::vec2 inner_size{ 0.f, 0.f };
	uint16_t item_id;
};

struct DynamicSlot {
	float current_size = 0.1f;
	glm::vec2 current_pos{ 0.0f };
	Engine::Resource::InventorySlot item_data;
};

class Inventory {
public:
	static Inventory& Instance() {
		static Inventory i;
		return i;
	}
	void init();
	void toggle_inventory();
	void update();
	
	void show_tooltip(uint32_t slot_index);
	void hide_tooltip();

	// returns true if specified <Amount> of this <Item> was placed in inventory
	bool place_item(uint16_t item_id, uint16_t amount);
	void craft_item();
	void spend_active_item();
	void on_slot_MLB_down(uint16_t slot_index, SlotType slot_type);
	void on_slot_MRB_down(uint16_t slot_index, SlotType slot_type);

	uint16_t get_active_item_id() const;
	void open_chest(Engine::Resource::InventorySlot* chest_slots_ptr);
	void update_crafts();
	Engine::Core::Craft::CraftableItem& get_craft_item(uint32_t craft_index);

	bool is_open = false;
	bool has_open_chest = false;

	static const uint32_t INVENTORY_SIZE = 50;
	static const uint32_t INVENTORY_MAIN_SIZE = 50;
	static const uint32_t INVENTORY_CHEST_SIZE = 40;
	static const uint16_t MAX_STACK_COUNT = 9999;

	Engine::Resource::InventorySlot items[INVENTORY_SIZE] = {};
	Engine::Resource::InventorySlot cursor_item;
	Engine::Resource::InventorySlot* active_chest_items_ptr = nullptr;

	uint32_t current_crafts_available = 160;
	int current_craftable_item_index = 0;
private:
	static const uint8_t hotbar_max_slot = 9;
	uint8_t current_active_hotbar_slot = 0;
	uint32_t index_of_last_slot_used = 0;

	/*
	bool can_scroll_craft_slots = false;
	bool should_update_available_crafts = false;
	bool helper_slots_are_visible = false;

	bool craft_slots_move_up = false;
	float craft_slots_move_speed = 0.84f;
	float craft_slots_move_dist = 0.14f;
	float current_slots_y_delta = 0.0f;

	float last_craft_slot_up_y;
	float last_craft_slot_bottom_y;
	float craft_slots_start_y;

	float craft_lb_hold_time = 0.0f;
	float craft_lb_hold_delta_time = 0.5f;
	bool crafting_with_lb_hold = false;
	*/
};