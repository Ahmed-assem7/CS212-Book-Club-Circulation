#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "Global.h"


using namespace std;
class clsProcessNextRequestScreen
{

private :
	static void _ShowScreenHeader(const string& title)
	{
		cout << "==========================================================\n";
		cout << "\t\t" << title << "\n";
		cout << "==========================================================\n";
	}

	static Member* _FindMember(BorrowRequest req)
	{
		Member* member = members.searchMember(req.memberId);
		if (member == nullptr)
		{
			borrowQueue.dequeue(req);
			cout << "\nRequest #" << req.requestId << " removed: Member ID " << req.memberId << " no longer exists.\n";
			
		}
		return member;
	}
	
	static Book* _FindBook(BorrowRequest req)
	{
		Book* book = bookList.searchById(req.bookId);
		if (book == nullptr)
		{
			borrowQueue.dequeue(req);
			cout << "\nRequest #" << req.requestId << " removed: Book ID " << req.bookId << " no longer exists.\n";
			
		}
		return book;

	}

	static bool _IsAvailableBook(Book* book, BorrowRequest req)
	{
		if (!book->isAvailable())
		{
			cout << "\nCannot process Request #" << req.requestId << ": \"" << book->getTitle()
				<< "\" is currently borrowed.\n";
			cout << "The request will remain at the front of the queue until the book is returned.\n";
			return false;
		}
		return true;
	}

	static void _PrintRequestDetailes(Member* member, Book* book, string today )
	{
		

		cout << "\n\nRequest Detailes : \n";
		cout << "-------------------------------------------------------\n";
		cout << "Member : " << member->name << " (ID: " << member->id << ")\n";
		cout << "Book   : " << book->getTitle() << " (ID: " << book->getId() << ")\n";
		cout << "Date   : " << today << "\n";
		cout << "-------------------------------------------------------\n";
	}

	static bool _ProcessNextOrNot()
	{
		bool processNext = true;
		cout << "\n\nDo you want to Proccess the Request after that ? (y/n): ";
		processNext = clsInputValidate::ReadYesNo();
		return processNext;
	}

public :

	static void ShowProcessNextRequestScreen()
	{

		bool processNext = true;

		do {
			system("cls");

			_ShowScreenHeader("Process Next Request Screen");

			BorrowRequest req;
			if (!borrowQueue.front(req))
			{
				cout << "\nNo pending borrowing requests.\n";
				return;
			}

			Member* member = _FindMember(req);
			if (member == nullptr)
				return;

			Book* book = _FindBook(req);
			if (book == nullptr)
				return;

			if (!_IsAvailableBook(book, req))
				return;
			


				borrowQueue.dequeue(req);
				string today = clsInputValidate::GetCurrentDate();
				bookList.setBookAvailability(req.bookId, false);
				history.addTransaction(req.memberId, req.bookId, "BORROW", today);

				cout << "\nRequest #" << req.requestId << " approved successfully.\n";

				_PrintRequestDetailes(member, book, today);
			
			processNext = _ProcessNextOrNot();

		} while (processNext);
	}
};

