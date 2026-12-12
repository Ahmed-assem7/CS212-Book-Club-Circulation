#pragma once
#include <iostream>
#include "Global.h"

using namespace std;

class clsDisplayAvilableBooksScreen
{
private :
	static void _ShowScreenHeader(const string& title)
	{
		cout << "==========================================================\n";
		cout << "\t\t" << title << "\n";
		cout << "==========================================================\n";
	}
public:

	static void ShowDisplayAvailableBooksScreen()
	{
		_ShowScreenHeader("Available Books");
		cout << "\n";
		bookList.displayAvailableBooks();
	}
};

