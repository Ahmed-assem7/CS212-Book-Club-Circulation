#include "ReturnStack.h"
#include <iostream>
#include <iomanip>

ReturnStack::ReturnStack() : topNode(nullptr), count(0) {}

ReturnStack::~ReturnStack() {
    clear();
}

void ReturnStack::push(const ReturnRecord& record) {
    Node* newNode = new Node(record, topNode);
    topNode = newNode;
    count++;
}

bool ReturnStack::pop(ReturnRecord& removedRecord) {
    if (isEmpty()) {
        return false;
    }

    Node* temp = topNode;
    removedRecord = temp->data;
    topNode = topNode->next;
    delete temp;
    count--;
    return true;
}

bool ReturnStack::peek(ReturnRecord& topRecord) const {
    if (isEmpty()) {
        return false;
    }

    topRecord = topNode->data;
    return true;
}

bool ReturnStack::isEmpty() const {
    return topNode == nullptr;
}

int ReturnStack::size() const {
    return count;
}

void ReturnStack::display() const {
    if (isEmpty()) {
        std::cout << "Recent Returns Stack is empty.\n";
        return;
    }

    std::cout << "\n--- Recent Book Returns (Top to Bottom) ---\n";
    std::cout << std::left
              << std::setw(12) << "Book Code"
              << std::setw(12) << "Member ID"
              << "Book Title\n";
    std::cout << std::string(50, '-') << "\n";

    Node* current = topNode;
    while (current != nullptr) {
        std::cout << std::left
                  << std::setw(12) << current->data.bookCode
                  << std::setw(12) << current->data.memberId
                  << current->data.bookTitle << "\n";
        current = current->next;
    }
    std::cout << "Total returned books in stack: " << count << "\n";
}

void ReturnStack::clear() {
    while (topNode != nullptr) {
        Node* temp = topNode;
        topNode = topNode->next;
        delete temp;
    }
    count = 0;
}
