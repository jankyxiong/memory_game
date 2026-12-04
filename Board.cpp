#include "Board.h"



bool Board::isFaceUp(const Letter& l, const Number& n)const 
{
   int r = static_cast<int>(l);
   int c = static_cast<int>(n);

   if(r>4 || r <0 || c > 4 || c<0)
   {
    std::__throw_out_of_range("Invalid Board Position");
   }

   return faceUp[r][c];
}

bool Board::turnFaceUp(const Letter& l, const Number& n) 
{
   int r = static_cast<int>(l);
   int c = static_cast<int>(n);

   if(r>4 || r <0 || c > 4 || c<0)
   {
    std::__throw_out_of_range("Invalid Board Position");
   }

   if(faceUp[r][c] == true)
   {
        return false;
   }else
   {
        faceUp[r][c] = true;
   }
}

bool Board::turnFaceDown(const Letter& l, const Number& n) 
{
   int r = static_cast<int>(l);
   int c = static_cast<int>(n);

   if(r>4 || r <0 || c > 4 || c<0)
   {
    std::__throw_out_of_range("Invalid Board Position");
   }

   if(faceUp[r][c] == false)
   {
        return false;
   }else
   {
        faceUp[r][c] = false;
   }
}

Card* Board::getCard (const Letter& l, const Number& n) 
{
   int r = static_cast<int>(l);
   int c = static_cast<int>(n);

   if(r>4 || r <0 || c > 4 || c<0)
   {
    std::__throw_out_of_range("Invalid Board Position");
   }

   cards[r][c];
}

void Board::setCard( const Letter& l, const Number& n, Card *card)
{
   int r = static_cast<int>(l);
   int c = static_cast<int>(n);

   if(r>4 || r <0 || c > 4 || c<0)
   {
    std::__throw_out_of_range("Invalid Board Position");
   }

    cards[r][c] = card;
}

void Board::allFacesDown()
{
    for(int i = 0; i < N; i++)
    {
        for(int j = 0 ; j < N; j++)
        {
            faceUp[i][j] = false;
        }
    }
}

