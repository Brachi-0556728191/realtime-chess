#include "script_runner.hpp"
#include "../io/board_parser.hpp"
#include "../io/board_printer.hpp"
#include <iostream>

namespace kungfu_chess {

void ScriptRunner::run(const ScriptData& script_data) {
    try {
        // שלב א': טעינת הלוח באמצעות ה-BoardParser
        auto board = BoardParser::parse(script_data.board_lines);

        // שלב ב': הרצת הפקודות (כרגע תומך ב-print board, בעתיד יתרחב בקלות)
        for (const auto& cmd : script_data.commands) {
            if (cmd == "print board") {
                std::cout << BoardPrinter::print(board);
            }
            // כאן בעתיד: else if (cmd.starts_with("click")) { ... }
        }
    } catch (const std::exception& e) {
        // טיפול מאוחד בשגיאות והדפסה ל-VPL
        std::cout << e.what() << "\n";
    }
}

} // namespace kungfu_chess