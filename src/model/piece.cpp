#include "../../include/model/piece.hpp"


namespace kungfu_chess {

Piece::Piece(std::string p_id, PieceColor p_color, PieceKind p_kind, Position p_cell)
    : id(std::move(p_id)), color(p_color), kind(p_kind), cell(p_cell), state(PieceState::Idle) {}

} // namespace kungfu_chess