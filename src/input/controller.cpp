#include "../../include/input/controller.hpp"
#include "../../include/input/board_mapper.hpp"

namespace kungfu_chess {

Controller::Controller(GameEngine& eng) : engine(eng), selected_cell(std::nullopt) {}

void Controller::handle_click(int x, int y) {
    if (!engine.is_initialized()) return;

    const Board& board = engine.get_board();
    auto cell_opt = BoardMapper::pixel_to_cell(x, y, board.get_width(), board.get_height());
    
    if (!cell_opt) return;

    Position clicked_cell = *cell_opt;
    const Piece* clicked_piece = board.get_piece_at(clicked_cell);

    // תרחיש 1: אין כלי מסומן כרגע
    if (!selected_cell) {
        if (clicked_piece) {
            selected_cell = clicked_cell;
        }
        return;
    }

    // תרחיש 2: יש כבר כלי מסומן
    Position from_cell = *selected_cell;
    const Piece* selected_piece = board.get_piece_at(from_cell);

    if (!selected_piece) {
        selected_cell = std::nullopt;
        return;
    }

    if (clicked_piece && clicked_piece->color == selected_piece->color) {
        selected_cell = clicked_cell;
    } else {
        engine.request_move(from_cell, clicked_cell);
        selected_cell = std::nullopt;
    }
}

} // namespace kungfu_chess