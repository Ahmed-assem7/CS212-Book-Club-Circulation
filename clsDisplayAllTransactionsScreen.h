#pragma once

#include <iostream>
#include "clsInputValidate.h"
#include "Global.h"

using namespace std;

class clsDisplayAllTransactionsScreen
{
private :
	static void _ShowScreenHeader(const string& title)
	{
		cout << "==========================================================\n";
		cout << "\t\t" << title << "\n";
		cout << "==========================================================\n";
	}
public:

	static void ShowDisplayAllTransactionsScreen()
	{
		_ShowScreenHeader("Display All Transactions Screen.");
		cout << "\n";
		history.displayAll();
	}

};

