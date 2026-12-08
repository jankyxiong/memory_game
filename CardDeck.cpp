#include "CardDeck.h"

CardDeck::CardDeck() {
    for (int i = 0; i < NumAnimals; ++i) {
        for (int j = 0; j < NumBackgrounds; ++j) {
            items.push_back(new Card(static_cast<FaceAnimal>(i), static_cast<FaceBackground>(j)));
        }
    }
}

CardDeck& CardDeck::make_CardDeck() {
    static CardDeck deck;
    return deck;
}