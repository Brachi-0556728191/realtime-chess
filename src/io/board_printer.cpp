#include "../../include/io/board_printer.hpp"
#include <sstream>

namespace kungfu_chess {

std::string BoardPrinter::print(const Board& board) {
    std::stringstream ss;
    for (int r = 0; r < board.get_height(); ++r) {
        for (int c = 0; c < board.get_width(); ++c) {
            const Piece* piece = board.get_piece_at(Position{r, c});
            if (piece) {
                ss << (piece->color == PieceColor::White ? 'w' : 'b');
                switch (piece->kind) {
                    case PieceKind::King:   ss << 'K'; break;
                    case PieceKind::Queen:  ss << 'Q'; break;
                    case PieceKind::Rook:   ss << 'R'; break;
                    case PieceKind::Bishop: ss << 'B'; break;
                    case PieceKind::Knight: ss << 'N'; break;
                    case PieceKind::Pawn:   ss << 'P'; break;
                }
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