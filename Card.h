#ifndef CARD_H
#define CARD_H

#include <string>

enum FaceAnimal { Crab, Penguin, Octopus, Turtle, Walrus, NumAnimals };
enum FaceBackground { Red, Green, Purple, Blue, Yellow, NumBackgrounds };

class CardDeck;

class Card {
  friend class CardDeck; // Only CardDeck can construct Cards

private:
  FaceAnimal animal;
  FaceBackground background;

  Card(FaceAnimal a, FaceBackground b);

  static char animalChar(FaceAnimal a);
  static char backgroundChar(FaceBackground b);

public:
  // Conversion operators
  operator FaceAnimal() const;
  operator FaceBackground() const;

  int getNRows() const;
  std::string operator()(int row) const ;
  void display() const;
};

#endif