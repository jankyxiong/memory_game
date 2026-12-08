#include "Card.h"

namespace {
const char ANIMAL_CHARS[] = "CPOTW";      // crab, penguin, octopus, turtle, walrus
const char BACKGROUND_CHARS[] = "rgpby";  // red, green, purple, blue, yellow
}  // namespace

// Returns one row of the card's 3x3 display.
std::string Card::operator()(int row) const {
    const char bg = BACKGROUND_CHARS[background];
    std::string line(3, bg);
    if (row == 1)
        line[1] = ANIMAL_CHARS[animal];
    return line;
}
