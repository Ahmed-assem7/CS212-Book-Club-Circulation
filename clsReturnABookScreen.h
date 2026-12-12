#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "Global.h"


using namespace std;

class clsReturnABookScreen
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
		cout << "Enter Book ID to return: ";
		int bookId = clsInputValidate::ReadIntNumber();
		return bookId;
	}

	static Member* _FindMember(int memberId)
	{
		Member* member = members.searchMember(memberId);
		if (member == nullptr)
		{
			cout << "\nMember not found.\n";
		}
		return member;
	}

	static Book* _FindBook(int bookId)
	{
		Book* book = bookList.searchById(bookId);
		if (book == nullptr)
		{
			cout << "\nBook not found.\n";
			
		}
		return book;
	}


	static int _FindCurrentBorrowerID(int memberId , int bookId)
	{
		int currentBorrower = history.getCurrentBorrowerId(bookId);
		if (currentBorrower != -1 && currentBorrower != memberId)
		{
			cout << "\nReturn blocked: Currently borrowed by Member ID " << currentBorrower << ".\n";
			
		}
		return currentBorrower;
	}

	static void _PrintTransactionDetailes(Member* member, Book* book)
	{
		cout << "\n\nTransaction Detailes : \n";
		cout << "-------------------------------------------------------\n";
		cout << "\nMember : " << member->name << " (ID: " << member->id << ")\n";
		cout << "Book   : " << book->getTitle() << " (ID: " << book->getId() << ")\n";
		cout << "-------------------------------------------------------\n";
	}

	static bool _ReturnMoreOrNot()
	{
		bool returnMore = true;
		cout << "\n\nDo you want to return another Book ? (y/n): ";
		returnMore = clsInputValidate::ReadYesNo();
		return returnMore;
	}

public:

	static void ShowReturnABookScreen()
	{

		bool returnMore = true;

		do {
			system("cls");

			_ShowScreenHeader("Return a Book Screen");


			int memberId = _ReadMemberID();

			Member* member = _FindMember(memberId);
			if (member == nullptr)
				return;


			int bookId = _ReadBookID();

			Book* book = _FindBook(bookId);
			if (book == nullptr)
				return;


			if (book->isAvailable())
			{
				cout << "\nThis book is already marked as Available.\n";
				return;
			}

			int currentBorrower = _FindCurrentBorrowerID(memberId, bookId);
			if (currentBorrower != -1 && currentBorrower != memberId)
				return;


			_PrintTransactionDetailes(member, book);


			cout << "\nConfirm return? (y/n): ";


			if (clsInputValidate::ReadYesNo())
			{
				string today = clsInputValidate::GetCurrentDate();
				bookList.setBookAvailability(bookId, true);
				returnStack.push(memberId, bookId, book->getTitle(), today);
				history.addTransaction(memberId, bookId, "RETURN", today);

				cout << "\nBook returned successfully (" << today << ").\n";
			}
			else
			{
				cout << "\nReturn cancelled.\n";
			}

			returnMore = _ReturnMoreOrNot();

		} while (returnMore);
	}

};

