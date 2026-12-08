#include "Board.h"

// Validates a position
void Board::checkPosition(const Letter& l, const Number& n) const {
    if (l < A || l > E || n < One || n > Five || (l == C && n == Three))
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
