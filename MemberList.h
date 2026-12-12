#pragma once


#include <string>
using namespace std;

struct Member {
    int id;
    string name;
    string phone;
};

class MemberList {
private:
    struct Node {
        Member data;
        Node* next;
    };

    Node* head;
    int count;

public:
    MemberList();
    ~MemberList();

    bool addMember(Member m);
    bool deleteMember(int id);
    Member* searchMember(int id);
    bool updateMember(int id, std::string newName, std::string newPhone);
    void displayAll();
    bool isEmpty();
    int size();
    void clear();

    void loadFromFile();
    void saveToFile();
};

