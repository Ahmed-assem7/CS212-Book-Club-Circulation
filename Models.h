#ifndef MODELS_H
#define MODELS_H

#include <string>

struct Book {
    int bookCode;          // Unique key for BookBST
    std::string title;
    std::string author;
    bool isAvailable;
};

struct BorrowRequest {
    int requestId;
    int memberId;
    int bookCode;
};

struct ReturnRecord {
    int memberId;
    int bookCode;
    std::string bookTitle;
};

struct ReadingEntry {
    int memberId;
    std::string memberName;
    int bookCode;
    std::string bookTitle;
};

#endif
