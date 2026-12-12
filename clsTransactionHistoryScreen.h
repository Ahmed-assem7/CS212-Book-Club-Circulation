#pragma once
#include <iostream>
#include <string>
#include "clsInputValidate.h"
#include "clsDisplayAllTransactionsScreen.h"
#include "clsSearchTransactionsByMemberIDScreen.h"
#include "clsSearchTransactionsByBookIDScreen.h"

#include "Global.h"

using namespace std;

class clsTransactionHistoryScreen
{
private:
	enum enTransactionHistoryMenueOptions {
		eDisplayAllTransactions = 1,
		eSearchTransactionsByMemberID = 2,
		eSearchTransactionsByBookID = 3,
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
		ShowTransactionHistoryMenueScreen();
	}


	static short _ReadTransactionHistoryMenueOption()
	{
		short choice = 0;
		cout << "Choose what do you want to do? [1 to 4]? ";
		choice = clsInputValidate::ReadShortNumberBetween(1, 4);
		return choice;
	}

	static void _PerformTransactionHistoryMenue(enTransactionHistoryMenueOptions TransactionHistoryMenueOption)
	{
		switch (TransactionHistoryMenueOption)
		{
		case eDisplayAllTransactions:
			system("cls");
			clsDisplayAllTransactionsScreen::ShowDisplayAllTransactionsScreen();
			_GoBackToHistoryMenu();
			break;

		case eSearchTransactionsByMemberID:
		{
			system("cls");
			clsSearchTransactionsByMemberIDScreen::ShowSearchTransactionsByMemberIDScreen();
			_GoBackToHistoryMenu();
			break;
		}

		case eSearchTransactionsByBookID:
		{
			system("cls");
			clsSearchTransactionsByBookIDScreen::ShowSearchTransactionsByBookIDScreen();
			_GoBackToHistoryMenu();
			break;
		}

		case eMainMenu:
		{

		}

		}
	}

public:
	static void ShowTransactionHistoryMenueScreen()
	{
		
			system("cls");
			_ShowScreenHeader("Transaction History Menu");
			cout << "\t[1] Display All Transactions.\n";
			cout << "\t[2] Search Transactions by Member ID.\n";
			cout << "\t[3] Search Transactions by Book ID.\n";
			cout << "\t[4] Main Menu.\n";
			cout << "==========================================================\n";
			
			_PerformTransactionHistoryMenue(enTransactionHistoryMenueOptions(_ReadTransactionHistoryMenueOption()));
	}
};