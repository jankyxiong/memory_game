#ifndef DECKFACTORY_H
#define DECKFACTORY_H

#include <algorithm>
#include <vector>


/*
 * Abstract factory for a deck of items (cards or rubis).
 * Holds pointers to the items it owns and deals them out one at a time.
 * CardDeck, RubisDeck are responsible for filling the deck. 
 */
template <class C>
class DeckFactory {

protected:
  std::vector<C*> items;
  size_t next = 0;

  DeckFactory() = default;

public:
  DeckFactory(const DeckFactory&) = delete;
  DeckFactory& operator=(const DeckFactory&) = delete;

  virtual ~DeckFactory() = 0;

  void shuffle() { std::random_shuffle(items.begin(), items.end()); }

  C* getNext() {
    if (isEmpty()) return nullptr;
    return items[next++];
  } 

  bool isEmpty() const { return next >= items.size(); }
};

/* 
 * Virtual destructor must still be defined, since defined destructors always call it.
 * Deletes every item the deck created.
 */
template <class C>
DeckFactory<C>::~DeckFactory() {
  for (C* item : items) delete items;
}

#endif