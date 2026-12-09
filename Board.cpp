#include "Board.h"
#include "CardDeck.h"

#include <ostream>
#include <string>

// Validates a position
void Board::checkPosition(const Letter& l, const Number& n) const {
    if (l < A || l > E || n < One || n > Five || isCenter(l, n))
        throw OutOfRange("Invalid board position");
}

// Returns true if the card at (l, n) is face up
bool Board::isFaceUp(const Letter& l, const Number& n) const {
    checkPosition(l, n);
    return faceUp[l][n];
}

// Turns the card at (l, n) face up
bool Board::turnFaceUp(const Letter& l, const Number& n) {
    checkPosition(l, n);
    if (faceUp[l][n])
        return false;
    faceUp[l][n] = true;
    return true;
}

// Turns the card at (l, n) face down
bool Board::turnFaceDown(const Letter& l, const Number& n) {
    checkPosition(l, n);
    if (!faceUp[l][n])
        return false;
    faceUp[l][n] = false;
    return true;
}

// Returns a pointer to the card at (l, n)
Card* Board::getCard(const Letter& l, const Number& n) const {
    checkPosition(l, n);
    return cards[l][n];
}

// Places the given card at (l, n)
void Board::setCard(const Letter& l, const Number& n, Card* card) {
    checkPosition(l, n);
    cards[l][n] = card;
}

// Turns every card face down
void Board::allFacesDown() {
    for (auto& row : faceUp)
        row.fill(false);
}

Board::Board() {
    CardDeck& deck = CardDeck::make_CardDeck();
    deck.shuffle();

    for (int row = 0; row < N; ++row) {
        for (int col = 0; col < N; ++col) {
            if (isCenter(row, col))
                continue;
            Card* card = deck.getNext();
            if (card == nullptr)
                throw NoMoreCards("Not enough cards to fill the board");
            cards[row][col] = card;
        }
    }
}

// Prints the board as in the spec: each card is 3x3 characters, cards are
// separated by one space and rows of cards by one blank line. Face-down cards
// show "zzz", the empty centre shows spaces. Row letters (A-E) appear beside
// the middle line of each row and column numbers (1-5) underneath.
std::ostream& operator<<(std::ostream& out, const Board& board) {
    const std::string ROW_LABELS = "ABCDE";
    const std::string MARGIN = "    ";    // left margin when no label
    const std::string FACE_DOWN = "zzz";  // one row of a hidden card
    const std::string EMPTY = "   ";      // one row of the empty centre
    const int CARD_ROWS = 3;

    for (int row = 0; row < Board::N; ++row) {
        for (int line = 0; line < CARD_ROWS; ++line) {
            // Row letter only on the middle line of the card
            out << (line == 1 ? std::string(1, ROW_LABELS[row]) + "   " : MARGIN);

            for (int col = 0; col < Board::N; ++col) {
                const Card* card = board.cards[row][col];
                std::string text = EMPTY;
                if (card != nullptr)
                    text = board.faceUp[row][col] ? (*card)(line) : FACE_DOWN;
                out << text << (col < Board::N - 1 ? " " : "");
            }
            out << '\n';
        }
        out << '\n';  // blank line between rows of cards
    }

    // Column numbers, centred under each card
    out << MARGIN;
    for (int col = 0; col < Board::N; ++col)
        out << ' ' << col + 1 << (col < Board::N - 1 ? "  " : "");
    out << '\n';
    return out;
}
