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
    std::vector<Position> faceUpOrder;  // face-up cards, in the order turned
    friend class Rules;  // Rules reads the player list to manage turns
    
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

    // Board helpers used by the game loop (each calls the same method in Board)
    bool isFaceUp(const Letter&, const Number&) const;
    bool turnFaceUp(const Letter&, const Number&);
    bool turnFaceDown(const Letter&, const Number&);
    void allFacesDown();

    // Face-up card positions in the order they were turned over
    const std::vector<Position>& getFaceUpPositions() const;

    // Swaps two cards on the board; each keeps its face-up/face-down state
    void swapCards(const Position&, const Position&);

    // All players, in the order they were added
    std::vector<Player>& getPlayers();
    const std::vector<Player>& getPlayers() const;
    
    // Prints the board 
    friend std::ostream& operator<<(std::ostream& out, const Game& game);
};

#endif  // GAME_H