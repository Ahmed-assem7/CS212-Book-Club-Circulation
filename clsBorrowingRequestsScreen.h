#pragma once
#include <iostream>
#include <string>
#include "clsInputValidate.h"
#include "clsSubmitRequestScreen.h"
#include "clsProcessNextRequestScreen.h"
#include "clsViewNextRequestScreen.h"
#include "clsViewPendingRequestsQueue.h"

#include "Global.h"

using namespace std;

class clsBorrowingRequestsScreen
{
private:
	enum enBorrowingRequestsMenueOptions {
		eSubmitRequest = 1,
		eProccessNextRequest = 2,
		eViewNextRequest = 3,
		eViewPendingRequestQueue = 4,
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
		ShowBorrowingRequestsMenue();
	}

	static void _ShowSubmitRequestScreen()
	{
		clsSubmitRequestScreen::ShowSubmitRequestScreen();
	}

	static void _ShowProcessNextRequestScreen()
	{
		clsProcessNextRequestScreen::ShowProcessNextRequestScreen();
	}

	static void _ShowViewNextRequestScreen()
	{
		clsViewNextRequestScreen::ShowViewNextRequestScreen();
	}

	static void _ShowViewPendingRequestsQueueScreen()
	{
		clsViewPendingRequestsQueue::ShowViewPendingRequestsQueueScreen();
	}

	static short _ReadBorrowingRequestsMenueOption()
	{
		short choice = 0;
		cout << "Choose what do you want to do? [1 to 5]? ";
		choice = clsInputValidate::ReadShortNumberBetween(1, 5);
		return choice;
	}

	static void _PerformBorrowingRequestMenue(enBorrowingRequestsMenueOptions BorrowingRequestsMenueOption)
	{
		switch (BorrowingRequestsMenueOption)
		{
		case eSubmitRequest:
			system("cls");
			_ShowSubmitRequestScreen();
			_GoBackToBorrowMenu();
			break;

		case eProccessNextRequest:
			system("cls");
			_ShowProcessNextRequestScreen();
			_GoBackToBorrowMenu();
			break;

		case eViewNextRequest:
			system("cls");
			_ShowViewNextRequestScreen();
			_GoBackToBorrowMenu();
			break;

		case eViewPendingRequestQueue:
			system("cls");
			_ShowViewPendingRequestsQueueScreen();
			_GoBackToBorrowMenu();
			break;

		case eMainMenu:
		{

		}

		}
	}

public:
	static void ShowBorrowingRequestsMenue()
	{
		
			system("cls");
			_ShowScreenHeader("Borrowing Requests Menu");
			cout << "\t[1] Submit New Borrow Request.\n";
			cout << "\t[2] Process Next Request.\n";
			cout << "\t[3] View Next Request.\n";
			cout << "\t[4] View Pending Requests Queue.\n";
			cout << "\t[5] Main Menu.\n";
			cout << "==========================================================\n";
			
			_PerformBorrowingRequestMenue(enBorrowingRequestsMenueOptions(_ReadBorrowingRequestsMenueOption()));
	}
};