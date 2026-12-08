#include "Core/Player/ConsoleController.h"
#include "Core/GameUI/HUD_UI.h"
#include "Core/Player/Inventory.h"
#include <Objects/ObjectManager.h>
#include <format>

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
	for (uint32_t i = 0; i < size; ++i) {
		if (input_text[i] == ' ') {
			if (start_pos < i) tokens.emplace_back(&input_text[start_pos], i - start_pos);
			start_pos = i + 1;
		}
	}
	if (start_pos < size) {
		tokens.emplace_back(&input_text[start_pos], size - start_pos);
	}
}

void ConsoleController::handle_command(std::vector<std::string_view>& tokens, const std::string& input_text) {
	auto& t0 = tokens[0];

	if (t0[0] == '/') { // text is a command
		std::string_view command_type = t0.substr(1);
		if (command_type == "help") {
			HUD_UI::Instance().add_string_to_logs_scroll("Available commands:\n/object give [UID] [count]", GUIDE_COLOR);
		}
		else if (command_type == "object") {
			if (tokens.size() < 4) {
				HUD_UI::Instance().add_string_to_logs_scroll("Usage: /object give UID count\n", ERROR_COLOR);
				return;
			}
			const auto& t1 = tokens[1];
			if (t1 == "give") {
				const std::string object_UID(tokens[2]);

				auto obj_id_opt = Engine::Object::ObjectManager::Instance().get_object_id(object_UID);
				if (!obj_id_opt.has_value()) {
					HUD_UI::Instance().add_string_to_logs_scroll("Object doesn't exist!\n", ERROR_COLOR);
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
					HUD_UI::Instance().add_string_to_logs_scroll("Invalid count!\n", ERROR_COLOR);
					return;
				}

				Inventory::Instance().place_item(obj_id_opt.value(), static_cast<uint16_t>(count));
				HUD_UI::Instance().add_string_to_logs_scroll(std::format("Give {}x of <{}> to <Player>\n", count, object_UID), INFO_COLOR);
			}
			else {
				HUD_UI::Instance().add_string_to_logs_scroll("Usage: /object give UID count", ERROR_COLOR);
				return;
			}
		}
		else {
			HUD_UI::Instance().add_string_to_logs_scroll("Unknown command! Type /help", ERROR_COLOR);
		}
	}
	else { // text is a message
		HUD_UI::Instance().add_string_to_logs_scroll("<Player>: " + input_text, MESSAGE_COLOR);
	}
}