#include "Game.h"

#include <algorithm>
#include <stdexcept>

int Game::getRound() const {
    return round;
}

void Game::setRound(int r) {
    round = r;
    previousCard = nullptr;
    currentCard = nullptr;
}

void Game::addPlayer(const Player& player) {
    players.push_back(player);
}

Player& Game::getPlayer(Side side) {
    auto it = std::find_if(players.begin(), players.end(),
                           [side](Player& p) { return p.getSide() == side; });
    if (it == players.end()) {
        throw std::invalid_argument("no player on that side");
    }
    return *it;
}

const Card* Game::getPreviousCard() const {
    return previousCard;
}

const Card* Game::getCurrentCard() const {
    return currentCard;
}

void Game::setCurrentCard(const Card* card) {
    previousCard = currentCard;
    currentCard = card;
}

Card* Game::getCard(const Letter& l, const Number& n) const {
    return board.getCard(l, n);
}

void Game::setCard(const Letter& l, const Number& n, Card* card) {
    board.setCard(l, n, card);
}

// Returns true if the card at (l, n) is face up.
bool Game::isFaceUp(const Letter& l, const Number& n) const {
    return board.isFaceUp(l, n);
}

// Turns the card at (l, n) face up; false if it was already up.
bool Game::turnFaceUp(const Letter& l, const Number& n) {
    if (!board.turnFaceUp(l, n))
        return false;
    faceUpOrder.push_back({l, n});
    return true;
}

// Turns the card at (l, n) face down; false if it was already down.
bool Game::turnFaceDown(const Letter& l, const Number& n) {
    if (!board.turnFaceDown(l, n))
        return false;
    faceUpOrder.erase(std::remove(faceUpOrder.begin(), faceUpOrder.end(), Position{l, n}),
                      faceUpOrder.end());
    return true;
}

// Turns every card on the board face down.
void Game::allFacesDown() {
    board.allFacesDown();
    faceUpOrder.clear();
}

// Returns the face-up card positions in the order they were turned over.
const std::vector<Position>& Game::getFaceUpPositions() const {
    return faceUpOrder;
}

// Swaps the cards at a and b. Each card keeps its own face-up/face-down state
// and, if face up, keeps its place in the face-up order under its new position.
void Game::swapCards(const Position& a, const Position& b) {
    Card* cardA = board.getCard(a.first, a.second);
    Card* cardB = board.getCard(b.first, b.second);
    const bool upA = board.isFaceUp(a.first, a.second);
    const bool upB = board.isFaceUp(b.first, b.second);

    board.setCard(a.first, a.second, cardB);
    board.setCard(b.first, b.second, cardA);
    board.turnFaceDown(a.first, a.second);
    board.turnFaceDown(b.first, b.second);
    if (upB)
        board.turnFaceUp(a.first, a.second);
    if (upA)
        board.turnFaceUp(b.first, b.second);

    for (Position& p : faceUpOrder)
        p = (p == a) ? b : (p == b) ? a : p;
}

// Returns all players so they can be updated (e.g. reactivated each round).
std::vector<Player>& Game::getPlayers() {
    return players;
}

// Returns all players, read-only.
const std::vector<Player>& Game::getPlayers() const {
    return players;
}

std::ostream& operator<<(std::ostream& out, const Game& game) {
    out << game.board << '\n';
    for (const Player& p : game.players) {
        out << p << '\n';
    }
    return out;
}
