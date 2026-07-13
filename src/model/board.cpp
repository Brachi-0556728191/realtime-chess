#include "board.h"
#include <stdexcept>

namespace kungfu_chess {

Board::Board(int w, int h) : width(w), height(h) {
    if (w <= 0 || h <= 0) {
        throw std::invalid_argument("Board dimensions must be positive");
    }
    // אתחול המטריצה בגודל המתאים עם nullptr
    grid.resize(height);
    for (int r = 0; r < height; ++r) {
        grid[r].resize(width);
    }
}

bool Board::is_in_bounds(const Position& pos) const {
    return pos.row >= 0 && pos.row < height && pos.col >= 0 && pos.col < width;
}

bool Board::add_piece(std::unique_ptr<Piece> piece) {
    if (!piece || !is_in_bounds(piece->cell)) return false;
    
    // דחיית תפוסה כפולה (לפי דרישות הארכיטקטורה)
    if (grid[piece->cell.row][piece->cell.col] != nullptr) {
        return false; 
    }

    grid[piece->cell.row][piece->cell.col] = std::move(piece);
    return true;
}

const Piece* Board::get_piece_at(const Position& pos) const {
    if (!is_in_bounds(pos)) return nullptr;
    return grid[pos.row][pos.col].get();
}

} // namespace kungfu_chess