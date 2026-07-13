#include "board_parser.h"
#include <sstream>
#include <stdexcept>

namespace kungfu_chess {

// פונקציית עזר לתרגום תווים מהטקסט לסוג כלי
std::optional<std::pair<PieceColor, PieceKind>> char_to_piece_info(char c) {
    switch (c) {
        case 'K': return {{PieceColor::White, PieceKind::King}};
        case 'Q': return {{PieceColor::White, PieceKind::Queen}};
        case 'R': return {{PieceColor::White, PieceKind::Rook}};
        case 'B': return {{PieceColor::White, PieceKind::Bishop}};
        case 'N': return {{PieceColor::White, PieceKind::Knight}};
        case 'P': return {{PieceColor::White, PieceKind::Pawn}};
        case 'k': return {{PieceColor::Black, PieceKind::King}};
        case 'q': return {{PieceColor::Black, PieceKind::Queen}};
        case 'r': return {{PieceColor::Black, PieceKind::Rook}};
        case 'b': return {{PieceColor::Black, PieceKind::Bishop}};
        case 'n': return {{PieceColor::Black, PieceKind::Knight}};
        case 'p': return {{PieceColor::Black, PieceKind::Pawn}};
        default: return std::nullopt; // תא ריק או תו לא מוכר
    }
}

Board BoardParser::parse(const std::vector<std::string>& lines) {
    if (lines.empty()) throw std::invalid_argument("Empty board input");

    int height = lines.size();
    
    // גזירת מימד הרוחב מהשורה הראשונה (פיצול לפי רווחים)
    std::vector<std::string> tokens;
    std::string token;
    std::stringstream ss_first(lines[0]);
    while (ss_first >> token) {
        tokens.push_back(token);
    }
    int width = tokens.size();
    if (width == 0) throw std::invalid_argument("Invalid board width");

    Board board(width, height);
    int id_counter = 1;

    // מעבר על כל השורות ופענוח הכלים
    for (int r = 0; r < height; ++r) {
        std::stringstream ss(lines[r]);
        for (int c = 0; c < width; ++c) {
            if (!(ss >> token)) {
                throw std::invalid_argument("Inconsistent row widths");
            }
            if (token == ".") continue; // תא ריק

            auto info = char_to_piece_info(token[0]);
            if (!info) throw std::invalid_argument("Invalid piece token");

            auto piece = std::make_unique<Piece>(
                std::to_string(id_counter++),
                info->first,
                info->second,
                Position{r, c}
            );
            
            if (!board.add_piece(std::move(piece))) {
                throw std::invalid_argument("Failed to add piece to board");
            }
        }
        // וידוא שאין תווים מיותרים בסוף השורה
        if (ss >> token) throw std::invalid_argument("Inconsistent row widths");
    }

    return board;
}

} // namespace kungfu_chess