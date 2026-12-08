// Display.h
// How the game is shown on screen. Each display mode is a subclass, so main
// picks one object at the start and never has to check the mode again.
#ifndef DISPLAY_H
#define DISPLAY_H

#include <ostream>

#include "Game.h"

// Abstract base class for all display modes.
class Display {
public:
    virtual ~Display() = default;

    // Prints the current state of the game to out.
    virtual void print(std::ostream& out, const Game& game) const = 0;
};

// Base game display: the full 5x5 board followed by all players.
class BoardDisplay : public Display {
public:
    void print(std::ostream& out, const Game& game) const override;
};

// Expert display: only the face-up cards, in a row, in the order they were
// turned over, each with its board position underneath; then all players.
class ExpertDisplay : public Display {
public:
    void print(std::ostream& out, const Game& game) const override;
};

#endif  // DISPLAY_H
