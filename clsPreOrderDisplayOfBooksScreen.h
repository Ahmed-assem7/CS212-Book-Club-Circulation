#pragma once
#include <iostream>
#include "Global.h"

using namespace std;
class clsPreOrdereDisplayOfBooksScreen
{
private:
	static void _ShowScreenHeader(const string& title)
	{
		cout << "==========================================================\n";
		cout << "\t\t" << title << "\n";
		cout << "==========================================================\n";
	}
public:
	static void ShowDisplayPreOrderScreen()
	{
		_ShowScreenHeader("Books (Pre-Order Traversal)");
		cout << "\n";
		bookList.displayPreOrder();
	}
};

