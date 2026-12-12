#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "Global.h"


using namespace std;

class clsViewNextRequestScreen
{
private :
	static void _ShowScreenHeader(const string& title)
	{
		cout << "==========================================================\n";
		cout << "\t\t" << title << "\n";
		cout << "==========================================================\n";
	}

	static void _PrintNextRequestDetailes(BorrowRequest req)
	{


		cout << "\n\nNext Request in Queue : \n";
		cout << "-------------------------------------------------------\n";
		cout << "Request ID : #" << req.requestId << "\n";
		cout << "Member ID  : " << req.memberId << "\n";
		cout << "Book ID    : " << req.bookId << "\n";
		cout << "Date       : " << req.requestDate << "\n";
		cout << "-------------------------------------------------------\n";
	}

public :

	static void ShowViewNextRequestScreen()
	{
		_ShowScreenHeader("Next Borrow Request");

		BorrowRequest req;
		if (!borrowQueue.front(req))
		{
			cout << "\nNo pending borrowing requests.\n";
			return;
		}

		_PrintNextRequestDetailes(req);
	}
};

