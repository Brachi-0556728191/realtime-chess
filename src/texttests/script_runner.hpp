#pragma once
#include "script_parser.hpp"

namespace kungfu_chess {

class ScriptRunner {
public:
    // מקבל את הנתונים שפורשו, ומריץ את הפקודות אחת אחת
    static void run(const ScriptData& script_data);
};

} // namespace kungfu_chess