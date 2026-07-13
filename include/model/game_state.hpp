#pragma once
#include "board.hpp"
#include <memory>

namespace kungfu_chess {

struct GameState {
    Board board;
    bool game_over = false;

    // הבנאי מקבל את הלוח שהפארסר יצר
    GameState(Board&& b) : board(std::move(b)), game_over(false) {}
};

} // namespace kungfu_chess