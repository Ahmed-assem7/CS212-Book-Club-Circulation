#pragma once
#include <iostream>
#include "MemberList.h"

using namespace std;

class clsDisplayAllMembersScreen
{
public:
	static void ShowDisplayAllMembersScreen(MemberList& members)
	{
		cout << "==========================================================\n";
		cout << "\t\tDisplay All Members Screen\n";
		cout << "==========================================================\n";

		members.displayAll();
	}
};