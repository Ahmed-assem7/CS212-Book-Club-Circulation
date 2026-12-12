#pragma once
#include <iostream>
#include "Global.h"

using namespace std;
class clsDisplayAllBooksSortedByTittleScreen
{
private:
	static void _ShowScreenHeader(const string& title)
	{
		cout << "==========================================================\n";
		cout << "\t\t" << title << "\n";
		cout << "==========================================================\n";
	}
public:
	static void ShowDisplaySortedByTitleScreen()
	{
		_ShowScreenHeader("All Books (Sorted by Title)");
		cout << "\n";
		bookList.displayBooksSortedByTitle();
	}

};

