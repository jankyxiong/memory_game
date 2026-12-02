#include "Card.h"

#include <iostream>

Card::Card(FaceAnimal a, FaceBackground b) : animal(a), background(b) {}

char Card::animalChar(FaceAnimal a) {
  switch (a) {
    case Crab:
      return 'C';
    case Penguin:
      return 'P';
    case Octopus:
      return 'O';
    case Turtle:
      return 'T';
    case Walrus:
      return 'W';
  }
  return '?';
}

char Card::backgroundChar(FaceBackground b) {
  switch (b) {
    case Red:
      return 'r';
    case Green:
      return 'g';
    case Purple:
      return 'p';
    case Blue:
      return 'b';
    case Yellow:
      return 'y';
  }
  return '?';
}

// Conversion operators
Card::operator FaceAnimal() const { return animal; }
Card::operator FaceBackground() const { return background; }

int Card::getNRows() const { return 3; }

std::string Card::operator()(int row) const {
  char bg = backgroundChar(background);
  if (row == 1) {
    return std::string(1, bg) + animalChar(animal) + bg;
  }
  return std::string(3, bg);
}

void Card::display() const {
  for (int row = 0; row < getNRows(); ++row) {
    std::cout << (*this)(row) << std::endl;
  }
}