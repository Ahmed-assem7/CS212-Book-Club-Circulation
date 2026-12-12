
#include "BookList.h"
#include <sstream>

Book::Book()
{
    id = 0;
    title = "";
    author = "";
    available = true;
}

Book::Book(int bookId, string bookTitle, string bookAuthor, bool isAvail)
{
    id = bookId;
    title = bookTitle;
    author = bookAuthor;
    available = isAvail;
}

void Book::setId(int bookId) { id = bookId; }
void Book::setTitle(string bookTitle) { title = bookTitle; }
void Book::setAuthor(string bookAuthor) { author = bookAuthor; }
void Book::setAvailable(bool isAvail) { available = isAvail; }

int Book::getId() { return id; }
string Book::getTitle() { return title; }
string Book::getAuthor() { return author; }
bool Book::isAvailable() { return available; }

void Book::displayBook()
{
    cout << "ID: " << id
         << " | Title: " << title
         << " | Author: " << author
         << " | Status: " << (available ? "Available" : "Borrowed") << endl;
}

// --- Private BST & Sorting/Searching Helpers ---

BookList::Node* BookList::insert(Node* node, Book b)
{
    if (node == nullptr)
        return new Node(b);

    if (b.getId() < node->data.getId())
        node->left = insert(node->left, b);
    else
        node->right = insert(node->right, b);

    return node;
}

BookList::Node* BookList::findMin(Node* node)
{
    while (node->left != nullptr)
        node = node->left;
    return node;
}

BookList::Node* BookList::remove(Node* node, int bookId)
{
    if (node == nullptr)
        return nullptr;

    if (bookId < node->data.getId())
    {
        node->left = remove(node->left, bookId);
    }
    else if (bookId > node->data.getId())
    {
        node->right = remove(node->right, bookId);
    }
    else
    {
        if (node->left == nullptr)
        {
            Node* temp = node->right;
            delete node;
            return temp;
        }
        if (node->right == nullptr)
        {
            Node* temp = node->left;
            delete node;
            return temp;
        }

        Node* successor = findMin(node->right);
        node->data = successor->data;
        node->right = remove(node->right, successor->data.getId());
    }

    return node;
}

void BookList::displayInOrder(Node* node)
{
    if (node == nullptr)
        return;

    displayInOrder(node->left);
    node->data.displayBook();
    displayInOrder(node->right);
}

void BookList::displayPreOrderHelper(Node* node)
{
    if (node == nullptr)
        return;

    node->data.displayBook();
    displayPreOrderHelper(node->left);
    displayPreOrderHelper(node->right);
}

void BookList::displayAvailableInOrder(Node* node, bool& found)
{
    if (node == nullptr)
        return;

    displayAvailableInOrder(node->left, found);
    if (node->data.isAvailable())
    {
        node->data.displayBook();
        found = true;
    }
    displayAvailableInOrder(node->right, found);
}

int BookList::countAvailable(Node* node)
{
    if (node == nullptr)
        return 0;

    int current = node->data.isAvailable() ? 1 : 0;
    return current + countAvailable(node->left) + countAvailable(node->right);
}

void BookList::fillArray(Node* node, Book* arr, int& index)
{
    if (node == nullptr)
        return;

    fillArray(node->left, arr, index);
    arr[index++] = node->data;
    fillArray(node->right, arr, index);
}

// Insertion Sort by Book Title - O(n^2) worst case, O(n) nearly sorted
void BookList::insertionSortByTitle(Book* arr, int n)
{
    for (int i = 1; i < n; i++)
    {
        Book key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j].getTitle() > key.getTitle())
        {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

// Binary Search by Book Title on sorted array - O(log n)
int BookList::binarySearchTitle(Book* arr, int n, const string& bookTitle)
{
    int left = 0;
    int right = n - 1;

    while (left <= right)
    {
        int mid = left + (right - left) / 2;
        string midTitle = arr[mid].getTitle();

        if (midTitle == bookTitle)
            return arr[mid].getId();
        else if (midTitle < bookTitle)
            left = mid + 1;
        else
            right = mid - 1;
    }

    return -1;
}

void BookList::savePreOrder(Node* node, ofstream& file)
{
    if (node == nullptr)
        return;

    file << node->data.getId() << "|"
         << node->data.getTitle() << "|"
         << node->data.getAuthor() << "|"
         << (node->data.isAvailable() ? 1 : 0) << "|" << endl;

    savePreOrder(node->left, file);
    savePreOrder(node->right, file);
}

void BookList::clear(Node* node)
{
    if (node == nullptr)
        return;

    clear(node->left);
    clear(node->right);
    delete node;
}

// --- Public Methods ---

BookList::BookList()
{
    root = nullptr;
    count = 0;
    loadFromFile();
}

BookList::~BookList()
{
    clear(root);
}

bool BookList::addBook(int bookId, string bookTitle, string bookAuthor)
{
    if (searchById(bookId) != nullptr)
        return false;

    root = insert(root, Book(bookId, bookTitle, bookAuthor, true));
    count++;
    saveToFile();
    return true;
}

bool BookList::removeBook(int bookId)
{
    if (searchById(bookId) == nullptr)
        return false;

    root = remove(root, bookId);
    count--;
    saveToFile();
    return true;
}

bool BookList::updateBook(int bookId, string newTitle, string newAuthor)
{
    Book* found = searchById(bookId);
    if (found == nullptr)
        return false;

    found->setTitle(newTitle);
    found->setAuthor(newAuthor);
    saveToFile();
    return true;
}

Book* BookList::searchById(int bookId)
{
    Node* curr = root;
    while (curr != nullptr)
    {
        if (bookId == curr->data.getId())
            return &(curr->data);
        else if (bookId < curr->data.getId())
            curr = curr->left;
        else
            curr = curr->right;
    }
    return nullptr;
}

Book* BookList::searchByTitle(string bookTitle)
{
    if (count == 0)
        return nullptr;

    Book* arr = new Book[count];
    int index = 0;
    fillArray(root, arr, index);

    insertionSortByTitle(arr, count);
    int foundId = binarySearchTitle(arr, count, bookTitle);

    delete[] arr;

    if (foundId == -1)
        return nullptr;

    return searchById(foundId);
}

bool BookList::setBookAvailability(int bookId, bool status)
{
    Book* found = searchById(bookId);
    if (found == nullptr)
        return false;

    found->setAvailable(status);
    saveToFile();
    return true;
}

void BookList::displayAllBooks()
{
    if (root == nullptr)
    {
        cout << "No books in the list." << endl;
        return;
    }
    displayInOrder(root);
}

void BookList::displayBooksSortedByTitle()
{
    if (count == 0)
    {
        cout << "No books in the list." << endl;
        return;
    }

    Book* arr = new Book[count];
    int index = 0;
    fillArray(root, arr, index);

    insertionSortByTitle(arr, count);

    for (int i = 0; i < count; i++)
    {
        arr[i].displayBook();
    }

    delete[] arr;
}

void BookList::displayAvailableBooks()
{
    bool found = false;
    displayAvailableInOrder(root, found);
    if (!found)
        cout << "No available books." << endl;
}

void BookList::displayPreOrder()
{
    if (root == nullptr)
    {
        cout << "No books in the list." << endl;
        return;
    }
    displayPreOrderHelper(root);
}

int BookList::getCount()
{
    return count;
}

int BookList::getAvailableCount()
{
    return countAvailable(root);
}

int BookList::getBorrowedCount()
{
    return count - countAvailable(root);
}

void BookList::loadFromFile()
{
    ifstream file("Books.txt");
    if (!file.is_open())
        return;

    string line;
    while (getline(file, line))
    {
        if (line.empty())
            continue;

        stringstream ss(line);
        string idStr, title, author, availStr;

        getline(ss, idStr, '|');
        getline(ss, title, '|');
        getline(ss, author, '|');
        getline(ss, availStr, '|');

        if (idStr.empty())
            continue;

        try
        {
            int id = stoi(idStr);
            if (searchById(id) != nullptr)
                continue;

            bool isAvail = (availStr != "0");
            root = insert(root, Book(id, title, author, isAvail));
            count++;
        }
        catch (...)
        {
            continue;
        }
    }

    file.close();
}

void BookList::saveToFile()
{
    ofstream file("Books.txt");
    if (!file.is_open())
        return;

    savePreOrder(root, file);
    file.close();
}