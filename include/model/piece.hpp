#pragma once
#include "position.hpp"
#include <string>

namespace kungfu_chess {

enum class PieceKind {
    King, Queen, Rook, Bishop, Knight, Pawn
};

enum class PieceColor {
    White, Black
};

enum class PieceState {
    Idle, Moving, Captured
};

struct Piece {
    std::string id;
    PieceColor color;
    PieceKind kind;
    Position cell;
    PieceState state = PieceState::Idle;

    // הצהרה על הבנאי בלבד
    Piece(std::string p_id, PieceColor p_color, PieceKind p_kind, Position p_cell);
};

} // namespace kungfu_chess