# CS212 - Book Club Circulation System

## Project Structure
```
CS212_Book_Club_Circulation/
├── README.md
├── Source_Code/
│   ├── Models.h               (Shared data structs - DO NOT modify without team agreement)
│   ├── ReturnStack.h/.cpp     (Member 1 - COMPLETE)
│   ├── BorrowQueue.h          (Member 2 - Add BorrowQueue.cpp)
│   ├── ReadingList.h          (Member 3 - Add ReadingList.cpp)
│   ├── BookBST.h              (Member 4 - Add BookBST.cpp)
│   ├── Algorithms.h           (Member 6 - Add Algorithms.cpp)
│   ├── main.cpp               (Member 5 - Integration & Menu)
│   └── test_return_stack.cpp  (Standalone test for Member 1)
├── Report/                    (Final 10-section PDF/DOCX report)
├── Screenshots/               (Annotated execution & test screenshots)
└── Tests/                     (Test cases & sample inputs)
```

## How to Compile & Run

### Test Member 1 (ReturnStack) Standalone
```bash
g++ -std=c++17 Source_Code/ReturnStack.cpp Source_Code/test_return_stack.cpp -o test_stack
./test_stack
```

### Run Current Starter Menu
```bash
g++ -std=c++17 Source_Code/ReturnStack.cpp Source_Code/main.cpp -o book_club
./book_club
```

### Full Integrated Build (Once All Members Finish)
```bash
g++ -std=c++17 Source_Code/ReturnStack.cpp Source_Code/BorrowQueue.cpp Source_Code/ReadingList.cpp Source_Code/BookBST.cpp Source_Code/Algorithms.cpp Source_Code/main.cpp -o book_club
./book_club
```

## Team Coding Rules
- No STL containers for assessed structures (`std::stack`, `std::queue`, `std::list`, `std::map`).
- Always `#include "Models.h"` and use `nullptr` for null pointers.
- Do not put `using namespace std;` inside `.h` files.
- Return `bool` (`false` on error) or `nullptr` from data-structure methods; let `main.cpp` print user messages.
