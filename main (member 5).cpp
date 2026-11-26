#include <iostream>
#include <limits>
#include "Models.h"
#include "ReturnStack.h"
// Uncomment as teammates finish their .cpp implementations:
// #include "BorrowQueue.h"
// #include "ReadingList.h"
// #include "BookBST.h"
// #include "Algorithms.h"

int main() {
    ReturnStack returnStack;
    int choice = -1;

    do {
        std::cout << "\n========================================\n";
        std::cout << "     BOOK CLUB CIRCULATION SYSTEM       \n";
        std::cout << "========================================\n";
        std::cout << "1. Push Returned Book (Stack Demo)\n";
        std::cout << "2. Undo/Process Latest Return (Pop Stack)\n";
        std::cout << "3. View Recent Returns (Display Stack)\n";
        std::cout << "0. Exit\n";
        std::cout << "Enter choice: ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        switch (choice) {
            case 1: {
                ReturnRecord rec;
                std::cout << "Enter Member ID: ";
                std::cin >> rec.memberId;
                std::cout << "Enter Book Code: ";
                std::cin >> rec.bookCode;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Enter Book Title: ";
                std::getline(std::cin, rec.bookTitle);
                returnStack.push(rec);
                std::cout << "Book return recorded.\n";
                break;
            }
            case 2: {
                ReturnRecord popped;
                if (returnStack.pop(popped)) {
                    std::cout << "Processed latest return: [" << popped.bookCode
                              << "] " << popped.bookTitle << "\n";
                } else {
                    std::cout << "No recent returns to process.\n";
                }
                break;
            }
            case 3:
                returnStack.display();
                break;
            case 0:
                std::cout << "Exiting Book Club Circulation System...\n";
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
                break;
        }
    } while (choice != 0);

    return 0;
}
