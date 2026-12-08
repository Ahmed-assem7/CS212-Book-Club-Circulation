#pragma once
#include <iostream>
#include <string>
#include "clsInputValidate.h"
#include "MemberList.h"
#include "BookList.h"
#include "BorrowQueue.h"
#include "TransactionHistory.h"
using namespace std;

class clsBorrowingRequestsScreen
{
private:
	enum enBorrowMenuOptions {
		eSubmitRequest = 1,
		eProcessNext = 2,
		eViewNext = 3,
		eViewQueue = 4,
		eMainMenu = 5
	};

	static void _ShowScreenHeader(const string& title)
	{
		cout << "==========================================================\n";
		cout << "\t\t" << title << "\n";
		cout << "==========================================================\n";
	}

	static void _GoBackToBorrowMenu()
	{
		cout << "\n\nPress any key to go back to Borrowing Requests Menu...";
		system("pause>0");
	}

	static void _ShowSubmitRequestScreen(MemberList& members, BookList& bookList,
		BorrowQueue& borrowQueue, TransactionHistory& history)
	{
		_ShowScreenHeader("Submit Borrow Request");

		cout << "\nEnter Member ID: ";
		int memberId = clsInputValidate::ReadIntNumber();
		Member* member = members.searchMember(memberId);
		if (member == nullptr)
		{
			cout << "\nMember not found.\n";
			return;
		}

		cout << "Enter Book ID: ";
		int bookId = clsInputValidate::ReadIntNumber();
		Book* book = bookList.searchById(bookId);
		if (book == nullptr)
		{
			cout << "\nBook not found.\n";
			return;
		}

		if (history.getCurrentBorrowerId(bookId) == memberId)
		{
			cout << "\nThis member already has this book borrowed.\n";
			return;
		}

		if (borrowQueue.hasPendingRequest(memberId, bookId))
		{
			cout << "\nThis member already has a pending request for this book.\n";
			return;
		}

		if (!book->isAvailable())
		{
			cout << "\nNote: \"" << book->getTitle() << "\" is currently borrowed. Request will be queued.\n";
		}

		string today = clsInputValidate::GetCurrentDate();
		borrowQueue.enqueue(memberId, bookId, today);

		cout << "\nRequest added to queue successfully.\n";
		cout << "Member : " << member->name << " (ID: " << memberId << ")\n";
		cout << "Book   : " << book->getTitle() << " (ID: " << bookId << ")\n";
		cout << "Date   : " << today << "\n";
	}

	static void _ShowProcessNextRequestScreen(MemberList& members, BookList& bookList,
		BorrowQueue& borrowQueue, TransactionHistory& history)
	{
		_ShowScreenHeader("Process Next Request");

		BorrowRequest req;
		if (!borrowQueue.front(req))
		{
			cout << "\nNo pending borrowing requests.\n";
			return;
		}

		Member* member = members.searchMember(req.memberId);
		if (member == nullptr)
		{
			borrowQueue.dequeue(req);
			cout << "\nRequest #" << req.requestId << " removed: Member ID " << req.memberId << " no longer exists.\n";
			return;
		}

		Book* book = bookList.searchById(req.bookId);
		if (book == nullptr)
		{
			borrowQueue.dequeue(req);
			cout << "\nRequest #" << req.requestId << " removed: Book ID " << req.bookId << " no longer exists.\n";
			return;
		}

		if (!book->isAvailable())
		{
			cout << "\nCannot process Request #" << req.requestId << ": \"" << book->getTitle()
				 << "\" is currently borrowed.\n";
			cout << "The request will remain at the front of the queue until the book is returned.\n";
			return;
		}

		borrowQueue.dequeue(req);
		string today = clsInputValidate::GetCurrentDate();
		bookList.setBookAvailability(req.bookId, false);
		history.addTransaction(req.memberId, req.bookId, "BORROW", today);

		cout << "\nRequest #" << req.requestId << " approved successfully.\n";
		cout << "Member : " << member->name << " (ID: " << req.memberId << ")\n";
		cout << "Book   : " << book->getTitle() << " (ID: " << req.bookId << ")\n";
		cout << "Date   : " << today << "\n";
	}

	static void _ShowNextRequestScreen(BorrowQueue& borrowQueue)
	{
		_ShowScreenHeader("Next Borrow Request");

		BorrowRequest req;
		if (!borrowQueue.front(req))
		{
			cout << "\nNo pending borrowing requests.\n";
			return;
		}

		cout << "\nNext Request in Queue:\n";
		cout << "Request ID : #" << req.requestId << "\n";
		cout << "Member ID  : " << req.memberId << "\n";
		cout << "Book ID    : " << req.bookId << "\n";
		cout << "Date       : " << req.requestDate << "\n";
	}

	static void _ShowPendingQueueScreen(BorrowQueue& borrowQueue)
	{
		_ShowScreenHeader("Pending Borrowing Requests");
		cout << "\n";
		borrowQueue.displayAll();
	}

public:
	static void ShowBorrowingRequestsScreen(MemberList& members, BookList& bookList,
		BorrowQueue& borrowQueue, TransactionHistory& history)
	{
		short choice = 0;

		do
		{
			system("cls");
			_ShowScreenHeader("Borrowing Requests Menu");
			cout << "\t[1] Submit New Borrow Request.\n";
			cout << "\t[2] Process Next Request.\n";
			cout << "\t[3] View Next Request.\n";
			cout << "\t[4] View Pending Requests Queue.\n";
			cout << "\t[5] Main Menu.\n";
			cout << "==========================================================\n";
			cout << "Choose what do you want to do? [1 to 5]? ";
			choice = clsInputValidate::ReadShortNumberBetween(1, 5);

			switch ((enBorrowMenuOptions)choice)
			{
			case eSubmitRequest:
				system("cls");
				_ShowSubmitRequestScreen(members, bookList, borrowQueue, history);
				_GoBackToBorrowMenu();
				break;

			case eProcessNext:
				system("cls");
				_ShowProcessNextRequestScreen(members, bookList, borrowQueue, history);
				_GoBackToBorrowMenu();
				break;

			case eViewNext:
				system("cls");
				_ShowNextRequestScreen(borrowQueue);
				_GoBackToBorrowMenu();
				break;

			case eViewQueue:
				system("cls");
				_ShowPendingQueueScreen(borrowQueue);
				_GoBackToBorrowMenu();
				break;

			case eMainMenu:
				break;
			}
		} while (choice != eMainMenu);
	}
};