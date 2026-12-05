#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "MemberList.h"
#include "BookList.h"
#include "clsBookManagementScreen.h"
#include "clsMemberManagementScreen.h"
#include "clsBorrowingRequestsScreen.h"
#include "clsReturnBookScreen.h"
#include "clsTransactionHistoryScreen.h"
#include "clsUndoLastOperationScreen.h"
#include "clsSystemStatisticsScreen.h"
#include "clsEndScreen.h"
using namespace std;

class clsMainScreen
{
private:
	enum enMainMenueOptions {
		eBookManagement = 1, eMemberManagement = 2, eBorrowingRequests = 3, eReturnBook = 4,
		eTransactionHistory = 5, eUndoLastOperation = 6, eSystemStatistics = 7, eExit = 8
	};

	static void _GoBackToMainMenu(MemberList& members, BookList& bookList)
	{
		cout << "\n\nPress any key to go back to Main Menu...";
		system("pause>0");
		ShowMainMenue(members, bookList);
	}

	static void _ShowBookManegementScreen(BookList& bookList)
	{
		clsBookManagementScreen::ShowBookManegementMenue(bookList);
	}

	static void _ShowMemberManegementScreen(MemberList& members)
	{
		clsMemberManagementScreen::ShowMemberManegementMenue(members);
	}

	static void _ShowBorrowingRequestsScreen()
	{
		clsBorrowingRequestsScreen::ShowBorrowingRequestsScreen();
	}

	static void _ShowReturnBookScreen()
	{
		clsReturnBookScreen::ShowReturnBookScreen();
	}

	static void _ShowTransactionHistoryScreen()
	{
		clsTransactionHistoryScreen::ShowTransactionHistoryScreen();
	}

	static void _ShowUndoLastOperationScreen()
	{
		clsUndoLastOperationScreen::ShowUndoLastOperationScreen();
	}

	static void _ShowSystemStatisticsScreen()
	{
		clsSystemStatisticsScreen::ShowSystemStatisticsScreen();
	}

	static void _ShowEndScreen()
	{
		clsEndScreen::ShowEndScreen();
	}

	static void _PerformMainMenueOption(enMainMenueOptions MainMenueOption, MemberList& members, BookList& bookList)
	{
		switch (MainMenueOption)
		{

		case enMainMenueOptions::eBookManagement:
		{
			system("cls");
			_ShowBookManegementScreen(bookList);
			_GoBackToMainMenu(members, bookList);
			break;
		}

		case enMainMenueOptions::eMemberManagement:
		{
			system("cls");
			_ShowMemberManegementScreen(members);
			_GoBackToMainMenu(members, bookList);
			break;
		}

		case enMainMenueOptions::eBorrowingRequests:
		{
			system("cls");
			_ShowBorrowingRequestsScreen();
			_GoBackToMainMenu(members, bookList);
			break;
		}

		case enMainMenueOptions::eReturnBook:
		{
			system("cls");
			_ShowReturnBookScreen();
			_GoBackToMainMenu(members, bookList);
			break;
		}

		case enMainMenueOptions::eTransactionHistory:
		{
			system("cls");
			_ShowTransactionHistoryScreen();
			_GoBackToMainMenu(members, bookList);
			break;
		}

		case enMainMenueOptions::eUndoLastOperation:
		{
			system("cls");
			_ShowUndoLastOperationScreen();
			_GoBackToMainMenu(members, bookList);
			break;
		}

		case enMainMenueOptions::eSystemStatistics:
		{
			system("cls");
			_ShowSystemStatisticsScreen();
			_GoBackToMainMenu(members, bookList);
			break;
		}

		case enMainMenueOptions::eExit:
		{
			system("cls");
			_ShowEndScreen();
			break;
		}

		}
	}

	static short _ReadMainMenueOption()
	{
		cout << "Choose what do you want to do? [1 to 8]? ";
		short Choice = clsInputValidate::ReadShortNumberBetween(1, 8);
		return Choice;
	}

public:
	static void ShowMainMenue(MemberList& members, BookList& bookList)
	{
		system("cls");
		cout << "==========================================================\n";
		cout << "\t\tBook Club Circulation System\n";
		cout << "==========================================================\n";
		cout << "\t[1] Book Management.\n";
		cout << "\t[2] Member Management.\n";
		cout << "\t[3] Borrowing Requests.\n";
		cout << "\t[4] Return Book.\n";
		cout << "\t[5] Transaction History.\n";
		cout << "\t[6] Undo Last Operation.\n";
		cout << "\t[7] System Statistics.\n";
		cout << "\t[8] Exit.\n";
		cout << "==========================================================\n";

		_PerformMainMenueOption((enMainMenueOptions)_ReadMainMenueOption(), members, bookList);
	}

};