#ifndef PLAYER_H
#define PLAYER_H
#include <string>
#include "Rubis.h";
using namespace std;


enum Side
{
    top,
    bottom,
    left,
    right, 
};

class Player
{
   

public:

    string getName() const;
    void setActive(bool);
    bool isActive();
    int getNRubies() const;
    void addRubis(const Rubis&);
    void setDisplayMode(bool endOfGame);
       

    Player(/* args */);
    ~Player();
    void setSide(Side);
    Side getSide();
};



#endif // 0