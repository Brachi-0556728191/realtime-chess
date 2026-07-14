#include "../../include/texttests/script_runner.hpp"
#include "../../include/io/board_parser.hpp"
#include "../../include/io/board_printer.hpp"
#include <iostream>
#include <sstream>
#include <algorithm>


namespace kungfu_chess {

// המימוש והאתחול של הבנאי קורים כאן ב-cpp:
ScriptRunner::ScriptRunner() : controller(engine) {}

// פונקציית עזר לניקוי רווחים ותווי קצה (כמו r\) מהשורות
std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\r\n");
    return str.substr(first, (last - first + 1));
}

void ScriptRunner::process_line(const std::string& raw_line) {
    std::string line = trim(raw_line);
    if (line.empty()) return;

    if (line == "Board:") {
        reading_board = true;
        reading_commands = false;
        accumulated_board_lines.clear();
        return;
    }
    
    if (line == "Commands:") {
        reading_board = false;
        reading_commands = true;
        
        if (!accumulated_board_lines.empty()) {
            try {
                auto parsed_board = BoardParser::parse(accumulated_board_lines);
                engine.initialize_game(std::move(parsed_board));
            } catch (const std::exception& e) {
                std::cout << e.what() << "\n";
                accumulated_board_lines.clear();
                reading_commands = false;
            }
        }
        return;
    }

    if (reading_board) {
        accumulated_board_lines.push_back(line);
    } 
    else if (reading_commands) {
        std::stringstream ss(line);
        std::string cmd_type;
        ss >> cmd_type;

        if (cmd_type == "print") {
            std::string target;
            if (ss >> target && target == "board" && engine.is_initialized()) {
                std::cout << BoardPrinter::print(engine.get_board());
            }
        } 
        else if (cmd_type == "click" && engine.is_initialized()) {
            int x, y;
            if (ss >> x >> y) {
                controller.handle_click(x, y);
            }
        } 
        else if (cmd_type == "wait" && engine.is_initialized()) {
            int ms;
            if (ss >> ms) {
                engine.advance_time(ms);
            }
        }
    }
}

} // namespace kungfu_chess