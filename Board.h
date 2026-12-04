#ifndef BOARD_H
#define BOARD_H
#include "Card.h";
#include <array>;

enum Letter{A,B,C,D,E};
enum Number{One, Two, Three, Four,Five};


class Board
{
private:
    static const int N = 5;
    std::array<std::array<Card*, N>, N> cards{};
    std::array<std::array<bool,  N>, N> faceUp{};
public:
    bool isFaceUp(const Letter&, const Number&)const;
    bool turnFaceUp(const Letter&, const Number&);
    bool turnFaceDown(const Letter&, const Number&);
    Card* getCard( const Letter&, const Number& );
    void setCard( const Letter&, const Number&, Card* ) ;
    void allFacesDown ();
    
    Board(/* args */);
    ~Board();
};


Board::Board(/* args */)
{
}

Board::~Board()
{
}


#endif // !BOARD_H
