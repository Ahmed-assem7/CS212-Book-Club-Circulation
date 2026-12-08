#pragma once
#include <iostream>
#include <string>
#include <limits>
#include "clsInputValidate.h"
#include "MemberList.h"
#include "BookList.h"
#include "ReturnStack.h"
#include "TransactionHistory.h"
using namespace std;

class clsReturnBookScreen
{
private:
	enum enReturnMenuOptions {
		eReturnBook = 1,
		eReshelveTop = 2,
		ePeekTop = 3,
		eViewStack = 4,
		eMainMenu = 5
	};

	static void _ShowScreenHeader(const string& title)
	{
		const int width = 58;
		int padding = (width - static_cast<int>(title.length())) / 2;
		if (padding < 0)
			padding = 0;

		cout << string(width, '=') << "\n";
		cout << string(padding, ' ') << title << "\n";
		cout << string(width, '=') << "\n";
	}

	static void _GoBackToReturnMenu()
	{
		cout << "\n\nPress any key to go back to Return Book Menu...";
		system("pause>0");
	}

	static void _ShowReturnABookScreen(MemberList& members, BookList& bookList,
		ReturnStack& returnStack, TransactionHistory& history)
	{
		_ShowScreenHeader("Return a Book");

		cout << "\nEnter Member ID: ";
		int memberId = clsInputValidate::ReadIntNumber();
		Member* member = members.searchMember(memberId);
		if (member == nullptr)
		{
			cout << "\nMember not found.\n";
			return;
		}

		cout << "Enter Book ID to return: ";
		int bookId = clsInputValidate::ReadIntNumber();
		Book* book = bookList.searchById(bookId);
		if (book == nullptr)
		{
			cout << "\nBook not found.\n";
			return;
		}

		if (book->isAvailable())
		{
			cout << "\nThis book is already marked as Available.\n";
			return;
		}

		int currentBorrower = history.getCurrentBorrowerId(bookId);
		if (currentBorrower != -1 && currentBorrower != memberId)
		{
			cout << "\nReturn blocked: Currently borrowed by Member ID " << currentBorrower << ".\n";
			return;
		}

		cout << "\nMember : " << member->name << " (ID: " << memberId << ")\n";
		cout << "Book   : " << book->getTitle() << " (ID: " << bookId << ")\n";
		cout << "\nConfirm return? (y/n): ";
		char confirm;
		cin >> confirm;
		cin.ignore(numeric_limits<streamsize>::max(), '\n');

		if (confirm == 'y' || confirm == 'Y')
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
	}

	static void _ShowReshelveTopScreen(ReturnStack& returnStack)
	{
		_ShowScreenHeader("Reshelve Latest Book");

		ReturnedBookRecord rec;
		if (!returnStack.pop(rec))
		{
			cout << "\nNo returned books waiting to be reshelved.\n";
			return;
		}

		cout << "\nBook reshelved successfully:\n";
		cout << "Book   : " << rec.bookTitle << " (ID: " << rec.bookId << ")\n";
		cout << "Member : ID " << rec.memberId << "\n";
		cout << "Date   : " << rec.returnDate << "\n";
	}

	static void _ShowPeekTopScreen(ReturnStack& returnStack)
	{
		_ShowScreenHeader("Last Returned Book");

		ReturnedBookRecord rec;
		if (!returnStack.peek(rec))
		{
			cout << "\nNo returned books waiting to be reshelved.\n";
			return;
		}

		cout << "\nNext Book to Reshelve:\n";
		cout << "Book   : " << rec.bookTitle << " (ID: " << rec.bookId << ")\n";
		cout << "Member : ID " << rec.memberId << "\n";
		cout << "Date   : " << rec.returnDate << "\n";
	}

	static void _ShowReturnStackScreen(ReturnStack& returnStack)
	{
		_ShowScreenHeader("Returned Books");
		cout << "\n";
		returnStack.displayAll();
	}

public:
	static void ShowReturnBookScreen(MemberList& members, BookList& bookList,
		ReturnStack& returnStack, TransactionHistory& history)
	{
		short choice = 0;

		do
		{
			system("cls");
			_ShowScreenHeader("Return Book Menu");
			cout << "\t[1] Return a Book.\n";
			cout << "\t[2] Reshelve Latest Book.\n";
			cout << "\t[3] View Last Returned Book.\n";
			cout << "\t[4] Display Returned Books.\n";
			cout << "\t[5] Main Menu.\n";
			cout << "==========================================================\n";
			cout << "Choose what do you want to do? [1 to 5]? ";
			choice = clsInputValidate::ReadShortNumberBetween(1, 5);

			switch ((enReturnMenuOptions)choice)
			{
			case eReturnBook:
				system("cls");
				_ShowReturnABookScreen(members, bookList, returnStack, history);
				_GoBackToReturnMenu();
				break;

			case eReshelveTop:
				system("cls");
				_ShowReshelveTopScreen(returnStack);
				_GoBackToReturnMenu();
				break;

			case ePeekTop:
				system("cls");
				_ShowPeekTopScreen(returnStack);
				_GoBackToReturnMenu();
				break;

			case eViewStack:
				system("cls");
				_ShowReturnStackScreen(returnStack);
				_GoBackToReturnMenu();
				break;

			case eMainMenu:
				break;
			}
		} while (choice != eMainMenu);
	}
};