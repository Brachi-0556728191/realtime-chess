#include "../../include/input/board_mapper.hpp"

namespace kungfu_chess {

std::optional<Position> BoardMapper::pixel_to_cell(int x, int y, int board_width, int board_height) {
    if (x < 0 || y < 0) return std::nullopt;

    // x מייצג עמודות (col), y מייצג שורות (row)
    int col = x / 100;
    int row = y / 100;

    if (row >= 0 && row < board_height && col >= 0 && col < board_width) {
        return Position{row, col};
    }
    return std::nullopt;
}

} // namespace kungfu_chess