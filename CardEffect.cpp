// CardEffect.cpp
// Implementation of the expert-rules animal actions.
#include "CardEffect.h"

#include <cstdlib>
#include <iostream>

#include "ExpertRules.h"

// Asks for a card next to the octopus (not diagonal, not the empty centre)
// and swaps the two cards. The swap is required, so it asks until it is valid.
bool OctopusEffect::apply(ExpertRules&, Game& game, const Position& where,
                          const AskPosition& ask) const {
    std::cout << "Octopus! It swaps places with a card next to it.\n";
    Position other;
    while (true) {
        if (!ask("Card next to the octopus to swap with (e.g. B4): ", other))
            continue;
        const int distance = std::abs(other.first - where.first) +
                             std::abs(other.second - where.second);
        if (distance != 1) {
            std::cout << "That card is not directly above, below, left or right of the octopus.\n";
            continue;
        }
        try {
            game.swapCards(where, other);
            return true;
        } catch (const OutOfRange&) {
            std::cout << "There is no card there.\n";
        }
    }
}

// Lets the player turn one face-up card face down, or press Enter to skip.
bool PenguinEffect::apply(ExpertRules&, Game& game, const Position&,
                          const AskPosition& ask) const {
    if (game.getPreviousCard() == nullptr) {
        std::cout << "Penguin turned over first: no special action.\n";
        return false;
    }
    std::cout << "Penguin! You may turn a face-up card face down.\n";
    Position pos;
    while (ask("Card to turn face down (Enter to skip): ", pos)) {
        try {
            if (game.turnFaceDown(pos.first, pos.second))
                return true;
            std::cout << "That card is already face down.\n";
        } catch (const OutOfRange&) {
            std::cout << "There is no card there.\n";
        }
    }
    return false;
}

// Lets the player block one face-down card for the next player, or skip.
bool WalrusEffect::apply(ExpertRules& rules, Game& game, const Position&,
                         const AskPosition& ask) const {
    std::cout << "Walrus! You may block a face-down card for the next player.\n";
    Position pos;
    while (ask("Card to block (Enter to skip): ", pos)) {
        try {
            if (!game.isFaceUp(pos.first, pos.second)) {
                rules.block(pos);
                return false;
            }
            std::cout << "That card is already face up.\n";
        } catch (const OutOfRange&) {
            std::cout << "There is no card there.\n";
        }
    }
    return false;
}

// The same player takes another turn straight away.
bool CrabEffect::apply(ExpertRules& rules, Game&, const Position&, const AskPosition&) const {
    std::cout << "Crab! Turn over another card right away.\n";
    rules.giveExtraTurn();
    return false;
}

// The next active player loses their turn.
bool TurtleEffect::apply(ExpertRules& rules, Game&, const Position&, const AskPosition&) const {
    std::cout << "Turtle! The next player is skipped.\n";
    rules.skipNextPlayer();
    return false;
}
