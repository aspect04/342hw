//
// Created by a on 28/10/25.
//

#ifndef INTSTACK_H
#define INTSTACK_H
#include <iosfwd>

struct Node {
    int value_ = 0;
    Node* next_ = nullptr;
};
class IntStack {

    public:
        IntStack();
        ~IntStack();
        void Push(int num);
        void Pop(int& answer);
        void Peek(int& answer);
        void Clear();
        bool IsEmpty();
        friend std::ostream& operator<<(std::ostream& os, const IntStack& stack);
    private:
        Node* head_ = nullptr;
        int size_ = 0;
};



#endif //INTSTACK_H
