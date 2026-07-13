#include "../../include/io/board_parser.hpp"
#include <sstream>
#include <stdexcept>

namespace kungfu_chess {

Board BoardParser::parse(const std::vector<std::string>& lines) {
    if (lines.empty()) {
        throw std::invalid_argument("ERROR ROW_WIDTH_MISMATCH");
    }

    int height = lines.size();
    
    // גזירת מימד הרוחב מהשורה הראשונה
    std::vector<std::string> tokens;
    std::string token;
    std::stringstream ss_first(lines[0]);
    while (ss_first >> token) {
        tokens.push_back(token);
    }
    int width = tokens.size();
    if (width == 0) {
        throw std::invalid_argument("ERROR ROW_WIDTH_MISMATCH");
    }

    Board board(width, height);
    int id_counter = 1;

    for (int r = 0; r < height; ++r) {
        std::stringstream ss(lines[r]);
        for (int c = 0; c < width; ++c) {
            if (!(ss >> token)) {
                throw std::invalid_argument("ERROR ROW_WIDTH_MISMATCH");
            }
            
            if (token == ".") {
                continue; // תא ריק
            }

            // טוקן חוקי חייב להיות באורך של 2 תווים בדיוק (למשל wK)
            if (token.length() != 2) {
                throw std::invalid_argument("ERROR UNKNOWN_TOKEN");
            }

            PieceColor color;
            if (token[0] == 'w') color = PieceColor::White;
            else if (token[0] == 'b') color = PieceColor::Black;
            else throw std::invalid_argument("ERROR UNKNOWN_TOKEN");

            PieceKind kind;
            switch (token[1]) {
                case 'K': kind = PieceKind::King; break;
                case 'Q': kind = PieceKind::Queen; break;
                case 'R': kind = PieceKind::Rook; break;
                case 'B': kind = PieceKind::Bishop; break;
                case 'N': kind = PieceKind::Knight; break;
                case 'P': kind = PieceKind::Pawn; break;
                default: throw std::invalid_argument("ERROR UNKNOWN_TOKEN");
            }

            auto piece = std::make_unique<Piece>(
                std::to_string(id_counter++),
                color,
                kind,
                Position{r, c}
            );
            
            if (!board.add_piece(std::move(piece))) {
                throw std::invalid_argument("ERROR UNKNOWN_TOKEN");
            }
        }
        // וידוא שאין איברים מיותרים בסוף השורה
        if (ss >> token) {
            throw std::invalid_argument("ERROR ROW_WIDTH_MISMATCH");
        }
    }

    return board;
}

} // namespace kungfu_chess