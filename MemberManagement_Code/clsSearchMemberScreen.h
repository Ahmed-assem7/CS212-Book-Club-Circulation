#pragma once
#include <iostream>
#include "clsInputValidate.h"
#include "MemberList.h"

using namespace std;

class clsSearchMemberScreen
{
public:
	static void ShowSearchMemberScreen(MemberList& members)
	{
		cout << "==========================================================\n";
		cout << "\t\tSearch Member Screen\n";
		cout << "==========================================================\n";

		cout << "\nEnter Member ID to search: ";
		int id = clsInputValidate::ReadIntNumber();

		Member* found = members.searchMember(id);

		if (found == nullptr)
		{
			cout << "\nMember not found.\n";
		}
		else
		{
			cout << "\nMember Found:\n";
			cout << "ID    : " << found->id << "\n";
			cout << "Name  : " << found->name << "\n";
			cout << "Phone : " << found->phone << "\n";
		}
	}
};