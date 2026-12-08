#pragma once
#include <iostream>
#include "MemberList.h"
#include "BookList.h"
#include "BorrowQueue.h"
#include "ReturnStack.h"
#include "TransactionHistory.h"
using namespace std;

class clsSystemStatisticsScreen
{
public:
	static void ShowSystemStatisticsScreen(MemberList& members, BookList& bookList,
		BorrowQueue& borrowQueue, ReturnStack& returnStack, TransactionHistory& history)
	{
		cout << "==========================================================\n";
		cout << "\t\tSystem Statistics Screen\n";
		cout << "==========================================================\n\n";

		cout << "Total Registered Members     : " << members.size() << "\n";
		cout << "Total Books in Catalog       : " << bookList.getCount() << "\n";
		cout << "  - Available Books          : " << bookList.getAvailableCount() << "\n";
		cout << "  - Borrowed Books           : " << bookList.getBorrowedCount() << "\n";
		cout << "Pending Borrow Requests      : " << borrowQueue.size() << "\n";
		cout << "Books on Return Stack        : " << returnStack.size() << "\n";
		cout << "Total Logged Transactions    : " << history.size() << "\n";
		cout << "  - Borrows                  : " << history.countByType("BORROW") << "\n";
		cout << "  - Returns                  : " << history.countByType("RETURN") << "\n";
		cout << "----------------------------------------------------------\n";

		int topBorrowCount = 0;
		int topBookId = history.getMostBorrowedBookId(topBorrowCount);
		if (topBookId != -1)
		{
			Book* topBook = bookList.searchById(topBookId);
			cout << "Most Borrowed Book           : ";
			if (topBook != nullptr)
				cout << topBook->getTitle() << " (ID: " << topBookId << ") - " << topBorrowCount << " time(s)\n";
			else
				cout << "Book ID " << topBookId << " - " << topBorrowCount << " time(s)\n";
		}
		else
		{
			cout << "Most Borrowed Book           : N/A\n";
		}

		int topMemberTx = 0;
		int topMemberId = history.getMostActiveMemberId(topMemberTx);
		if (topMemberId != -1)
		{
			Member* topMember = members.searchMember(topMemberId);
			cout << "Most Active Member           : ";
			if (topMember != nullptr)
				cout << topMember->name << " (ID: " << topMemberId << ") - " << topMemberTx << " transaction(s)\n";
			else
				cout << "Member ID " << topMemberId << " - " << topMemberTx << " transaction(s)\n";
		}
		else
		{
			cout << "Most Active Member           : N/A\n";
		}
	}
};