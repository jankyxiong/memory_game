#ifndef GAME_H
#define GAME_H

#include <ostream>
#include <vector>

#include "Board.h"
#include "Card.h"
#include "Player.h"

class Game {
private:
    Board board;
    std::vector<Player> players;
    int round = 0;
    const Card* previousCard = nullptr;
    const Card* currentCard = nullptr;
    
public:
    Game() = default;
    int getRound() const;
    // sets the current round and clears the cards turned in the last round
    void setRound(int);
    void addPlayer(const Player&);
    Player& getPlayer(Side);
    const Card* getPreviousCard() const;
    const Card* getCurrentCard() const;
    void setCurrentCard(const Card*);
    Card* getCard(const Letter&, const Number&) const;
    void setCard(const Letter&, const Number&, Card*);
  
    
    // Prints the board 
    friend std::ostream& operator<<(std::ostream& out, const Game& game);
};

#endif  // GAME_H