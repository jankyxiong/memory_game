#ifndef CARDDECK_H
#define CARDDECK_H

#include "Card.h"
#include "DeckFactory.h"

class CardDeck : public DeckFactory<Card> {
private:
    CardDeck();

public:
    static CardDeck& make_CardDeck();
};

#endif
