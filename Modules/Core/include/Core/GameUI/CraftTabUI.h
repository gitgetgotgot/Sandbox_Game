#pragma once
#include <Core/GameUI/InventoryBaseUI.h>
#include <Utility/TextBufferBuilder.h>

struct CraftTabUI : TabUI {
	void setup();
	void add_available_craft_slots(uint32_t count);
	void add_info_craft_slots(uint32_t count);

	void update_available_crafts();
	void update_selected_craft(uint32_t craftable_item_id);
	void clear_selected_craft();

	Engine::Util::TextBufferBuilder text_builder;

	std::vector<ItemSlotUI> slots;
	std::vector<ItemSlotUI> info_slots;
	Engine::UI::UI_Component_Ptr<Engine::UI::ScrollView> scroll_view;
	Engine::UI::UI_Component_Ptr<Engine::UI::ContentLayout> content_layout;
	Engine::UI::UI_Obj_Ptr content_obj;
	Engine::UI::UI_Component_Ptr<Engine::UI::ScrollView> info_scroll_view;
	Engine::UI::UI_Component_Ptr<Engine::UI::ContentLayout> info_content_layout;
	Engine::UI::UI_Obj_Ptr info_content_obj;
	ItemSlotUI main_craft_slot;
};