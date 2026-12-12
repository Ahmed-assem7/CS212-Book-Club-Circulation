#pragma once
#include <iostream>
#include "Global.h"

using namespace std;

class clsDisplayAllBooksScreen
{
private:
	static void _ShowScreenHeader(const string& title)
	{
		cout << "==========================================================\n";
		cout << "\t\t" << title << "\n";
		cout << "==========================================================\n";
	}
public:

	static void ShowDisplayAllBooksScreen()
	{
		_ShowScreenHeader("All Books (Sorted by ID)");
		cout << "\n";
		bookList.displayAllBooks();
	}
};

