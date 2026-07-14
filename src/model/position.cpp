#include "../../include/model/position.hpp"


namespace kungfu_chess {

bool Position::operator==(const Position& other) const {
    return row == other.row && col == other.col;
}

bool Position::operator<(const Position& other) const {
    if (row != other.row) return row < other.row;
    return col < other.col;
}

std::string Position::to_string() const {
    return "(" + std::to_string(row) + "," + std::to_string(col) + ")";
}

} // namespace kungfu_chess