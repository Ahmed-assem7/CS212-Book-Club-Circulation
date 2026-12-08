#ifndef BOOKLIST_H
#define BOOKLIST_H

#include <iostream>
#include <string>
#include <fstream>
using namespace std;

class Book
{
private:
    int id;
    string title;
    string author;
    bool available;

public:
    Book();
    Book(int bookId, string bookTitle, string bookAuthor, bool isAvail = true);

    void setId(int bookId);
    void setTitle(string bookTitle);
    void setAuthor(string bookAuthor);
    void setAvailable(bool isAvail);

    int getId();
    string getTitle();
    string getAuthor();
    bool isAvailable();

    void displayBook();
};

class BookList
{
private:
    struct Node
    {
        Book data;
        Node* left;
        Node* right;

        Node(Book b) : data(b), left(nullptr), right(nullptr) {}
    };

    Node* root;
    int count;

    Node* insert(Node* node, Book b);
    Node* remove(Node* node, int bookId);
    Node* findMin(Node* node);
    void displayInOrder(Node* node);
    void displayPreOrderHelper(Node* node);
    void displayAvailableInOrder(Node* node, bool& found);
    int countAvailable(Node* node);
    void fillArray(Node* node, Book* arr, int& index);
    void insertionSortByTitle(Book* arr, int n);
    int binarySearchTitle(Book* arr, int n, const string& bookTitle);
    void savePreOrder(Node* node, ofstream& file);
    void clear(Node* node);

public:
    BookList();
    ~BookList();

    bool addBook(int bookId, string bookTitle, string bookAuthor);
    bool removeBook(int bookId);
    bool updateBook(int bookId, string newTitle, string newAuthor);
    Book* searchById(int bookId);
    Book* searchByTitle(string bookTitle);
    bool setBookAvailability(int bookId, bool status);
    void displayAllBooks();
    void displayBooksSortedByTitle();
    void displayAvailableBooks();
    void displayPreOrder();
    int getCount();
    int getAvailableCount();
    int getBorrowedCount();

    void loadFromFile();
    void saveToFile();
};

#endif