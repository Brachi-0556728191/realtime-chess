#pragma once
#include <string>

namespace kungfu_chess {

struct Position {
    int row;
    int col;

    // הצהרות על האופרטורים ופונקציית העזר
    bool operator==(const Position& other) const;
    bool operator<(const Position& other) const;
    std::string to_string() const;
};

} // namespace kungfu_chess