#pragma once
#include <string>

namespace kungfu_chess {

// Value Object המייצג משבצת על הלוח
struct Position {
    int row;
    int col;

    // אופרטור השוואה לבדיקת שוויון בין מיקומים (נדרש לפי הארכיטקטורה)
    bool operator==(const Position& other) const = default;

    // ייצוג טקסטואלי קריא לטובת שגיאות
    std::string to_string() const {
        return "(" + std::to_string(row) + "," + std::to_string(col) + ")";
    }
};

} // namespace kungfu_chess