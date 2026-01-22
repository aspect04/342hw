//
// Created by a on 2/10/25.
//
#include "card.h"

Card::Card() {
    value_ = 1;
    suit_ = kSpade;
};

Card::Card(int value, Suit suit) {
    if (value_ > 13 || value_ < 1) {
        value_ = 1;
    }
    else {
        value_ = value;
    }
    suit_ = suit;
};

int Card::value() const {
    return value_;
};

Suit Card::suit() const {
    return suit_;
};

ostream& operator<<(ostream& stream, const Card& card) { 
    stream << card.value() << " of " << card.suit() << endl;
    return stream;
};