#pragma once

#include <iostream>
#include "clsInputValidate.h"
#include "Global.h"

using namespace std;

class clsSearchTransactionsByBookIDScreen
{
private:
	static void _ShowScreenHeader(const string& title)
	{
		cout << "==========================================================\n";
		cout << "\t\t" << title << "\n";
		cout << "==========================================================\n";
	}
	static int _ReadBookID()
	{
		cout << "\nEnter Book ID: ";
		int bookId = clsInputValidate::ReadIntNumber();
		return bookId;
	}
public:
	static void ShowSearchTransactionsByBookIDScreen()
	{
		_ShowScreenHeader("Search Transactions by Book ID Screen.");
		
		int bookId = _ReadBookID();
		cout << "\n";
		history.displayByBook(bookId);
	}
};

