#pragma once
#include <iostream>
#include "Global.h"


using namespace std;

class clsDisplayAllMembersScreen
{
public:
	static void ShowDisplayAllMembersScreen()
	{
		cout << "==========================================================\n";
		cout << "\t\tDisplay All Members Screen\n";
		cout << "==========================================================\n";

		members.displayAll();
	}
};