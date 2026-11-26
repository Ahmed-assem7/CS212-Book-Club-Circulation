#ifndef READINGLIST_H
#define READINGLIST_H

#include "Models.h"

// Assigned to: Member 3 (Member Reading Lists - Linked List)
// TODO: Create ReadingList.cpp to implement all methods below without using std::list.
class ReadingList {
private:
    struct Node {
        ReadingEntry data;
        Node* next;
        Node(const ReadingEntry& entry, Node* n = nullptr)
            : data(entry), next(n) {}
    };

    Node* head;
    int count;

public:
    ReadingList();
    ~ReadingList();

    bool insert(const ReadingEntry& entry);
    bool remove(int memberId, int bookCode);
    ReadingEntry* search(int memberId, int bookCode);
    bool updateTitle(int bookCode, const std::string& newTitle);
    bool isEmpty() const;
    int size() const;
    void displayAll() const;
    void displayByMember(int memberId) const;
    void clear();
};

#endif
