#pragma once

#include <iostream>
#include "clsInputValidate.h"
#include "Global.h"


using namespace std;

class clsViewLastReturnedBookScreen
{
private:
	static void _ShowScreenHeader(const string& title)
	{
		cout << "==========================================================\n";
		cout << "\t\t" << title << "\n";
		cout << "==========================================================\n";
	}

	static void _PrintLastBookInfo(ReturnedBookRecord rec)
	{
		cout << "\n\nNext Book to Reshelve: : \n";
		cout << "-------------------------------------------------------\n";
		cout << "Book   : " << rec.bookTitle << " (ID: " << rec.bookId << ")\n";
		cout << "Member : ID " << rec.memberId << "\n";
		cout << "Date   : " << rec.returnDate << "\n";
		cout << "-------------------------------------------------------\n";
	}
public:

	static void ShowViewLastReturnedBookScreen()
	{
		_ShowScreenHeader("Last Returned Book Screen");

		ReturnedBookRecord rec;
		if (!returnStack.peek(rec))
		{
			cout << "\nNo returned books waiting to be reshelved.\n";
			return;
		}
		_PrintLastBookInfo(rec);
		
	}


};

