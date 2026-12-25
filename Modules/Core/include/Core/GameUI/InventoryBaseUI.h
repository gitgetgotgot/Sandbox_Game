#pragma once
#include <cstdint>
#include <UI/UI_Creator.h>
#include <UI/Widgets/SDF_Text.h>
#include <UI/Widgets/ScrollView.h>
#include <UI/Widgets/Image.h>
#include <Core/Player/SlotType.h>
#include <Utility/CoroutineTask.h>

enum TabType : uint8_t {
	ArmorTab, CraftTab, HandbookTab
};

struct ItemSlotUI {
	Engine::UI::UI_Obj_Ptr obj{};
	Engine::UI::UI_Component_Ptr<Engine::UI::Image> frame{};
	Engine::UI::UI_Component_Ptr<Engine::UI::Image> item{};
	Engine::UI::UI_Component_Ptr<Engine::UI::SDF_Text> text{};
};

struct InfoWidgetUI {
	Engine::UI::UI_Obj_Ptr obj{};
	Engine::UI::UI_Component_Ptr<Engine::UI::Image> icon{};
	Engine::UI::UI_Component_Ptr<Engine::UI::SDF_Text> text{};
};

struct TabUI {
	Engine::UI::UI_Obj_Ptr obj{};
	bool is_open = false;
	Engine::Util::CoroutineTask task{};
	float min_x{}, max_x{};
};

template<typename SlotScriptType>
void create_item_slot(
	ItemSlotUI& slot_data, SlotType slot_type, uint32_t slot_sprite, bool slot_9_sliced, uint32_t slot_index,
	float slot_size, float item_size, bool has_text, float text_size
) {
	Engine::UI::UI_Obj_Ptr slot;
	if (slot_9_sliced) {
		slot = Engine::UI::UI_Creator::create_image9sliced(slot_sprite, glm::vec2(slot_size), glm::vec2(0.0f));
	}
	else {
		slot = Engine::UI::UI_Creator::create_image(slot_sprite, glm::vec2(slot_size), glm::vec2(0.0f));
	}
	auto slot_item = Engine::UI::UI_Creator::create_image(0, glm::vec2(item_size), glm::vec2(0.0f));
	auto slot_item_image = slot_item->get_component<Engine::UI::Image>();
	slot_item_image->set_interactable(true);
	slot_item_image->set_block_input(true);

	auto* slot_script = slot_item->add_component_behaviour<SlotScriptType>();
	slot_script->set_slot_obj(slot);
	slot_script->set_slot_index(slot_index);
	slot_script->set_slot_type(slot_type);

	slot.add_child(slot_item);
	slot_data.obj = slot;
	slot_data.frame = slot->get_component<Engine::UI::Image>();
	slot_data.item = slot_item_image;
	if (has_text) {
		auto slot_text = Engine::UI::UI_Creator::create_SDF_text(
			glm::vec2(slot_size), glm::vec2(0.0f), "", text_size, glm::vec4(1.0f), Engine::UI::SDF_Text::TextAlign::BottomLeft
		);
		slot_data.text = slot_text->get_component<Engine::UI::SDF_Text>();
		slot.add_child(slot_text);
	}
}