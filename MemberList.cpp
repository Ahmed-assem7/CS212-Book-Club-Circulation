#include "MemberList.h"
#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

MemberList::MemberList() {
    head = nullptr;
    count = 0;
    loadFromFile();
}

MemberList::~MemberList() {
    clear();
}

bool MemberList::addMember(Member m) {
    if (searchMember(m.id) != nullptr) {
        return false;
    }

    Node* newNode = new Node;
    newNode->data = m;
    newNode->next = nullptr;

    if (head == nullptr) {
        head = newNode;
    } else {
        Node* current = head;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = newNode;
    }

    count++;
    return true;
}

bool MemberList::deleteMember(int id) {
    if (head == nullptr) {
        return false;
    }

    if (head->data.id == id) {
        Node* temp = head;
        head = head->next;
        delete temp;
        count--;
        return true;
    }

    Node* prev = head;
    Node* current = head->next;
    while (current != nullptr) {
        if (current->data.id == id) {
            prev->next = current->next;
            delete current;
            count--;
            return true;
        }
        prev = current;
        current = current->next;
    }

    return false;
}

Member* MemberList::searchMember(int id) {
    Node* current = head;
    while (current != nullptr) {
        if (current->data.id == id) {
            return &(current->data);
        }
        current = current->next;
    }
    return nullptr;
}

bool MemberList::updateMember(int id, string newName, string newPhone) {
    Member* found = searchMember(id);
    if (found == nullptr) {
        return false;
    }

    found->name = newName;
    found->phone = newPhone;
    return true;
}

void MemberList::displayAll() {
    if (isEmpty()) {
        cout << "\nNo members registered yet." << endl;
        return;
    }

    cout << "\nRegistered Members:" << endl;
    cout << "----------------------------------------------------------" << endl;
    Node* current = head;
    while (current != nullptr) {
        cout << "ID: " << current->data.id
             << " | Name: " << current->data.name
             << " | Phone: " << current->data.phone << endl;
        current = current->next;
    }
    cout << "----------------------------------------------------------" << endl;
}

bool MemberList::isEmpty() {
    return head == nullptr;
}

int MemberList::size() {
    return count;
}

void MemberList::clear() {
    while (head != nullptr) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
    count = 0;
}

void MemberList::loadFromFile() {
    ifstream file("Members.txt");
    if (!file.is_open()) {
        return;
    }

    string line;
    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        stringstream ss(line);
        string idStr, name, phone;

        getline(ss, idStr, '|');
        getline(ss, name, '|');
        getline(ss, phone, '|');

        if (idStr.empty()) {
            continue;
        }

        try {
            Member m;
            m.id = stoi(idStr);
            m.name = name;
            m.phone = phone.empty() ? "N/A" : phone;

            addMember(m);
        }
        catch (...) {
            continue;
        }
    }

    file.close();
}

void MemberList::saveToFile() {
    ofstream file("Members.txt");
    if (!file.is_open()) {
        return;
    }

    Node* current = head;
    while (current != nullptr) {
        file << current->data.id << "|"
             << current->data.name << "|"
             << current->data.phone << "|" << endl;
        current = current->next;
    }

    file.close();
}