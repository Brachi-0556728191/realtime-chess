#pragma once
#include "position.h"

namespace kungfu_chess {

// סוגי הכלים האפשריים במשחק
enum class PieceKind {
    King, Queen, Rook, Bishop, Knight, Pawn
};

// צבעי הכלים
enum class PieceColor {
    White, Black
};

// מצבי מחזור החיים של הכלי
enum class PieceState {
    Idle, Moving, Captured
};

// מייצג כלי לוגי - ללא נתוני תנועה בזמן אמת או רינדור
struct Piece {
    std::string id;
    PieceColor color;
    PieceKind kind;
    Position cell;
    PieceState state = PieceState::Idle;
};

} // namespace kungfu_chess