#pragma once
#include <string>
#include <vector>
#include "../model/board.hpp"

namespace kungfu_chess {

class BoardParser {
public:
    // מקבלת את כל שורות הטקסט ומייצרת אובייקט לוח מלא
    static Board parse(const std::vector<std::string>& lines);
};

} // namespace kungfu_chess