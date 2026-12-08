// ExpertRules.cpp
// Implementation of the expert rules.
#include "ExpertRules.h"

#include <iostream>

// Registers one action object per animal.
ExpertRules::ExpertRules() {
    effects[Octopus] = std::unique_ptr<CardEffect>(new OctopusEffect);
    effects[Penguin] = std::unique_ptr<CardEffect>(new PenguinEffect);
    effects[Walrus] = std::unique_ptr<CardEffect>(new WalrusEffect);
    effects[Crab] = std::unique_ptr<CardEffect>(new CrabEffect);
    effects[Turtle] = std::unique_ptr<CardEffect>(new TurtleEffect);
}

// Returns the player for the turn that is starting now.
const Player& ExpertRules::getNextPlayer(const Game& game) {
    // A walrus block chosen last turn applies to this turn only
    hasActiveBlock = hasPendingBlock;
    activeBlock = pendingBlock;
    hasPendingBlock = false;

    // Crab: the same player goes again (if still in the round)
    if (extraTurn) {
        extraTurn = false;
        if (lastPlayer != nullptr && lastPlayer->isActive())
            return *lastPlayer;
    }

    // Turtle: pass over the next player once
    if (skipNext) {
        skipNext = false;
        std::cout << Rules::getNextPlayer(game).getName() << " is skipped by the turtle.\n";
    }

    lastPlayer = &Rules::getNextPlayer(game);
    return *lastPlayer;
}

// Resets everything carried over between turns.
void ExpertRules::newRound() {
    lastPlayer = nullptr;
    extraTurn = false;
    skipNext = false;
    hasPendingBlock = false;
    hasActiveBlock = false;
}

// Returns true if this position is blocked by a walrus for the current turn.
bool ExpertRules::isBlocked(const Position& pos) const {
    return hasActiveBlock && pos == activeBlock;
}

// Finds the turned card's animal and runs its action.
bool ExpertRules::applyEffect(Game& game, const Position& where, const AskPosition& ask) {
    const Card* card = game.getCard(where.first, where.second);
    return effects.at(static_cast<FaceAnimal>(*card))->apply(*this, game, where, ask);
}

// Crab: the current player plays again next.
void ExpertRules::giveExtraTurn() {
    extraTurn = true;
}

// Turtle: the next player is skipped.
void ExpertRules::skipNextPlayer() {
    skipNext = true;
}

// Walrus: block a position for the next player's turn.
void ExpertRules::block(const Position& pos) {
    hasPendingBlock = true;
    pendingBlock = pos;
}
