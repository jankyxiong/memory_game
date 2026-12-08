#include "Board.h"
#include "CardDeck.h"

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
