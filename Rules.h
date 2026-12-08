#ifndef RULES_H
#define RULES_H
#include <cstddef>
#include <functional>
#include <string>
#include "Game.h"
#include "Player.h"

// Asks the current player for a board position. Returns false if the player
// pressed Enter without typing one (used to skip an optional action).
using AskPosition = std::function<bool(const std::string& prompt, Position& pos)>;

class Rules {
private:
    std::size_t nextIndex = 0;  // index of the player whose turn comes next

public:
    bool isValid(const Game&);
    bool gameOver(const Game&);
    bool roundOver(const Game&);
    virtual const Player& getNextPlayer(const Game&);

    // Hooks for rule variants (see ExpertRules); the base game does nothing.
    virtual void newRound();
    virtual bool isBlocked(const Position&) const;
    virtual bool applyEffect(Game&, const Position&, const AskPosition&);

    Rules(/* args */);
    virtual ~Rules();
};

#endif
