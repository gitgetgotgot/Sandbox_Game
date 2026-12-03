#include "Core/Player/ConsoleController.h"
#include <print>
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
			std::print("Executing <help> command\n");
		}
		else if (command_type == "object") {
			if (tokens.size() < 4) {
				std::print("Usage: /object give UID count\n");
				return;
			}
			const auto& t1 = tokens[1];
			if (t1 == "give") {
				const auto& object_UID = tokens[2];
				uint32_t count = 0;
				const auto& object_count = tokens[3];
				auto [ptr, ec] = std::from_chars(
					object_count.data(),
					object_count.data() + object_count.size(),
					count
				);
				if (ec != std::errc{}) {
					std::print("Invalid count!\n");
					return;
				}
				std::print("Give {}x of {} to player\n", count, object_UID);
			}
			else {
				std::print("Usage: /object give UID count\n");
				return;
			}
		}
		else {
			std::print("Unknown command!\n");
		}
	}
	else { // text is a message
		std::print("Message to chat: {}\n", input_text);
	}
}