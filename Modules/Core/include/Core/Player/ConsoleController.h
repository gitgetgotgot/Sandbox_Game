#pragma once
#include <string>
#include <cstdint>
#include <vector>

class ConsoleController {
public:
	static ConsoleController& Instance() {
		static ConsoleController c;
		return c;
	}
	void execute_command(const std::string& input_text);
private:
	void tokenize_input(std::vector<std::string_view>& tokens, const std::string& input_text);
	void handle_command(std::vector<std::string_view>& tokens, const std::string& input_text);
};