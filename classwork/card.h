//
// Created by a on 2/10/25.
//

#ifndef Card_H_
#define Card_H_
#include <iostream>
using namespace std;

enum Suit {kHeart, kDiamond, kSpade, kClub};

class Card {

    public:
        Card();
        Card(int value, Suit suit);
        //getter
        Suit suit() const;
        int value() const;       

    friend ostream& operator<<(ostream& stream, const Card&);

    private:
        Suit suit_;
        int value_; // A(1), 2, 3, 4, 5, 6, 7, 8, 9, 10, J, Q, K, A(14)
        int CardsInDeck_; //starts at 52 and goes down


};

#endif //Card_H_
