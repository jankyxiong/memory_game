// deckfactory.h
#ifndef DECKFACTORY_H
#define DECKFACTORY_H

#include <vector>
#include <algorithm>  // std::random_shuffle
#include <cstddef>

template <class C>  // C is intended to be Card or Rubis
class DeckFactory {
protected:
    std::vector<C*> items;  // the deck owns its cards/rubis
    std::size_t next = 0;   // index of the next item to hand out

    // Protected constructor: abstract factory, only derived decks can be built
    DeckFactory() = default;

public:
    virtual ~DeckFactory() = 0;

    // A deck is a unique resource, so no copying
    DeckFactory(const DeckFactory&) = delete;
    DeckFactory& operator=(const DeckFactory&) = delete;

    void shuffle() {
        std::random_shuffle(items.begin(), items.end());
        next = 0;  // restart dealing from the top
    }

    C* getNext() {
        if (isEmpty())
            return nullptr;
        return items[next++];
    }

    bool isEmpty() const { return next >= items.size(); }
};

template <class C>
DeckFactory<C>::~DeckFactory() {
    for (C* item : items)
        delete item;
}

#endif