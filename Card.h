// card.h
#ifndef CARD_H
#define CARD_H

#include <string>

enum FaceAnimal     { Crab, Penguin, Octopus, Turtle, Walrus, NumAnimals };
enum FaceBackground { Red, Green, Purple, Blue, Yellow, NumBackgrounds };

class Card {
private:
    FaceAnimal     animal;
    FaceBackground background;

    // Private: only the factory can create cards (25 unique cards, no duplicates)
    Card(FaceAnimal a, FaceBackground b) : animal{a}, background{b} {}
    friend class CardDeck;

public:
    // Cards are unique game pieces, so don't allow copies
    Card(const Card&) = delete;
    Card& operator=(const Card&) = delete;

    // Type conversions so a Card can be used as its animal or colour
    operator FaceAnimal()     const { return animal; }
    operator FaceBackground() const { return background; }

    int getNRows() const { return 3; }

    // Returns one printable row of the card
    std::string operator()(int row) const;
};

#endif