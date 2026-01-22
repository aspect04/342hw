//
// Created by a on 21/10/25.
//

#include "complex_number.h"

#include <iostream>

Complex_Number::Complex_Number() {
    a_ = 0;
    b_ = 0;
}
Complex_Number::Complex_Number(int a, int b) {
    a_ = a;
    b_ = b;
}


Complex_Number Complex_Number::operator*(Complex_Number cmplx2) {
    int c = this->a_* cmplx2.a_ - this->b_ * cmplx2.b_;
    int d = this->b_* cmplx2.a_ + this->a_ * cmplx2.b_;
    return {c, d};
}
Complex_Number Complex_Number::operator*=(Complex_Number cmplx2) {
    this->a_ = this->a_* cmplx2.a_ - this->b_ * cmplx2.b_;
    this->b_ = this->b_* cmplx2.a_ + this->a_ * cmplx2.b_;
    return *this;
}
std::ostream& operator<<(std::ostream& os, Complex_Number cmplx2) {
    os << cmplx2.a() << " + " << cmplx2.b() << "i";
    return os;
}
int Complex_Number::a() const {return this->a_;}
int Complex_Number::b() const {return this->b_;}

void Complex_Number::a(int a) {
    this->a_ = a;
}
void Complex_Number::b(int b) {
    this->b_ = b;
}