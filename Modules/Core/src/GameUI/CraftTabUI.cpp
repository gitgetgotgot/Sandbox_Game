#include <Core/GameUI/CraftTabUI.h>
#include <Core/Player/SlotScript.h>
#include <UI/UI_Creator.h>
#include <Resources/Sprite.h>
#include <Core/System/Craft.h>
#include <Core/System/CraftingSystem.h>
#include <Objects/ObjectManager.h>

void CraftTabUI::setup() {
	min_x = 0.95f; max_x = 2.6f;

	uint32_t frame_sprite = Engine::Resource::SpriteManager::Instance().get_sprite9sliced_id("Core:UI_Frame0").value();
	obj = Engine::UI::UI_Creator::create_image9sliced(frame_sprite, glm::vec2(1.6f, 1.4f), glm::vec2(max_x, 0.0f), glm::vec4(1.0f), 0.04f);

	uint32_t white_sprite = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:White").value();
	auto scroll_bg = Engine::UI::UI_Creator::create_image(white_sprite, glm::vec2(1.52f, 0.8f), glm::vec2(0.0f, 0.8f), glm::vec4(0.22f, 0.184f, 0.165f, 1.0f));
	scroll_bg->transform.set_anchor(Engine::UI::UI_Transform::Anchor::BottomCenter);

	auto scroll_view_obj = Engine::UI::UI_Creator::create_scroll_view(glm::vec2(1.52f, 0.8f), glm::vec2(0.0f));
	scroll_view = scroll_view_obj->get_component<Engine::UI::ScrollView>();
	content_obj = scroll_view_obj.get_child_by_index(0);
	content_layout = content_obj->get_component<Engine::UI::ContentLayout>();
	content_layout->set_layout_type(Engine::UI::ContentLayout::LayoutType::LAYOUT_UNIFORM_GRID);
	content_layout->set_grid_size(9, 9);

	uint32_t thumb_sprite = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:UI_Button64p").value();
	auto scroll_bar_Y = Engine::UI::UI_Creator::create_scroll_bar(
		glm::vec2(0.04f, 0.8f), glm::vec2(0.04f, 0.8f), glm::vec2(0.07f), glm::vec2(-0.04f, 0.0f),
		false, true, white_sprite, thumb_sprite, glm::vec4(0.1f, 0.1f, 0.1f, 1.0f), glm::vec4(0.441f, 0.386f, 0.351f, 1.0f), true, false
	);
	scroll_bar_Y->transform.set_anchor(Engine::UI::UI_Transform::Anchor::MiddleRight);
	auto scrollbar = scroll_bar_Y->get_component<Engine::UI::ScrollBar>();
	scroll_view->has_vertical_scrollbar = true;
	scroll_view->bind_vertical_scrollbar(scrollbar);
	scroll_view_obj.add_child(scroll_bar_Y);

	scroll_bg.add_child(scroll_view_obj);
	obj.add_child(scroll_bg);

	// Category buttons
	uint32_t handbook_sprite = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:HandbookTab").value();
	const float buttons_size = 0.12f;
	const float offset = 0.01f;
	float x_pos = 0.05f + buttons_size * 0.5f;
	float y_pos = -0.04f - buttons_size * 0.5f;
	for (uint32_t i = 0; i < 10; ++i) {
		auto button = Engine::UI::UI_Creator::create_button_image(glm::vec2(buttons_size), glm::vec2(x_pos, y_pos), false, handbook_sprite);
		button->transform.set_anchor(Engine::UI::UI_Transform::Anchor::TopLeft);
		obj.add_child(button);
		x_pos += offset + buttons_size;
	}

	// Slots for available crafts
	add_available_craft_slots(81); // 9 X 9 GRID by default

	// Crafting Area
	uint32_t craft_tab_sprite = Engine::Resource::SpriteManager::Instance().get_sprite9sliced_id("Core:TabFrame0").value();
	uint32_t main_craft_sprite = Engine::Resource::SpriteManager::Instance().get_sprite9sliced_id("Core:MainCraftSlot").value();
	auto craft_bg = Engine::UI::UI_Creator::create_image9sliced(craft_tab_sprite, glm::vec2(1.52f, 0.36f), glm::vec2(0.0f, 0.22f), glm::vec4(1.0f), 0.06f);
	craft_bg->transform.set_anchor(Engine::UI::UI_Transform::Anchor::BottomCenter);

	create_item_slot<CraftSlotScript>(main_craft_slot, SlotType::CraftSlot, main_craft_sprite, true, 0, 0.24f, 0.16f, true, 0.09f);
	main_craft_slot.obj->transform.set_local_pos(0.18f, 0.0f);
	main_craft_slot.obj->transform.set_anchor(Engine::UI::UI_Transform::Anchor::MiddleLeft);
	main_craft_slot.frame->set_border_size(0.04f);

	auto info_scroll_view_obj = Engine::UI::UI_Creator::create_scroll_view(glm::vec2(1.16f, 0.24f), glm::vec2(-0.64f, 0.0f));
	info_scroll_view_obj->transform.set_anchor(Engine::UI::UI_Transform::Anchor::MiddleRight);
	info_scroll_view = info_scroll_view_obj->get_component<Engine::UI::ScrollView>();
	info_content_obj = info_scroll_view_obj.get_child_by_index(0);
	info_content_layout = info_content_obj->get_component<Engine::UI::ContentLayout>();
	info_content_layout->set_layout_type(Engine::UI::ContentLayout::LayoutType::LAYOUT_UNIFORM_GRID);
	info_content_layout->set_border_offsets(0.01f, 0.04f);
	info_content_layout->set_grid_size(1, 10);

	auto info_scroll_bar_Y = Engine::UI::UI_Creator::create_scroll_bar(
		glm::vec2(1.16f, 0.04f), glm::vec2(1.16f, 0.04f), glm::vec2(0.04f), glm::vec2(0.0f, 0.02f),
		false, true, white_sprite, thumb_sprite, glm::vec4(0.1f, 0.1f, 0.1f, 1.0f), glm::vec4(0.441f, 0.386f, 0.351f, 1.0f), false, false
	);
	info_scroll_bar_Y->transform.set_anchor(Engine::UI::UI_Transform::Anchor::BottomCenter);
	auto info_scrollbar = info_scroll_bar_Y->get_component<Engine::UI::ScrollBar>();
	info_scroll_view->has_horizontal_scrollbar = true;
	info_scroll_view->bind_horizontal_scrollbar(info_scrollbar);
	info_scroll_view_obj.add_child(info_scroll_bar_Y);

	craft_bg.add_child(main_craft_slot.obj);
	craft_bg.add_child(info_scroll_view_obj);
	add_info_craft_slots(10);
	obj.add_child(craft_bg);
}

void CraftTabUI::add_available_craft_slots(uint32_t count) {
	uint32_t slot_sprite = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:BaseSlot").value();
	const float slot_size = 0.15f;
	const float item_size = 0.11f;
	uint32_t slot_index = slots.size();

	for (uint32_t i = 0; i < count; ++i) {
		auto& slot_ref = slots.emplace_back();
		create_item_slot<CraftSlotScript>(slot_ref, SlotType::AvailableCraftSlot, slot_sprite, false, slot_index, slot_size, item_size, false, 0.0f);
		content_obj.add_child(slot_ref.obj);
		++slot_index;
	}
}

void CraftTabUI::add_info_craft_slots(uint32_t count) {
	uint32_t slot_sprite = Engine::Resource::SpriteManager::Instance().get_sprite_id("Core:CraftInfoSlot").value();
	const float slot_size = 0.16f;
	const float item_size = 0.12f;
	uint32_t slot_index = info_slots.size();

	for (uint32_t i = 0; i < count; ++i) {
		auto& slot_ref = info_slots.emplace_back();
		create_item_slot<CraftSlotScript>(slot_ref, SlotType::AvailableCraftSlot, slot_sprite, false, slot_index, slot_size, item_size, true, 0.05f);
		info_content_obj.add_child(slot_ref.obj);
		++slot_index;
	}
}

void CraftTabUI::update_available_crafts() {
	const auto& available_crafts = CraftSystem::Instance().get_available_crafts();
	const uint32_t crafts_size = available_crafts.size();

	for (uint32_t i = 0; i < crafts_size; ++i) {
		const auto& craft = Engine::Core::Craft::CraftManager::Instance().get_craft(available_crafts[i]);
		const auto object = Engine::Object::ObjectManager::Instance().get_object_info(craft.item_id);
		if (object) {
			slots[i].item->set_sprite(object->sprites[0]);
		}
	}

	content_layout->set_content_active_count(crafts_size);
}

void CraftTabUI::update_selected_craft(uint32_t craftable_item_id) {
	const auto& craft = Engine::Core::Craft::CraftManager::Instance().get_craft(craftable_item_id);
	const auto* main_item = Engine::Object::ObjectManager::Instance().get_object_info(craft.item_id);

	main_craft_slot.item->set_sprite(main_item->sprites[0]);
	if (craft.item_amount > 1) {
		text_builder.add_int(craft.item_amount);
		main_craft_slot.text->set_text(text_builder.data());
		text_builder.reset();
	}
	else main_craft_slot.text->text.clear();
	for (uint32_t i = 0; i < craft.items_needed.size; ++i) {
		Engine::Core::Craft::CraftingPair used_pair = craft.items_needed[i];
		auto* used_item = Engine::Object::ObjectManager::Instance().get_object_info(used_pair.item_id);
		info_slots[i].item->set_sprite(used_item->sprites[0]);
		if (used_pair.amount > 1) {
			text_builder.add_int(used_pair.amount);
			info_slots[i].text->set_text(text_builder.data());
			text_builder.reset();
		}
		else info_slots[i].text->text.clear();
	}
	info_content_layout->set_content_active_count(craft.items_needed.size);
}

void CraftTabUI::clear_selected_craft() {
	main_craft_slot.item->set_sprite(0);
	main_craft_slot.text->text.clear();
	info_content_layout->set_content_active_count(0);
}