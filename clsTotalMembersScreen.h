#pragma once
#include <iostream>
#include "Global.h"


using namespace std;

class clsTotalMembersScreen
{
public:
	static void ShowTotalMembersScreen()
	{
		cout << "==========================================================\n";
		cout << "\t\tTotal Members Screen\n";
		cout << "==========================================================\n";

		cout << "\nTotal Registered Members: " << members.size() << "\n";
	}
};