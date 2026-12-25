#include "Core/Player/ConsoleController.h"
#include "Core/GameUI/HUD_UI.h"
#include "Core/Player/Inventory.h"
#include <Objects/ObjectManager.h>
#include <format>

void ConsoleController::setup() {
	command_handlers["help"] = &ConsoleController::help_cmd_handler;
	command_handlers["object"] = &ConsoleController::object_cmd_handler;
	command_handlers["stats"] = &ConsoleController::player_stats_cmd_handler;
}

void ConsoleController::execute_command(const std::string& input_text) {
	if (input_text.empty()) return;
	std::vector<std::string_view> tokens;
	tokens.reserve(7);

	tokenize_input(tokens, input_text);
	handle_command(tokens, input_text);
}

void ConsoleController::tokenize_input(std::vector<std::string_view>& tokens, const std::string& input_text) {
	uint32_t size = input_text.size();
	uint32_t start_pos = 0;
	bool token_is_quoted = false;
	char prev_c = ' ';
	for (uint32_t i = 0; i < size; ++i) {
		if (input_text[i] == ' ' && !token_is_quoted) {
			if (start_pos < i) tokens.emplace_back(&input_text[start_pos], i - start_pos);
			start_pos = i + 1;
		}
		if (token_is_quoted && input_text[i] == ' ' && prev_c == '"') { // close quoted token with "
			if (start_pos < i - 1) tokens.emplace_back(&input_text[start_pos], i - 1 - start_pos);
			token_is_quoted = false;
			start_pos = i + 1;
		}
		if (input_text[i] == '"' && prev_c == ' ' && !token_is_quoted) { // open quoted token with "
			token_is_quoted = true;
			start_pos = i + 1;
		}
		prev_c = input_text[i];
	}
	if (start_pos < size) {
		const uint32_t end = (token_is_quoted && input_text[size - 1] == '"') ? size - 1 : size;
		if (start_pos < end) {
			tokens.emplace_back(&input_text[start_pos], end - start_pos);
		}
	}
}

void ConsoleController::handle_command(std::vector<std::string_view>& tokens, const std::string& input_text) {
	auto& t0 = tokens[0];

	if (t0[0] == '/') { // text is a command
		const std::string command_type(t0.substr(1));
		if (auto it = command_handlers.find(command_type); it != command_handlers.end()) {
			it->second(tokens);
		}
		else {
			HUD_UI::Instance().add_string_to_chat_view("Unknown command! Type /help", ERROR_COLOR);
		}
	}
	else { // text is a message
		HUD_UI::Instance().add_string_to_chat_view("<Player>: " + input_text, MESSAGE_COLOR);
	}
}

void ConsoleController::help_cmd_handler(std::vector<std::string_view>& tokens) {
	HUD_UI::Instance().add_string_to_chat_view("Available commands:\n	/object give \"UID\" count\n	/stats STAT_NAME set value", GUIDE_COLOR);
}

void ConsoleController::object_cmd_handler(std::vector<std::string_view>& tokens) {
	if (tokens.size() < 4) {
		HUD_UI::Instance().add_string_to_chat_view("Usage: /object give UID count", ERROR_COLOR);
		return;
	}
	const auto& t1 = tokens[1];
	if (t1 == "give") {
		const std::string object_UID(tokens[2]);

		auto obj_id_opt = Engine::Object::ObjectManager::Instance().get_object_id(object_UID);
		if (!obj_id_opt.has_value()) {
			HUD_UI::Instance().add_string_to_chat_view("Object doesn't exist!", ERROR_COLOR);
			return;
		}
		int count = 0;
		const auto& object_count = tokens[3];
		auto [ptr, ec] = std::from_chars(
			object_count.data(),
			object_count.data() + object_count.size(),
			count
		);
		if (ec != std::errc{}) {
			HUD_UI::Instance().add_string_to_chat_view("Invalid object count!", ERROR_COLOR);
			return;
		}
		Inventory::Instance().place_item(obj_id_opt.value(), static_cast<uint16_t>(count));
		HUD_UI::Instance().add_string_to_chat_view(std::format("Give {}x of <{}> to <Player>", count, object_UID), INFO_COLOR);
	}
	else {
		HUD_UI::Instance().add_string_to_chat_view("Usage: /object give UID count", ERROR_COLOR);
		return;
	}
}

void ConsoleController::player_stats_cmd_handler(std::vector<std::string_view>& tokens) {
	if (tokens.size() < 4) {
		HUD_UI::Instance().add_string_to_chat_view("Usage: /stats STAT_NAME set value", ERROR_COLOR);
		return;
	}
	const auto& t1 = tokens[1];
	if (t1 == "HP") {
		const auto& action = tokens[2];
		if (action != "set") {
			HUD_UI::Instance().add_string_to_chat_view("Usage: /stats HP set value", ERROR_COLOR);
			return;
		}
		int value = 0;
		const auto& object_count = tokens[3];
		auto [ptr, ec] = std::from_chars(
			object_count.data(),
			object_count.data() + object_count.size(),
			value
		);
		if (ec != std::errc{}) {
			HUD_UI::Instance().add_string_to_chat_view("Invalid stat value!", ERROR_COLOR);
			return;
		}
		HUD_UI::Instance().update_HP(value, 100);
		HUD_UI::Instance().add_string_to_chat_view(std::format("Set HP value to {}", value), INFO_COLOR);
	}
	else if (t1 == "MANA") {
		const auto& action = tokens[2];
		if (action != "set") {
			HUD_UI::Instance().add_string_to_chat_view("Usage: /stats MANA set value", ERROR_COLOR);
			return;
		}
		int value = 0;
		const auto& object_count = tokens[3];
		auto [ptr, ec] = std::from_chars(
			object_count.data(),
			object_count.data() + object_count.size(),
			value
		);
		if (ec != std::errc{}) {
			HUD_UI::Instance().add_string_to_chat_view("Invalid stat value!", ERROR_COLOR);
			return;
		}
		HUD_UI::Instance().update_MANA(value, 100);
		HUD_UI::Instance().add_string_to_chat_view(std::format("Set MANA value to {}", value), INFO_COLOR);
	}
	else {
		HUD_UI::Instance().add_string_to_chat_view("Available stats:\nHP, MANA", INFO_COLOR);
		return;
	}
}