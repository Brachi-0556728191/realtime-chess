#pragma once
#include "../model/position.hpp"
#include <optional>


#pragma once
#include "../model/position.hpp"
#include <optional>

namespace kungfu_chess {

class BoardMapper {
public:
    static std::optional<Position> pixel_to_cell(int x, int y, int board_width, int board_height);
};

} // namespace kungfu_chess