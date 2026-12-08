// CardEffect.h
// Special actions of the animals in the expert rules. Each animal has its own
// subclass, and ExpertRules looks the right one up by animal (no switch).
#ifndef CARDEFFECT_H
#define CARDEFFECT_H

#include "Rules.h"

class ExpertRules;

// Abstract base class: the action triggered when a card is turned over.
class CardEffect {
public:
    virtual ~CardEffect() = default;

    // Carries out the action for the card just turned over at `where`.
    // `ask` asks the current player for a position. Returns true if the
    // board changed (so it should be shown again).
    virtual bool apply(ExpertRules& rules, Game& game, const Position& where,
                       const AskPosition& ask) const = 0;
};

// Octopus: swaps places with an adjacent card in the same row or column.
class OctopusEffect : public CardEffect {
public:
    bool apply(ExpertRules&, Game&, const Position&, const AskPosition&) const override;
};

// Penguin: the player may turn a face-up card face down
// (no effect if the penguin is the first card of the round).
class PenguinEffect : public CardEffect {
public:
    bool apply(ExpertRules&, Game&, const Position&, const AskPosition&) const override;
};

// Walrus: the player may block a face-down card for the next player.
class WalrusEffect : public CardEffect {
public:
    bool apply(ExpertRules&, Game&, const Position&, const AskPosition&) const override;
};

// Crab: the player must immediately turn over another card.
class CrabEffect : public CardEffect {
public:
    bool apply(ExpertRules&, Game&, const Position&, const AskPosition&) const override;
};

// Turtle: the next player in the round is skipped.
class TurtleEffect : public CardEffect {
public:
    bool apply(ExpertRules&, Game&, const Position&, const AskPosition&) const override;
};

#endif  // CARDEFFECT_H
