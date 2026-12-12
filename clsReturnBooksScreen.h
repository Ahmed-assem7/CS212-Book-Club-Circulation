#pragma once
#include <iostream>
#include <string>
#include <limits>
#include "clsInputValidate.h"
#include "clsReturnABookScreen.h"
#include "clsReshelveLatestBookScreen.h"
#include "clsViewLastReturnedBookScreen.h"
#include"clsDisplayAllReturnedBooksScreen.h"

#include "Global.h"

using namespace std;

class clsReturnBooksScreen
{
private:
	enum enReturnBooksMenueOptions {
		eReturnBook = 1,
		eReshelveLatestReturnedBook = 2,
		eViewLastReturnedBook = 3,
		eDisplayAllReturnedBooks = 4,
		eMainMenu = 5
	};

	static void _ShowScreenHeader(const string& title)
	{
		cout << "==========================================================\n";
		cout << "\t\t" << title << "\n";
		cout << "==========================================================\n";
	}


	static void _GoBackToReturnMenu()
	{
		cout << "\n\nPress any key to go back to Return Book Menu...";
		system("pause>0");
		ShowReturnBooksMenueScreen();
	}

	static void _ShowReturnABookScreen()
	{
		clsReturnABookScreen::ShowReturnABookScreen();
	}

	static void _ShowReshelveLatestBookScreen()
	{
		clsReshelveLatestBookScreen::ShowReshelveLatestBookScreen();
	}

	static void _ShowViewLastReturnedBookScreen()
	{
		clsViewLastReturnedBookScreen::ShowViewLastReturnedBookScreen();
	}

	static void _ShowDisplayAllReturnedBooksScreen()
	{
		clsDisplayAllReturnedBooksScreen::ShowDisplayAllReturnedBooksScreen();
	}

	static short _ReadReturnBooksMenueOption()
	{
		short choice = 0;
		cout << "Choose what do you want to do? [1 to 5]? ";
		choice = clsInputValidate::ReadShortNumberBetween(1, 5);
		return choice;
	}

	static void _PerformReturnBooksMenue(enReturnBooksMenueOptions ReturnBooksMenueOption)
	{
		switch (ReturnBooksMenueOption)
		{
		case eReturnBook:
			system("cls");
			_ShowReturnABookScreen();
			_GoBackToReturnMenu();
			break;

		case eReshelveLatestReturnedBook:
			system("cls");
			_ShowReshelveLatestBookScreen();
			_GoBackToReturnMenu();
			break;

		case eViewLastReturnedBook:
			system("cls");
			_ShowViewLastReturnedBookScreen();
			_GoBackToReturnMenu();
			break;

		case eDisplayAllReturnedBooks:
			system("cls");
			_ShowDisplayAllReturnedBooksScreen();
			_GoBackToReturnMenu();
			break;

		case eMainMenu:
		{

		}

		}
	}

public:
	static void ShowReturnBooksMenueScreen()
	{
		
			system("cls");
			_ShowScreenHeader("Return Books Menue.");
			cout << "\t[1] Return a Book.\n";
			cout << "\t[2] Reshelve Latest Book.\n";
			cout << "\t[3] View Last Returned Book.\n";
			cout << "\t[4] Display Returned Books.\n";
			cout << "\t[5] Main Menu.\n";
			cout << "==========================================================\n";
			
			_PerformReturnBooksMenue(enReturnBooksMenueOptions(_ReadReturnBooksMenueOption()));
			
	}
};