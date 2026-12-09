#ifndef BOARD_H
#define BOARD_H

#include "Card.h"
#include <array>
#include <stdexcept>
#include <utility>
#include <ostream>

enum Letter { A, B, C, D, E };
enum Number { One, Two, Three, Four, Five };

// A board position such as B4: (row letter, column number)
using Position = std::pair<Letter, Number>;

// Thrown when a position is outside the board or is the empty centre
class OutOfRange : public std::out_of_range {
public:
    using std::out_of_range::out_of_range;
};

// Thrown when the deck runs out of cards while building the board
class NoMoreCards : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class Board {
private:
    static const int N = 5;
    std::array<std::array<Card*, N>, N> cards{};  // nullptr = empty
    std::array<std::array<bool, N>, N> faceUp{};  // all false initially

    // Throws OutOfRange if (l, n) is off the board or the empty centre
    void checkPosition(const Letter& l, const Number& n) const;
    static bool isCenter(int row, int col) { return row == C && col == Three; }

public:
    Board();

    bool isFaceUp(const Letter&, const Number&) const;
    bool turnFaceUp(const Letter&, const Number&);
    bool turnFaceDown(const Letter&, const Number&);
    Card* getCard(const Letter&, const Number&) const;
    void setCard(const Letter&, const Number&, Card*);
    void allFacesDown();
    friend std::ostream& operator<<(std::ostream& out, const Board& board);
};

#endif  // BOARD_H
