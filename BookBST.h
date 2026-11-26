#ifndef BOOKBST_H
#define BOOKBST_H

#include "Models.h"

// Assigned to: Member 4 (Book Catalog - Binary Search Tree)
// TODO: Create BookBST.cpp to implement all methods below without using std::map/std::set.
class BookBST {
private:
    struct Node {
        Book data;
        Node* left;
        Node* right;
        Node(const Book& b) : data(b), left(nullptr), right(nullptr) {}
    };

    Node* root;
    int count;

    // Private recursive helpers
    bool insertRec(Node*& node, const Book& book);
    bool removeRec(Node*& node, int bookCode);
    Node* findMin(Node* node) const;
    Book* searchRec(Node* node, int bookCode) const;
    void inorderRec(Node* node) const;
    void preorderRec(Node* node) const;
    void clearRec(Node*& node);

public:
    BookBST();
    ~BookBST();

    bool insert(const Book& book);       // Reject duplicate bookCode
    bool remove(int bookCode);           // Handle 0, 1, and 2 children
    Book* search(int bookCode) const;    // Return nullptr if not found
    bool updateAvailability(int bookCode, bool available);
    void displayInorder() const;         // Sorted by bookCode
    void displayPreorder() const;        // Second traversal required by rubric
    bool isEmpty() const;
    int size() const;
    void clear();
};

#endif
