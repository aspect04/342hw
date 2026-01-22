//
// Created by a on 28/10/25.
//

#include "int_stack.h"
#include <iostream>
using namespace std;

IntStack::IntStack() {

}
IntStack::~IntStack() {
    int a;
    while (size_ > 0) {
        Pop(a);
    }
}
void IntStack::Push(int value) {
    Node* n = new Node();
    n->value_ = value;
    n->next_ = head_;
    head_ = n;
    size_++;
}
void IntStack::Pop(int& answer) {
    if (size_ < 1) {}
    else {
        answer = head_->value_;
        Node* temp = head_;
        head_ = head_->next_;
        delete temp;
        size_--;
    }
}
void IntStack::Peek(int& answer) {
    if (size_ < 1) {}
    else {
        answer = head_->value_;
    }
}
void IntStack::Clear() {

}
bool IntStack::IsEmpty() {

    return true;
}
ostream& operator<<(std::ostream& os, const IntStack& stack) {
    Node* temp = stack.head_;
    while (temp != nullptr) {
        os << temp->value_ << " ";
        temp = temp->next_;
    }
    return os;
}

