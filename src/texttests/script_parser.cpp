#include "../../include/texttests/script_parser.hpp"

namespace kungfu_chess {

ScriptData ScriptParser::parse_script(const std::vector<std::string>& all_lines) {
    ScriptData data;
    bool reading_board = false;
    bool reading_commands = false;

    for (const auto& line : all_lines) {
        if (line.empty()) continue;

        if (line == "Board:") {
            reading_board = true;
            reading_commands = false;
            continue;
        }
        if (line == "Commands:") {
            reading_board = false;
            reading_commands = true;
            continue;
        }

        if (reading_board) {
            data.board_lines.push_back(line);
        } else if (reading_commands) {
            data.commands.push_back(line);
        }
    }
    return data;
}

} // namespace kungfu_chess