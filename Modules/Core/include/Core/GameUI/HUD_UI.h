#pragma once
#include <UI/Canvas.h>
#include <UI/Widgets/InputField.h>
#include <UI/Widgets/SDF_Text.h>
#include <UI/Widgets/Image.h>
#include <UI/Widgets/ScrollView.h>
#include <Utility/TextBufferBuilder.h>
#include <Utility/CoroutineTask.h>

class HUD_UI {
public:
	static HUD_UI& Instance() {
		static HUD_UI h;
		return h;
	}
	void update();
	void enable(bool state);
	void setup();

	void enable_console(bool state);
	bool console_enabled();
	void execute_console_command();
	void add_string_to_chat_view(const std::string& str, const glm::vec4& str_color = glm::vec4(1.0f));

	void change_selected_item_pos(uint8_t slot, uint32_t object_id);
	Engine::Util::CoroutineTask present_hint_text();
	Engine::Util::CoroutineTask present_logs_view();
	void update_slot_item(uint8_t slot, uint32_t object_id, uint16_t object_amount);

	void update_HP(uint32_t new_value, uint32_t max_value);
	void update_MANA(uint32_t new_value, uint32_t max_value);

	void toggle_entity_name_text(bool state);
	void show_entity_name_text(const std::string& txt);
private:
	HUD_UI() = default;
	~HUD_UI() = default;

	void setup_entity_name_text();
	void setup_hotbar();
	void setup_stats();
	void setup_console();
	void setup_chat_view();

	Engine::Util::TextBufferBuilder text_builder;
	Engine::UI::UI_Canvas_Ptr canvas;

	// Hotbar
	static constexpr uint32_t hotbar_items_size = 10;
	static constexpr float slot_regular_size = 0.12f;
	static constexpr float slot_selected_size = 0.15f;
	static constexpr float slot_item_regular_size = 0.09f;
	static constexpr float slot_item_selected_size = 0.1125f;
	uint32_t unknown_object_sprite_id = 0;

	Engine::UI::UI_Obj_Ptr hotbar_slots[hotbar_items_size] = {};
	Engine::UI::UI_Obj_Ptr hotbar_items[hotbar_items_size] = {};
	Engine::UI::UI_Component_Ptr<Engine::UI::Image> hotbar_slot_imgs[hotbar_items_size] = {};
	Engine::UI::UI_Component_Ptr<Engine::UI::Image> hotbar_item_imgs[hotbar_items_size] = {};
	Engine::UI::UI_Component_Ptr<Engine::UI::SDF_Text> hotbar_items_text[hotbar_items_size] = {};
	Engine::UI::UI_Component_Ptr<Engine::UI::SDF_Text> active_item_hint_text;
	Engine::Util::CoroutineTask hint_task{};
	Engine::Util::CoroutineTask chat_view_task{};

	// Stats
	static constexpr uint32_t stats_icons_size = 10;
	static constexpr float stat_icon_size = 0.06f;
	Engine::UI::UI_Component_Ptr<Engine::UI::Image> HP_hearts[stats_icons_size] = {};
	Engine::UI::UI_Component_Ptr<Engine::UI::Image> MANA_stars[stats_icons_size] = {};
	uint32_t sprite_hp_full, sprite_hp_half, sprite_hp_empty;
	uint32_t sprite_mana_full, sprite_mana_half, sprite_mana_empty;

	// Console
	Engine::UI::UI_Obj_Ptr console_obj;
	Engine::UI::UI_Component_Ptr<Engine::UI::InputField> console_field;
	Engine::UI::UI_Component_Ptr<Engine::UI::SDF_Text> console_text;

	// Chat
	Engine::UI::UI_Obj_Ptr chat_scroll_view_obj;
	Engine::UI::UI_Component_Ptr<Engine::UI::ScrollView> chat_scroll_view;
	Engine::UI::UI_Obj_Ptr chat_content_obj;
	Engine::UI::UI_Component_Ptr<Engine::UI::ContentLayout> chat_content_layout;

	// Entity Name Text
	Engine::UI::UI_Obj_Ptr entity_name_text_obj;
	Engine::UI::UI_Component_Ptr<Engine::UI::SDF_Text> entity_name_text;

	const uint8_t MAX_CHAT_SIZE = 30;
	uint8_t current_chat_size = 0;
	uint8_t active_hud_slot = 0;
};