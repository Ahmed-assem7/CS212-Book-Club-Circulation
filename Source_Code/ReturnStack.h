#ifndef RETURNSTACK_H
#define RETURNSTACK_H

#include "Models.h"

class ReturnStack {
private:
    struct Node {
        ReturnRecord data;
        Node* next;
    };

    Node* topNode;
    int count;

public:
    ReturnStack();
    ~ReturnStack();

    void push(ReturnRecord record);
    bool pop(ReturnRecord& removedRecord);
    bool peek(ReturnRecord& topRecord);
    bool isEmpty();
    int size();
    void display();
    void clear();
};

#endif
