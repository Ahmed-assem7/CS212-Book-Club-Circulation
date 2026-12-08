# Book Club Circulation System

**Course:** CS212 – Data Structures  
**College:** College of Information Technology, Misr University for Science and Technology (MUST)  
**Semester:** Fall 2026–2027  

A menu-driven C++ console application for managing a book club's catalog, registered members, borrowing requests, book returns, transaction logs, and circulation statistics. All core data structures and sorting/searching algorithms are implemented manually from scratch without STL containers (`std::stack`, `std::queue`, `std::list`, or `std::map`).

---

## Data Structures & Algorithms Used

| Component | Structure / Algorithm | Implementation Files | Role in System |
| :--- | :--- | :--- | :--- |
| **Members** | Singly Linked List | `MemberList.h`, `MemberList.cpp` | Stores member records with insert, delete, search, update, and traversal. |
| **Book Catalog** | Binary Search Tree (BST) | `BookList.h`, `BookList.cpp` | Organizes books by unique Book ID for fast lookup, 3-case deletion, In-Order display (sorted by ID), Pre-Order display/saving, and Post-Order cleanup. |
| **Borrowing Queue** | Linked FIFO Queue | `BorrowQueue.h` | Processes pending borrowing requests in First-In, First-Out order (`enqueue`, `dequeue`, `front`, `isEmpty`, `size`). |
| **Return Stack** | Linked LIFO Stack | `ReturnStack.h` | Tracks recently returned books waiting to be reshelved in Last-In, First-Out order (`push`, `pop`, `peek`, `isEmpty`, `size`). |
| **Transaction Log** | Singly Linked List | `TransactionHistory.h` | Records every borrow and return event for member/book filtering and circulation analytics. |
| **Sorting & Searching** | Insertion Sort + Binary Search | `BookList.cpp` | Sorts catalog books alphabetically by title (`O(n^2)`) and locates exact titles via Binary Search (`O(log n)`). |

---

## Application Features

1. **Book Management:** Add, update, remove (blocked if borrowed or queued), search by ID (BST), search by Title (Insertion Sort + Binary Search), display all books by ID (In-Order), display sorted by Title, display available books, and display Pre-Order traversal.
2. **Member Management:** Register, update, delete (blocked if holding a book or pending request), search by ID, display all members, and view total registered members.
3. **Borrowing Requests:** Submit validated borrow requests, view the next request in line (`front`), process requests in FIFO order, and display all pending requests.
4. **Return Book:** Return borrowed books (verified against current borrower), push to the Return Stack, peek at the latest returned book, pop/reshelve the top book, and display the stack.
5. **Transaction History:** View all borrow/return transactions and filter by Member ID or Book ID.
6. **System Statistics:** Live counts of members, total/available/borrowed books, pending requests, books on the return stack, total borrows/returns, most borrowed book, and most active member.
7. **File Persistence:** Automatically loads and saves state using `|`-delimited text files (`Members.txt`, `Books.txt`, `Requests.txt`, `Returns.txt`, `Transactions.txt`).

---

## How to Compile and Run

### Option 1: Using `g++` (Command Prompt / PowerShell)

Open a terminal in the project root folder and run:

```powershell
g++ -std=c++17 -Wall -Wextra "Book Club.cpp" MemberList.cpp BookList.cpp -o book_club.exe
.\book_club.exe
```

### Option 2: Using Visual Studio

1. Open `Book Club.sln` (or create a C++ Console Project and add all `.cpp` and `.h` files).
2. Make sure `Book Club.cpp`, `MemberList.cpp`, and `BookList.cpp` are included in the project build.
3. Build and run with **Ctrl + F5** (Start Without Debugging).

---

## Repository Structure

```text
CS212-Book-Club-Circulation/
├── README.md
├── Book Club.cpp
├── clsInputValidate.h
├── clsMainScreen.h
├── clsEndScreen.h
├── MemberList.h / MemberList.cpp
├── BookList.h / BookList.cpp
├── BorrowQueue.h
├── ReturnStack.h
├── TransactionHistory.h
├── cls*Screen.h          # Console menu screens
├── Members.txt           # Sample member data
├── Books.txt             # Sample book catalog
├── Report/               # Final CS212 Project Report (PDF/DOCX)
├── Screenshots/          # Annotated execution screenshots
└── Tests/                # Test cases and sample data
```

---

## Team Members

**Practical Section:** `[Add Section Number]`

| Name | University ID | Role |
| :--- | :--- | :--- |
| Ahmed Assem | 200067671 | Integration, GitHub, Queue/Stack/History/Sorting |
| `[Member 2 Name]` | `[ID]` | `[Assigned Role]` |
| `[Member 3 Name]` | `[ID]` | `[Assigned Role]` |
| `[Member 4 Name]` | `[ID]` | `[Assigned Role]` |
| `[Member 5 Name]` | `[ID]` | `[Assigned Role]` |
