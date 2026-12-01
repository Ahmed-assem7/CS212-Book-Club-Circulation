#include "ReturnStack.h"
#include <iostream>
using namespace std;

ReturnStack::ReturnStack() {
    topNode = nullptr;
    count = 0;
}

ReturnStack::~ReturnStack() {
    clear();
}

void ReturnStack::push(ReturnRecord record) {
    Node* newNode = new Node;
    newNode->data = record;
    newNode->next = topNode;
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

bool ReturnStack::peek(ReturnRecord& topRecord) {
    if (isEmpty()) {
        return false;
    }

    topRecord = topNode->data;
    return true;
}

bool ReturnStack::isEmpty() {
    return topNode == nullptr;
}

int ReturnStack::size() {
    return count;
}

void ReturnStack::display() {
    if (isEmpty()) {
        cout << "No recent returns." << endl;
        return;
    }

    cout << "\nRecent Book Returns (Latest First):" << endl;
    Node* current = topNode;
    while (current != nullptr) {
        cout << "Book Code: " << current->data.bookCode
             << " | Member ID: " << current->data.memberId
             << " | Title: " << current->data.bookTitle << endl;
        current = current->next;
    }
    cout << "Total returned books: " << count << endl;
}

void ReturnStack::clear() {
    while (topNode != nullptr) {
        Node* temp = topNode;
        topNode = topNode->next;
        delete temp;
    }
    count = 0;
}
