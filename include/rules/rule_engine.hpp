#pragma once

#include <string>
#include "../model/board.hpp"
#include "../model/position.hpp"

namespace kungfu_chess {

struct MoveValidation {
    bool is_valid = false;
    std::string reason;
};

class RuleEngine {
public:
    static MoveValidation validate_move(const Board& board, const Position& source, const Position& destination);
};

} // namespace kungfu_chess
