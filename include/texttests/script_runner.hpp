#pragma once
#include <string>
#include <vector>
#include "../engine/game_engine.hpp"
#include "../input/controller.hpp"

namespace kungfu_chess {

class ScriptRunner {
private:
    GameEngine engine;   // המנוע קיים תמיד כחלק מה-Runner
    Controller controller; // הבקר קיים תמיד ומקבל רפרנס למנוע
    
    std::vector<std::string> accumulated_board_lines;
    bool reading_board = false;
    bool reading_commands = false;

public:
    // אתחול קבוע בבנאי - הבקר נקשר למנוע פעם אחת ולתמיד
    ScriptRunner() : controller(engine) {}

    void process_line(const std::string& line);
};

} // namespace kungfu_chess