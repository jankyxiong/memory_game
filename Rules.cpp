// Rules.cpp
// Implementation of the Rules class: checks whether a move is valid and
// whether a round or the whole game is over, and decides whose turn it is.
#include "Rules.h"

#include <algorithm>
#include <stdexcept>

namespace {
const int NUM_ROUNDS = 7;  // the game lasts seven rounds
}  // namespace

// Starts with the first player added to the game.
Rules::Rules(/* args */) {
}

// Nothing to clean up.
Rules::~Rules() {
}

// Returns true if the card just turned over matches the previous card's
// animal or background colour. The first card of a round is always valid.
bool Rules::isValid(const Game& game) {
    const Card* previous = game.getPreviousCard();
    const Card* current = game.getCurrentCard();
    if (previous == nullptr || current == nullptr)
        return true;
    return static_cast<FaceAnimal>(*previous) == static_cast<FaceAnimal>(*current) ||
           static_cast<FaceBackground>(*previous) == static_cast<FaceBackground>(*current);
}

// Returns true once seven rounds have been played.
bool Rules::gameOver(const Game& game) {
    return game.getRound() >= NUM_ROUNDS;
}

// Returns true when only one player (or none) is still active in the round.
bool Rules::roundOver(const Game& game) {
    auto nActive = std::count_if(game.players.begin(), game.players.end(),
                                 [](const Player& p) { return p.isActive(); });
    return nActive <= 1;
}

// Returns the next active player, going around the table in the order the
// players were added and skipping anyone who is out of the current round.
// Throws std::logic_error if no player is active.
const Player& Rules::getNextPlayer(const Game& game) {
    const std::size_t n = game.players.size();
    for (std::size_t tried = 0; tried < n; ++tried) {
        const Player& player = game.players[nextIndex % n];
        nextIndex = (nextIndex + 1) % n;
        if (player.isActive())
            return player;
    }
    throw std::logic_error("No active player left");
}

// Called at the start of every round. Nothing to reset in the base game.
void Rules::newRound() {
}

// Returns true if the position may not be chosen this turn. Never in the base game.
bool Rules::isBlocked(const Position&) const {
    return false;
}

// Applies the special effect of the card just turned over at the given
// position. Returns true if the board changed. No effects in the base game.
bool Rules::applyEffect(Game&, const Position&, const AskPosition&) {
    return false;
}
