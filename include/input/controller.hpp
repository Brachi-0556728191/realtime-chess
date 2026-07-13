#pragma once
#include "../engine/game_engine.hpp"
#include "board_mapper.hpp"
#include <optional>

namespace kungfu_chess {

class Controller {
private:
    GameEngine& engine;
    std::optional<Position> selected_cell; // שומר את המשבצת המסומנת כרגע (אם יש)

public:
    Controller(GameEngine& eng) : engine(eng) {}

    // עיבוד פקודת קליק מהמסך (פיקסלים)
    void handle_click(int x, int y) {
        const Board& board = engine.get_board();
        auto cell_opt = BoardMapper::pixel_to_cell(x, y, board.get_width(), board.get_height());
        
        // אם הלחיצה מחוץ לגבולות הלוח - מתעלמים לחלוטין
        if (!cell_opt) return;

        Position clicked_cell = *cell_opt;
        const Piece* clicked_piece = board.get_piece_at(clicked_cell);

        // תרחיש 1: אין כלי מסומן כרגע
        if (!selected_cell) {
            if (clicked_piece) {
                // לחיצה על כלי מסמנת אותו
                selected_cell = clicked_cell;
            }
            // לחיצה על תא ריק כשאין סימון - מתעלמים
            return;
        }

        // תרחיש 2: יש כבר כלי מסומן מקליק קודם
        Position from_cell = *selected_cell;
        const Piece* selected_piece = board.get_piece_at(from_cell);

        if (!selected_piece) {
            // הגנה: אם הכלי המסומן נעלם בינתיים, ננקה את הסימון
            selected_cell = std::nullopt;
            return;
        }

        if (clicked_piece && clicked_piece->color == selected_piece->color) {
            // החלפת סימון: לחיצה על כלי אחר מאותו הצבע מעבירה אליו את הסימון
            selected_cell = clicked_cell;
        } else {
            // שליחת בקשת מהלך למנוע המשחק (לתא ריק או לכלי יריב)
            engine.request_move(from_cell, clicked_cell);
            // לאחר שליחת בקשת המהלך, הסימון מתאפס
            selected_cell = std::nullopt;
        }
    }
};

} // namespace kungfu_chess