// Player.cpp
// Implementation of the Player class.
#include "Player.h"

#include <array>

// Builds a player with the given name and side; starts active with 0 rubies.
Player::Player(const std::string& name, Side side) : name{name}, side{side} {
}

// Nothing to clean up: all members manage themselves.
Player::~Player() {
}

// Returns the player's name.
std::string Player::getName() const {
    return name;
}

// Sets whether the player is still in the current round.
void Player::setActive(bool isActive) {
    active = isActive;
}

// Returns true if the player is still in the current round.
bool Player::isActive() const {
    return active;
}

// Returns the total number of rubies won.
int Player::getNRubies() const {
    return nRubies;
}

// Adds a Rubis to the total (Rubis converts to int).
void Player::addRubis(const Rubis& rubis) {
    nRubies += static_cast<int>(rubis);
}

// Chooses what operator<< prints (status during play, rubies at the end).
void Player::setDisplayMode(bool endOfGame) {
    this->endOfGame = endOfGame;
}

// Returns the player's side of the board.
Side Player::getSide() const {
    return side;
}

// Changes the player's side of the board.
void Player::setSide(Side newSide) {
    side = newSide;
}

// Converts a Side to text using a lookup table (no switch needed).
std::string toString(Side side) {
    static const std::array<const char*, 4> NAMES{"top", "bottom", "left", "right"};
    return NAMES[static_cast<int>(side)];
}

// Prints "Name: left (active)" during play, or "Name: 3 rubies" at the end.
std::ostream& operator<<(std::ostream& out, const Player& player) {
    out << player.name << ": ";
    if (player.endOfGame)
        out << player.nRubies << (player.nRubies == 1 ? " ruby" : " rubies");
    else
        out << toString(player.side) << (player.active ? " (active)" : " (inactive)");
    return out;
}
