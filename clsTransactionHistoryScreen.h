#pragma once
#include <iostream>
#include <string>
#include "clsInputValidate.h"
#include "TransactionHistory.h"
using namespace std;

class clsTransactionHistoryScreen
{
private:
	enum enHistoryMenuOptions {
		eDisplayAll = 1,
		eSearchByMember = 2,
		eSearchByBook = 3,
		eMainMenu = 4
	};

	static void _ShowScreenHeader(const string& title)
	{
		cout << "==========================================================\n";
		cout << "\t\t" << title << "\n";
		cout << "==========================================================\n";
	}

	static void _GoBackToHistoryMenu()
	{
		cout << "\n\nPress any key to go back to Transaction History Menu...";
		system("pause>0");
	}

public:
	static void ShowTransactionHistoryScreen(TransactionHistory& history)
	{
		short choice = 0;

		do
		{
			system("cls");
			_ShowScreenHeader("Transaction History Menu");
			cout << "\t[1] Display All Transactions.\n";
			cout << "\t[2] Search Transactions by Member ID.\n";
			cout << "\t[3] Search Transactions by Book ID.\n";
			cout << "\t[4] Main Menu.\n";
			cout << "==========================================================\n";
			cout << "Choose what do you want to do? [1 to 4]? ";
			choice = clsInputValidate::ReadShortNumberBetween(1, 4);

			switch ((enHistoryMenuOptions)choice)
			{
			case eDisplayAll:
				system("cls");
				_ShowScreenHeader("All Transactions");
				cout << "\n";
				history.displayAll();
				_GoBackToHistoryMenu();
				break;

			case eSearchByMember:
			{
				system("cls");
				_ShowScreenHeader("Transactions by Member ID");
				cout << "\nEnter Member ID: ";
				int memberId = clsInputValidate::ReadIntNumber();
				cout << "\n";
				history.displayByMember(memberId);
				_GoBackToHistoryMenu();
				break;
			}

			case eSearchByBook:
			{
				system("cls");
				_ShowScreenHeader("Transactions by Book ID");
				cout << "\nEnter Book ID: ";
				int bookId = clsInputValidate::ReadIntNumber();
				cout << "\n";
				history.displayByBook(bookId);
				_GoBackToHistoryMenu();
				break;
			}

			case eMainMenu:
				break;
			}
		} while (choice != eMainMenu);
	}
};