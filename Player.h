#ifndef PLAYER_H
#define PLAYER_H
#include <string>
#include "Rubis.h"

enum class Side {
    top,
    bottom,
    left,
    right,
};

class Player {
private:
    std::string name;             // player's name
    Side side;               // side of the board where the player sits
    int nRubies = 0;         // rubies won so far
    bool active = true;      // still in the current round?
    bool endOfGame = false;  // display mode used by operator<<

public:
    std::string getName() const;
    void setActive(bool);
    bool isActive() const;
    int getNRubies() const;
    void addRubis(const Rubis&);
    void setDisplayMode(bool endOfGame);

    Player(const std::string& name, Side side);
    ~Player();
    void setSide(Side);
    Side getSide() const;
    friend std::ostream& operator<<(std::ostream& out, const Player& player);
};

// Returns the side as text, e.g. left -> "left".
std::string toString(Side side);

#endif // PLAYER_H
