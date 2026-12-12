#pragma once

#include <iostream>
#include "clsInputValidate.h"
#include "Global.h"


using namespace std;


class clsDisplayAllReturnedBooksScreen
{
private:
	static void _ShowScreenHeader(const string& title)
	{
		cout << "==========================================================\n";
		cout << "\t\t" << title << "\n";
		cout << "==========================================================\n";
	}
public:
	static void ShowDisplayAllReturnedBooksScreen()
	{
		_ShowScreenHeader("Returned Books");
		cout << "\n";
		returnStack.displayAll();
	}
};

