#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "MemberList.h"
#include "BookList.h"
#include "BorrowQueue.h"
#include "ReturnStack.h"
#include "TransactionHistory.h"
#include "clsBookManagementScreen.h"
#include "clsMemberManagementScreen.h"
#include "clsBorrowingRequestsScreen.h"
#include "clsReturnBookScreen.h"
#include "clsTransactionHistoryScreen.h"
#include "clsSystemStatisticsScreen.h"
#include "clsEndScreen.h"
using namespace std;

class clsMainScreen
{
private:
	enum enMainMenueOptions {
		eBookManagement = 1,
		eMemberManagement = 2,
		eBorrowingRequests = 3,
		eReturnBook = 4,
		eTransactionHistory = 5,
		eSystemStatistics = 6,
		eExit = 7
	};

	static void _GoBackToMainMenu()
	{
		cout << "\n\nPress any key to go back to Main Menu...";
		system("pause>0");
	}

	static short _ReadMainMenueOption()
	{
		cout << "Choose what do you want to do? [1 to 7]? ";
		return clsInputValidate::ReadShortNumberBetween(1, 7);
	}

public:
	static void ShowMainMenue(MemberList& members, BookList& bookList,
		BorrowQueue& borrowQueue, ReturnStack& returnStack, TransactionHistory& history)
	{
		short choice = 0;

		do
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
			cout << "\t[6] System Statistics.\n";
			cout << "\t[7] Exit.\n";
			cout << "==========================================================\n";

			choice = _ReadMainMenueOption();

			switch ((enMainMenueOptions)choice)
			{
			case eBookManagement:
				system("cls");
				clsBookManagementScreen::ShowBookManegementMenue(bookList, borrowQueue);
				_GoBackToMainMenu();
				break;

			case eMemberManagement:
				system("cls");
				clsMemberManagementScreen::ShowMemberManegementMenue(members, borrowQueue, history);
				_GoBackToMainMenu();
				break;

			case eBorrowingRequests:
				system("cls");
				clsBorrowingRequestsScreen::ShowBorrowingRequestsScreen(members, bookList, borrowQueue, history);
				_GoBackToMainMenu();
				break;

			case eReturnBook:
				system("cls");
				clsReturnBookScreen::ShowReturnBookScreen(members, bookList, returnStack, history);
				_GoBackToMainMenu();
				break;

			case eTransactionHistory:
				system("cls");
				clsTransactionHistoryScreen::ShowTransactionHistoryScreen(history);
				_GoBackToMainMenu();
				break;

			case eSystemStatistics:
				system("cls");
				clsSystemStatisticsScreen::ShowSystemStatisticsScreen(members, bookList, borrowQueue, returnStack, history);
				_GoBackToMainMenu();
				break;

			case eExit:
				system("cls");
				clsEndScreen::ShowEndScreen();
				break;
			}
		} while (choice != eExit);
	}
};