#pragma once
#include <string>
#include <vector>

namespace kungfu_chess {

struct ScriptData {
    std::vector<std::string> board_lines;
    std::vector<std::string> commands;
};

class ScriptParser {
public:
    // מפרש את כל קלט הטקסט ומפריד לבלוקים
    static ScriptData parse_script(const std::vector<std::string>& all_lines);
};

} // namespace kungfu_chess