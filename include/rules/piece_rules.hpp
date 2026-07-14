#pragma once

#include <set>
#include "../model/board.hpp"
#include "../model/piece.hpp"

namespace kungfu_chess::rules {

std::set<Position> legal_destinations(const Board& board, const Piece& piece);

} // namespace kungfu_chess::rules
