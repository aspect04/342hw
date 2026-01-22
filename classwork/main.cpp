//
// Created by a on 2/10/25.
//


#include <iostream>
#include "card.h" // # = preprocessor command not compiler command
#include "card.cpp"
#include "int_stack.h"
using namespace std;

typedef struct {
    int width;
    int length;
} Rectangle;

void MySwap(string& a, string& b);
int Area(Rectangle& rect);
long Factorial(long n);
int AddItUp(int* arr, int i);

int main() {
    // string name1 = "sue";
    // string name2 = "ravi";
    // cout << name1 << " " << name2 << endl;
    // MySwap(name1, name2);
   // cout << name1 << " " << name2 << endl;

    // Rectangle my_yard = {5, 7};
    // int result = Area(my_yard);
    // cout << "Area of Rectangle: (" << my_yard.width << ", " << my_yard.length << "): " << result << endl;
    
    //Card myfav;
    //cout << myfav << endl;


    // int numbers[3] = { 34, 87, 34 };
    // int sum_of_numbers = AddItUp(numbers, 3);
    // cout << sum_of_numbers << endl;
    // cout << numbers[1] << endl;

    // cout << Factorial(0) << endl;
    // cout << Factorial(5) << endl;
    // cout << Factorial(31) << endl;


    IntStack nums;
    nums.Push(3);
    nums.Push(7);
    nums.Push(14);
    int answer;
    nums.Pop(answer);
    cout << answer << endl;
    cout << nums << endl;



    return 0;

};

long Factorial(long n) {
    if (n < 0) return -1;
    else if (n <= 1) {
        return 1;
    }
    else return n * Factorial(n-1);
}

void MySwap(string& a, string& b) {
    string temp = a;
    a = b;
    b = temp;

};

int Area(Rectangle& rect) {
    int area;
    area = rect.width * rect.length;
    return area;
};

int AddItUp(int* arr, int length) {

    int answer = 0;
    for (int i = 0; i < length; i++) {
        //answer += arr[i];
        answer += arr[i];
    }
    arr[1] = -7;
    return answer;
}

