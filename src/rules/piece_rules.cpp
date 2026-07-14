#include "../../include/rules/piece_rules.hpp"
#include <vector>

namespace kungfu_chess::rules {

namespace {

bool is_enemy_or_empty(const Board& board, const Piece& piece, const Position& target) {
    const Piece* occupant = board.get_piece_at(target);
    return occupant == nullptr || occupant->color != piece.color;
}

std::set<Position> collect_line_moves(const Board& board, const Piece& piece, int drow, int dcol) {
    std::set<Position> result;
    Position current = piece.cell;

    while (true) {
        current.row += drow;
        current.col += dcol;

        if (!board.is_in_bounds(current)) {
            break;
        }

        const Piece* occupant = board.get_piece_at(current);
        if (occupant == nullptr) {
            result.insert(current);
            continue;
        }

        if (occupant->color != piece.color) {
            result.insert(current);
        }
        break;
    }

    return result;
}

} // namespace

std::set<Position> legal_destinations(const Board& board, const Piece& piece) {
    std::set<Position> destinations;

    switch (piece.kind) {
        case PieceKind::King: {
            for (int drow = -1; drow <= 1; ++drow) {
                for (int dcol = -1; dcol <= 1; ++dcol) {
                    if (drow == 0 && dcol == 0) {
                        continue;
                    }

                    Position candidate{piece.cell.row + drow, piece.cell.col + dcol};
                    if (board.is_in_bounds(candidate) && is_enemy_or_empty(board, piece, candidate)) {
                        destinations.insert(candidate);
                    }
                }
            }
            break;
        }
        case PieceKind::Queen: {
            std::vector<std::pair<int, int>> directions {
                {1, 0}, {-1, 0}, {0, 1}, {0, -1},
                {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
            };
            for (auto [drow, dcol] : directions) {
                auto line_targets = collect_line_moves(board, piece, drow, dcol);
                destinations.insert(line_targets.begin(), line_targets.end());
            }
            break;
        }
        case PieceKind::Rook: {
            std::vector<std::pair<int, int>> directions {
                {1, 0}, {-1, 0}, {0, 1}, {0, -1}
            };
            for (auto [drow, dcol] : directions) {
                auto line_targets = collect_line_moves(board, piece, drow, dcol);
                destinations.insert(line_targets.begin(), line_targets.end());
            }
            break;
        }
        case PieceKind::Bishop: {
            std::vector<std::pair<int, int>> directions {
                {1, 1}, {1, -1}, {-1, 1}, {-1, -1}
            };
            for (auto [drow, dcol] : directions) {
                auto line_targets = collect_line_moves(board, piece, drow, dcol);
                destinations.insert(line_targets.begin(), line_targets.end());
            }
            break;
        }
        case PieceKind::Knight: {
            std::vector<std::pair<int, int>> jumps {
                {2, 1}, {2, -1}, {-2, 1}, {-2, -1},
                {1, 2}, {1, -2}, {-1, 2}, {-1, -2}
            };
            for (auto [drow, dcol] : jumps) {
                Position candidate{piece.cell.row + drow, piece.cell.col + dcol};
                if (board.is_in_bounds(candidate) && is_enemy_or_empty(board, piece, candidate)) {
                    destinations.insert(candidate);
                }
            }
            break;
        }
        case PieceKind::Pawn: {
            // Pawn movement is handled in a later iteration.
            break;
        }
    }

    return destinations;
}

} // namespace kungfu_chess::rules
