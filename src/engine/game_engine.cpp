#include "../../include/engine/game_engine.hpp"
#include "../../include/rules/rule_engine.hpp"

namespace kungfu_chess {

// בנאי ברירת מחדל
GameEngine::GameEngine() : game_state(nullptr), current_time_ms(0) {}

// אתחול ה-GameState עם הלוח החדש
void GameEngine::initialize_game(Board&& parsed_board) {
    game_state = std::make_unique<GameState>(std::move(parsed_board));
    current_time_ms = 0;
}

// שליפת הלוח לקריאה בלבד
const Board& GameEngine::get_board() const {
    return game_state->board;
}

// שליפת הלוח לטובת שינויים
Board& GameEngine::get_board_mutable() {
    return game_state->board;
}

// בקשת ביצוע תנועה: מבצעת אימות חוקי צורה לפני הזזה
void GameEngine::request_move(const Position& from, const Position& to) {
    if (!game_state) return;

    MoveValidation validation = RuleEngine::validate_move(game_state->board, from, to);
    if (!validation.is_valid) {
        return;
    }

    game_state->board.move_piece_instantly(from, to);
}

// קידום שעון המשחק במילישניות
void GameEngine::advance_time(int ms) {
    if (ms > 0) {
        current_time_ms += ms;
    }
}

// בדיקה האם מנוע המשחק מאותחל ומוכן לעבודה
bool GameEngine::is_initialized() const {
    return game_state != nullptr;
}

} // namespace kungfu_chess