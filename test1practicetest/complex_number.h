//
// Created by a on 21/10/25.
//

#ifndef COMPLEX_NUMBER_H
#define COMPLEX_NUMBER_H

#include <iostream>

class Complex_Number {

    public:
        Complex_Number();
        Complex_Number(int a, int b);
        Complex_Number operator*(Complex_Number cmplx2);
        Complex_Number operator*=(Complex_Number cmplx2);
        int a() const;
        int b() const;
        void a(int a);
        void b(int b);


    friend std::ostream& operator<<(std::ostream& os, Complex_Number cmplx2);

    private:
        int a_; // real value
        int b_; // i value

};



#endif //COMPLEX_NUMBER_H
