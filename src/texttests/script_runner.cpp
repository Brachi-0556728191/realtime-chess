#include "../../include/texttests/script_runner.hpp"
#include "../../include/io/board_parser.hpp"
#include "../../include/io/board_printer.hpp"
#include <iostream>
#include <sstream>

namespace kungfu_chess {

void ScriptRunner::process_line(const std::string& line) {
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
                // 1. הפארסר מייצר לוח גולמי מהטקסט
                auto parsed_board = BoardParser::parse(accumulated_board_lines);
                
                // 2. מנוע המשחק מאתחל את ה-GameState פנימית עם הלוח שנוצר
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
        ss >> cmd_type; // קריאת המילה הראשונה (click / wait / print)

        if (cmd_type == "print") {
            // וידוא שהפקודה המלאה היא "print board" ושהמנוע אותחל
            if (line == "print board" && engine.is_initialized()) {
                std::cout << BoardPrinter::print(engine.get_board());
            }
        } 
        else if (cmd_type == "click" && engine.is_initialized()) {
            int x, y;
            // חילוץ בטוח של קואורדינטות הפיקסלים מהשורה
            if (ss >> x >> y) {
                controller.handle_click(x, y);
            }
        } 
        else if (cmd_type == "wait" && engine.is_initialized()) {
            int ms;
            // חילוץ בטוח של מספר המילישניות מהשורה
            if (ss >> ms) {
                engine.advance_time(ms);
            }
        }
    }
}

} // namespace kungfu_chess