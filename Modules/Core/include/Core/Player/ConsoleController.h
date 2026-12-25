#pragma once
#include <string>
#include <cstdint>
#include <vector>
#include <unordered_map>
#include <glm/vec4.hpp>

class ConsoleController {
public:
	static ConsoleController& Instance() {
		static ConsoleController c;
		return c;
	}
	void setup();
	void execute_command(const std::string& input_text);
private:
	void tokenize_input(std::vector<std::string_view>& tokens, const std::string& input_text);
	void handle_command(std::vector<std::string_view>& tokens, const std::string& input_text);
private:
	static constexpr glm::vec4 ERROR_COLOR{ 1.0f, 0.0f, 0.0f, 1.0f };
	static constexpr glm::vec4 MESSAGE_COLOR{ 1.0f };
	static constexpr glm::vec4 INFO_COLOR{ 0.18f, 0.37f, 1.0f, 1.0f };
	static constexpr glm::vec4 GUIDE_COLOR{ 1.0f, 1.0f, 0.0f, 1.0f };

	static void help_cmd_handler(std::vector<std::string_view>& tokens);
	static void object_cmd_handler(std::vector<std::string_view>& tokens);
	static void player_stats_cmd_handler(std::vector<std::string_view>& tokens);
	
	using CommandHandler = void(*)(std::vector<std::string_view>&);
	std::unordered_map<std::string, CommandHandler> command_handlers;
};