#include "board_printer.h"
#include <sstream>

namespace kungfu_chess {

char piece_info_to_char(PieceColor color, PieceKind kind) {
    if (color == PieceColor::White) {
        switch (kind) {
            case PieceKind::King:   return 'K';
            case PieceKind::Queen:  return 'Q';
            case PieceKind::Rook:   return 'R';
            case PieceKind::Bishop: return 'B';
            case PieceKind::Knight: return 'N';
            case PieceKind::Pawn:   return 'P';
        }
    } else {
        switch (kind) {
            case PieceKind::King:   return 'k';
            case PieceKind::Queen:  return 'q';
            case PieceKind::Rook:   return 'r';
            case PieceKind::Bishop: return 'b';
            case PieceKind::Knight: return 'n';
            case PieceKind::Pawn:   return 'p';
        }
    }
    return '.';
}

std::string BoardPrinter::print(const Board& board) {
    std::stringstream ss;
    for (int r = 0; r < board.get_height(); ++r) {
        for (int c = 0; c < board.get_width(); ++c) {
            const Piece* piece = board.get_piece_at(Position{r, c});
            if (piece) {
                ss << piece_info_to_char(piece->color, piece->kind);
            } else {
                ss << '.';
            }
            if (c < board.get_width() - 1) {
                ss << ' ';
            }
        }
        ss << '\n';
    }
    return ss.str();
}

} // namespace kungfu_chess