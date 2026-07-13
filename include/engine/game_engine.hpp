#pragma once
#include "../model/game_state.hpp"
#include <memory>

namespace kungfu_chess {

class GameEngine {
private:
    std::unique_ptr<GameState> game_state;
    long long current_time_ms = 0;

public:
    GameEngine();

    // הצהרות על הפונקציות הלוגיות של המנוע
    void initialize_game(Board&& parsed_board);
    
    const Board& get_board() const;
    Board& get_board_mutable();

    void request_move(const Position& from, const Position& to);
    void advance_time(int ms);
    
    bool is_initialized() const;
};

} // namespace kungfu_chess