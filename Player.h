#ifndef PLAYER_H
#define PLAYER_H
#include <string>
#include "Rubis.h"
using namespace std;

enum Side {
    top,
    bottom,
    left,
    right,
};

class Player {
private:
    string name;             // player's name
    Side side;               // side of the board where the player sits
    int nRubies = 0;         // rubies won so far
    bool active = true;      // still in the current round?
    bool endOfGame = false;  // display mode used by operator<<

public:
    string getName() const;
    void setActive(bool);
    bool isActive() const;
    int getNRubies() const;
    void addRubis(const Rubis&);
    void setDisplayMode(bool endOfGame);

    Player(const string& name, Side side);
    ~Player();
    void setSide(Side);
    Side getSide() const;
    friend std::ostream& operator<<(std::ostream& out, const Player& player);
};

// Returns the side as text, e.g. left -> "left".
string toString(Side side);

#endif  // 0
