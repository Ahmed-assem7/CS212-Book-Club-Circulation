#include <iostream>
#include "ReturnStack.h"

int main() {
    ReturnStack stack;
    ReturnRecord rec;

    std::cout << "=== TEST 1: Empty Stack Edge Cases ===\n";
    std::cout << "isEmpty(): " << (stack.isEmpty() ? "true" : "false") << "\n";
    std::cout << "size(): " << stack.size() << "\n";
    std::cout << "peek() on empty: " << (stack.peek(rec) ? "success" : "failed safely") << "\n";
    std::cout << "pop() on empty: " << (stack.pop(rec) ? "success" : "failed safely") << "\n";
    stack.display();

    std::cout << "\n=== TEST 2: Single-Element Boundary ===\n";
    stack.push({1001, 501, "Dune"});
    std::cout << "After 1 push -> size(): " << stack.size() << "\n";
    if (stack.peek(rec)) {
        std::cout << "peek(): [" << rec.bookCode << "] " << rec.bookTitle
                  << " (Member " << rec.memberId << ")\n";
    }
    if (stack.pop(rec)) {
        std::cout << "pop(): removed [" << rec.bookCode << "] " << rec.bookTitle << "\n";
    }
    std::cout << "After pop -> isEmpty(): " << (stack.isEmpty() ? "true" : "false")
              << ", size(): " << stack.size() << "\n";

    std::cout << "\n=== TEST 3: LIFO Order with Multiple Returns ===\n";
    stack.push({1001, 101, "Clean Code"});
    stack.push({1002, 102, "The Pragmatic Programmer"});
    stack.push({1003, 103, "Data Structures in C++"});
    stack.display();

    std::cout << "\nPopping all items (expected LIFO: 103 -> 102 -> 101):\n";
    while (stack.pop(rec)) {
        std::cout << "Popped -> Code: " << rec.bookCode
                  << " | Title: " << rec.bookTitle
                  << " | Member: " << rec.memberId << "\n";
    }

    std::cout << "\nFinal size(): " << stack.size()
              << " | isEmpty(): " << (stack.isEmpty() ? "true" : "false") << "\n";
    return 0;
}
