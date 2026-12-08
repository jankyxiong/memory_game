// ExpertRules.h
// The expert rules: same matching rules as the base game, plus a special
// action for each animal. Extends Rules by overriding its virtual hooks.
#ifndef EXPERTRULES_H
#define EXPERTRULES_H

#include <map>
#include <memory>

#include "CardEffect.h"
#include "Rules.h"

class ExpertRules : public Rules {
private:
    // The action for each animal, looked up instead of using a switch
    std::map<FaceAnimal, std::unique_ptr<CardEffect>> effects;

    const Player* lastPlayer = nullptr;  // player who played the last turn
    bool extraTurn = false;              // crab: last player plays again
    bool skipNext = false;               // turtle: skip the next player

    // Walrus: a block chosen this turn applies during the next turn only
    bool hasPendingBlock = false;
    Position pendingBlock;
    bool hasActiveBlock = false;
    Position activeBlock;

public:
    // Sets up one action per animal.
    ExpertRules();

    // Like the base rules, but handles the crab's extra turn, the turtle's
    // skip and the timing of the walrus block.
    const Player& getNextPlayer(const Game&) override;

    // Clears any extra turn, skip or block left over from the last round.
    void newRound() override;

    // Returns true if the walrus blocked this position for the current turn.
    bool isBlocked(const Position&) const override;

    // Runs the action of the animal just turned over at the given position.
    // Returns true if the board changed.
    bool applyEffect(Game&, const Position&, const AskPosition&) override;

    // Used by the animal actions:
    void giveExtraTurn();               // crab
    void skipNextPlayer();              // turtle
    void block(const Position& pos);    // walrus
};

#endif  // EXPERTRULES_H
