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

std::ostream& operator<<(std::ostream& out, const Game& game) {
    out << game.board << '\n';
    for (const Player& p : game.players) {
        out << p << '\n';
    }
    return out;
}
