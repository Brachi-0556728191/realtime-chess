#pragma once
#include "../engine/game_engine.hpp"
#include "board_mapper.hpp"
#include <optional>


namespace kungfu_chess {

class Controller {
private:
    GameEngine& engine;
    std::optional<Position> selected_cell;

public:
    Controller(GameEngine& eng);

    void handle_click(int x, int y);
};

} // namespace kungfu_chess