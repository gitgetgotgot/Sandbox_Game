#pragma once
#include <UI/Canvas.h>
#include <UI/Widgets/SDF_Text.h>
#include <UI/Widgets/Image.h>
#include <Utility/TextBufferBuilder.h>

class Inventory_UI {
public:
	static Inventory_UI& Instance() {
		static Inventory_UI i;
		return i;
	}
	void update();
	void enable(bool state);
	void setup();

	void toggle_chest_slots(bool state);

	void show_tooltip(uint16_t item_id);
	void hide_tooltip();

	void show_captured_item(uint16_t item_id, uint16_t item_amount);
	void hide_captured_item();

	void update_slot_item(uint8_t slot, uint16_t object_id, uint16_t object_amount);
	void update_chest_slot_item(uint8_t slot, uint16_t object_id, uint16_t object_amount);
private:
	Inventory_UI() = default;
	~Inventory_UI() = default;

	Engine::Util::TextBufferBuilder text_builder;

	Engine::UI::UI_Canvas_Ptr canvas;

	static constexpr uint32_t slots_count = 50;
	static constexpr uint32_t chest_slots_count = 50;
	static constexpr float slot_size = 0.12f;
	static constexpr float slot_item_size = 0.09f;

	Engine::UI::UI_Obj_Ptr slots_holder;
	Engine::UI::UI_Component_Ptr<Engine::UI::Image> slots[slots_count] = {};
	Engine::UI::UI_Component_Ptr<Engine::UI::Image> slot_items[slots_count] = {};
	Engine::UI::UI_Component_Ptr<Engine::UI::SDF_Text> slot_items_text[slots_count] = {};

	Engine::UI::UI_Obj_Ptr chest_slots_holder;
	Engine::UI::UI_Component_Ptr<Engine::UI::Image> chest_slots[chest_slots_count] = {};
	Engine::UI::UI_Component_Ptr<Engine::UI::Image> chest_slot_items[chest_slots_count] = {};
	Engine::UI::UI_Component_Ptr<Engine::UI::SDF_Text> chest_slot_items_text[chest_slots_count] = {};

	Engine::UI::UI_Obj_Ptr item_tooltip;
	Engine::UI::UI_Component_Ptr<Engine::UI::Image> tooltip_frame;
	Engine::UI::UI_Component_Ptr<Engine::UI::SDF_Text> tooltip_text;

	Engine::UI::UI_Obj_Ptr captured_item;
	Engine::UI::UI_Component_Ptr<Engine::UI::Image> captured_item_image;
	Engine::UI::UI_Component_Ptr<Engine::UI::SDF_Text> captured_item_text;
};