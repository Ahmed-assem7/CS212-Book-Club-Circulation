#pragma once
#include <iostream>
#include "MemberList.h"

using namespace std;

class clsTotalMembersScreen
{
public:
	static void ShowTotalMembersScreen(MemberList& members)
	{
		cout << "==========================================================\n";
		cout << "\t\tTotal Members Screen\n";
		cout << "==========================================================\n";

		cout << "\nTotal Registered Members: " << members.size() << "\n";
	}
};