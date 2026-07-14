#include "../../include/rules/rule_engine.hpp"
#include "../../include/rules/piece_rules.hpp"

namespace kungfu_chess {

MoveValidation RuleEngine::validate_move(const Board& board, const Position& source, const Position& destination) {
    if (!board.is_in_bounds(source) || !board.is_in_bounds(destination)) {
        return {false, "outside_board"};
    }

    const Piece* piece = board.get_piece_at(source);
    if (!piece) {
        return {false, "empty_source"};
    }

    const Piece* destination_piece = board.get_piece_at(destination);
    if (destination_piece && destination_piece->color == piece->color) {
        return {false, "friendly_destination"};
    }

    auto legal_targets = rules::legal_destinations(board, *piece);
    if (legal_targets.find(destination) == legal_targets.end()) {
        return {false, "illegal_shape"};
    }

    return {true, "valid"};
}

} // namespace kungfu_chess
