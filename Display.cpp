// Display.cpp
// Implementation of the display modes.
#include "Display.h"

namespace {
const int CARD_ROWS = 3;  // every card is drawn 3 characters high
}  // namespace

// Prints the board and players exactly as Game's operator<< does.
void BoardDisplay::print(std::ostream& out, const Game& game) const {
    out << game;
}

// Prints e.g.
//   yyy yyy bbb
//   yWy yPy bPb
//   yyy yyy bbb
//   A1  D1  B4
// followed by the players.
void ExpertDisplay::print(std::ostream& out, const Game& game) const {
    const std::vector<Position>& faceUp = game.getFaceUpPositions();

    if (faceUp.empty())
        out << "(no cards face up)\n";

    for (int row = 0; row < CARD_ROWS && !faceUp.empty(); ++row) {
        for (const Position& pos : faceUp)
            out << (*game.getCard(pos.first, pos.second))(row) << ' ';
        out << '\n';
    }
    for (const Position& pos : faceUp)
        out << static_cast<char>('A' + pos.first) << pos.second + 1 << "  ";
    out << "\n\n";

    for (const Player& player : game.getPlayers())
        out << player << '\n';
}
