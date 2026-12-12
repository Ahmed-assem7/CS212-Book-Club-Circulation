#pragma once
#include <iostream>
#include <string>
#include "clsInputValidate.h"
#include"clsAddBookScreen.h"
#include"clsUpdateBookScreen.h"
#include "clsRemoveBookScreen.h"
#include "clsSearchBookByIdScreen.h"
#include "clsSearchBookByTitleScreen.h"
#include "clsDisplayAllBooksScreen.h"
#include"clsDisplayAllBooksSortedByTittleScreen.h"
#include "clsDisplayAvilableBooksScreen.h"
#include "clsPreOrderDisplayOfBooksScreen.h"

#include "Global.h"


using namespace std;

class clsBookManagementScreen
{
private:
	enum enBookManagementMenuOptions {
		eAddBook = 1,
		eUpdateBook = 2,
		eRemoveBook = 3,
		eSearchById = 4,
		eSearchByTitle = 5,
		eDisplayAllBooks = 6,
		eDisplaySortedByTitle = 7,
		eDisplayAvailableBooks = 8,
		eDisplayPreOrder = 9,
		eMainMenu = 10
	};

	static void _ShowScreenHeader(const string& title)
	{
		cout << "==========================================================\n";
		cout << "\t\t" << title << "\n";
		cout << "==========================================================\n";
	}

	static void _GoBackToBookManagementMenu()
	{
		cout << "\n\nPress any key to go back to Book Management Menu...";
		system("pause>0");
		ShowBookManegementMenue();
	}

	static void _ShowAddBookScreen()
	{
		clsAddBookScreen::ShowAddBookScreen();
	}

	static void _ShowUpdateBookScreen()
	{
		clsUpdateBookScreen::ShowUpdateBookScreen();
	}

	static void _ShowRemoveBookScreen()
	{
		clsRemoveBookScreen::ShowRemoveBookScreen();
	}

	static void _ShowSearchByIdScreen()
	{
		clsSearchBookByIdScreen::ShowSearchByIdScreen();
	}

	static void _ShowSearchByTitleScreen()
	{
		clsSearchBookByTitleScreen::ShowSearchByTitleScreen();
	}

	static void _ShowDisplayAllBooksScreen()
	{
		clsDisplayAllBooksScreen::ShowDisplayAllBooksScreen();
	}

	static void _ShowDisplaySortedByTitleScreen()
	{
		clsDisplayAllBooksSortedByTittleScreen::ShowDisplaySortedByTitleScreen();
	}

	static void _ShowDisplayAvailableBooksScreen()
	{
		clsDisplayAvilableBooksScreen::ShowDisplayAvailableBooksScreen();
	}

	static void _ShowDisplayPreOrderScreen()
	{
		clsPreOrdereDisplayOfBooksScreen::ShowDisplayPreOrderScreen();
	}

	static short _ReadBookManagementMenuOption()
	{
		cout << "Choose what do you want to do? [1 to 10]? ";
		return clsInputValidate::ReadShortNumberBetween(1, 10);
	}

	static short _ReadBookManagementMenueOption()
	{
		short choice = 0;
		cout << "Choose what do you want to do? [1 to 10]? ";
		choice = clsInputValidate::ReadShortNumberBetween(1, 10);
		return choice;
	}
	static void _PerformBookManagementMenue(enBookManagementMenuOptions BookManagementMenuOption)
	{
		switch (BookManagementMenuOption)
		{
		case eAddBook:
			system("cls");
			_ShowAddBookScreen();
			_GoBackToBookManagementMenu();
			break;

		case eUpdateBook:
			system("cls");
			_ShowUpdateBookScreen();
			_GoBackToBookManagementMenu();
			break;

		case eRemoveBook:
			system("cls");
			_ShowRemoveBookScreen();
			_GoBackToBookManagementMenu();
			break;

		case eSearchById:
			system("cls");
			_ShowSearchByIdScreen();
			_GoBackToBookManagementMenu();
			break;

		case eSearchByTitle:
			system("cls");
			_ShowSearchByTitleScreen();
			_GoBackToBookManagementMenu();
			break;

		case eDisplayAllBooks:
			system("cls");
			_ShowDisplayAllBooksScreen();
			_GoBackToBookManagementMenu();
			break;

		case eDisplaySortedByTitle:
			system("cls");
			_ShowDisplaySortedByTitleScreen();
			_GoBackToBookManagementMenu();
			break;

		case eDisplayAvailableBooks:
			system("cls");
			_ShowDisplayAvailableBooksScreen();
			_GoBackToBookManagementMenu();
			break;

		case eDisplayPreOrder:
			system("cls");
			_ShowDisplayPreOrderScreen();
			_GoBackToBookManagementMenu();
			break;

		case eMainMenu:
		{

		}

		}
	}


public:
	static void ShowBookManegementMenue()
	{
		
			system("cls");
			cout << "==========================================================\n";
			cout << "\t\tBook Management Menu\n";
			cout << "==========================================================\n";
			cout << "\t[1] Add Book.\n";
			cout << "\t[2] Update Book.\n";
			cout << "\t[3] Remove Book.\n";
			cout << "\t[4] Search Book by ID.\n";
			cout << "\t[5] Search Book by Title.\n";
			cout << "\t[6] Display All Books (By ID).\n";
			cout << "\t[7] Display All Books (By Title).\n";
			cout << "\t[8] Display Available Books.\n";
			cout << "\t[9] Display Books (Pre-Order).\n";
			cout << "\t[10] Main Menu.\n";
			cout << "==========================================================\n";

			_PerformBookManagementMenue(enBookManagementMenuOptions(_ReadBookManagementMenueOption()));
			
	}
};