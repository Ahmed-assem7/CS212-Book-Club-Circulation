#ifndef BORROWQUEUE_H
#define BORROWQUEUE_H

#include "Models.h"

// Assigned to: Member 2 (Borrowing Requests Queue - FIFO)
// TODO: Create BorrowQueue.cpp to implement all methods below without using std::queue.
class BorrowQueue {
private:
    struct Node {
        BorrowRequest data;
        Node* next;
        Node(const BorrowRequest& req, Node* n = nullptr)
            : data(req), next(n) {}
    };

    Node* frontNode;
    Node* rearNode;
    int count;

public:
    BorrowQueue();
    ~BorrowQueue();

    void enqueue(const BorrowRequest& request);
    bool dequeue(BorrowRequest& servedRequest);
    bool front(BorrowRequest& nextRequest) const;
    bool isEmpty() const;
    int size() const;
    void display() const;
    void clear();
};

#endif
