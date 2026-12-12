#pragma once

#include <iostream>
#include "clsInputValidate.h"
#include "Global.h"


using namespace std;

class clsViewPendingRequestsQueue
{
private :
	static void _ShowScreenHeader(const string& title)
	{
		cout << "==========================================================\n";
		cout << "\t\t" << title << "\n";
		cout << "==========================================================\n";
	}
public :

	static void ShowViewPendingRequestsQueueScreen()
	{
		_ShowScreenHeader("Pending Borrowing Requests Screen");
		cout << "\n";
		borrowQueue.displayAll();
	}

};

