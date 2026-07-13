#pragma once
#include <string>
#include "../model/board.hpp"

namespace kungfu_chess {

class BoardPrinter {
public:
    // מדפיס את תפוסת הלוח הלוגי למחרוזת בפורמט קנוני
    static std::string print(const Board& board);
};

} // namespace kungfu_chess