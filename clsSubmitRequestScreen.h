#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "Global.h"


using namespace std;

class clsSubmitRequestScreen
{

private :
	static void _ShowScreenHeader(const string& title)
	{
		cout << "==========================================================\n";
		cout << "\t\t" << title << "\n";
		cout << "==========================================================\n";
	}

	static int _ReadMemberID()
	{
		cout << "\nEnter Member ID: ";
		int id = clsInputValidate::ReadIntNumber();
		return id;
	}

	static int _ReadBookID()
	{
		cout << "\nEnter Book ID: ";
		int id = clsInputValidate::ReadPositiveIntNumber();
		return id;
	}

	static Member* _FindMember(int id)
	{
		Member* found = members.searchMember(id);

		if (found == nullptr)
		{
			cout << "\nMember not found :-( \n";
		}
		
		return found;
	}

	static Book* _FindBook(int bookId)
	{
		Book* book = bookList.searchById(bookId);

		if (book == nullptr)
		{
			cout << "\nBook not found :-( \n";
		}

		return book;
	}


	static bool _DidBorrowThisBook(int BookID , int MemberID)
	{
		if (history.getCurrentBorrowerId(BookID) == MemberID)
		{
			cout << "\nThis member already has this book borrowed.\n";
			return true;
		}
		return false;
	}

	static bool _HasaPendingRequestForThisBook(int BookID, int MemberID)
	{
		if (borrowQueue.hasPendingRequest(MemberID, BookID))
		{
			cout << "\nThis member already has a pending request for this book.\n";
			return true;
		}
		return false;
	}

	static void _PrintRequestDetailes(Member* member, Book* book , string today)
	{

		cout << "\n\nRequest Detailes : \n";
		cout << "-------------------------------------------------------\n";
		cout << "Member : " << member->name << " (ID: " << member->id << ")\n";
		cout << "Book   : " << book->getTitle() << " (ID: " << book->getId() << ")\n";
		cout << "Date   : " << today << "\n";
		cout << "-------------------------------------------------------\n";
	}

	static bool _BorrowMoreOrNot()
	{
		bool borrowMore = true;
		cout << "\n\nDo you want to Submit another Request ? (y/n): ";
		borrowMore = clsInputValidate::ReadYesNo();
		return borrowMore;
	}

public :

	static void ShowSubmitRequestScreen()
	{
		bool borrowMore = true;

		do {

			system("cls");

			_ShowScreenHeader("Submit Borrow Request Screen ");

			int memberId = _ReadMemberID();

			Member* member = _FindMember(memberId);
			if (member)
			{
				int bookId = _ReadBookID();
				Book* book = _FindBook(bookId);
				if (book)
				{

					if (_DidBorrowThisBook(bookId, memberId))
						return;

					if (_HasaPendingRequestForThisBook(bookId, memberId))
						return;

					if (!book->isAvailable())
						cout << "\nNote: \"" << book->getTitle() << "\" is currently borrowed. Request will be queued.\n";


					string today = clsInputValidate::GetCurrentDate();
					borrowQueue.enqueue(memberId, bookId, today);

					cout << "\nRequest added to queue successfully.\n";

					_PrintRequestDetailes(member, book, today);
				}
			}

			borrowMore = _BorrowMoreOrNot();

		} while (borrowMore);
		
	}

};

