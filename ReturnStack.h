#ifndef RETURNSTACK_H
#define RETURNSTACK_H

#include "Models.h"

class ReturnStack {
private:
    struct Node {
        ReturnRecord data;
        Node* next;
        Node(const ReturnRecord& rec, Node* n = nullptr)
            : data(rec), next(n) {}
    };

    Node* topNode;
    int count;

public:
    ReturnStack();
    ~ReturnStack();

    // Core Stack operations (LIFO)
    void push(const ReturnRecord& record);
    bool pop(ReturnRecord& removedRecord);
    bool peek(ReturnRecord& topRecord) const;
    bool isEmpty() const;
    int size() const;

    // Utility operations
    void display() const;
    void clear();
};

#endif
