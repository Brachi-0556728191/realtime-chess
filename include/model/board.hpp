#pragma once
#include <vector>
#include <memory>
#include <optional>
#include "piece.hpp"

namespace kungfu_chess {

class Board {
private:
    int width = 0;
    int height = 0;
    std::vector<std::vector<std::unique_ptr<Piece>>> grid;

public:
    Board(int w, int h);
    
    Board(const Board&) = delete;
    Board& operator=(const Board&) = delete;
    
    Board(Board&&) noexcept = default;
    Board& operator=(Board&&) noexcept = default;

    int get_width() const;
    int get_height() const;

    bool is_in_bounds(const Position& pos) const;
    bool add_piece(std::unique_ptr<Piece> piece);
    const Piece* get_piece_at(const Position& pos) const;

    void move_piece_instantly(const Position& from, const Position& to);
};

} // namespace kungfu_chess