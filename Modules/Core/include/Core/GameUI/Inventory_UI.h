#pragma once
#include <Core/GameUI/InventoryBaseUI.h>
#include <Core/GameUI/CraftTabUI.h>
#include <vector>

class Inventory_UI {
	friend class Inventory;
public:
	static Inventory_UI& Instance() {
		static Inventory_UI i;
		return i;
	}
	void update();
	void enable(bool state);
	bool enabled();
	void setup();

	void toggle_chest_slots(bool state);

	void show_tooltip(Engine::UI::UI_Obj_Ptr slot, uint16_t slot_index, uint16_t item_id);
	void hide_tooltip();

	void show_captured_item(uint16_t item_id, uint16_t item_amount);
	void hide_captured_item();

	void update_slot_item(uint16_t slot, SlotType slot_type, uint16_t object_id, uint16_t object_amount);

	void toggle_armor_tab();
	void toggle_craft_tab();
	void toggle_handbook_tab();
private:
	Inventory_UI() = default;
	~Inventory_UI() = default;

	void setup_slots(
		const float slots_x, const float slots_y,
		const float start_x, const float start_y,
		const float slot_offset, uint32_t slot_sprite,
		ItemSlotUI* slots, Engine::UI::UI_Obj_Ptr& parent
	);
	void setup_slots_text(
		const float slots_x, const float slots_y,
		const float start_x, const float start_y,
		const float slot_offset,
		ItemSlotUI* slots, Engine::UI::UI_Obj_Ptr& parent
	);

	void setup_base_inventory_slots();
	void setup_tooltip();
	void setup_captured_item();
	void setup_tabs_buttons();
	void setup_armor_tab();
	void setup_craft_tab();
	void setup_handbook_tab();

	Engine::Util::CoroutineTask move_tab(TabType type);
private:
	Engine::Util::TextBufferBuilder text_builder;
	Engine::UI::UI_Canvas_Ptr canvas;

	static constexpr uint32_t SLOTS_COUNT = 50;
	static constexpr uint32_t CHEST_SLOTS_COUNT = 50;
	static constexpr float slot_size = 0.12f;
	static constexpr float slot_item_size = 0.09f;
private:
	Engine::UI::UI_Obj_Ptr slots_holder;
	std::vector<ItemSlotUI> slots;

	Engine::UI::UI_Obj_Ptr chest_slots_holder;
	std::vector<ItemSlotUI> chest_slots;

	InfoWidgetUI tooltip;
	InfoWidgetUI captured_item;

	const float TABS_MOVE_VELOCITY = 5.0f;
	TabUI armor_tab;
	CraftTabUI craft_tab;
	TabUI handbook_tab;
};