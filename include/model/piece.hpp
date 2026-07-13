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

    // הוספת בנאי מפורש כדי ש-std::make_unique יעבוד בכל קומפיילר
    Piece(std::string p_id, PieceColor p_color, PieceKind p_kind, Position p_cell)
        : id(std::move(p_id)), color(p_color), kind(p_kind), cell(p_cell), state(PieceState::Idle) {}
};

} // namespace kungfu_chess