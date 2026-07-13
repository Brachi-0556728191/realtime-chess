#pragma once
#include <string>

namespace kungfu_chess {

struct Position {
    int row;
    int col;

    // מימוש ידני פשוט שתואם לכל גרסאות ה-C++
    bool operator==(const Position& other) const {
        return row == other.row && col == other.col;
    }

    std::string to_string() const {
        return "(" + std::to_string(row) + "," + std::to_string(col) + ")";
    }
};

} // namespace kungfu_chess