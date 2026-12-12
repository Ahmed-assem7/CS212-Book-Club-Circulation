#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "Global.h"


using namespace std;


class clsReshelveLatestBookScreen
{
private:
	static void _ShowScreenHeader(const string& title)
	{
		cout << "==========================================================\n";
		cout << "\t\t" << title << "\n";
		cout << "==========================================================\n";
	}

	static void _PrintReshelveProccessDetailes(ReturnedBookRecord rec)
	{
		cout << "\n\nReshelve Proccess Detailes : \n";
		cout << "-------------------------------------------------------\n";
		cout << "Book   : " << rec.bookTitle << " (ID: " << rec.bookId << ")\n";
		cout << "Member : ID " << rec.memberId << "\n";
		cout << "Date   : " << rec.returnDate << "\n";
		cout << "-------------------------------------------------------\n";
	}

public:

	static void ShowReshelveLatestBookScreen()
	{
		_ShowScreenHeader("Reshelve Latest Book Screen");

		ReturnedBookRecord rec;
		if (!returnStack.pop(rec))
		{
			cout << "\nNo returned books waiting to be reshelved.\n";
			return;
		}

		cout << "\nBook reshelved successfully:\n";
		_PrintReshelveProccessDetailes(rec);
	}

};

